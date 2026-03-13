/**
 * @file PassengerService.h
 * @brief Business logic for passenger management.
 */

#ifndef PASSENGERSERVICE_H
#define PASSENGERSERVICE_H

#include "../core/Models.h"
#include "../database/PassengerRepository.h"
#include <QPair>
#include <QVector>

class PassengerService {
public:
    PassengerService() = default;

    QPair<int64_t, QString> createPassenger(const Passenger& p);
    QPair<bool, QString>    updatePassenger(const Passenger& p);
    bool                    deletePassenger(int64_t id);
    QVector<Passenger>      getAllPassengers() const;
    QVector<Passenger>      searchPassengers(const QString& query) const;
    std::optional<Passenger> getByIdNumber(const QString& idNo) const;

private:
    PassengerRepository m_repo;
    QString validate(const Passenger& p) const;
};

#endif // PASSENGERSERVICE_H
