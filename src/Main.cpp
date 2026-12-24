// SPDX-FileCopyrightText: 2026 Denis
// SPDX-License-Identifier: GPL-3.0-only

#include <QGuiApplication>
#include <QIcon>
#include <QQmlApplicationEngine>

int main(int argc, char* argv[])
{
  QGuiApplication application(argc, argv);

  QGuiApplication::setWindowIcon(QIcon(":/qt/qml/DesktopClockQml/resources/icons/app.svg"));

  QQmlApplicationEngine engine;
  engine.loadFromModule("DesktopClockQml", "Main");
  if (engine.rootObjects().isEmpty()) { return -1; }

  return QGuiApplication::exec();
}
