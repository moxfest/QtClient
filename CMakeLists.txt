cmake_minimum_required(VERSION 3.16)

project(TestClient VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS
    Quick
    Network
    Qml
    QuickControls2 # <--- ИСПРАВЛЕНО
)
qt_standard_project_setup(REQUIRES 6.8)

qt_add_executable(appTestClient
    main.cpp
)

qt_add_qml_module(appTestClient
    URI TestClient
    VERSION 1.0
    SOURCES
        weatherclient.h
        weatherclient.cpp
    QML_FILES
        Main.qml



)


# # Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# # If you are developing for iOS or macOS you should consider setting an
# # explicit, fixed bundle identifier manually though.
# set_target_properties(appTestClient PROPERTIES
# #    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.appTestClient
#     MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
#     MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
#     MACOSX_BUNDLE TRUE
#     WIN32_EXECUTABLE TRUE
# )

target_link_libraries(appTestClient PRIVATE
    Qt6::Quick
    Qt6::Network
    Qt6::Qml
    Qt6::QuickControls2
    # <--- ИСПРАВЛЕНО
)

# include(GNUInstallDirs)
# install(TARGETS appTestClient
#     BUNDLE DESTINATION .
#     LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
#     RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
# )
