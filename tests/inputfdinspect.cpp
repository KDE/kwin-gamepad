/*
 *   SPDX-FileCopyrightText: 2022 Aleix Pol i Gonzalez <aleixpol@kde.org>
 *
 *   SPDX-License-Identifier: MIT
 */

#include "inputfd_v1.h"
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
#include <qpa/qplatformnativeinterface.h>
#endif

int main(int argc, char **argv)
{
    QGuiApplication app(argc, argv);
    app.setDesktopFileName("enabler-top");

    auto e = new QQmlApplicationEngine(&app);
    e->loadData("import QtQuick 2.0\nimport QtQuick.Window 2.0\n\nWindow {\nvisible: true; width: 400; height: 400; color: 'blue' }");

    InputFdManagerV1 input;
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

    if (!input.isInitialized()) {
        qWarning() << "Could not initialise" << input.interface()->name;
        return 1;
    }
    input.seat(wlSeat);

    return app.exec();
}
