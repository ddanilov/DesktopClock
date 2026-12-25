# SPDX-FileCopyrightText: 2026 Denis
# SPDX-License-Identifier: GPL-3.0-only

cmake_minimum_required(VERSION 3.24)

project(DesktopClock VERSION 0.1.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(QT_BASE_VERSION 6.8)
find_package(Qt6 ${QT_BASE_VERSION} REQUIRED COMPONENTS
    Quick
    Svg
)
message(STATUS "Using Qt ${Qt6_VERSION} from ${Qt6_DIR}")

qt_standard_project_setup(REQUIRES ${QT_BASE_VERSION})

qt_add_executable(${PROJECT_NAME} WIN32
    src/Main.cpp
)

if(WIN32)
    enable_language(RC)
    configure_file(resources/icons/app.rc.in app.rc @ONLY)
    target_sources(${PROJECT_NAME} PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/app.rc")
endif()

qt_add_qml_module(${PROJECT_NAME}
    URI DesktopClockQml
    SOURCES
        src/ClockController.h
        src/ClockController.cpp
        src/ClockSettings.h
        src/ClockSettings.cpp
    QML_FILES
        qml/AnalogClock.qml
        qml/Main.qml
        qml/TimeZoneInfo.qml
    RESOURCES
        resources/clock/dial.svg
        resources/clock/hour.svg
        resources/clock/minute.svg
        resources/clock/second.svg
        resources/icons/app.svg
)

target_include_directories(${PROJECT_NAME} PRIVATE src)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
        Qt6::Quick
        Qt6::Svg
)
