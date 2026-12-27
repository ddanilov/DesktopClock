// SPDX-FileCopyrightText: 2026 Denis
// SPDX-License-Identifier: GPL-3.0-only

import QtQuick
import DesktopClockQml

Window {
    id: root

    property bool tray: false

    width: 500
    height: 500
    minimumWidth: 100
    minimumHeight: 100
    color: "transparent"
    flags: Qt.WindowStaysOnTopHint |
           (tray ? (Qt.Tool | Qt.FramelessWindowHint) :
                   (Qt.Window |
                    Qt.WindowTitleHint |
                    Qt.WindowSystemMenuHint |
                    Qt.WindowMinimizeButtonHint |
                    Qt.WindowMaximizeButtonHint |
                    Qt.WindowCloseButtonHint))

    title: clockController.timeZoneInfo1

    Component.onCompleted: {
        ClockSettings.restoreGeometry(root);
        visible = !tray;
    }
    onClosing: ClockSettings.saveGeometry(root)

    onVisibilityChanged: visibility => {
        if (visibility === Window.Hidden || visibility === Window.Minimized)
            clockController.stop();
        else
            clockController.start();
    }

    ClockController {
        id: clockController
    }

    TrayIcon {
        id: trayIcon

        window: root
        tooltip: clockController.timeZoneInfo1
        visible: root.tray
    }

    AnalogClock {
        anchors.centerIn: parent

        hourAngle: clockController.hourAngle
        minuteAngle: clockController.minuteAngle
        secondAngle: clockController.secondAngle
    }

    HoverHandler {
        id: hoverHandler
    }

    TimeZoneInfo {
        visible: hoverHandler.hovered
        anchors.top: parent.top
        zoneInfo: clockController.timeZoneInfo1
        heightScale: parent.height
    }

    TimeZoneInfo {
        visible: hoverHandler.hovered
        anchors.bottom: parent.bottom
        zoneInfo: clockController.timeZoneInfo2
        heightScale: parent.height
    }

    MouseArea {
        anchors.fill: parent
        z: 0.5
        visible: root.tray
        acceptedButtons: Qt.LeftButton
        cursorShape: Qt.SizeAllCursor
        preventStealing: false
        onPressed: root.startSystemMove()
    }
}
