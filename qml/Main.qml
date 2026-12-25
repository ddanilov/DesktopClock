// SPDX-FileCopyrightText: 2026 Denis
// SPDX-License-Identifier: GPL-3.0-only

import QtQuick
import DesktopClockQml

Window {
    id: root

    width: 500
    height: 500
    minimumWidth: 100
    minimumHeight: 100
    color: "transparent"
    flags: Qt.WindowStaysOnTopHint |
           Qt.Window |
           Qt.WindowTitleHint |
           Qt.WindowSystemMenuHint |
           Qt.WindowMinimizeButtonHint |
           Qt.WindowMaximizeButtonHint |
           Qt.WindowCloseButtonHint

    title: clockController.timeZoneInfo1

    Component.onCompleted: {
        ClockSettings.restoreGeometry(root);
        visible = true;
    }
    onClosing: ClockSettings.saveGeometry(root)

    onVisibilityChanged: visibility => {
        switch (visibility) {
        case Window.AutomaticVisibility:
        case Window.Windowed:
        case Window.Maximized:
        case Window.FullScreen:
            clockController.start();
            break;
        case Window.Hidden:
        case Window.Minimized:
            clockController.stop();
            break;
        }
    }

    ClockController {
        id: clockController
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
}
