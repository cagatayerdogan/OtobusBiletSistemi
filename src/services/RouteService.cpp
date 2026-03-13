/**
 * @file RouteService.cpp
 * @brief Implementation of route business logic.
 */

#include "RouteService.h"

QPair<int64_t, QString> RouteService::createRoute(const Route& route)
{
    const QString error = validate(route);
    if (!error.isEmpty()) {
        return {-1, error};
    }

    int64_t id = m_repo.create(route);
    if (id < 0) {
        return {-1, QStringLiteral("Failed to save route to database. Route code may already exist.")};
    }
    return {id, {}};
}

QPair<bool, QString> RouteService::updateRoute(const Route& route)
{
    const QString error = validate(route);
    if (!error.isEmpty()) {
        return {false, error};
    }

    if (!m_repo.update(route)) {
        return {false, QStringLiteral("Failed to update route in database.")};
    }
    return {true, {}};
}

bool RouteService::deleteRoute(int64_t id)
{
    return m_repo.remove(id);
}

QVector<Route> RouteService::getAllRoutes() const
{
    return m_repo.getAll();
}

QVector<Route> RouteService::searchRoutes(
    const QString& depCity,
    const QString& arrCity,
    const QDateTime& fromDate,
    const QDateTime& toDate,
    double minPrice,
    double maxPrice) const
{
    return m_repo.search(depCity, arrCity, fromDate, toDate, minPrice, maxPrice);
}

QString RouteService::validate(const Route& route) const
{
    if (route.routeCode.trimmed().isEmpty())
        return QStringLiteral("Route code cannot be empty.");
    if (route.departureCity.trimmed().isEmpty())
        return QStringLiteral("Departure city cannot be empty.");
    if (route.arrivalCity.trimmed().isEmpty())
        return QStringLiteral("Arrival city cannot be empty.");
    if (!route.departureTime.isValid())
        return QStringLiteral("Invalid departure time.");
    if (!route.arrivalTime.isValid())
        return QStringLiteral("Invalid arrival time.");
    if (route.departureTime >= route.arrivalTime)
        return QStringLiteral("Departure time must be before arrival time.");
    if (route.price <= 0)
        return QStringLiteral("Price must be positive.");
    return {};
}
