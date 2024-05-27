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

namespace KWin
{

GamePadInput::GamePadInput()
    : m_interfaceInputFd(new InputFdManagerV1Interface(effects->waylandDisplay(), this))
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
        InputFdDeviceEvdevV1Interface *gamepad = new InputFdDeviceEvdevV1Interface(effects->waylandDisplay(), inputDevice->device(), name, generic->property("ID_VENDOR_ID").toInt(), generic->property("ID_MODEL_ID").toInt(), device.udi());

        auto seats = effects->waylandDisplay()->seats();
        if (seats.isEmpty()) {
            qCWarning(KWIN_GAMEPAD) << "we need seats!";
            return;
        }
        auto seat = m_interfaceInputFd->get(seats.constFirst());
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
    Solid::Predicate p4 = Solid::Predicate(Solid::DeviceInterface::GenericInterface, "ID_INPUT_JOYSTICK", true);
    const auto devices = Solid::Device::listFromQuery(p4);
    qDebug() << "found gamepad candidates:" << devices.count();
    for (const Solid::Device &device : devices) {
        addDevice(device);
    }
}

} // namespace KWin

#include "moc_gamepadinput.cpp"
