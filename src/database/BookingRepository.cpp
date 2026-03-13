/**
 * @file BookingRepository.cpp
 * @brief Implementation of BookingRepository CRUD and analytics operations.
 */

#include "BookingRepository.h"
#include "DatabaseManager.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

static constexpr auto kTicketColumns =
    "id, pnr, route_id, passenger_id, seat_number, price, status, payment_status, created_at";

QVector<Ticket> BookingRepository::getAll() const
{
    QVector<Ticket> list;
    QSqlQuery q(DatabaseManager::instance().database());
    q.prepare(QStringLiteral("SELECT %1 FROM tickets ORDER BY created_at DESC")
                  .arg(QLatin1String(kTicketColumns)));

    if (q.exec()) {
        while (q.next()) {
            list.append(rowToTicket(q));
        }
    }
    return list;
}

std::optional<Ticket> BookingRepository::getById(int64_t id) const
{
    QSqlQuery q(DatabaseManager::instance().database());
    q.prepare(QStringLiteral("SELECT %1 FROM tickets WHERE id = :id")
                  .arg(QLatin1String(kTicketColumns)));
    q.bindValue(QStringLiteral(":id"), id);

    if (q.exec() && q.next()) {
        return rowToTicket(q);
    }
    return std::nullopt;
}

std::optional<Ticket> BookingRepository::getByPnr(const QString& pnr) const
{
    QSqlQuery q(DatabaseManager::instance().database());
    q.prepare(QStringLiteral("SELECT %1 FROM tickets WHERE pnr = :pnr")
                  .arg(QLatin1String(kTicketColumns)));
    q.bindValue(QStringLiteral(":pnr"), pnr);

    if (q.exec() && q.next()) {
        return rowToTicket(q);
    }
    return std::nullopt;
}

int64_t BookingRepository::create(const Ticket& t)
{
    QSqlQuery q(DatabaseManager::instance().database());
    q.prepare(QStringLiteral(
        "INSERT INTO tickets (pnr, route_id, passenger_id, seat_number, "
        "price, status, payment_status, created_at) "
        "VALUES (:pnr, :rid, :pid, :seat, :price, :status, :pstatus, :created)"));
    q.bindValue(QStringLiteral(":pnr"),     t.pnr);
    q.bindValue(QStringLiteral(":rid"),     t.routeId);
    q.bindValue(QStringLiteral(":pid"),     t.passengerId);
    q.bindValue(QStringLiteral(":seat"),    t.seatNumber);
    q.bindValue(QStringLiteral(":price"),   t.price);
    q.bindValue(QStringLiteral(":status"),  static_cast<int>(t.status));
    q.bindValue(QStringLiteral(":pstatus"), static_cast<int>(t.paymentStatus));
    q.bindValue(QStringLiteral(":created"), t.createdAt.toString(Qt::ISODate));

    if (q.exec()) {
        return q.lastInsertId().toLongLong();
    }
    qWarning() << "BookingRepository::create failed:" << q.lastError().text();
    return -1;
}

bool BookingRepository::update(const Ticket& t)
{
    QSqlQuery q(DatabaseManager::instance().database());
    q.prepare(QStringLiteral(
        "UPDATE tickets SET pnr = :pnr, route_id = :rid, passenger_id = :pid, "
        "seat_number = :seat, price = :price, status = :status, "
        "payment_status = :pstatus WHERE id = :id"));
    q.bindValue(QStringLiteral(":pnr"),     t.pnr);
    q.bindValue(QStringLiteral(":rid"),     t.routeId);
    q.bindValue(QStringLiteral(":pid"),     t.passengerId);
    q.bindValue(QStringLiteral(":seat"),    t.seatNumber);
    q.bindValue(QStringLiteral(":price"),   t.price);
    q.bindValue(QStringLiteral(":status"),  static_cast<int>(t.status));
    q.bindValue(QStringLiteral(":pstatus"), static_cast<int>(t.paymentStatus));
    q.bindValue(QStringLiteral(":id"),      t.id);

    if (q.exec()) {
        return q.numRowsAffected() > 0;
    }
    return false;
}

bool BookingRepository::remove(int64_t id)
{
    QSqlQuery q(DatabaseManager::instance().database());
    q.prepare(QStringLiteral("DELETE FROM tickets WHERE id = :id"));
    q.bindValue(QStringLiteral(":id"), id);
    if (q.exec()) {
        return q.numRowsAffected() > 0;
    }
    return false;
}

