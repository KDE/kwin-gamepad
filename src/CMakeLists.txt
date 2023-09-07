kcoreaddons_add_plugin(gamepadinput INSTALL_NAMESPACE "kwin/plugins")
target_sources(gamepadinput PRIVATE
    main.cpp
    gamepadinput.cpp
    inputfd_v1_interface.cpp
    evdevdevice.cpp
    filedescriptor.cpp
)
ecm_add_qtwayland_server_protocol(gamepadinput
    PROTOCOL inputfd-v1.xml
    BASENAME inputfd-v1
)

ecm_qt_declare_logging_category(gamepadinput
    HEADER kwingamepadinput_logging.h
    IDENTIFIER KWIN_GAMEPAD
    CATEGORY_NAME kwin_gamepadinput
    DEFAULT_SEVERITY Warning
)

target_link_libraries(gamepadinput KWin::kwin KF5::Solid PkgConfig::Evdev)
