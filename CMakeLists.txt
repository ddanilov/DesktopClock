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
)
message(STATUS "Using Qt ${Qt6_VERSION} from ${Qt6_DIR}")

qt_standard_project_setup(REQUIRES ${QT_BASE_VERSION})

qt_add_executable(${PROJECT_NAME} WIN32
    src/Main.cpp
)

qt_add_qml_module(${PROJECT_NAME}
    URI DesktopClockQml
    QML_FILES
        qml/Main.qml
)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
        Qt6::Quick
)
