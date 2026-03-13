/**
 * @file PassengerService.cpp
 * @brief Implementation of passenger management logic.
 */

#include "PassengerService.h"
#include "../utils/Validators.h"

QPair<int64_t, QString> PassengerService::createPassenger(const Passenger& p)
{
    const QString error = validate(p);
    if (!error.isEmpty()) return {-1, error};

    // Check duplicate ID number
    auto existing = m_repo.getByIdNumber(p.idNumber);
    if (existing.has_value()) {
        return {-1, QStringLiteral("A passenger with this ID number already exists.")};
    }

    int64_t id = m_repo.create(p);
    if (id < 0) {
        return {-1, QStringLiteral("Failed to save passenger.")};
    }
    return {id, {}};
}

QPair<bool, QString> PassengerService::updatePassenger(const Passenger& p)
{
    const QString error = validate(p);
    if (!error.isEmpty()) return {false, error};

    if (!m_repo.update(p)) {
        return {false, QStringLiteral("Failed to update passenger.")};
    }
    return {true, {}};
}

bool PassengerService::deletePassenger(int64_t id)
{
    return m_repo.remove(id);
}

QVector<Passenger> PassengerService::getAllPassengers() const
{
    return m_repo.getAll();
}

QVector<Passenger> PassengerService::searchPassengers(const QString& query) const
{
    return m_repo.search(query);
}

std::optional<Passenger> PassengerService::getByIdNumber(const QString& idNo) const
{
    return m_repo.getByIdNumber(idNo);
}

QString PassengerService::validate(const Passenger& p) const
{
    if (p.firstName.trimmed().isEmpty())
        return QStringLiteral("First name is required.");
    if (p.lastName.trimmed().isEmpty())
        return QStringLiteral("Last name is required.");
    if (!Validators::isValidTcKimlik(p.idNumber))
        return QStringLiteral("Invalid TC Kimlik Number. Must be 11 digits and pass the checksum.");
    if (!Validators::isValidEmail(p.email))
        return QStringLiteral("Invalid email address format.");
    if (!Validators::isValidPhone(p.phone))
        return QStringLiteral("Invalid phone number format.");
    return {};
}
