/**
 * @file DashboardPage.h
 * @brief Dashboard page with statistics cards.
 */

#ifndef DASHBOARDPAGE_H
#define DASHBOARDPAGE_H

#include <QWidget>

class QLabel;

class DashboardPage : public QWidget {
    Q_OBJECT

public:
    explicit DashboardPage(QWidget* parent = nullptr);
    void refresh();

private:
    QLabel* m_routeCount    = nullptr;
    QLabel* m_ticketCount   = nullptr;
    QLabel* m_passengerCount= nullptr;
    QLabel* m_revenueLabel  = nullptr;

    QWidget* createStatCard(const QString& title, const QString& icon, QLabel*& valueLabel);
};

#endif // DASHBOARDPAGE_H
