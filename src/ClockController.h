// SPDX-FileCopyrightText: 2026 Denis
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include <QTimer>

#include <QtQmlIntegration/qqmlintegration.h>

class ClockController : public QObject
{
  Q_OBJECT
  QML_ELEMENT

  Q_PROPERTY(qreal hourAngle READ hourAngle NOTIFY clockAnglesChanged)
  Q_PROPERTY(qreal minuteAngle READ minuteAngle NOTIFY clockAnglesChanged)
  Q_PROPERTY(qreal secondAngle READ secondAngle NOTIFY clockAnglesChanged)

public:
  explicit ClockController(QObject* parent = nullptr);

  [[nodiscard]] qreal hourAngle() const;
  [[nodiscard]] qreal minuteAngle() const;
  [[nodiscard]] qreal secondAngle() const;

  Q_INVOKABLE void start();
  Q_INVOKABLE void stop();

signals:
  void clockAnglesChanged();

private:
  void updateClockAngles();
  void refreshClockAndReschedule();
  void scheduleNextClockUpdate();

  QTimer m_clock_timer;
  qreal m_hour_angle{0};
  qreal m_minute_angle{0};
  qreal m_second_angle{0};
};
