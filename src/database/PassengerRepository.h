/**
 * @file PassengerRepository.h
 * @brief Data access layer for Passenger entities.
 */

#ifndef PASSENGERREPOSITORY_H
#define PASSENGERREPOSITORY_H

#include "../core/Models.h"
#include <QVector>
#include <optional>

class PassengerRepository {
public:
    PassengerRepository() = default;

    QVector<Passenger>       getAll() const;
    std::optional<Passenger> getById(int64_t id) const;
    std::optional<Passenger> getByIdNumber(const QString& idNumber) const;
    int64_t                  create(const Passenger& p);
    bool                     update(const Passenger& p);
    bool                     remove(int64_t id);
    QVector<Passenger>       search(const QString& nameOrId) const;
    int                      count() const;

private:
    Passenger rowToPassenger(const class QSqlQuery& q) const;
};

#endif // PASSENGERREPOSITORY_H
