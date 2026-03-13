/**
 * @file BookingWizard.cpp
 * @brief Multi-step booking wizard: Route → Seat → Passenger → Confirm.
 */

#include "BookingWizard.h"
#include "SeatMapWidget.h"
#include "../services/RouteService.h"
#include "../services/BookingService.h"
#include "../services/PassengerService.h"
#include "../utils/PdfExporter.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QStackedWidget>
#include <QLabel>
#include <QPushButton>
#include <QTableWidget>
#include <QHeaderView>
#include <QLineEdit>
#include <QMessageBox>
#include <QFileDialog>
#include <QFrame>
#include <QScrollArea>

BookingWizard::BookingWizard(QWidget* parent)
    : QWidget(parent)
{
    auto* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(24, 24, 24, 24);
    mainLayout->setSpacing(16);

    // Title
    auto* title = new QLabel(QStringLiteral("🎫 Book a Ticket"), this);
    title->setObjectName(QStringLiteral("pageTitle"));
    QFont tf(QStringLiteral("Segoe UI"), 22, QFont::Bold);
    title->setFont(tf);
    mainLayout->addWidget(title);

    // Step indicator
    m_stepLabel = new QLabel(this);
    m_stepLabel->setObjectName(QStringLiteral("stepIndicator"));
    QFont sf(QStringLiteral("Segoe UI"), 10);
    m_stepLabel->setFont(sf);
    mainLayout->addWidget(m_stepLabel);

    // Stacked widget
    m_stack = new QStackedWidget(this);
    mainLayout->addWidget(m_stack, 1);

    setupRoutePage();
    setupSeatPage();
    setupInfoPage();
    setupConfirmPage();

    // Navigation buttons
    auto* navLayout = new QHBoxLayout;
    m_backBtn = new QPushButton(QStringLiteral("← Back"), this);
    m_backBtn->setObjectName(QStringLiteral("secondaryButton"));
    m_backBtn->setMinimumHeight(40);
    m_nextBtn = new QPushButton(QStringLiteral("Next →"), this);
    m_nextBtn->setObjectName(QStringLiteral("primaryButton"));
    m_nextBtn->setMinimumHeight(40);
    navLayout->addWidget(m_backBtn);
    navLayout->addStretch();
    navLayout->addWidget(m_nextBtn);
    mainLayout->addLayout(navLayout);

    connect(m_backBtn, &QPushButton::clicked, this, &BookingWizard::goBack);
    connect(m_nextBtn, &QPushButton::clicked, this, &BookingWizard::goNext);

    m_stack->setCurrentIndex(0);
    updateStepIndicator();
    loadRoutes();
}

void BookingWizard::setupRoutePage()
{
    m_routePage = new QWidget;
    auto* layout = new QVBoxLayout(m_routePage);
    layout->setContentsMargins(0, 0, 0, 0);

    auto* label = new QLabel(QStringLiteral("Select a route:"));
    QFont f(QStringLiteral("Segoe UI"), 12, QFont::Bold);
    label->setFont(f);
    layout->addWidget(label);

    m_routeTable = new QTableWidget;
    m_routeTable->setObjectName(QStringLiteral("dataTable"));
    m_routeTable->setColumnCount(5);
    m_routeTable->setHorizontalHeaderLabels({
        QStringLiteral("Code"), QStringLiteral("From → To"),
        QStringLiteral("Departure"), QStringLiteral("Arrival"),
        QStringLiteral("Price (₺)")
    });
    m_routeTable->horizontalHeader()->setStretchLastSection(true);
    m_routeTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_routeTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_routeTable->setSelectionMode(QAbstractItemView::SingleSelection);
    m_routeTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_routeTable->verticalHeader()->setVisible(false);
    layout->addWidget(m_routeTable);

    connect(m_routeTable, &QTableWidget::cellClicked, this, &BookingWizard::onRouteSelected);

    m_stack->addWidget(m_routePage);
}

