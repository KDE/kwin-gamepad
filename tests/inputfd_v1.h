/*
 *   SPDX-FileCopyrightText: 2022 Aleix Pol i Gonzalez <aleix.pol_gonzalez@mercedes-benz.com>
 *
 *   SPDX-License-Identifier: MIT
 */

#pragma once

#include "evdevdevice.h"
#include "qwayland-inputfd-v1.h"
#include <QObject>
#include <QDebug>
#include <QWaylandClientExtensionTemplate>

class InputFdDeviceV1 : public QObject, public QtWayland::mbition_inputfd_device_evdev_v1
{
public:
    InputFdDeviceV1(struct ::mbition_inputfd_device_evdev_v1 *id, QObject *parent)
        : QObject(parent)
        , QtWayland::mbition_inputfd_device_evdev_v1(id)
    {
    }

    ~InputFdDeviceV1()
    {
        qDebug() << "closing";
        destroy();
    }
    void mbition_inputfd_device_evdev_v1_name(const QString &name) override
    {
        m_name = name;
    }
    void mbition_inputfd_device_evdev_v1_usb_id(uint32_t vid, uint32_t pid) override
    {
        m_vid = vid;
        m_pid = pid;
    }
    void mbition_inputfd_device_evdev_v1_done() override
    {
        qDebug() << "device done" << m_name << m_vid << m_pid;
    }
    void mbition_inputfd_device_evdev_v1_removed() override
    {
        deleteLater();
        qDebug() << "device removed" << m_name;
    }
    void mbition_inputfd_device_evdev_v1_focus_in(uint32_t serial, int32_t fd, struct ::wl_surface *surface) override;
    void mbition_inputfd_device_evdev_v1_focus_out() override;

private:
    QString m_name;
    uint32_t m_vid = 0, m_pid = 0;
    std::unique_ptr<KWin::EvdevDevice> m_dev;
};

class InputFdSeatV1 : public QObject, public QtWayland::mbition_inputfd_seat_evdev_v1
{
    Q_OBJECT
public:
    InputFdSeatV1(struct ::mbition_inputfd_seat_evdev_v1 *seat, QObject *parent)
        : QObject(parent)
        , QtWayland::mbition_inputfd_seat_evdev_v1(seat)
    {
    }
    ~InputFdSeatV1 () {
        destroy();
        qDebug() << "Seat destroyed";
    }

    void mbition_inputfd_seat_evdev_v1_device_added(struct ::mbition_inputfd_device_evdev_v1 *id) override
    {
        qDebug() << "device added";
        Q_EMIT deviceAdded(new InputFdDeviceV1(id, this));
    }
    Q_SIGNALS:
        void deviceAdded(InputFdDeviceV1 *);
};

class InputFdManagerV1 : public QWaylandClientExtensionTemplate<InputFdManagerV1>, public QtWayland::mbition_inputfd_manager_v1
{
public:
    ~InputFdManagerV1() { qDebug() << "Manager destroyed"; }
    InputFdManagerV1()
        : QWaylandClientExtensionTemplate<InputFdManagerV1>(1)
    {
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
        QMetaObject::invokeMethod(this, "addRegistryListener");
#else
        initialize();
#endif
    }
    InputFdSeatV1 *seat(wl_seat *seat);
};
