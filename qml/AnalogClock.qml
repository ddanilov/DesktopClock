// SPDX-FileCopyrightText: 2026 Denis
// SPDX-License-Identifier: GPL-3.0-only

import QtQuick

Item {
    id: root

    required property real hourAngle
    required property real minuteAngle
    required property real secondAngle

    width: parent ? Math.min(parent.width, parent.height) : 0
    height: width

    component ClockLayer: Image {
        anchors.fill: parent
        sourceSize: Qt.size(Math.max(1, Math.ceil(width * Screen.devicePixelRatio)),
                            Math.max(1, Math.ceil(height * Screen.devicePixelRatio)))
        fillMode: Image.PreserveAspectFit
        transformOrigin: Item.Center
        antialiasing: true
    }

    ClockLayer {
        id: dial
        source: "../resources/clock/dial.svg"
    }

    ClockLayer {
        id: hourHand
        source: "../resources/clock/hour.svg"
        rotation: root.hourAngle
    }

    ClockLayer {
        id: minuteHand
        source: "../resources/clock/minute.svg"
        rotation: root.minuteAngle
    }

    ClockLayer {
        id: secondHand
        source: "../resources/clock/second.svg"
        rotation: root.secondAngle
    }
}
