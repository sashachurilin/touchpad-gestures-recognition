cmake_minimum_required(VERSION 3.19)
project(touchpad-gestures-recognition LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(BUILD_SHARED_LIBS OFF)

set(CMAKE_PREFIX_PATH "/opt/qt6-static")

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

qt_add_executable(touchpad-gestures-recognition
    main.cpp
    TouchpadWidget.cpp
    TouchpadWidget.h
    TouchpadWidget.ui
    input.h input.cpp
)

# set(CMAKE_EXE_LINKER_FLAGS "-static-libstdc++ -static-libgcc")

target_link_options(touchpad-gestures-recognition PRIVATE
    "-Wl,--allow-multiple-definition"
)

target_link_libraries(touchpad-gestures-recognition
    PRIVATE
        Qt::Core
        Qt::Widgets
        evdev
        udev
)

target_include_directories(touchpad-gestures-recognition PRIVATE
    /usr/local/include/libevdev-1.0
    /usr/include/libevdev-1.0
)

# target_link_libraries(touchpad-gestures-recognition PRIVATE
#     /usr/local/lib/libevdev.a
# )

# set_target_properties(touchpad-gestures-recognition PROPERTIES
#     LINK_SEARCH_START_STATIC ON
#     LINK_SEARCH_END_STATIC ON
# )

include(GNUInstallDirs)

install(TARGETS touchpad-gestures-recognition
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
