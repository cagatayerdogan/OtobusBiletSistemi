/**
 * @file PassengersPage.h
 * @brief Passenger management page.
 */

#ifndef PASSENGERSPAGE_H
#define PASSENGERSPAGE_H

#include <QWidget>
#include "../core/Models.h"

class QTableWidget;
class QLineEdit;
class QPushButton;

class PassengersPage : public QWidget {
    Q_OBJECT

public:
    explicit PassengersPage(QWidget* parent = nullptr);

public slots:
    void refresh();

private slots:
    void onAdd();
    void onEdit();
    void onDelete();
    void onSearchChanged(const QString& text);

private:
    QTableWidget* m_table      = nullptr;
    QLineEdit*    m_searchEdit = nullptr;
    QVector<Passenger> m_passengers;

    void populateTable(const QVector<Passenger>& list);
    bool showPassengerDialog(Passenger& p, const QString& title);
};

#endif // PASSENGERSPAGE_H
