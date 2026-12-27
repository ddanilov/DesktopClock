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

    component ResizeHandle: MouseArea {
        required property int edges
        property int cursor: Qt.ArrowCursor
        readonly property int resizeMargin: 8

        z: 2
        hoverEnabled: true
        cursorShape: cursor
        visible: root.tray
        onPressed: root.startSystemResize(edges)

        Rectangle {
            anchors.fill: parent
            color: "#ff7a1a"
            opacity: 0.75
            visible: parent.containsMouse
        }
    }

    ResizeHandle {
        edges: Qt.LeftEdge
        cursor: Qt.SizeHorCursor
        anchors.left: parent.left
        anchors.top: parent.top
        anchors.bottom: parent.bottom
        width: resizeMargin
    }
    ResizeHandle {
        edges: Qt.RightEdge
        cursor: Qt.SizeHorCursor
        anchors.right: parent.right
        anchors.top: parent.top
        anchors.bottom: parent.bottom
        width: resizeMargin
    }
    ResizeHandle {
        edges: Qt.TopEdge
        cursor: Qt.SizeVerCursor
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.top: parent.top
        height: resizeMargin
    }
    ResizeHandle {
        edges: Qt.BottomEdge
        cursor: Qt.SizeVerCursor
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        height: resizeMargin
    }
    ResizeHandle {
        edges: Qt.TopEdge | Qt.LeftEdge
        cursor: Qt.SizeFDiagCursor
        anchors.left: parent.left
        anchors.top: parent.top
        width: resizeMargin
        height: resizeMargin
    }
    ResizeHandle {
        edges: Qt.TopEdge | Qt.RightEdge
        cursor: Qt.SizeBDiagCursor
        anchors.right: parent.right
        anchors.top: parent.top
        width: resizeMargin
        height: resizeMargin
    }
    ResizeHandle {
        edges: Qt.BottomEdge | Qt.LeftEdge
        cursor: Qt.SizeBDiagCursor
        anchors.left: parent.left
        anchors.bottom: parent.bottom
        width: resizeMargin
        height: resizeMargin
    }
    ResizeHandle {
        edges: Qt.BottomEdge | Qt.RightEdge
        cursor: Qt.SizeFDiagCursor
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        width: resizeMargin
        height: resizeMargin
    }
}
