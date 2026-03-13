/**
 * @file BusRepository.h
 * @brief Data access layer for Bus entities.
 */

#ifndef BUSREPOSITORY_H
#define BUSREPOSITORY_H

#include "../core/Models.h"
#include <QVector>
#include <optional>

class BusRepository {
public:
    BusRepository() = default;

    QVector<Bus>       getAll() const;
    std::optional<Bus> getById(int64_t id) const;
    int64_t            create(const Bus& bus);
    bool               update(const Bus& bus);
    bool               remove(int64_t id);
    QVector<Bus>       getAvailable() const;

private:
    Bus rowToBus(const class QSqlQuery& q) const;
};

#endif // BUSREPOSITORY_H
