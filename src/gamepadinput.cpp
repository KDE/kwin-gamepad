/*
    SPDX-FileCopyrightText: 2023 Aleix Pol Gonzalez <aleix.pol_gonzalez@mercedes-benz.com>

    SPDX-License-Identifier: LGPL-2.0-or-later
*/

#include "gamepadinput.h"
#include "inputfd_v1_interface.h"
#include <Solid/Block>
#include <Solid/Device>
#include <Solid/DeviceNotifier>
#include <Solid/GenericInterface>
#include <Solid/Predicate>

#include <kwingamepadinput_logging.h>
#include <wayland_server.h>

#include <QRegularExpression>
#include <QRegularExpressionMatch>

namespace KWin
{

GamePadInput::GamePadInput()
    : m_interfaceInputFd(new InputFdManagerV1Interface(waylandServer()->display(), this))
{
    const auto addDevice = [this](const Solid::Device &device) {
        if (!device.is<Solid::Block>()) {
            return;
        }
        auto inputDevice = device.as<Solid::Block>();
        auto generic = device.as<Solid::GenericInterface>();
        if (!generic) {
            qCDebug(KWIN_GAMEPAD) << "Device without generic interfaces" << inputDevice->device();
            return;
        }
        if (!generic->property("ID_INPUT_JOYSTICK").toBool()) {
            qCDebug(KWIN_GAMEPAD) << "no ID_INPUT_JOYSTICK for" << inputDevice->device() << device.product() << generic->allProperties();
            return;
        }
        if (!qEnvironmentVariableIsSet("XDG_CURRENT_DESKTOP") && !generic->property("CURRENT_TAGS").toString().contains(QLatin1String(":ugamepad:"))) {
            qCDebug(KWIN_GAMEPAD) << "no :ugamepad: in CURRENT_TAGS for" << inputDevice->device() << device.product() << generic->allProperties();
            return;
        }
        if (inputDevice->device().contains("/js")) {
            qCDebug(KWIN_GAMEPAD) << "no js0" << inputDevice->device();
            return;
        }
        qCInfo(KWIN_GAMEPAD) << "Found gamepad:" << device.product() << device.as<Solid::Block>()->device() << generic->allProperties();
        QString name = generic->property("ID_MODEL").toString();
        if (name.isEmpty()) {
            name = inputDevice->device();
        }
        InputFdDeviceEvdevV1Interface *gamepad = new InputFdDeviceEvdevV1Interface(waylandServer()->display(), inputDevice->device(), name, generic->property("ID_VENDOR_ID").toInt(), generic->property("ID_MODEL_ID").toInt(), device.udi());

        QString devlinks_property = generic->property("DEVLINKS").toString();
        std::unique_ptr<QRegularExpressionMatch> regex_match = std::make_unique<QRegularExpressionMatch>();
        QString seat_string = "seat0";
        QString reg_seatid_expression = R"((?<seat>seat)(?<seat_id>\d+))";
        if (devlinks_property.contains(QRegularExpression(reg_seatid_expression), regex_match.get())) {
            qCInfo(KWIN_GAMEPAD) << "extracted seat id from the devlinks property: " << regex_match->captured("seat_id");
            seat_string = regex_match->captured("seat") + regex_match->captured("seat_id");   
        } else {
            qCWarning(KWIN_GAMEPAD) << "regex failed to find a match for a seat: " << devlinks_property << " contains returns: " << devlinks_property.contains(QRegularExpression(reg_seatid_expression), regex_match.get());
        }
        gamepad->setGamepadName(seat_string + "_" + gamepad->getGamepadName());


        auto seats = waylandServer()->display()->seats();
        qCInfo(KWIN_GAMEPAD) << "Total seats: " << seats.size();
        if (seats.isEmpty()) {
            qCWarning(KWIN_GAMEPAD) << "we need seats!";
            return;
        }
        auto seat = m_interfaceInputFd->get(seats.constFirst());
        seat->setFocusedSurfaceWithSeat(seats.constFirst());
        connect(Solid::DeviceNotifier::instance(), &Solid::DeviceNotifier::deviceRemoved, gamepad, [seat, gamepad](const QString &uid) {
            if (uid == gamepad->udi() && !gamepad->property("done").toBool()) {
                gamepad->setProperty("done", 1);
                seat->removeGamepad(gamepad);
            }
        });
        seat->addGamepad(gamepad);
    };
    auto notifier = Solid::DeviceNotifier::instance();
    auto addDeviceUdi = [addDevice](const QString &udi) {
        addDevice(Solid::Device(udi));
    };
    connect(notifier, &Solid::DeviceNotifier::deviceAdded, this, addDeviceUdi);
    const auto devices = Solid::Device::listFromType(Solid::DeviceInterface::GenericInterface);
    qCInfo(KWIN_GAMEPAD) << "found gamepad candidates:" << devices.count();
    for (const Solid::Device &device : devices) {
        addDevice(device);
    }
}

} // namespace KWin

#include "moc_gamepadinput.cpp"
