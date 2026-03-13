-- Bus Ticket System - SQLite Schema
-- Version 1.0

CREATE TABLE IF NOT EXISTS buses (
    id          INTEGER PRIMARY KEY AUTOINCREMENT,
    plate       TEXT    NOT NULL UNIQUE,
    brand       TEXT    NOT NULL,
    model       TEXT    NOT NULL,
    capacity    INTEGER NOT NULL DEFAULT 40,
    status      INTEGER NOT NULL DEFAULT 0  -- BusStatus enum
);

CREATE TABLE IF NOT EXISTS routes (
    id              INTEGER PRIMARY KEY AUTOINCREMENT,
    route_code      TEXT    NOT NULL UNIQUE,
    departure_city  TEXT    NOT NULL,
    arrival_city    TEXT    NOT NULL,
    departure_time  TEXT    NOT NULL,  -- ISO 8601
    arrival_time    TEXT    NOT NULL,  -- ISO 8601
    price           REAL    NOT NULL DEFAULT 0.0,
    status          INTEGER NOT NULL DEFAULT 0,  -- RouteStatus enum
    bus_id          INTEGER,
    FOREIGN KEY (bus_id) REFERENCES buses(id) ON DELETE SET NULL
);

CREATE TABLE IF NOT EXISTS passengers (
    id          INTEGER PRIMARY KEY AUTOINCREMENT,
    first_name  TEXT    NOT NULL,
    last_name   TEXT    NOT NULL,
    id_number   TEXT    NOT NULL UNIQUE, -- TC Kimlik No
    email       TEXT,
    phone       TEXT,
    gender      INTEGER NOT NULL DEFAULT 2  -- Gender enum (Unspecified)
);

CREATE TABLE IF NOT EXISTS tickets (
    id              INTEGER PRIMARY KEY AUTOINCREMENT,
    pnr             TEXT    NOT NULL UNIQUE,
    route_id        INTEGER NOT NULL,
    passenger_id    INTEGER NOT NULL,
    seat_number     INTEGER NOT NULL,
    price           REAL    NOT NULL DEFAULT 0.0,
    status          INTEGER NOT NULL DEFAULT 0,  -- TicketStatus enum
    payment_status  INTEGER NOT NULL DEFAULT 1,  -- PaymentStatus enum (Unpaid)
    created_at      TEXT    NOT NULL DEFAULT (datetime('now')),
    FOREIGN KEY (route_id)     REFERENCES routes(id)     ON DELETE CASCADE,
    FOREIGN KEY (passenger_id) REFERENCES passengers(id) ON DELETE CASCADE
);

-- Indexes for common queries
CREATE INDEX IF NOT EXISTS idx_routes_departure_city ON routes(departure_city);
CREATE INDEX IF NOT EXISTS idx_routes_arrival_city   ON routes(arrival_city);
CREATE INDEX IF NOT EXISTS idx_routes_departure_time ON routes(departure_time);
CREATE INDEX IF NOT EXISTS idx_tickets_route_id      ON tickets(route_id);
CREATE INDEX IF NOT EXISTS idx_tickets_passenger_id  ON tickets(passenger_id);
CREATE INDEX IF NOT EXISTS idx_tickets_pnr           ON tickets(pnr);
CREATE INDEX IF NOT EXISTS idx_passengers_id_number  ON passengers(id_number);

-- Unique constraint: one seat per route
CREATE UNIQUE INDEX IF NOT EXISTS idx_unique_seat_per_route ON tickets(route_id, seat_number)
    WHERE status != 2; -- Exclude cancelled tickets (TicketStatus::Cancelled = 2)
