add_definitions(-DTRANSLATION_DOMAIN=\"plasmanetworkmanagement_amneziawgui\")

add_library(plasmanetworkmanagement_amneziawgui MODULE)
target_sources(plasmanetworkmanagement_amneziawgui PRIVATE
    amneziawg.cpp
    amneziawg.h
    amneziawgauthwidget.cpp
    amneziawgauthwidget.h
    amneziawgkeys.h
    amneziawgpeerwidget.cpp
    amneziawgpeerwidget.h
    amneziawgpeersdialog.cpp
    amneziawgpeersdialog.h
    amneziawgutils.cpp
    amneziawgutils.h
    amneziawgwidget.cpp
    amneziawgwidget.h
)

target_link_libraries(plasmanetworkmanagement_amneziawgui
    plasmanm_internal
    plasmanm_editor
    KF6::CoreAddons
    KF6::I18n
    KF6::WidgetsAddons
)

install(TARGETS plasmanetworkmanagement_amneziawgui DESTINATION ${KDE_INSTALL_PLUGINDIR}/plasma/network/vpn)
