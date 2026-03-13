/**
 * @file DatabaseManager.h
 * @brief Singleton database connection manager for SQLite.
 */

#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QSqlDatabase>
#include <QString>

/**
 * @class DatabaseManager
 * @brief Manages the SQLite database connection and schema initialization.
 *
 * Uses the Meyers singleton pattern. The database file is stored in
 * QStandardPaths::AppDataLocation. Schema is auto-created on first run.
 */
class DatabaseManager {
public:
    /** @brief Get the singleton instance. */
    static DatabaseManager& instance();

    /** @brief Get the active database connection. */
    QSqlDatabase& database();

    /** @brief Check if the database is open and ready. */
    bool isOpen() const;

    // Non-copyable
    DatabaseManager(const DatabaseManager&) = delete;
    DatabaseManager& operator=(const DatabaseManager&) = delete;

private:
    DatabaseManager();
    ~DatabaseManager();

    void initializeSchema();

    QSqlDatabase m_db;
};

#endif // DATABASEMANAGER_H