void BookingWizard::setupSeatPage()
{
    m_seatPage = new QWidget;
    auto* layout = new QVBoxLayout(m_seatPage);
    layout->setContentsMargins(0, 0, 0, 0);

    auto* label = new QLabel(QStringLiteral("Select your seat:"));
    QFont f(QStringLiteral("Segoe UI"), 12, QFont::Bold);
    label->setFont(f);
    layout->addWidget(label);

    auto* scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    m_seatMap = new SeatMapWidget;
    scroll->setWidget(m_seatMap);
    layout->addWidget(scroll, 1);

    m_seatInfo = new QLabel(QStringLiteral("Click a seat to select it."));
    m_seatInfo->setObjectName(QStringLiteral("infoLabel"));
    layout->addWidget(m_seatInfo);

    connect(m_seatMap, &SeatMapWidget::seatSelected, this, &BookingWizard::onSeatSelected);

    m_stack->addWidget(m_seatPage);
}

void BookingWizard::setupInfoPage()
{
    m_infoPage = new QWidget;
    auto* layout = new QVBoxLayout(m_infoPage);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(12);

    auto* label = new QLabel(QStringLiteral("Passenger Information:"));
    QFont f(QStringLiteral("Segoe UI"), 12, QFont::Bold);
    label->setFont(f);
    layout->addWidget(label);

    auto createField = [&](const QString& placeholder) -> QLineEdit* {
        auto* edit = new QLineEdit;
        edit->setPlaceholderText(placeholder);
        edit->setMinimumHeight(36);
        layout->addWidget(edit);
        return edit;
    };

    m_firstNameEdit = createField(QStringLiteral("First Name *"));
    m_lastNameEdit  = createField(QStringLiteral("Last Name *"));
    m_tcEdit        = createField(QStringLiteral("TC Kimlik No (11 digits) *"));
    m_emailEdit     = createField(QStringLiteral("Email"));
    m_phoneEdit     = createField(QStringLiteral("Phone (05XX XXX XX XX)"));

    layout->addStretch();
    m_stack->addWidget(m_infoPage);
}

void BookingWizard::setupConfirmPage()
{
    m_confirmPage = new QWidget;
    auto* layout = new QVBoxLayout(m_confirmPage);
    layout->setContentsMargins(0, 0, 0, 0);

    auto* label = new QLabel(QStringLiteral("Confirm Booking:"));
    QFont f(QStringLiteral("Segoe UI"), 12, QFont::Bold);
    label->setFont(f);
    layout->addWidget(label);

    m_confirmDetails = new QLabel;
    m_confirmDetails->setObjectName(QStringLiteral("confirmDetails"));
    m_confirmDetails->setWordWrap(true);
    QFont df(QStringLiteral("Segoe UI"), 11);
    m_confirmDetails->setFont(df);
    layout->addWidget(m_confirmDetails);

    layout->addStretch();
    m_stack->addWidget(m_confirmPage);
}

void BookingWizard::loadRoutes()
{
    RouteService svc;
    m_routes = svc.getAllRoutes();

    // Filter to bookable routes
    QVector<Route> bookable;
    for (const auto& r : m_routes) {
        if (r.status == RouteStatus::OnSale || r.status == RouteStatus::Planned) {
            bookable.append(r);
        }
    }
    m_routes = bookable;

    m_routeTable->setRowCount(m_routes.size());
    for (int i = 0; i < m_routes.size(); ++i) {
        const Route& r = m_routes[i];
        m_routeTable->setItem(i, 0, new QTableWidgetItem(r.routeCode));
        m_routeTable->setItem(i, 1, new QTableWidgetItem(
            QStringLiteral("%1 → %2").arg(r.departureCity, r.arrivalCity)));
        m_routeTable->setItem(i, 2, new QTableWidgetItem(
            r.departureTime.toString(QStringLiteral("dd.MM.yyyy HH:mm"))));
        m_routeTable->setItem(i, 3, new QTableWidgetItem(
            r.arrivalTime.toString(QStringLiteral("dd.MM.yyyy HH:mm"))));
        m_routeTable->setItem(i, 4, new QTableWidgetItem(
            QString::number(r.price, 'f', 2)));
    }
}

