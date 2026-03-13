/**
 * @file RouteService.h
 * @brief Business logic for route management.
 */

#ifndef ROUTESERVICE_H
#define ROUTESERVICE_H

#include "../core/Models.h"
#include "../database/RouteRepository.h"
#include <QVector>
#include <QPair>

/**
 * @class RouteService
 * @brief Validates and manages route operations.
 */
class RouteService {
public:
    RouteService() = default;

    /** @brief Create a route with validation. Returns <id, errorMsg>. */
    QPair<int64_t, QString> createRoute(const Route& route);

    /** @brief Update a route with validation. */
    QPair<bool, QString> updateRoute(const Route& route);

    /** @brief Delete a route. */
    bool deleteRoute(int64_t id);

    /** @brief Get all routes. */
    QVector<Route> getAllRoutes() const;

    /** @brief Search routes. */
    QVector<Route> searchRoutes(const QString& depCity = {},
                                const QString& arrCity = {},
                                const QDateTime& fromDate = {},
                                const QDateTime& toDate = {},
                                double minPrice = -1,
                                double maxPrice = -1) const;

private:
    RouteRepository m_repo;

    /** @brief Validate route data. Returns empty string if valid. */
    QString validate(const Route& route) const;
};

#endif // ROUTESERVICE_H
