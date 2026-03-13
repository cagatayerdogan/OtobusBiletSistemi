/**
 * @file MainWindow.cpp
 * @brief Main window with sidebar navigation, theme toggle, and page management.
 */

#include "MainWindow.h"
#include "ThemeManager.h"
#include "DashboardPage.h"
#include "RoutesPage.h"
#include "BookingWizard.h"
#include "PassengersPage.h"
#include "AdminPage.h"

#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QStackedWidget>
#include <QPushButton>
#include <QLabel>
#include <QFrame>
#include <QPropertyAnimation>
#include <QFont>
#include <QDebug>
#include <QApplication>

MainWindow::MainWindow(bool isAdmin, QWidget* parent)
    : QMainWindow(parent), m_isAdmin(isAdmin)
{
    setWindowTitle(QStringLiteral("Otobüs Bilet Sistemi"));
    resize(1280, 800);

    // Central widget
    auto* centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    auto* mainLayout = new QHBoxLayout(centralWidget);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // ─── Sidebar ──────────────────────────────────────────
    m_sidebar = new QWidget(this);
    m_sidebar->setObjectName(QStringLiteral("sidebar"));
    m_sidebar->setFixedWidth(220);

    auto* sidebarLayout = new QVBoxLayout(m_sidebar);
    sidebarLayout->setContentsMargins(0, 0, 0, 0);
    sidebarLayout->setSpacing(0);

    // Logo area
    auto* logoFrame = new QFrame(m_sidebar);
    logoFrame->setObjectName(QStringLiteral("logoFrame"));
    auto* logoLayout = new QVBoxLayout(logoFrame);
    logoLayout->setContentsMargins(16, 20, 16, 20);

    auto* logoLabel = new QLabel(QStringLiteral("🚌"), logoFrame);
    QFont logoFont(QStringLiteral("Segoe UI"), 28);
    logoLabel->setFont(logoFont);
    logoLabel->setAlignment(Qt::AlignCenter);

    auto* appName = new QLabel(QStringLiteral("Otobüs Bilet\nSistemi"), logoFrame);
    appName->setObjectName(QStringLiteral("appName"));
    QFont nameFont(QStringLiteral("Segoe UI"), 14, QFont::Bold);
    appName->setFont(nameFont);
    appName->setAlignment(Qt::AlignCenter);

    logoLayout->addWidget(logoLabel);
    logoLayout->addWidget(appName);
    sidebarLayout->addWidget(logoFrame);

    // Navigation buttons
    m_navLayout = new QVBoxLayout;
    m_navLayout->setContentsMargins(8, 8, 8, 8);
    m_navLayout->setSpacing(4);

    auto* titleLabel = new QLabel(QStringLiteral("<b>Meni</b>"));
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet(QStringLiteral("font-size: 18px; margin-bottom: 20px;"));
    m_navLayout->addWidget(titleLabel);

    m_navLayout->addWidget(createNavButton(QStringLiteral("Gösterge Paneli"), 0));
    m_navLayout->addWidget(createNavButton(QStringLiteral("Seferler"), 1));
    m_navLayout->addWidget(createNavButton(QStringLiteral("Rezervasyon"), 2));
    m_navLayout->addWidget(createNavButton(QStringLiteral("Yolcular"), 3));
    
    if (m_isAdmin) {
        m_navLayout->addWidget(createNavButton(QStringLiteral("Yönetici"), 4));
    }

    sidebarLayout->addLayout(m_navLayout);
    sidebarLayout->addStretch();

    // Theme toggle button
    m_themeBtn = new QPushButton(
        ThemeManager::instance().isDarkMode()
            ? QStringLiteral("☀️  Açık Mod")
            : QStringLiteral("🌙  Koyu Mod"),
        m_sidebar);
    m_themeBtn->setObjectName(QStringLiteral("themeButton"));
    m_themeBtn->setMinimumHeight(40);
    m_themeBtn->setCursor(Qt::PointingHandCursor);

    auto* bottomLayout = new QVBoxLayout;
    bottomLayout->setContentsMargins(8, 8, 8, 16);
    bottomLayout->addWidget(m_themeBtn);
    sidebarLayout->addLayout(bottomLayout);

    mainLayout->addWidget(m_sidebar);

    // ─── Pages ────────────────────────────────────────────
    m_pages = new QStackedWidget(this);
    m_pages->setObjectName(QStringLiteral("pageStack"));

    m_dashboard  = new DashboardPage;
    m_routes     = new RoutesPage;
    m_booking    = new BookingWizard;
    m_passengers = new PassengersPage;
    m_admin      = new AdminPage;

    m_pages->addWidget(m_dashboard);   // index 0
    m_pages->addWidget(m_routes);      // index 1
    m_pages->addWidget(m_booking);     // index 2
    m_pages->addWidget(m_passengers);  // index 3
    m_pages->addWidget(m_admin);       // index 4

    mainLayout->addWidget(m_pages, 1);

    // Connections
    connect(m_themeBtn, &QPushButton::clicked, this, &MainWindow::onThemeToggle);
    connect(&ThemeManager::instance(), &ThemeManager::themeChanged, this, [this](bool dark) {
        m_themeBtn->setText(dark
            ? QStringLiteral("☀️  Açık Mod")
            : QStringLiteral("🌙  Koyu Mod"));
    });
    connect(m_routes,  &RoutesPage::dataChanged,        this, &MainWindow::refreshAll);
    connect(m_booking, &BookingWizard::bookingCompleted, this, &MainWindow::refreshAll);

    // Start on dashboard
    switchPage(0);

    // Apply theme
    ThemeManager::instance().applyTheme();
}

QPushButton* MainWindow::createNavButton(const QString& text, int pageIndex)
{
    auto* btn = new QPushButton(text, m_sidebar);
    btn->setObjectName(QStringLiteral("navButton"));
    btn->setMinimumHeight(44);
    btn->setCursor(Qt::PointingHandCursor);
    btn->setCheckable(true);

    connect(btn, &QPushButton::clicked, this, [this, pageIndex]() {
        switchPage(pageIndex);
    });

    m_navButtons.append(btn);
    return btn;
}

void MainWindow::switchPage(int index)
{
    m_pages->setCurrentIndex(index);
    updateNavSelection(index);

    // Refresh page data when switching
    switch (index) {
        case 0: m_dashboard->refresh();  break;
        case 1: m_routes->refresh();     break;
        case 3: m_passengers->refresh(); break;
        case 4: m_admin->refresh();      break;
    }
}

void MainWindow::updateNavSelection(int index)
{
    for (int i = 0; i < m_navButtons.size(); ++i) {
        m_navButtons[i]->setChecked(i == index);
    }
}

void MainWindow::onThemeToggle()
{
    ThemeManager::instance().toggle();
}

void MainWindow::refreshAll()
{
    m_dashboard->refresh();
    m_routes->refresh();
    m_passengers->refresh();
    m_admin->refresh();
}
