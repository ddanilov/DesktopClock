// SPDX-FileCopyrightText: 2026 Denis
// SPDX-License-Identifier: GPL-3.0-only

#include <QCommandLineParser>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QSettings>
#include <QSystemTrayIcon>
#include <QtLogging>

int main(int argc, char* argv[])
{
  QGuiApplication application(argc, argv);

  QGuiApplication::setOrganizationName("Danilov");
  QGuiApplication::setApplicationName("DesktopClock");
  QGuiApplication::setWindowIcon(QIcon(":/qt/qml/DesktopClockQml/resources/icons/app.svg"));

#if defined(Q_OS_WIN)
  QSettings::setDefaultFormat(QSettings::IniFormat);
#endif

  QCommandLineParser parser;
  parser.addHelpOption();
  const QCommandLineOption tray_option("tray", QCoreApplication::translate("Help", "Start in system tray."));
  parser.addOption(tray_option);
  parser.process(application);
  bool tray = parser.isSet(tray_option);

  if (tray)
  {
    if (QSystemTrayIcon::isSystemTrayAvailable())
    {
      QGuiApplication::setQuitOnLastWindowClosed(false);
    }
    else
    {
      qWarning("System tray is not available");
      tray = false;
    }
  }

  QQmlApplicationEngine engine;
  engine.setInitialProperties({{"tray", tray}});
  engine.loadFromModule("DesktopClockQml", "Main");
  if (engine.rootObjects().isEmpty()) { return -1; }

  return QGuiApplication::exec();
}
