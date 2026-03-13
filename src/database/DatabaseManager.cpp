/**
 * @file DatabaseManager.cpp
 * @brief Implementation of the DatabaseManager singleton.
 */

#include "DatabaseManager.h"

#include <QCoreApplication>
#include <QDebug>
#include <QDir>
#include <QFile>
#include <QSqlError>
#include <QSqlQuery>
#include <QStandardPaths>
#include <QTextStream>

DatabaseManager &DatabaseManager::instance() {
  static DatabaseManager inst;
  return inst;
}

DatabaseManager::DatabaseManager() {
  // Determine database file location
  const QString dataDir =
      QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
  QDir().mkpath(dataDir);
  const QString dbPath = dataDir + QStringLiteral("/busticket.db");

  m_db = QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"));
  m_db.setDatabaseName(dbPath);

  if (!m_db.open()) {
    qCritical() << "Failed to open database:" << m_db.lastError().text();
    return;
  }

  // Enable WAL mode for better concurrent read performance
  QSqlQuery pragma(m_db);
  pragma.exec(QStringLiteral("PRAGMA journal_mode=WAL"));
  pragma.exec(QStringLiteral("PRAGMA foreign_keys=ON"));

  initializeSchema();
  qInfo() << "Database opened at:" << dbPath;
}

DatabaseManager::~DatabaseManager() {
  if (m_db.isOpen()) {
    m_db.close();
  }
}

QSqlDatabase &DatabaseManager::database() { return m_db; }

bool DatabaseManager::isOpen() const { return m_db.isOpen(); }

void DatabaseManager::initializeSchema() {
  // Read schema.sql from the embedded Qt resource
  QFile schemaFile(QStringLiteral(":/sql/schema.sql"));
  if (!schemaFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
    qWarning() << "Could not open embedded schema.sql resource";
    return;
  }

  QTextStream stream(&schemaFile);
  const QString schemaContent = stream.readAll();
  schemaFile.close();

  // Split by semicolons and execute each statement
  const QStringList statements =
      schemaContent.split(QLatin1Char(';'), Qt::SkipEmptyParts);

  QSqlQuery query(m_db);
  for (const QString &stmt : statements) {
    const QString trimmed = stmt.trimmed();
    if (trimmed.isEmpty() || trimmed.startsWith(QLatin1String("--"))) {
      continue;
    }
    if (!query.exec(trimmed)) {
      qWarning() << "Schema exec failed:" << query.lastError().text()
                 << "\nStatement:" << trimmed.left(120);
    }
  }
}
