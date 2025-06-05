# SPDX-FileCopyrightText: 2025 Aleix Pol Gonzalez <aleix.pol_gonzalez@mercedes-benz.com>
# SPDX-License-Identifier: BSD-3-Clause

add_library(kwin_gamepadinput)
target_sources(kwin_gamepadinput PRIVATE
    main.cpp
    gamepadinput.cpp
    inputfd_v1_interface.cpp
    evdevdevice.cpp
)

ecm_add_qtwayland_server_protocol(kwin_gamepadinput
    PROTOCOL ${MBITION_WAYLAND_PROTOCOLS_DIR}/mbition-inputfd-v1.xml
    BASENAME inputfd-v1
)

ecm_qt_declare_logging_category(kwin_gamepadinput
    HEADER kwingamepadinput_logging.h
    IDENTIFIER KWIN_GAMEPAD
    CATEGORY_NAME kwin_gamepadinput
    DEFAULT_SEVERITY Debug
)

target_link_libraries(kwin_gamepadinput KWin::kwin KF${QT_MAJOR_VERSION}::Solid PkgConfig::Evdev)
install(
    TARGETS
        kwin_gamepadinput

    DESTINATION
        ${KDE_INSTALL_PLUGINDIR}/kwin/effects/plugins/
)
