/**
 * @file Enums.h
 * @brief Enumeration types used throughout the Bus Ticket System.
 *
 * Provides strongly-typed enums for bus status, route status,
 * ticket status, payment status, and gender.
 */

#ifndef ENUMS_H
#define ENUMS_H

#include <QString>

/**
 * @brief Status of a bus in the fleet.
 */
enum class BusStatus {
    InGarage,   ///< Bus is parked in the garage
    OnRoute,    ///< Bus is currently on a route
    Maintenance,///< Bus is under maintenance
    OutOfOrder  ///< Bus has a mechanical issue
};

/**
 * @brief Status of a route/trip.
 */
enum class RouteStatus {
    Planned,    ///< Route has been planned but not yet on sale
    OnSale,     ///< Tickets are available for purchase
    InTransit,  ///< Bus is currently traveling
    Completed,  ///< Route has been completed
    Cancelled   ///< Route has been cancelled
};

/**
 * @brief Status of payment for a ticket.
 */
enum class PaymentStatus {
    Paid,       ///< Payment received
    Unpaid,     ///< Payment pending
    Refunded    ///< Payment refunded
};

/**
 * @brief Status of a ticket.
 */
enum class TicketStatus {
    Reserved,   ///< Seat reserved, not yet paid
    Sold,       ///< Ticket sold and confirmed
    Cancelled,  ///< Ticket cancelled
    Used,       ///< Passenger has traveled
    Unused      ///< Ticket was not used (no-show)
};

/**
 * @brief Gender of a passenger.
 */
enum class Gender {
    Male,
    Female,
    Unspecified
};

// --- Helper functions for enum <-> string/int conversion ---

inline QString busStatusToString(BusStatus s) {
    switch (s) {
        case BusStatus::InGarage:    return QStringLiteral("Garajda");
        case BusStatus::OnRoute:     return QStringLiteral("Seferde");
        case BusStatus::Maintenance: return QStringLiteral("Bakımda");
        case BusStatus::OutOfOrder:  return QStringLiteral("Arızalı");
    }
    return {};
}

inline QString routeStatusToString(RouteStatus s) {
    switch (s) {
        case RouteStatus::Planned:   return QStringLiteral("Planlandı");
        case RouteStatus::OnSale:    return QStringLiteral("Satışta");
        case RouteStatus::InTransit: return QStringLiteral("Yolda");
        case RouteStatus::Completed: return QStringLiteral("Tamamlandı");
        case RouteStatus::Cancelled: return QStringLiteral("İptal Edildi");
    }
    return {};
}

inline QString paymentStatusToString(PaymentStatus s) {
    switch (s) {
        case PaymentStatus::Paid:     return QStringLiteral("Ödendi");
        case PaymentStatus::Unpaid:   return QStringLiteral("Ödenmedi");
        case PaymentStatus::Refunded: return QStringLiteral("İade Edildi");
    }
    return {};
}

inline QString ticketStatusToString(TicketStatus s) {
    switch (s) {
        case TicketStatus::Reserved:  return QStringLiteral("Rezerve");
        case TicketStatus::Sold:      return QStringLiteral("Satıldı");
        case TicketStatus::Cancelled: return QStringLiteral("İptal Edildi");
        case TicketStatus::Used:      return QStringLiteral("Kullanıldı");
        case TicketStatus::Unused:    return QStringLiteral("Kullanılmadı");
    }
    return {};
}

inline QString genderToString(Gender g) {
    switch (g) {
        case Gender::Male:        return QStringLiteral("Erkek");
        case Gender::Female:      return QStringLiteral("Kadın");
        case Gender::Unspecified: return QStringLiteral("Belirtilmemiş");
    }
    return {};
}

#endif // ENUMS_H
