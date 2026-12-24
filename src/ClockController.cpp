// SPDX-FileCopyrightText: 2026 Denis
// SPDX-License-Identifier: GPL-3.0-only

#include "ClockController.h"

#include <QGuiApplication>
#include <QTime>

#include <chrono>

ClockController::ClockController(QObject* parent) :
    QObject(parent),
    m_clock_timer(this)
{
  m_clock_timer.setTimerType(Qt::PreciseTimer);
  m_clock_timer.setSingleShot(true);
  connect(&m_clock_timer, &QTimer::timeout, this, &ClockController::refreshClockAndReschedule);
}

qreal ClockController::hourAngle() const
{
  return m_hour_angle;
}

qreal ClockController::minuteAngle() const
{
  return m_minute_angle;
}

qreal ClockController::secondAngle() const
{
  return m_second_angle;
}

const QString& ClockController::timeZoneInfo1() const
{
  return m_time_zone_info1;
}

const QString& ClockController::timeZoneInfo2() const
{
  return m_time_zone_info2;
}

void ClockController::start()
{
  refreshClockAndReschedule();
}

void ClockController::stop()
{
  m_clock_timer.stop();
}

void ClockController::updateClockAngles()
{
  const auto current_time = QTime::currentTime();

  const auto hour = current_time.hour() % 12;
  const auto minute = current_time.minute();
  const auto second = current_time.second();

  constexpr qreal degrees = 360;
  constexpr qreal degrees_per_hour = degrees / 12;
  constexpr qreal degrees_per_tick = degrees / 60;
  constexpr qreal hour_degrees_per_minute = degrees_per_hour / 60;
  constexpr qreal minute_degrees_per_second = degrees_per_tick / 60;

  m_hour_angle = hour * degrees_per_hour + minute * hour_degrees_per_minute;
  m_minute_angle = minute * degrees_per_tick + second * minute_degrees_per_second;
  m_second_angle = second * degrees_per_tick;

  emit clockAnglesChanged();
}

void ClockController::refreshClockAndReschedule()
{
  updateClockAngles();
  updateTimeZoneInfo();
  scheduleNextClockUpdate();
}

void ClockController::scheduleNextClockUpdate()
{
  m_clock_timer.start(std::chrono::seconds{1} - std::chrono::milliseconds{QTime::currentTime().msec()});
}

void ClockController::updateTimeZoneInfo()
{
  const auto time_zone = QTimeZone::systemTimeZone();
  const auto time_type = time_zone.isDaylightTime(QDateTime::currentDateTime()) ? QTimeZone::DaylightTime : QTimeZone::StandardTime;

  if (time_zone == m_time_zone && time_type == m_time_type) { return; }

  m_time_zone = time_zone;
  m_time_type = time_type;

  const auto zone_id = QString::fromUtf8(QTimeZone::systemTimeZoneId());
  const auto utc_offset = m_time_zone.displayName(m_time_type, QTimeZone::OffsetName);
  m_time_zone_info1 = QString("%1 %2").arg(zone_id, utc_offset);
  m_time_zone_info2 = m_time_zone.displayName(m_time_type);

  emit timeZoneInfoChanged();
}
