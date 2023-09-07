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

#include <kwineffects.h>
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
        qCInfo(KWIN_GAMEPAD) << "Trying device on evdev:" << device.product() << device.as<Solid::Block>()->device();
        auto inputDevice = device.as<Solid::Block>();
        auto generic = device.as<Solid::GenericInterface>();
        if (generic && !generic->property("ID_INPUT_JOYSTICK").toBool()) {
            return;
        }
        InputFdDeviceEvdevV1Interface *gamepad = new InputFdDeviceEvdevV1Interface(effects->waylandDisplay(), inputDevice->device(), generic->property("ID_MODEL").toString(), generic->property("ID_VENDOR_ID").toInt(), generic->property("ID_MODEL_ID").toInt(), device.udi());

        auto seats = effects->waylandDisplay()->seats();
        if (seats.isEmpty()) {
            qCWarning(KWIN_GAMEPAD) << "we need seats!";
            return;
        }
        auto seat = m_interfaceInputFd->get(seats.constFirst());
        connect(Solid::DeviceNotifier::instance(), &Solid::DeviceNotifier::deviceRemoved, seat, [seat, gamepad](const QString &uid) {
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
    const auto devices = Solid::Device::listFromType(Solid::DeviceInterface::Block);
    for (const Solid::Device &device : devices) {
        addDevice(device);
    }
}

} // namespace KWin

#include "moc_gamepadinput.cpp"
