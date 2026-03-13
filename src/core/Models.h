/**
 * @file Models.h
 * @brief Domain model structs for the Bus Ticket System.
 *
 * All models are plain value-types (no raw pointer ownership).
 * IDs use int64_t; an ID of -1 means "not yet persisted".
 */

#pragma once

#ifndef MODELS_H
#define MODELS_H

#include <QString>
#include <QDateTime>
#include <cstdint>
#include <optional>
#include "Enums.h"

/**
 * @brief Represents a bus in the fleet.
 */
struct Bus {
    int64_t   id        = -1;
    QString   plate;            ///< License plate (e.g. "34 ABC 123")
    QString   brand;            ///< Manufacturer
    QString   model;            ///< Model name/year
    int       capacity  = 40;   ///< Total seat count
    BusStatus status    = BusStatus::InGarage;
};

/**
 * @brief Represents a scheduled route/trip.
 */
struct Route {
    int64_t     id             = -1;
    QString     routeCode;          ///< Unique route identifier (e.g. "IST-ANK-001")
    QString     departureCity;
    QString     arrivalCity;
    QDateTime   departureTime;
    QDateTime   arrivalTime;
    double      price          = 0.0;
    RouteStatus status         = RouteStatus::Planned;
    int64_t     busId          = -1; ///< FK → Bus
};

/**
 * @brief Represents a passenger.
 */
struct Passenger {
    int64_t  id          = -1;
    QString  firstName;
    QString  lastName;
    QString  idNumber;          ///< TC Kimlik No (11 digits)
    QString  email;
    QString  phone;
    Gender   gender      = Gender::Unspecified;
};

/**
 * @brief Represents a booked ticket.
 */
struct Ticket {
    int64_t       id            = -1;
    QString       pnr;              ///< 6-char alphanumeric PNR code
    int64_t       routeId       = -1;
    int64_t       passengerId   = -1;
    int           seatNumber    = 0;
    double        price         = 0.0;
    TicketStatus  status        = TicketStatus::Reserved;
    PaymentStatus paymentStatus = PaymentStatus::Unpaid;
    QDateTime     createdAt;
};

/**
 * @brief Dashboard statistics snapshot.
 */
struct DashboardStats {
    int    totalRoutes     = 0;
    int    totalTickets    = 0;
    int    totalPassengers = 0;
    double totalRevenue    = 0.0;
    int    availableSeats  = 0;
};

#endif // MODELS_H
