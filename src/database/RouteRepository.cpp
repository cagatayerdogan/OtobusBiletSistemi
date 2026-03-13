/**
 * @file RouteRepository.cpp
 * @brief Implementation of RouteRepository CRUD operations.
 */

#include "RouteRepository.h"
#include "DatabaseManager.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

QVector<Route> RouteRepository::getAll() const
{
    QVector<Route> routes;
    QSqlQuery q(DatabaseManager::instance().database());
    q.prepare(QStringLiteral(
        "SELECT id, route_code, departure_city, arrival_city, "
        "departure_time, arrival_time, price, status, bus_id "
        "FROM routes ORDER BY departure_time DESC"));

    if (q.exec()) {
        while (q.next()) {
            routes.append(rowToRoute(q));
        }
    } else {
        qWarning() << "RouteRepository::getAll failed:" << q.lastError().text();
    }
    return routes;
}

std::optional<Route> RouteRepository::getById(int64_t id) const
{
    QSqlQuery q(DatabaseManager::instance().database());
    q.prepare(QStringLiteral(
        "SELECT id, route_code, departure_city, arrival_city, "
        "departure_time, arrival_time, price, status, bus_id "
        "FROM routes WHERE id = :id"));
    q.bindValue(QStringLiteral(":id"), id);

    if (q.exec() && q.next()) {
        return rowToRoute(q);
    }
    return std::nullopt;
}

int64_t RouteRepository::create(const Route& route)
{
    QSqlQuery q(DatabaseManager::instance().database());
    q.prepare(QStringLiteral(
        "INSERT INTO routes (route_code, departure_city, arrival_city, "
        "departure_time, arrival_time, price, status, bus_id) "
        "VALUES (:code, :dep, :arr, :depTime, :arrTime, :price, :status, :busId)"));
    q.bindValue(QStringLiteral(":code"),    route.routeCode);
    q.bindValue(QStringLiteral(":dep"),     route.departureCity);
    q.bindValue(QStringLiteral(":arr"),     route.arrivalCity);
    q.bindValue(QStringLiteral(":depTime"), route.departureTime.toString(Qt::ISODate));
    q.bindValue(QStringLiteral(":arrTime"), route.arrivalTime.toString(Qt::ISODate));
    q.bindValue(QStringLiteral(":price"),   route.price);
    q.bindValue(QStringLiteral(":status"),  static_cast<int>(route.status));
    q.bindValue(QStringLiteral(":busId"),   route.busId > 0 ? route.busId : QVariant());

    if (q.exec()) {
        return q.lastInsertId().toLongLong();
    }
    qWarning() << "RouteRepository::create failed:" << q.lastError().text();
    return -1;
}

bool RouteRepository::update(const Route& route)
{
    QSqlQuery q(DatabaseManager::instance().database());
    q.prepare(QStringLiteral(
        "UPDATE routes SET route_code = :code, departure_city = :dep, "
        "arrival_city = :arr, departure_time = :depTime, arrival_time = :arrTime, "
        "price = :price, status = :status, bus_id = :busId WHERE id = :id"));
    q.bindValue(QStringLiteral(":code"),    route.routeCode);
    q.bindValue(QStringLiteral(":dep"),     route.departureCity);
    q.bindValue(QStringLiteral(":arr"),     route.arrivalCity);
    q.bindValue(QStringLiteral(":depTime"), route.departureTime.toString(Qt::ISODate));
    q.bindValue(QStringLiteral(":arrTime"), route.arrivalTime.toString(Qt::ISODate));
    q.bindValue(QStringLiteral(":price"),   route.price);
    q.bindValue(QStringLiteral(":status"),  static_cast<int>(route.status));
    q.bindValue(QStringLiteral(":busId"),   route.busId > 0 ? route.busId : QVariant());
    q.bindValue(QStringLiteral(":id"),      route.id);

    if (q.exec()) {
        return q.numRowsAffected() > 0;
    }
    qWarning() << "RouteRepository::update failed:" << q.lastError().text();
    return false;
}

