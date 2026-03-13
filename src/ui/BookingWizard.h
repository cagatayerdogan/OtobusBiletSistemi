/**
 * @file BookingWizard.h
 * @brief Multi-step ticket booking wizard.
 */

#ifndef BOOKINGWIZARD_H
#define BOOKINGWIZARD_H

#include <QWidget>
#include "../core/Models.h"

class QStackedWidget;
class QLabel;
class QPushButton;
class QTableWidget;
class QLineEdit;
class SeatMapWidget;

class BookingWizard : public QWidget {
    Q_OBJECT

public:
    explicit BookingWizard(QWidget* parent = nullptr);

signals:
    void bookingCompleted();

private slots:
    void goNext();
    void goBack();
    void onRouteSelected(int row, int col);
    void onSeatSelected(int seat);
    void onConfirmBooking();

private:
    // Pages
    QStackedWidget* m_stack       = nullptr;
    QWidget*        m_routePage   = nullptr;
    QWidget*        m_seatPage    = nullptr;
    QWidget*        m_infoPage    = nullptr;
    QWidget*        m_confirmPage = nullptr;

    // Navigation
    QPushButton* m_nextBtn  = nullptr;
    QPushButton* m_backBtn  = nullptr;
    QLabel*      m_stepLabel= nullptr;

    // Route selection
    QTableWidget* m_routeTable = nullptr;

    // Seat selection
    SeatMapWidget* m_seatMap = nullptr;
    QLabel*        m_seatInfo = nullptr;

    // Passenger info
    QLineEdit* m_firstNameEdit = nullptr;
    QLineEdit* m_lastNameEdit  = nullptr;
    QLineEdit* m_tcEdit        = nullptr;
    QLineEdit* m_emailEdit     = nullptr;
    QLineEdit* m_phoneEdit     = nullptr;

    // Confirmation
    QLabel* m_confirmDetails = nullptr;

    // State
    QVector<Route> m_routes;
    int     m_selectedRouteIdx = -1;
    int     m_selectedSeat     = -1;

    void setupRoutePage();
    void setupSeatPage();
    void setupInfoPage();
    void setupConfirmPage();

    void updateStepIndicator();
    void loadRoutes();
    void updateConfirmationDetails();
};

#endif // BOOKINGWIZARD_H
