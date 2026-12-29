# SPDX-FileCopyrightText: 2026 Denis
# SPDX-License-Identifier: GPL-3.0-only

cmake_minimum_required(VERSION 3.24)

project(DesktopClock VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(WITH_DEPLOY_SCRIPT "Enable Qt deploy script." OFF)

set(QT_BASE_VERSION 6.8)
find_package(Qt6 ${QT_BASE_VERSION} REQUIRED COMPONENTS
    Quick
    Svg
    Widgets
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
    set(CMAKE_INSTALL_DOCDIR ".")
endif()

set_source_files_properties(icons/hicolor/scalable/apps/DesktopClock.svg
    PROPERTIES QT_RESOURCE_ALIAS resources/icons/app.svg
)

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
        qml/TrayIcon.qml
    RESOURCES
        resources/clock/dial.svg
        resources/clock/hour.svg
        resources/clock/minute.svg
        resources/clock/second.svg
        icons/hicolor/scalable/apps/DesktopClock.svg
)

target_include_directories(${PROJECT_NAME} PRIVATE src)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
        Qt6::Quick
        Qt6::Svg
        Qt6::Widgets
)

install(TARGETS ${PROJECT_NAME})

if(UNIX AND NOT APPLE)
    install(DIRECTORY "applications" TYPE DATA)
    install(DIRECTORY "icons" TYPE DATA)
endif()

if(WITH_DEPLOY_SCRIPT)
    install(FILES
        "${PROJECT_SOURCE_DIR}/README.md"
        "${PROJECT_SOURCE_DIR}/LICENSE"
        TYPE DOC
    )

    qt_generate_deploy_qml_app_script(
        TARGET ${PROJECT_NAME}
        OUTPUT_SCRIPT deploy_script
        NO_UNSUPPORTED_PLATFORM_ERROR
    )
    install(SCRIPT "${deploy_script}")

    if(WIN32)
        set(CPACK_GENERATOR "ZIP;NSIS")
        set(CPACK_RESOURCE_FILE_LICENSE "${PROJECT_SOURCE_DIR}/LICENSE")
        set(CPACK_PACKAGE_INSTALL_DIRECTORY ${PROJECT_NAME})
        set(CPACK_PACKAGE_EXECUTABLES "${PROJECT_NAME}" "${PROJECT_NAME}")
        set(CPACK_NSIS_ENABLE_UNINSTALL_BEFORE_INSTALL ON)
        set(CPACK_NSIS_MANIFEST_DPI_AWARE ON)
        set(CPACK_NSIS_CREATE_ICONS_EXTRA
            "CreateShortCut '$SMPROGRAMS\\\\$STARTMENU_FOLDER\\\\${PROJECT_NAME} (system tray).lnk' '$INSTDIR\\\\bin\\\\${PROJECT_NAME}.exe' '--tray'"
        )
        set(CPACK_NSIS_DELETE_ICONS_EXTRA
            "Delete '$SMPROGRAMS\\\\$START_MENU\\\\${PROJECT_NAME} (system tray).lnk'"
        )
    endif()
    include(CPack)
endif()
