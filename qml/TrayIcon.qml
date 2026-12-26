// SPDX-FileCopyrightText: 2026 Denis
// SPDX-License-Identifier: GPL-3.0-only

import QtQuick
import Qt.labs.platform
import DesktopClockQml

SystemTrayIcon {
    id: root

    required property Window window

    icon.source: Qt.resolvedUrl("../resources/icons/app.svg")

    function showWindow() {
        window.show();
        window.raise();
        window.requestActivate();
    }

    function hideWindow() {
        ClockSettings.saveGeometry(window);
        window.hide();
    }

    function toggleWindow() {
        if (window.visible) {
            hideWindow();
        } else {
            showWindow();
        }
    }

    onActivated: reason => {
        if (reason === SystemTrayIcon.Trigger) {
            toggleWindow();
        }
    }

    menu: Menu {
        MenuItem {
            text: qsTr("Show")
            onTriggered: root.showWindow()
        }
        MenuItem {
            text: qsTr("Hide")
            onTriggered: root.hideWindow()
        }
        MenuSeparator {}
        MenuItem {
            text: qsTr("Quit")
            onTriggered: Qt.quit()
        }
    }
}
