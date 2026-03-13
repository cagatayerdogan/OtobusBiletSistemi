/**
 * @file main.cpp
 * @brief Application entry point for the Bus Ticket System.
 *
 * Initializes the database, applies the theme, and shows the main window.
 */

#include "database/DatabaseManager.h"
#include "ui/MainWindow.h"
#include "ui/ThemeManager.h"
#include "ui/LoginDialog.h"

#include <QApplication>
#include <QString>

int main(int argc, char *argv[]) {
  QApplication app(argc, argv);

  // Application metadata (used by QSettings and QStandardPaths)
  app.setOrganizationName(QStringLiteral("BusTicketSystem"));
  app.setApplicationName(QStringLiteral("BusTicketSystem"));
  app.setApplicationVersion(QStringLiteral("1.0.0"));

  // Initialize database (creates schema on first run)
  DatabaseManager::instance();

  // Apply saved theme
  ThemeManager::instance().applyTheme();

  LoginDialog loginDialog;
  if (loginDialog.exec() == QDialog::Accepted) {
      bool isAdmin = loginDialog.isAdmin();
      // Show main window
      MainWindow window(isAdmin);
      window.show();
      return app.exec();
  }

  return 0;
}
