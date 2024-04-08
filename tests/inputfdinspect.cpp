/*
 *   SPDX-FileCopyrightText: 2022 Aleix Pol i Gonzalez <aleixpol@kde.org>
 *
 *   SPDX-License-Identifier: MIT
 */

#include "inputfd_v1.h"
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QWaylandClientExtensionTemplate>
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
#include <qpa/qplatformnativeinterface.h>
#endif

class InputFdV1Extension : public QWaylandClientExtensionTemplate<InputFdV1Extension>, public InputFdManagerV1
{
public:
    InputFdV1Extension()
        : QWaylandClientExtensionTemplate<InputFdV1Extension>(1)
    {
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
        QMetaObject::invokeMethod(this, "addRegistryListener");
#else
        initialize();
#endif
    }
};

int main(int argc, char **argv)
{
    QGuiApplication app(argc, argv);
    app.setDesktopFileName("enabler-2");

    auto e = new QQmlApplicationEngine(&app);
    e->loadData("import QtQuick 2.0\nimport QtQuick.Window 2.0\n\nWindow {\nvisible: true; width: 400; height: 400; color: 'blue' }");

    auto input = new InputFdV1Extension;
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QPlatformNativeInterface *native = qGuiApp->platformNativeInterface();
    auto wlSeat = static_cast<wl_seat *>(native->nativeResourceForIntegration("wl_seat"));
#else
    auto nativeInterface = qGuiApp->nativeInterface<QNativeInterface::QWaylandApplication>();
    if (!nativeInterface) {
        qDebug() << "no wayland interface";
        return 123;
    }
    auto wlSeat = nativeInterface->seat();
#endif

    input->seat(wlSeat);

    return app.exec();
}
