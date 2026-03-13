/**
 * @file tst_RouteRepository.cpp
 * @brief Unit tests for RouteRepository CRUD operations.
 *
 * Uses the application's DatabaseManager (which auto-creates schema).
 */

#include <QtTest>
#include <QCoreApplication>
#include <optional>
#include "database/DatabaseManager.h"
#include "database/RouteRepository.h"

class TestRouteRepository : public QObject {
    Q_OBJECT

private slots:
    void initTestCase()
    {
        // DatabaseManager singleton auto-initializes schema
        QVERIFY(DatabaseManager::instance().isOpen());
    }

    void testCreateRoute()
    {
        RouteRepository repo;

        Route r;
        r.routeCode     = QStringLiteral("TST-001");
        r.departureCity  = QStringLiteral("Istanbul");
        r.arrivalCity    = QStringLiteral("Ankara");
        r.departureTime  = QDateTime::currentDateTime();
        r.arrivalTime    = QDateTime::currentDateTime().addSecs(3600 * 5);
        r.price          = 250.0;
        r.status         = RouteStatus::OnSale;

        int64_t id = repo.create(r);
        QVERIFY(id > 0);
    }

    void testGetById()
    {
        RouteRepository repo;
        auto all = repo.getAll();
        QVERIFY(!all.isEmpty());

        auto opt = repo.getById(all.first().id);
        QVERIFY(opt.has_value());
        QCOMPARE(opt->routeCode, all.first().routeCode);
    }

    void testUpdateRoute()
    {
        RouteRepository repo;
        auto all = repo.getAll();
        QVERIFY(!all.isEmpty());

        Route r = all.first();
        r.price = 300.0;
        QVERIFY(repo.update(r));

        auto updated = repo.getById(r.id);
        QVERIFY(updated.has_value());
        QCOMPARE(updated->price, 300.0);
    }

    void testSearchByCity()
    {
        RouteRepository repo;
        auto results = repo.search(QStringLiteral("Istanbul"));
        QVERIFY(!results.isEmpty());

        for (const auto& r : results) {
            QVERIFY(r.departureCity.contains(QStringLiteral("Istanbul"), Qt::CaseInsensitive) ||
                    r.arrivalCity.contains(QStringLiteral("Istanbul"), Qt::CaseInsensitive));
        }
    }

    void testDeleteRoute()
    {
        RouteRepository repo;
        auto all = repo.getAll();
        qsizetype sizeBefore = all.size();
        QVERIFY(sizeBefore > 0);

        QVERIFY(repo.remove(all.first().id));

        auto afterAll = repo.getAll();
        QCOMPARE(afterAll.size(), sizeBefore - 1);
    }
};

QTEST_MAIN(TestRouteRepository)
#include "tst_RouteRepository.moc"