QSet<int> BookingRepository::getOccupiedSeats(int64_t routeId) const
{
    QSet<int> seats;
    QSqlQuery q(DatabaseManager::instance().database());
    q.prepare(QStringLiteral(
        "SELECT seat_number FROM tickets "
        "WHERE route_id = :rid AND status != :cancelled"));
    q.bindValue(QStringLiteral(":rid"), routeId);
    q.bindValue(QStringLiteral(":cancelled"), static_cast<int>(TicketStatus::Cancelled));

    if (q.exec()) {
        while (q.next()) {
            seats.insert(q.value(0).toInt());
        }
    }
    return seats;
}

QVector<Ticket> BookingRepository::getByPassengerId(int64_t passengerId) const
{
    QVector<Ticket> list;
    QSqlQuery q(DatabaseManager::instance().database());
    q.prepare(QStringLiteral("SELECT %1 FROM tickets WHERE passenger_id = :pid ORDER BY created_at DESC")
                  .arg(QLatin1String(kTicketColumns)));
    q.bindValue(QStringLiteral(":pid"), passengerId);

    if (q.exec()) {
        while (q.next()) {
            list.append(rowToTicket(q));
        }
    }
    return list;
}

QVector<Ticket> BookingRepository::getByRouteId(int64_t routeId) const
{
    QVector<Ticket> list;
    QSqlQuery q(DatabaseManager::instance().database());
    q.prepare(QStringLiteral("SELECT %1 FROM tickets WHERE route_id = :rid ORDER BY seat_number")
                  .arg(QLatin1String(kTicketColumns)));
    q.bindValue(QStringLiteral(":rid"), routeId);

    if (q.exec()) {
        while (q.next()) {
            list.append(rowToTicket(q));
        }
    }
    return list;
}

int BookingRepository::count() const
{
    QSqlQuery q(DatabaseManager::instance().database());
    if (q.exec(QStringLiteral("SELECT COUNT(*) FROM tickets")) && q.next()) {
        return q.value(0).toInt();
    }
    return 0;
}

double BookingRepository::totalRevenue() const
{
    QSqlQuery q(DatabaseManager::instance().database());
    q.prepare(QStringLiteral(
        "SELECT COALESCE(SUM(price), 0) FROM tickets "
        "WHERE payment_status = :paid AND status != :cancelled"));
    q.bindValue(QStringLiteral(":paid"), static_cast<int>(PaymentStatus::Paid));
    q.bindValue(QStringLiteral(":cancelled"), static_cast<int>(TicketStatus::Cancelled));

    if (q.exec() && q.next()) {
        return q.value(0).toDouble();
    }
    return 0.0;
}

DashboardStats BookingRepository::getStats() const
{
    DashboardStats stats;
    QSqlQuery q(DatabaseManager::instance().database());

    // Total routes
    if (q.exec(QStringLiteral("SELECT COUNT(*) FROM routes WHERE status != 4")) && q.next())
        stats.totalRoutes = q.value(0).toInt();

    // Total tickets
    if (q.exec(QStringLiteral("SELECT COUNT(*) FROM tickets WHERE status != 2")) && q.next())
        stats.totalTickets = q.value(0).toInt();

    // Total passengers
    if (q.exec(QStringLiteral("SELECT COUNT(*) FROM passengers")) && q.next())
        stats.totalPassengers = q.value(0).toInt();

    // Revenue
    q.prepare(QStringLiteral(
        "SELECT COALESCE(SUM(price), 0) FROM tickets "
        "WHERE payment_status = 0 AND status != 2"));
    if (q.exec() && q.next())
        stats.totalRevenue = q.value(0).toDouble();

    return stats;
}

Ticket BookingRepository::rowToTicket(const QSqlQuery& q) const
{
    Ticket t;
    t.id            = q.value(0).toLongLong();
    t.pnr           = q.value(1).toString();
    t.routeId       = q.value(2).toLongLong();
    t.passengerId   = q.value(3).toLongLong();
    t.seatNumber    = q.value(4).toInt();
    t.price         = q.value(5).toDouble();
    t.status        = static_cast<TicketStatus>(q.value(6).toInt());
    t.paymentStatus = static_cast<PaymentStatus>(q.value(7).toInt());
    t.createdAt     = QDateTime::fromString(q.value(8).toString(), Qt::ISODate);
    return t;
}
