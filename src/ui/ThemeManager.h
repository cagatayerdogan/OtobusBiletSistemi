/**
 * @file ThemeManager.h
 * @brief Manages dark/light theme loading and switching.
 */

#ifndef THEMEMANAGER_H
#define THEMEMANAGER_H

#include <QObject>
#include <QString>

/**
 * @class ThemeManager
 * @brief Loads QSS themes from resources and applies them to QApplication.
 */
class ThemeManager : public QObject {
    Q_OBJECT
    Q_PROPERTY(bool darkMode READ isDarkMode WRITE setDarkMode NOTIFY themeChanged)

public:
    static ThemeManager& instance();

    bool isDarkMode() const { return m_darkMode; }
    void setDarkMode(bool dark);
    void toggle();

    /** @brief Apply the current theme to the application. */
    void applyTheme();

signals:
    void themeChanged(bool isDark);

private:
    explicit ThemeManager(QObject* parent = nullptr);
    bool m_darkMode = true; // Dark by default
};

#endif // THEMEMANAGER_H
