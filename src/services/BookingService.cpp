/**
 * @file BookingService.cpp
 * @brief Implementation of booking workflow.
 */

#include "BookingService.h"
#include <QRandomGenerator>
#include <QDateTime>

QPair<int64_t, QString> BookingService::bookTicket(
    int64_t routeId, int64_t passengerId, int seatNumber)
{
    // 1. Validate route exists
    auto routeOpt = m_routeRepo.getById(routeId);
    if (!routeOpt.has_value()) {
        return {-1, QStringLiteral("Route not found.")};
    }
    const Route& route = routeOpt.value();

    // 2. Check route is on sale
    if (route.status != RouteStatus::OnSale && route.status != RouteStatus::Planned) {
        return {-1, QStringLiteral("This route is not available for booking.")};
    }

    // 3. Check seat availability
    QSet<int> occupied = m_bookingRepo.getOccupiedSeats(routeId);
    if (occupied.contains(seatNumber)) {
        return {-1, QStringLiteral("Seat %1 is already occupied.").arg(seatNumber)};
    }

    // 4. Validate seat number range (1 .. capacity, default 40)
    if (seatNumber < 1 || seatNumber > 40) {
        return {-1, QStringLiteral("Invalid seat number. Must be between 1 and 40.")};
    }

    // 5. Create ticket
    Ticket ticket;
    ticket.pnr           = generatePnr();
    ticket.routeId       = routeId;
    ticket.passengerId   = passengerId;
    ticket.seatNumber    = seatNumber;
    ticket.price         = route.price;
    ticket.status        = TicketStatus::Sold;
    ticket.paymentStatus = PaymentStatus::Paid;
    ticket.createdAt     = QDateTime::currentDateTime();

    int64_t id = m_bookingRepo.create(ticket);
    if (id < 0) {
        return {-1, QStringLiteral("Failed to create ticket in database.")};
    }
    return {id, {}};
}

QPair<bool, QString> BookingService::cancelTicket(int64_t ticketId)
{
    auto opt = m_bookingRepo.getById(ticketId);
    if (!opt.has_value()) {
        return {false, QStringLiteral("Ticket not found.")};
    }

    Ticket ticket = opt.value();
    if (ticket.status == TicketStatus::Cancelled) {
        return {false, QStringLiteral("Ticket is already cancelled.")};
    }

    ticket.status        = TicketStatus::Cancelled;
    ticket.paymentStatus = PaymentStatus::Refunded;

    if (!m_bookingRepo.update(ticket)) {
        return {false, QStringLiteral("Failed to cancel ticket in database.")};
    }
    return {true, {}};
}

QSet<int> BookingService::getOccupiedSeats(int64_t routeId) const
{
    return m_bookingRepo.getOccupiedSeats(routeId);
}

QVector<Ticket> BookingService::getAllTickets() const
{
    return m_bookingRepo.getAll();
}

QVector<Ticket> BookingService::getTicketsForPassenger(int64_t passengerId) const
{
    return m_bookingRepo.getByPassengerId(passengerId);
}

std::optional<Ticket> BookingService::getTicketByPnr(const QString& pnr) const
{
    return m_bookingRepo.getByPnr(pnr);
}

DashboardStats BookingService::getDashboardStats() const
{
    return m_bookingRepo.getStats();
}

QString BookingService::generatePnr()
{
    static const char chars[] = "ABCDEFGHJKLMNPQRSTUVWXYZ23456789";
    static constexpr int kPnrLen = 6;

    QString pnr;
    pnr.reserve(kPnrLen);
    auto* rng = QRandomGenerator::global();

    for (int i = 0; i < kPnrLen; ++i) {
        pnr.append(QLatin1Char(chars[rng->bounded(static_cast<int>(sizeof(chars) - 1))]));
    }
    return pnr;
}
