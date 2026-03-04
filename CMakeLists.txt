cmake_minimum_required(VERSION 3.20)
project(phpgui VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Qml Quick QuickControls2)
find_package(ECM NO_MODULE)
set(CMAKE_MODULE_PATH ${ECM_MODULE_PATH})
find_package(KF6WindowSystem REQUIRED)

qt_add_executable(phpgui
    src/main.cpp
    src/servermanager.cpp
    src/servermanager.h
)

qt_add_qml_module(phpgui
    URI "com.phpgui"
    VERSION 1.0
    QML_FILES
        qml/main.qml
    RESOURCES
        assets/logo.png
)

target_include_directories(phpgui PRIVATE src)

# Copy icon to build dir and generate .desktop with correct icon path
configure_file(assets/logo.png ${CMAKE_BINARY_DIR}/phpgui.png COPYONLY)
configure_file(packaging/phpgui.desktop ${CMAKE_BINARY_DIR}/phpgui.desktop @ONLY)

install(TARGETS phpgui DESTINATION bin)
install(FILES ${CMAKE_BINARY_DIR}/phpgui.desktop DESTINATION share/applications)
install(FILES assets/logo.png DESTINATION share/pixmaps RENAME phpgui.png)
install(FILES assets/logo.png DESTINATION share/icons/hicolor/256x256/apps RENAME phpgui.png)

target_link_libraries(phpgui PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Qml
    Qt6::Quick
    Qt6::QuickControls2
    KF6::WindowSystem
)
