/**
 * @file Validators.h
 * @brief Input validation utilities.
 */

#ifndef VALIDATORS_H
#define VALIDATORS_H

#include <QString>
#include <QRegularExpression>

/**
 * @class Validators
 * @brief Static validation functions for user input.
 */
class Validators {
public:
    /**
     * @brief Validate Turkish TC Kimlik No (11-digit identity number).
     *
     * Applies the official algorithm:
     * - Must be 11 digits, first digit != 0
     * - d10 = ((d1+d3+d5+d7+d9)*7 - (d2+d4+d6+d8)) mod 10
     * - d11 = (d1+d2+...+d10) mod 10
     */
    static bool isValidTcKimlik(const QString& tc)
    {
        if (tc.length() != 11) return false;
        if (tc.at(0) == QLatin1Char('0')) return false;

        // Check all digits
        for (const QChar& ch : tc) {
            if (!ch.isDigit()) return false;
        }

        int digits[11];
        for (int i = 0; i < 11; ++i) {
            digits[i] = tc.at(i).digitValue();
        }

        // 10th digit check
        int oddSum  = digits[0] + digits[2] + digits[4] + digits[6] + digits[8];
        int evenSum = digits[1] + digits[3] + digits[5] + digits[7];
        int d10 = (oddSum * 7 - evenSum) % 10;
        if (d10 < 0) d10 += 10;
        if (d10 != digits[9]) return false;

        // 11th digit check
        int totalSum = 0;
        for (int i = 0; i < 10; ++i) {
            totalSum += digits[i];
        }
        if ((totalSum % 10) != digits[10]) return false;

        return true;
    }

    /**
     * @brief Validate email format (basic regex check).
     */
    static bool isValidEmail(const QString& email)
    {
        if (email.isEmpty()) return true; // Optional field
        static const QRegularExpression re(
            QStringLiteral(R"(^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,}$)"));
        return re.match(email).hasMatch();
    }

    /**
     * @brief Validate phone number (Turkish format: 05XX XXX XX XX).
     */
    static bool isValidPhone(const QString& phone)
    {
        if (phone.isEmpty()) return true; // Optional field
        static const QRegularExpression re(
            QStringLiteral(R"(^(0|\+90)?\s*5\d{2}\s*\d{3}\s*\d{2}\s*\d{2}$)"));
        return re.match(phone.trimmed()).hasMatch();
    }

    /**
     * @brief Check that a string is non-empty after trimming.
     */
    static bool isNonEmpty(const QString& s)
    {
        return !s.trimmed().isEmpty();
    }

    /**
     * @brief Validate price is positive.
     */
    static bool isValidPrice(double price)
    {
        return price > 0.0;
    }
};

#endif // VALIDATORS_H