void BookingWizard::onRouteSelected(int row, int /*col*/)
{
    m_selectedRouteIdx = row;
}

void BookingWizard::onSeatSelected(int seat)
{
    m_selectedSeat = seat;
    if (seat > 0) {
        m_seatInfo->setText(QStringLiteral("✅ Seat %1 selected").arg(seat));
    } else {
        m_seatInfo->setText(QStringLiteral("Click a seat to select it."));
    }
}

void BookingWizard::updateStepIndicator()
{
    const int step = m_stack->currentIndex() + 1;
    const QStringList steps = {
        QStringLiteral("Select Route"), QStringLiteral("Select Seat"),
        QStringLiteral("Passenger Info"), QStringLiteral("Confirmation")
    };

    QString text;
    for (int i = 0; i < steps.size(); ++i) {
        if (i > 0) text += QStringLiteral("  ➜  ");
        if (i + 1 == step) {
            text += QStringLiteral("<b>%1. %2</b>").arg(i + 1).arg(steps[i]);
        } else {
            text += QStringLiteral("%1. %2").arg(i + 1).arg(steps[i]);
        }
    }
    m_stepLabel->setText(text);

    m_backBtn->setVisible(step > 1);
    m_nextBtn->setText(step == 4 ? QStringLiteral("✅ Confirm & Book") : QStringLiteral("Next →"));
}

void BookingWizard::updateConfirmationDetails()
{
    if (m_selectedRouteIdx < 0 || m_selectedRouteIdx >= m_routes.size()) return;
    const Route& r = m_routes[m_selectedRouteIdx];

    QString details = QStringLiteral(
        "<h3>Booking Summary</h3>"
        "<table cellpadding='4'>"
        "<tr><td><b>Route:</b></td><td>%1 → %2</td></tr>"
        "<tr><td><b>Departure:</b></td><td>%3</td></tr>"
        "<tr><td><b>Arrival:</b></td><td>%4</td></tr>"
        "<tr><td><b>Seat:</b></td><td>%5</td></tr>"
        "<tr><td><b>Passenger:</b></td><td>%6 %7</td></tr>"
        "<tr><td><b>TC Kimlik:</b></td><td>%8</td></tr>"
        "<tr><td><b>Price:</b></td><td><b>%9 ₺</b></td></tr>"
        "</table>"
    ).arg(r.departureCity, r.arrivalCity,
          r.departureTime.toString(QStringLiteral("dd.MM.yyyy HH:mm")),
          r.arrivalTime.toString(QStringLiteral("dd.MM.yyyy HH:mm")),
          QString::number(m_selectedSeat),
          m_firstNameEdit->text(), m_lastNameEdit->text(),
          m_tcEdit->text(),
          QString::number(r.price, 'f', 2));

    m_confirmDetails->setText(details);
}

void BookingWizard::goNext()
{
    int page = m_stack->currentIndex();

    // Validation per page
    if (page == 0) {
        if (m_selectedRouteIdx < 0) {
            QMessageBox::warning(this, QStringLiteral("Warning"),
                                 QStringLiteral("Please select a route first."));
            return;
        }
        // Load seat map for selected route
        BookingService svc;
        auto occupied = svc.getOccupiedSeats(m_routes[m_selectedRouteIdx].id);
        m_seatMap->setCapacity(40);
        m_seatMap->setOccupiedSeats(occupied);
        m_seatMap->clearSelection();
        m_selectedSeat = -1;
        m_seatInfo->setText(QStringLiteral("Click a seat to select it."));
    }
    else if (page == 1) {
        if (m_selectedSeat < 1) {
            QMessageBox::warning(this, QStringLiteral("Warning"),
                                 QStringLiteral("Please select a seat."));
            return;
        }
    }
    else if (page == 2) {
        if (m_firstNameEdit->text().trimmed().isEmpty() ||
            m_lastNameEdit->text().trimmed().isEmpty() ||
            m_tcEdit->text().trimmed().isEmpty()) {
            QMessageBox::warning(this, QStringLiteral("Warning"),
                                 QStringLiteral("Please fill in all required fields (*)."));
            return;
        }
        updateConfirmationDetails();
    }
    else if (page == 3) {
        onConfirmBooking();
        return;
    }

    m_stack->setCurrentIndex(page + 1);
    updateStepIndicator();
}

