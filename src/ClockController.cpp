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
  scheduleNextClockUpdate();
}

void ClockController::scheduleNextClockUpdate()
{
  m_clock_timer.start(std::chrono::seconds{1} - std::chrono::milliseconds{QTime::currentTime().msec()});
}
