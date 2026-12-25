// SPDX-FileCopyrightText: 2026 Denis
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include <QWindow>

#include <QtQmlIntegration/qqmlintegration.h>

class ClockSettings : public QObject
{
  Q_OBJECT
  QML_ELEMENT
  QML_SINGLETON

public:
  Q_INVOKABLE static void saveGeometry(const QWindow* window);
  Q_INVOKABLE static void restoreGeometry(QWindow* window);

private:
  static constexpr auto WINDOW_SHIFT = "window/shift";
  static constexpr auto WINDOW_SIZE = "window/size";
  static constexpr auto WINDOW_ANCHOR_RIGHT = "window/anchorRight";
  static constexpr auto WINDOW_ANCHOR_BOTTOM = "window/anchorBottom";
  static constexpr auto WINDOW_SCREEN_NAME = "window/screenName";
};
