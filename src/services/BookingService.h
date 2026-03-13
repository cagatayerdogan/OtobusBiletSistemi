/**
 * @file BookingService.h
 * @brief Business logic for the ticket booking workflow.
 */

#ifndef BOOKINGSERVICE_H
#define BOOKINGSERVICE_H

#include "../core/Models.h"
#include "../database/BookingRepository.h"
#include "../database/RouteRepository.h"
#include <QPair>
#include <QSet>
#include <QVector>

/**
 * @class BookingService
 * @brief Manages the booking lifecycle: create, cancel, and query tickets.
 */
class BookingService {
public:
    BookingService() = default;

    /**
     * @brief Book a ticket.
     * Validates seat availability, generates PNR, creates ticket.
     * @return <ticketId, errorMsg>. errorMsg is empty on success.
     */
    QPair<int64_t, QString> bookTicket(int64_t routeId,
                                       int64_t passengerId,
                                       int seatNumber);

    /**
     * @brief Cancel a ticket by ID.
     * Sets status to Cancelled and payment to Refunded.
     */
    QPair<bool, QString> cancelTicket(int64_t ticketId);

    /** @brief Get occupied seats for a route. */
    QSet<int> getOccupiedSeats(int64_t routeId) const;

    /** @brief Get all tickets. */
    QVector<Ticket> getAllTickets() const;

    /** @brief Get tickets for a passenger. */
    QVector<Ticket> getTicketsForPassenger(int64_t passengerId) const;

    /** @brief Get a ticket by PNR. */
    std::optional<Ticket> getTicketByPnr(const QString& pnr) const;

    /** @brief Get dashboard stats. */
    DashboardStats getDashboardStats() const;

    /** @brief Generate a random 6-char alphanumeric PNR. */
    static QString generatePnr();

private:
    BookingRepository m_bookingRepo;
    RouteRepository   m_routeRepo;
};

#endif // BOOKINGSERVICE_H
