/**
 * @file PdfExporter.h
 * @brief Ticket PDF export using QPrinter/QPainter.
 */

#ifndef PDFEXPORTER_H
#define PDFEXPORTER_H

#include "../core/Models.h"
#include <QString>

/**
 * @class PdfExporter
 * @brief Exports a ticket as a formatted PDF document.
 */
class PdfExporter {
public:
    /**
     * @brief Export a ticket to PDF.
     * @param ticket The ticket data.
     * @param route  The associated route data.
     * @param passenger The passenger data.
     * @param filePath Output PDF file path.
     * @return true if export succeeded.
     */
    static bool exportTicket(const Ticket& ticket,
                             const Route& route,
                             const Passenger& passenger,
                             const QString& filePath);
};

#endif // PDFEXPORTER_H