void BookingWizard::goBack()
{
    int page = m_stack->currentIndex();
    if (page > 0) {
        m_stack->setCurrentIndex(page - 1);
        updateStepIndicator();
    }
}

void BookingWizard::onConfirmBooking()
{
    if (m_selectedRouteIdx < 0 || m_selectedSeat < 1) return;
    const Route& route = m_routes[m_selectedRouteIdx];

    // Create or find passenger
    PassengerService pSvc;
    Passenger passenger;
    passenger.firstName = m_firstNameEdit->text().trimmed();
    passenger.lastName  = m_lastNameEdit->text().trimmed();
    passenger.idNumber  = m_tcEdit->text().trimmed();
    passenger.email     = m_emailEdit->text().trimmed();
    passenger.phone     = m_phoneEdit->text().trimmed();

    // Try to find existing passenger by TC
    auto existing = pSvc.getByIdNumber(passenger.idNumber);
    int64_t passengerId;
    if (existing.has_value()) {
        passengerId = existing->id;
    } else {
        auto [pid, pErr] = pSvc.createPassenger(passenger);
        if (pid < 0) {
            QMessageBox::critical(this, QStringLiteral("Error"), pErr);
            return;
        }
        passengerId = pid;
    }

    // Book the ticket
    BookingService bSvc;
    auto [ticketId, bErr] = bSvc.bookTicket(route.id, passengerId, m_selectedSeat);
    if (ticketId < 0) {
        QMessageBox::critical(this, QStringLiteral("Error"), bErr);
        return;
    }

    // Get the created ticket for PDF
    std::optional<Ticket> ticketOpt = std::nullopt;
    const auto allTickets = bSvc.getAllTickets();
    for (const auto& t : allTickets) {
        if (t.id == ticketId) {
            ticketOpt = t;
            break;
        }
    }

    QMessageBox::information(this, QStringLiteral("Success"),
        QStringLiteral("🎉 Ticket booked successfully!\n\nPNR: %1\nSeat: %2\nPrice: %3 ₺")
            .arg(ticketOpt.has_value() ? ticketOpt->pnr : QStringLiteral("N/A"))
            .arg(m_selectedSeat)
            .arg(route.price, 0, 'f', 2));

    // Offer PDF export
    if (ticketOpt.has_value()) {
        auto answer = QMessageBox::question(this, QStringLiteral("Export PDF"),
            QStringLiteral("Would you like to export this ticket as PDF?"));
        if (answer == QMessageBox::Yes) {
            QString filePath = QFileDialog::getSaveFileName(
                this, QStringLiteral("Save Ticket PDF"),
                QStringLiteral("ticket_%1.pdf").arg(ticketOpt->pnr),
                QStringLiteral("PDF Files (*.pdf)"));
            if (!filePath.isEmpty()) {
                passenger.id = passengerId;
                PdfExporter::exportTicket(ticketOpt.value(), route, passenger, filePath);
            }
        }
    }

    // Reset wizard
    m_stack->setCurrentIndex(0);
    m_selectedRouteIdx = -1;
    m_selectedSeat = -1;
    m_firstNameEdit->clear();
    m_lastNameEdit->clear();
    m_tcEdit->clear();
    m_emailEdit->clear();
    m_phoneEdit->clear();
    loadRoutes();
    updateStepIndicator();

    emit bookingCompleted();
}
