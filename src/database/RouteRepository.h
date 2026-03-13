/**
 * @file RouteRepository.h
 * @brief Data access layer for Route entities.
 */

#ifndef ROUTEREPOSITORY_H
#define ROUTEREPOSITORY_H

#include "../core/Models.h"
#include <QVector>
#include <optional>

/**
 * @class RouteRepository
 * @brief Provides CRUD and query operations for routes in SQLite.
 */
class RouteRepository {
public:
    RouteRepository() = default;

    QVector<Route>       getAll() const;
    std::optional<Route> getById(int64_t id) const;
    int64_t              create(const Route& route);
    bool                 update(const Route& route);
    bool                 remove(int64_t id);

    /** @brief Search routes by departure/arrival city and date range. */
    QVector<Route> search(const QString& departureCity = {},
                          const QString& arrivalCity = {},
                          const QDateTime& fromDate = {},
                          const QDateTime& toDate = {},
                          double minPrice = -1,
                          double maxPrice = -1) const;

    /** @brief Count active (non-cancelled) routes. */
    int countActive() const;

private:
    Route rowToRoute(const class QSqlQuery& q) const;
};

#endif // ROUTEREPOSITORY_H
