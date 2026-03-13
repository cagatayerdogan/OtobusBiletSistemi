/**
 * @file BookingRepository.h
 * @brief Data access layer for Ticket/Booking entities.
 */

#ifndef BOOKINGREPOSITORY_H
#define BOOKINGREPOSITORY_H

#include "../core/Models.h"
#include <QVector>
#include <QSet>
#include <optional>

class BookingRepository {
public:
    BookingRepository() = default;

    QVector<Ticket>       getAll() const;
    std::optional<Ticket> getById(int64_t id) const;
    std::optional<Ticket> getByPnr(const QString& pnr) const;
    int64_t               create(const Ticket& ticket);
    bool                  update(const Ticket& ticket);
    bool                  remove(int64_t id);

    /** @brief Get all sold/reserved seat numbers for a given route. */
    QSet<int> getOccupiedSeats(int64_t routeId) const;

    /** @brief Get tickets for a specific passenger. */
    QVector<Ticket> getByPassengerId(int64_t passengerId) const;

    /** @brief Get tickets for a specific route. */
    QVector<Ticket> getByRouteId(int64_t routeId) const;

    /** @brief Total ticket count. */
    int count() const;

    /** @brief Sum of price for all paid tickets. */
    double totalRevenue() const;

    /** @brief Get dashboard statistics. */
    DashboardStats getStats() const;

private:
    Ticket rowToTicket(const class QSqlQuery& q) const;
};

#endif // BOOKINGREPOSITORY_H
