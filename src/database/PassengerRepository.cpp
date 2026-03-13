/**
 * @file PassengerRepository.cpp
 * @brief Implementation of PassengerRepository CRUD operations.
 */

#include "PassengerRepository.h"
#include "DatabaseManager.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

QVector<Passenger> PassengerRepository::getAll() const
{
    QVector<Passenger> list;
    QSqlQuery q(DatabaseManager::instance().database());
    q.prepare(QStringLiteral(
        "SELECT id, first_name, last_name, id_number, email, phone, gender "
        "FROM passengers ORDER BY last_name, first_name"));

    if (q.exec()) {
        while (q.next()) {
            list.append(rowToPassenger(q));
        }
    }
    return list;
}

std::optional<Passenger> PassengerRepository::getById(int64_t id) const
{
    QSqlQuery q(DatabaseManager::instance().database());
    q.prepare(QStringLiteral(
        "SELECT id, first_name, last_name, id_number, email, phone, gender "
        "FROM passengers WHERE id = :id"));
    q.bindValue(QStringLiteral(":id"), id);

    if (q.exec() && q.next()) {
        return rowToPassenger(q);
    }
    return std::nullopt;
}

std::optional<Passenger> PassengerRepository::getByIdNumber(const QString& idNumber) const
{
    QSqlQuery q(DatabaseManager::instance().database());
    q.prepare(QStringLiteral(
        "SELECT id, first_name, last_name, id_number, email, phone, gender "
        "FROM passengers WHERE id_number = :idNo"));
    q.bindValue(QStringLiteral(":idNo"), idNumber);

    if (q.exec() && q.next()) {
        return rowToPassenger(q);
    }
    return std::nullopt;
}

int64_t PassengerRepository::create(const Passenger& p)
{
    QSqlQuery q(DatabaseManager::instance().database());
    q.prepare(QStringLiteral(
        "INSERT INTO passengers (first_name, last_name, id_number, email, phone, gender) "
        "VALUES (:fn, :ln, :idNo, :email, :phone, :gender)"));
    q.bindValue(QStringLiteral(":fn"),     p.firstName);
    q.bindValue(QStringLiteral(":ln"),     p.lastName);
    q.bindValue(QStringLiteral(":idNo"),   p.idNumber);
    q.bindValue(QStringLiteral(":email"),  p.email);
    q.bindValue(QStringLiteral(":phone"),  p.phone);
    q.bindValue(QStringLiteral(":gender"), static_cast<int>(p.gender));

    if (q.exec()) {
        return q.lastInsertId().toLongLong();
    }
    qWarning() << "PassengerRepository::create failed:" << q.lastError().text();
    return -1;
}

bool PassengerRepository::update(const Passenger& p)
{
    QSqlQuery q(DatabaseManager::instance().database());
    q.prepare(QStringLiteral(
        "UPDATE passengers SET first_name = :fn, last_name = :ln, "
        "id_number = :idNo, email = :email, phone = :phone, gender = :gender "
        "WHERE id = :id"));
    q.bindValue(QStringLiteral(":fn"),     p.firstName);
    q.bindValue(QStringLiteral(":ln"),     p.lastName);
    q.bindValue(QStringLiteral(":idNo"),   p.idNumber);
    q.bindValue(QStringLiteral(":email"),  p.email);
    q.bindValue(QStringLiteral(":phone"),  p.phone);
    q.bindValue(QStringLiteral(":gender"), static_cast<int>(p.gender));
    q.bindValue(QStringLiteral(":id"),     p.id);

    if (q.exec()) {
        return q.numRowsAffected() > 0;
    }
    return false;
}

bool PassengerRepository::remove(int64_t id)
{
    QSqlQuery q(DatabaseManager::instance().database());
    q.prepare(QStringLiteral("DELETE FROM passengers WHERE id = :id"));
    q.bindValue(QStringLiteral(":id"), id);

    if (q.exec()) {
        return q.numRowsAffected() > 0;
    }
    return false;
}

QVector<Passenger> PassengerRepository::search(const QString& nameOrId) const
{
    QVector<Passenger> list;
    QSqlQuery q(DatabaseManager::instance().database());
    q.prepare(QStringLiteral(
        "SELECT id, first_name, last_name, id_number, email, phone, gender "
        "FROM passengers WHERE first_name LIKE :s OR last_name LIKE :s2 "
        "OR id_number LIKE :s3 ORDER BY last_name, first_name"));
    const QString pattern = QStringLiteral("%") + nameOrId + QStringLiteral("%");
    q.bindValue(QStringLiteral(":s"),  pattern);
    q.bindValue(QStringLiteral(":s2"), pattern);
    q.bindValue(QStringLiteral(":s3"), pattern);

    if (q.exec()) {
        while (q.next()) {
            list.append(rowToPassenger(q));
        }
    }
    return list;
}

int PassengerRepository::count() const
{
    QSqlQuery q(DatabaseManager::instance().database());
    if (q.exec(QStringLiteral("SELECT COUNT(*) FROM passengers")) && q.next()) {
        return q.value(0).toInt();
    }
    return 0;
}

Passenger PassengerRepository::rowToPassenger(const QSqlQuery& q) const
{
    Passenger p;
    p.id        = q.value(0).toLongLong();
    p.firstName = q.value(1).toString();
    p.lastName  = q.value(2).toString();
    p.idNumber  = q.value(3).toString();
    p.email     = q.value(4).toString();
    p.phone     = q.value(5).toString();
    p.gender    = static_cast<Gender>(q.value(6).toInt());
    return p;
}
