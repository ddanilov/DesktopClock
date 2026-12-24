// SPDX-FileCopyrightText: 2026 Denis
// SPDX-License-Identifier: GPL-3.0-only

import QtQuick

Rectangle {
    required property string zoneInfo
    required property real heightScale

    anchors.horizontalCenter: parent.horizontalCenter

    readonly property real padding: heightScale / 100
    width: timeZoneText.implicitWidth + 4 * padding
    height: timeZoneText.implicitHeight + padding

    color: "#121a14"

    Text {
        id: timeZoneText

        anchors.centerIn: parent
        text: parent.zoneInfo
        color: "#ff7a1a"
        font.pixelSize: heightScale / 20
    }
}
