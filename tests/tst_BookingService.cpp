/**
 * @file tst_BookingService.cpp
 * @brief Unit tests for BookingService business logic.
 */

#include <QtTest>
#include <tuple>
#include <cstdint>
#include "database/DatabaseManager.h"
#include "database/RouteRepository.h"
#include "database/PassengerRepository.h"
#include "services/BookingService.h"

class TestBookingService : public QObject {
    Q_OBJECT

private:
    int64_t m_routeId     = -1;
    int64_t m_passengerId = -1;

private slots:
    void initTestCase()
    {
        QVERIFY(DatabaseManager::instance().isOpen());

        // Create a test route
        RouteRepository rRepo;
        Route r;
        r.routeCode     = QStringLiteral("BK-TEST-001");
        r.departureCity  = QStringLiteral("Izmir");
        r.arrivalCity    = QStringLiteral("Antalya");
        r.departureTime  = QDateTime::currentDateTime().addDays(1);
        r.arrivalTime    = QDateTime::currentDateTime().addDays(1).addSecs(3600 * 6);
        r.price          = 180.0;
        r.status         = RouteStatus::OnSale;
        m_routeId = rRepo.create(r);
        QVERIFY(m_routeId > 0);

        // Create a test passenger
        PassengerRepository pRepo;
        Passenger p;
        p.firstName = QStringLiteral("Test");
        p.lastName  = QStringLiteral("User");
        p.idNumber  = QStringLiteral("10000000146");
        p.email     = QStringLiteral("test@test.com");
        m_passengerId = pRepo.create(p);
        QVERIFY(m_passengerId > 0);
    }

    void testGeneratePnr()
    {
        QString pnr = BookingService::generatePnr();
        QCOMPARE(pnr.length(), 6);
        // Should be alphanumeric
        for (const QChar& c : pnr) {
            QVERIFY(c.isLetterOrNumber());
        }
    }

    void testGeneratePnrUniqueness()
    {
        QSet<QString> pnrs;
        for (int i = 0; i < 100; ++i) {
            pnrs.insert(BookingService::generatePnr());
        }
        // Very high probability all 100 are unique
        QVERIFY(pnrs.size() >= 95);
    }

    void testBookTicket()
    {
        BookingService svc;
        auto [id, err] = svc.bookTicket(m_routeId, m_passengerId, 1);
        QVERIFY2(id > 0, qPrintable(err));
    }

    void testSeatConflict()
    {
        BookingService svc;
        // Try to book same seat again
        auto [id, err] = svc.bookTicket(m_routeId, m_passengerId, 1);
        QVERIFY(id < 0);
        QVERIFY(err.contains(QStringLiteral("occupied")));
    }

    void testInvalidSeat()
    {
        BookingService svc;
        auto [id, err] = svc.bookTicket(m_routeId, m_passengerId, 99);
        QVERIFY(id < 0);
        QVERIFY(err.contains(QStringLiteral("Invalid")));
    }

    void testCancelTicket()
    {
        BookingService svc;
        // Book seat 2
        auto [id, bookErr] = svc.bookTicket(m_routeId, m_passengerId, 2);
        QVERIFY2(id > 0, qPrintable(bookErr));

        // Cancel it
        auto [ok, cancelErr] = svc.cancelTicket(id);
        QVERIFY2(ok, qPrintable(cancelErr));

        // Seat 2 should be available again
        auto occupied = svc.getOccupiedSeats(m_routeId);
        QVERIFY(!occupied.contains(2));
    }

    void testGetOccupiedSeats()
    {
        BookingService svc;
        auto occupied = svc.getOccupiedSeats(m_routeId);
        QVERIFY(occupied.contains(1)); // Booked in testBookTicket
    }
};

QTEST_MAIN(TestBookingService)
#include "tst_BookingService.moc"
