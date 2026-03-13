/**
 * @file BusRepository.cpp
 * @brief Implementation of BusRepository CRUD operations.
 */

#include "BusRepository.h"
#include "DatabaseManager.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

QVector<Bus> BusRepository::getAll() const
{
    QVector<Bus> buses;
    QSqlQuery q(DatabaseManager::instance().database());
    q.prepare(QStringLiteral(
        "SELECT id, plate, brand, model, capacity, status FROM buses ORDER BY plate"));

    if (q.exec()) {
        while (q.next()) {
            buses.append(rowToBus(q));
        }
    }
    return buses;
}

std::optional<Bus> BusRepository::getById(int64_t id) const
{
    QSqlQuery q(DatabaseManager::instance().database());
    q.prepare(QStringLiteral(
        "SELECT id, plate, brand, model, capacity, status FROM buses WHERE id = :id"));
    q.bindValue(QStringLiteral(":id"), id);

    if (q.exec() && q.next()) {
        return rowToBus(q);
    }
    return std::nullopt;
}

int64_t BusRepository::create(const Bus& bus)
{
    QSqlQuery q(DatabaseManager::instance().database());
    q.prepare(QStringLiteral(
        "INSERT INTO buses (plate, brand, model, capacity, status) "
        "VALUES (:plate, :brand, :model, :capacity, :status)"));
    q.bindValue(QStringLiteral(":plate"),    bus.plate);
    q.bindValue(QStringLiteral(":brand"),    bus.brand);
    q.bindValue(QStringLiteral(":model"),    bus.model);
    q.bindValue(QStringLiteral(":capacity"), bus.capacity);
    q.bindValue(QStringLiteral(":status"),   static_cast<int>(bus.status));

    if (q.exec()) {
        return q.lastInsertId().toLongLong();
    }
    qWarning() << "BusRepository::create failed:" << q.lastError().text();
    return -1;
}

bool BusRepository::update(const Bus& bus)
{
    QSqlQuery q(DatabaseManager::instance().database());
    q.prepare(QStringLiteral(
        "UPDATE buses SET plate = :plate, brand = :brand, model = :model, "
        "capacity = :capacity, status = :status WHERE id = :id"));
    q.bindValue(QStringLiteral(":plate"),    bus.plate);
    q.bindValue(QStringLiteral(":brand"),    bus.brand);
    q.bindValue(QStringLiteral(":model"),    bus.model);
    q.bindValue(QStringLiteral(":capacity"), bus.capacity);
    q.bindValue(QStringLiteral(":status"),   static_cast<int>(bus.status));
    q.bindValue(QStringLiteral(":id"),       bus.id);

    if (q.exec()) {
        return q.numRowsAffected() > 0;
    }
    return false;
}

bool BusRepository::remove(int64_t id)
{
    QSqlQuery q(DatabaseManager::instance().database());
    q.prepare(QStringLiteral("DELETE FROM buses WHERE id = :id"));
    q.bindValue(QStringLiteral(":id"), id);

    if (q.exec()) {
        return q.numRowsAffected() > 0;
    }
    return false;
}

QVector<Bus> BusRepository::getAvailable() const
{
    QVector<Bus> buses;
    QSqlQuery q(DatabaseManager::instance().database());
    q.prepare(QStringLiteral(
        "SELECT id, plate, brand, model, capacity, status "
        "FROM buses WHERE status = :status ORDER BY plate"));
    q.bindValue(QStringLiteral(":status"), static_cast<int>(BusStatus::InGarage));

    if (q.exec()) {
        while (q.next()) {
            buses.append(rowToBus(q));
        }
    }
    return buses;
}

Bus BusRepository::rowToBus(const QSqlQuery& q) const
{
    Bus b;
    b.id       = q.value(0).toLongLong();
    b.plate    = q.value(1).toString();
    b.brand    = q.value(2).toString();
    b.model    = q.value(3).toString();
    b.capacity = q.value(4).toInt();
    b.status   = static_cast<BusStatus>(q.value(5).toInt());
    return b;
}
