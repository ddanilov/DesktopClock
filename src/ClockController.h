// SPDX-FileCopyrightText: 2026 Denis
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include <QTimeZone>
#include <QTimer>

#include <QtQmlIntegration/qqmlintegration.h>

class ClockController : public QObject
{
  Q_OBJECT
  QML_ELEMENT

  Q_PROPERTY(qreal hourAngle READ hourAngle NOTIFY clockAnglesChanged)
  Q_PROPERTY(qreal minuteAngle READ minuteAngle NOTIFY clockAnglesChanged)
  Q_PROPERTY(qreal secondAngle READ secondAngle NOTIFY clockAnglesChanged)

  Q_PROPERTY(QString timeZoneInfo1 READ timeZoneInfo1 NOTIFY timeZoneInfoChanged)
  Q_PROPERTY(QString timeZoneInfo2 READ timeZoneInfo2 NOTIFY timeZoneInfoChanged)

public:
  explicit ClockController(QObject* parent = nullptr);

  [[nodiscard]] qreal hourAngle() const;
  [[nodiscard]] qreal minuteAngle() const;
  [[nodiscard]] qreal secondAngle() const;

  [[nodiscard]] const QString& timeZoneInfo1() const;
  [[nodiscard]] const QString& timeZoneInfo2() const;

  Q_INVOKABLE void start();
  Q_INVOKABLE void stop();

signals:
  void clockAnglesChanged();
  void timeZoneInfoChanged();

private:
  void updateClockAngles();
  void refreshClockAndReschedule();
  void scheduleNextClockUpdate();
  void updateTimeZoneInfo();

  QTimer m_clock_timer;
  qreal m_hour_angle{0};
  qreal m_minute_angle{0};
  qreal m_second_angle{0};

  QTimeZone m_time_zone;
  QTimeZone::TimeType m_time_type{QTimeZone::StandardTime};
  QString m_time_zone_info1;
  QString m_time_zone_info2;
};
