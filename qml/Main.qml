// SPDX-FileCopyrightText: 2026 Denis
// SPDX-License-Identifier: GPL-3.0-only

import QtQuick

Window {
    width: 500
    height: 500
    minimumWidth: 100
    minimumHeight: 100

    title: "Desktop Clock"

    visible: true

    Text {
        anchors.centerIn: parent
        text: "Desktop Clock"
        font.pixelSize: 32
    }
}
