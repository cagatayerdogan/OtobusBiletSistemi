/**
 * @file MainWindow.h
 * @brief Main application window with sidebar navigation.
 */

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QVector>
#include <QString>

class QStackedWidget;
class QPushButton;
class QVBoxLayout;
class DashboardPage;
class RoutesPage;
class BookingWizard;
class PassengersPage;
class AdminPage;

/**
 * @class MainWindow
 * @brief Sidebar-navigated main window hosting all application pages.
 */
class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(bool isAdmin = false, QWidget* parent = nullptr);
    ~MainWindow() override = default;

private slots:
    void switchPage(int index);
    void onThemeToggle();
    void refreshAll();

private:
    QStackedWidget* m_pages    = nullptr;
    QWidget*        m_sidebar  = nullptr;
    QVBoxLayout*    m_navLayout= nullptr;

    DashboardPage*  m_dashboard = nullptr;
    RoutesPage*     m_routes    = nullptr;
    BookingWizard*  m_booking   = nullptr;
    PassengersPage* m_passengers= nullptr;
    AdminPage*      m_admin     = nullptr;

    QPushButton*    m_themeBtn  = nullptr;

    QVector<QPushButton*> m_navButtons;

    bool m_isAdmin;

    QPushButton* createNavButton(const QString& text, int pageIndex);
    void updateNavSelection(int index);
};

#endif // MAINWINDOW_H
