// SPDX-FileCopyrightText: 2026 Denis
// SPDX-License-Identifier: GPL-3.0-only

#include "ClockSettings.h"

#include <QRect>
#include <QScreen>
#include <QSettings>
#include <QString>
#include <QTimeZone>
#include <QWindow>

#include <algorithm>

namespace
{
QScreen* findScreen(const QString& name)
{
  if (!name.isEmpty())
  {
    const auto screens = QGuiApplication::screens();
    const auto it = std::find_if(screens.cbegin(), screens.cend(),
                                 [&name](const QScreen* screen) { return screen->name() == name; });
    if (it != screens.cend()) { return *it; }
  }
  return QGuiApplication::primaryScreen();
}

QString timeZoneGroup()
{
  return QString("TimeZone/%1").arg(QString::fromUtf8(QTimeZone::systemTimeZoneId()));
}
} // namespace

void ClockSettings::saveGeometry(const QWindow* window)
{
  if (window == nullptr) { return; }
  if (window->visibility() != QWindow::Windowed) { return; }

  const auto* screen = window->screen();
  if (screen == nullptr) { return; }

  const auto window_geometry = window->geometry();
  const auto window_center = window_geometry.center();
  const auto screen_geometry = screen->geometry();

  const auto from_top_left = window_center - screen_geometry.topLeft();
  const auto from_bottom_right = window_center - screen_geometry.bottomRight();

  const auto anchor_right = std::abs(from_bottom_right.x()) < std::abs(from_top_left.x());
  const auto anchor_bottom = std::abs(from_bottom_right.y()) < std::abs(from_top_left.y());

  const QPoint window_shift{
      anchor_right ? window_geometry.left() - screen_geometry.right() : window_geometry.left() - screen_geometry.left(),
      anchor_bottom ? window_geometry.top() - screen_geometry.bottom() : window_geometry.top() - screen_geometry.top(),
  };

  QSettings settings;
  settings.beginGroup(timeZoneGroup());
  settings.setValue(WINDOW_SHIFT, window_shift);
  settings.setValue(WINDOW_SIZE, window_geometry.size());
  settings.setValue(WINDOW_ANCHOR_RIGHT, anchor_right);
  settings.setValue(WINDOW_ANCHOR_BOTTOM, anchor_bottom);
  settings.setValue(WINDOW_SCREEN_NAME, screen->name());
  settings.endGroup();
}

void ClockSettings::restoreGeometry(QWindow* window)
{
  if (window == nullptr) { return; }

  QSettings settings;
  settings.beginGroup(timeZoneGroup());
  if (!settings.contains(WINDOW_SHIFT) || !settings.contains(WINDOW_SIZE) ||
      !settings.contains(WINDOW_ANCHOR_RIGHT) || !settings.contains(WINDOW_ANCHOR_BOTTOM) ||
      !settings.contains(WINDOW_SCREEN_NAME))
  {
    return;
  }

  auto* screen = findScreen(settings.value(WINDOW_SCREEN_NAME).toString());
  if (screen == nullptr) { return; }
  const auto screen_geometry = screen->geometry();

  const auto window_shift = settings.value(WINDOW_SHIFT).toPoint();
  const auto anchor_right = settings.value(WINDOW_ANCHOR_RIGHT).toBool();
  const auto anchor_bottom = settings.value(WINDOW_ANCHOR_BOTTOM).toBool();

  const QPoint window_top_left{
      anchor_right ? screen_geometry.right() + window_shift.x() : screen_geometry.left() + window_shift.x(),
      anchor_bottom ? screen_geometry.bottom() + window_shift.y() : screen_geometry.top() + window_shift.y(),
  };
  const auto window_size = settings.value(WINDOW_SIZE).toSize();
  const QRect window_geometry(window_top_left, window_size);

  window->setScreen(screen);
  window->setGeometry(window_geometry);
}
