/**
 * @file ThemeManager.cpp
 * @brief Implementation of ThemeManager.
 */

#include "ThemeManager.h"

#include <QApplication>
#include <QFile>
#include <QTextStream>
#include <QSettings>

ThemeManager& ThemeManager::instance()
{
    static ThemeManager inst;
    return inst;
}

ThemeManager::ThemeManager(QObject* parent)
    : QObject(parent)
{
    QSettings settings;
    m_darkMode = settings.value(QStringLiteral("theme/darkMode"), true).toBool();
}

void ThemeManager::setDarkMode(bool dark)
{
    if (m_darkMode == dark) return;
    m_darkMode = dark;

    QSettings settings;
    settings.setValue(QStringLiteral("theme/darkMode"), dark);

    applyTheme();
    emit themeChanged(dark);
}

void ThemeManager::toggle()
{
    setDarkMode(!m_darkMode);
}

void ThemeManager::applyTheme()
{
    const QString path = m_darkMode
        ? QStringLiteral(":/themes/dark.qss")
        : QStringLiteral(":/themes/light.qss");

    QFile file(path);
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream ts(&file);
        qApp->setStyleSheet(ts.readAll());
        file.close();
    }
}
