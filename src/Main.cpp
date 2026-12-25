// SPDX-FileCopyrightText: 2026 Denis
// SPDX-License-Identifier: GPL-3.0-only

#include <QGuiApplication>
#include <QIcon>
#include <QQmlApplicationEngine>
#include <QSettings>

int main(int argc, char* argv[])
{
  QGuiApplication application(argc, argv);

  QGuiApplication::setOrganizationName("Danilov");
  QGuiApplication::setApplicationName("DesktopClock");
  QGuiApplication::setWindowIcon(QIcon(":/qt/qml/DesktopClockQml/resources/icons/app.svg"));

#if defined(Q_OS_WIN)
  QSettings::setDefaultFormat(QSettings::IniFormat);
#endif

  QQmlApplicationEngine engine;
  engine.loadFromModule("DesktopClockQml", "Main");
  if (engine.rootObjects().isEmpty()) { return -1; }

  return QGuiApplication::exec();
}
