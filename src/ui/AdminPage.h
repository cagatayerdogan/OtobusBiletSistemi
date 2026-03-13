/**
 * @file AdminPage.h
 * @brief Admin panel for bus fleet and booking management.
 */

#ifndef ADMINPAGE_H
#define ADMINPAGE_H

#include <QWidget>
#include "../core/Models.h"

class QTableWidget;
class QTabWidget;

class AdminPage : public QWidget {
    Q_OBJECT

public:
    explicit AdminPage(QWidget* parent = nullptr);

public slots:
    void refresh();

private slots:
    void onAddBus();
    void onEditBus();
    void onDeleteBus();
    void onCancelTicket();

private:
    QTabWidget*   m_tabs         = nullptr;
    QTableWidget* m_busTable     = nullptr;
    QTableWidget* m_ticketTable  = nullptr;

    QVector<Bus>    m_buses;
    QVector<Ticket> m_tickets;

    void refreshBuses();
    void refreshTickets();
    bool showBusDialog(Bus& bus, const QString& title);
};

#endif // ADMINPAGE_H