bool RouteRepository::remove(int64_t id)
{
    QSqlQuery q(DatabaseManager::instance().database());
    q.prepare(QStringLiteral("DELETE FROM routes WHERE id = :id"));
    q.bindValue(QStringLiteral(":id"), id);

    if (q.exec()) {
        return q.numRowsAffected() > 0;
    }
    qWarning() << "RouteRepository::remove failed:" << q.lastError().text();
    return false;
}

QVector<Route> RouteRepository::search(
    const QString& departureCity,
    const QString& arrivalCity,
    const QDateTime& fromDate,
    const QDateTime& toDate,
    double minPrice,
    double maxPrice) const
{
    QStringList conditions;
    if (!departureCity.isEmpty())
        conditions << QStringLiteral("departure_city LIKE :dep");
    if (!arrivalCity.isEmpty())
        conditions << QStringLiteral("arrival_city LIKE :arr");
    if (fromDate.isValid())
        conditions << QStringLiteral("departure_time >= :fromDate");
    if (toDate.isValid())
        conditions << QStringLiteral("departure_time <= :toDate");
    if (minPrice >= 0)
        conditions << QStringLiteral("price >= :minPrice");
    if (maxPrice >= 0)
        conditions << QStringLiteral("price <= :maxPrice");

    QString sql = QStringLiteral(
        "SELECT id, route_code, departure_city, arrival_city, "
        "departure_time, arrival_time, price, status, bus_id FROM routes");
    if (!conditions.isEmpty()) {
        sql += QStringLiteral(" WHERE ") + conditions.join(QStringLiteral(" AND "));
    }
    sql += QStringLiteral(" ORDER BY departure_time DESC");

    QSqlQuery q(DatabaseManager::instance().database());
    q.prepare(sql);

    if (!departureCity.isEmpty())
        q.bindValue(QStringLiteral(":dep"), QStringLiteral("%") + departureCity + QStringLiteral("%"));
    if (!arrivalCity.isEmpty())
        q.bindValue(QStringLiteral(":arr"), QStringLiteral("%") + arrivalCity + QStringLiteral("%"));
    if (fromDate.isValid())
        q.bindValue(QStringLiteral(":fromDate"), fromDate.toString(Qt::ISODate));
    if (toDate.isValid())
        q.bindValue(QStringLiteral(":toDate"), toDate.toString(Qt::ISODate));
    if (minPrice >= 0)
        q.bindValue(QStringLiteral(":minPrice"), minPrice);
    if (maxPrice >= 0)
        q.bindValue(QStringLiteral(":maxPrice"), maxPrice);

    QVector<Route> results;
    if (q.exec()) {
        while (q.next()) {
            results.append(rowToRoute(q));
        }
    } else {
        qWarning() << "RouteRepository::search failed:" << q.lastError().text();
    }
    return results;
}

int RouteRepository::countActive() const
{
    QSqlQuery q(DatabaseManager::instance().database());
    q.prepare(QStringLiteral(
        "SELECT COUNT(*) FROM routes WHERE status != :cancelled"));
    q.bindValue(QStringLiteral(":cancelled"), static_cast<int>(RouteStatus::Cancelled));

    if (q.exec() && q.next()) {
        return q.value(0).toInt();
    }
    return 0;
}

Route RouteRepository::rowToRoute(const QSqlQuery& q) const
{
    Route r;
    r.id            = q.value(0).toLongLong();
    r.routeCode     = q.value(1).toString();
    r.departureCity = q.value(2).toString();
    r.arrivalCity   = q.value(3).toString();
    r.departureTime = QDateTime::fromString(q.value(4).toString(), Qt::ISODate);
    r.arrivalTime   = QDateTime::fromString(q.value(5).toString(), Qt::ISODate);
    r.price         = q.value(6).toDouble();
    r.status        = static_cast<RouteStatus>(q.value(7).toInt());
    r.busId         = q.value(8).toLongLong();
    return r;
}
