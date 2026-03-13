/**
 * @file tst_Validators.cpp
 * @brief Unit tests for the Validators utility class.
 */

#include <QtTest>
#include "utils/Validators.h"

class TestValidators : public QObject {
    Q_OBJECT

private slots:
    void testValidTcKimlik()
    {
        // Known valid TC number (example from public algorithm docs)
        QVERIFY(Validators::isValidTcKimlik(QStringLiteral("10000000146")));
    }

    void testInvalidTcKimlik_TooShort()
    {
        QVERIFY(!Validators::isValidTcKimlik(QStringLiteral("1234567890")));
    }

    void testInvalidTcKimlik_StartsWithZero()
    {
        QVERIFY(!Validators::isValidTcKimlik(QStringLiteral("01234567890")));
    }

    void testInvalidTcKimlik_ContainsLetters()
    {
        QVERIFY(!Validators::isValidTcKimlik(QStringLiteral("1234567890A")));
    }

    void testInvalidTcKimlik_WrongChecksum()
    {
        QVERIFY(!Validators::isValidTcKimlik(QStringLiteral("10000000147")));
    }

    void testValidEmail()
    {
        QVERIFY(Validators::isValidEmail(QStringLiteral("user@example.com")));
        QVERIFY(Validators::isValidEmail(QStringLiteral("test.name+tag@domain.co")));
    }

    void testInvalidEmail()
    {
        QVERIFY(!Validators::isValidEmail(QStringLiteral("not-an-email")));
        QVERIFY(!Validators::isValidEmail(QStringLiteral("@nodomain")));
        QVERIFY(!Validators::isValidEmail(QStringLiteral("user@.com")));
    }

    void testEmptyEmailIsValid()
    {
        // Email is optional, empty string should pass
        QVERIFY(Validators::isValidEmail(QStringLiteral("")));
    }

    void testIsNonEmpty()
    {
        QVERIFY(Validators::isNonEmpty(QStringLiteral("hello")));
        QVERIFY(!Validators::isNonEmpty(QStringLiteral("")));
        QVERIFY(!Validators::isNonEmpty(QStringLiteral("   ")));
    }

    void testValidPrice()
    {
        QVERIFY(Validators::isValidPrice(100.0));
        QVERIFY(Validators::isValidPrice(0.01));
        QVERIFY(!Validators::isValidPrice(0.0));
        QVERIFY(!Validators::isValidPrice(-5.0));
    }
};

QTEST_MAIN(TestValidators)
#include "tst_Validators.moc"
