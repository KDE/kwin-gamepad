# SPDX-FileCopyrightText: 2022 Aleix Pol i Gonzalez <aleix.pol_gonzalez@mercedes-benz.com>
# SPDX-License-Identifier: MIT

add_executable(inputfd-inspect evdevdevice.cpp inputfdinspect.cpp inputfd_v1.cpp)
ecm_add_qtwayland_client_protocol(inputfd-inspect
    PROTOCOL ${MBITION_WAYLAND_PROTOCOLS_DIR}/mbition-inputfd-v1.xml
    BASENAME inputfd-v1
)

if (QT_MAJOR_VERSION STREQUAL 5)
    target_link_libraries(inputfd-inspect PRIVATE Qt::GuiPrivate Wayland::Client)
endif()
target_link_libraries(inputfd-inspect PRIVATE Qt::Gui Qt::WaylandClient Qt::Quick PkgConfig::Evdev)
install(TARGETS inputfd-inspect DESTINATION ${KDE_INSTALL_TARGETS_DEFAULT_ARGS})
