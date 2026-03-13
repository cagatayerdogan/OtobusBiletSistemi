/**
 * @file AdminPage.cpp
 * @brief Admin panel with bus management and booking management tabs.
 */

#include "AdminPage.h"
#include "../database/BusRepository.h"
#include "../services/BookingService.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTabWidget>
#include <QTableWidget>
#include <QHeaderView>
#include <QPushButton>
#include <QLabel>
#include <QMessageBox>
#include <QDialog>
#include <QFormLayout>
#include <QLineEdit>
#include <QSpinBox>
#include <QComboBox>

AdminPage::AdminPage(QWidget* parent)
    : QWidget(parent)
{
    auto* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(24, 24, 24, 24);
    mainLayout->setSpacing(16);

    auto* title = new QLabel(QStringLiteral("⚙️ Admin Panel"), this);
    title->setObjectName(QStringLiteral("pageTitle"));
    QFont tf(QStringLiteral("Segoe UI"), 22, QFont::Bold);
    title->setFont(tf);
    mainLayout->addWidget(title);

    m_tabs = new QTabWidget(this);
    m_tabs->setObjectName(QStringLiteral("adminTabs"));

    // ─── Bus Fleet Tab ───
    auto* busWidget = new QWidget;
    auto* busLayout = new QVBoxLayout(busWidget);
    busLayout->setContentsMargins(8, 8, 8, 8);

    auto* busToolbar = new QHBoxLayout;
    auto* addBusBtn  = new QPushButton(QStringLiteral("➕ Add Bus"));
    addBusBtn->setObjectName(QStringLiteral("primaryButton"));
    addBusBtn->setMinimumHeight(34);
    auto* editBusBtn = new QPushButton(QStringLiteral("✏️ Edit"));
    editBusBtn->setObjectName(QStringLiteral("secondaryButton"));
    editBusBtn->setMinimumHeight(34);
    auto* delBusBtn  = new QPushButton(QStringLiteral("🗑️ Delete"));
    delBusBtn->setObjectName(QStringLiteral("dangerButton"));
    delBusBtn->setMinimumHeight(34);
    busToolbar->addStretch();
    busToolbar->addWidget(addBusBtn);
    busToolbar->addWidget(editBusBtn);
    busToolbar->addWidget(delBusBtn);
    busLayout->addLayout(busToolbar);

    m_busTable = new QTableWidget;
    m_busTable->setObjectName(QStringLiteral("dataTable"));
    m_busTable->setColumnCount(5);
    m_busTable->setHorizontalHeaderLabels({
        QStringLiteral("Plate"), QStringLiteral("Brand"),
        QStringLiteral("Model"), QStringLiteral("Capacity"),
        QStringLiteral("Status")
    });
    m_busTable->horizontalHeader()->setStretchLastSection(true);
    m_busTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_busTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_busTable->setSelectionMode(QAbstractItemView::SingleSelection);
    m_busTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_busTable->verticalHeader()->setVisible(false);
    busLayout->addWidget(m_busTable);

    m_tabs->addTab(busWidget, QStringLiteral("🚌 Bus Fleet"));

    connect(addBusBtn,  &QPushButton::clicked, this, &AdminPage::onAddBus);
    connect(editBusBtn, &QPushButton::clicked, this, &AdminPage::onEditBus);
    connect(delBusBtn,  &QPushButton::clicked, this, &AdminPage::onDeleteBus);

    // ─── Bookings Tab ───
    auto* ticketWidget = new QWidget;
    auto* ticketLayout = new QVBoxLayout(ticketWidget);
    ticketLayout->setContentsMargins(8, 8, 8, 8);

    auto* cancelBtn = new QPushButton(QStringLiteral("❌ Cancel Selected Ticket"));
    cancelBtn->setObjectName(QStringLiteral("dangerButton"));
    cancelBtn->setMinimumHeight(34);
    auto* tToolbar = new QHBoxLayout;
    tToolbar->addStretch();
    tToolbar->addWidget(cancelBtn);
    ticketLayout->addLayout(tToolbar);

    m_ticketTable = new QTableWidget;
    m_ticketTable->setObjectName(QStringLiteral("dataTable"));
    m_ticketTable->setColumnCount(7);
    m_ticketTable->setHorizontalHeaderLabels({
        QStringLiteral("PNR"), QStringLiteral("Route ID"),
        QStringLiteral("Passenger ID"), QStringLiteral("Seat"),
        QStringLiteral("Price (₺)"), QStringLiteral("Status"),
        QStringLiteral("Payment")
    });
    m_ticketTable->horizontalHeader()->setStretchLastSection(true);
    m_ticketTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_ticketTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_ticketTable->setSelectionMode(QAbstractItemView::SingleSelection);
    m_ticketTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_ticketTable->verticalHeader()->setVisible(false);
    ticketLayout->addWidget(m_ticketTable);

    m_tabs->addTab(ticketWidget, QStringLiteral("🎫 All Bookings"));

    connect(cancelBtn, &QPushButton::clicked, this, &AdminPage::onCancelTicket);

    mainLayout->addWidget(m_tabs);
    refresh();
}

void AdminPage::refresh()
{
    refreshBuses();
    refreshTickets();
}

void AdminPage::refreshBuses()
{
    BusRepository repo;
    m_buses = repo.getAll();
    m_busTable->setRowCount(m_buses.size());
    for (int i = 0; i < m_buses.size(); ++i) {
        const Bus& b = m_buses[i];
        m_busTable->setItem(i, 0, new QTableWidgetItem(b.plate));
        m_busTable->setItem(i, 1, new QTableWidgetItem(b.brand));
        m_busTable->setItem(i, 2, new QTableWidgetItem(b.model));
        m_busTable->setItem(i, 3, new QTableWidgetItem(QString::number(b.capacity)));
        m_busTable->setItem(i, 4, new QTableWidgetItem(busStatusToString(b.status)));
    }
}

void AdminPage::refreshTickets()
{
    BookingService svc;
    m_tickets = svc.getAllTickets();
    m_ticketTable->setRowCount(m_tickets.size());
    for (int i = 0; i < m_tickets.size(); ++i) {
        const Ticket& t = m_tickets[i];
        m_ticketTable->setItem(i, 0, new QTableWidgetItem(t.pnr));
        m_ticketTable->setItem(i, 1, new QTableWidgetItem(QString::number(t.routeId)));
        m_ticketTable->setItem(i, 2, new QTableWidgetItem(QString::number(t.passengerId)));
        m_ticketTable->setItem(i, 3, new QTableWidgetItem(QString::number(t.seatNumber)));
        m_ticketTable->setItem(i, 4, new QTableWidgetItem(QString::number(t.price, 'f', 2)));
        m_ticketTable->setItem(i, 5, new QTableWidgetItem(ticketStatusToString(t.status)));
        m_ticketTable->setItem(i, 6, new QTableWidgetItem(paymentStatusToString(t.paymentStatus)));
    }
}

bool AdminPage::showBusDialog(Bus& bus, const QString& dialogTitle)
{
    QDialog dlg(this);
    dlg.setWindowTitle(dialogTitle);
    dlg.setMinimumWidth(380);

    auto* form = new QFormLayout(&dlg);
    form->setSpacing(12);
    form->setContentsMargins(20, 20, 20, 20);

    auto* plateEdit = new QLineEdit(bus.plate);
    auto* brandEdit = new QLineEdit(bus.brand);
    auto* modelEdit = new QLineEdit(bus.model);
    auto* capSpin   = new QSpinBox;
    capSpin->setRange(1, 60);
    capSpin->setValue(bus.capacity > 0 ? bus.capacity : 40);

    auto* statusCombo = new QComboBox;
    statusCombo->addItem(QStringLiteral("In Garage"),    static_cast<int>(BusStatus::InGarage));
    statusCombo->addItem(QStringLiteral("On Route"),     static_cast<int>(BusStatus::OnRoute));
    statusCombo->addItem(QStringLiteral("Maintenance"),  static_cast<int>(BusStatus::Maintenance));
    statusCombo->addItem(QStringLiteral("Out of Order"), static_cast<int>(BusStatus::OutOfOrder));
    statusCombo->setCurrentIndex(static_cast<int>(bus.status));

    form->addRow(QStringLiteral("Plate *:"), plateEdit);
    form->addRow(QStringLiteral("Brand *:"), brandEdit);
    form->addRow(QStringLiteral("Model *:"), modelEdit);
    form->addRow(QStringLiteral("Capacity:"), capSpin);
    form->addRow(QStringLiteral("Status:"), statusCombo);

    auto* btnLayout = new QHBoxLayout;
    auto* saveBtn   = new QPushButton(QStringLiteral("💾 Save"));
    saveBtn->setObjectName(QStringLiteral("primaryButton"));
    auto* cancelBtn = new QPushButton(QStringLiteral("Cancel"));
    btnLayout->addStretch();
    btnLayout->addWidget(cancelBtn);
    btnLayout->addWidget(saveBtn);
    form->addRow(btnLayout);

    connect(saveBtn,   &QPushButton::clicked, &dlg, &QDialog::accept);
    connect(cancelBtn, &QPushButton::clicked, &dlg, &QDialog::reject);

    if (dlg.exec() != QDialog::Accepted) return false;

    bus.plate    = plateEdit->text();
    bus.brand    = brandEdit->text();
    bus.model    = modelEdit->text();
    bus.capacity = capSpin->value();
    bus.status   = static_cast<BusStatus>(statusCombo->currentData().toInt());
    return true;
}

void AdminPage::onAddBus()
{
    Bus bus;
    if (!showBusDialog(bus, QStringLiteral("Add Bus"))) return;

    BusRepository repo;
    if (repo.create(bus) < 0) {
        QMessageBox::warning(this, QStringLiteral("Error"),
                             QStringLiteral("Failed to add bus. Plate may already exist."));
        return;
    }
    refreshBuses();
}

void AdminPage::onEditBus()
{
    int row = m_busTable->currentRow();
    if (row < 0 || row >= m_buses.size()) {
        QMessageBox::information(this, QStringLiteral("Info"),
                                 QStringLiteral("Select a bus first."));
        return;
    }
    Bus bus = m_buses[row];
    if (!showBusDialog(bus, QStringLiteral("Edit Bus"))) return;

    BusRepository repo;
    repo.update(bus);
    refreshBuses();
}

void AdminPage::onDeleteBus()
{
    int row = m_busTable->currentRow();
    if (row < 0 || row >= m_buses.size()) {
        QMessageBox::information(this, QStringLiteral("Info"),
                                 QStringLiteral("Select a bus first."));
        return;
    }
    auto answer = QMessageBox::question(this, QStringLiteral("Confirm"),
        QStringLiteral("Delete bus '%1'?").arg(m_buses[row].plate));
    if (answer != QMessageBox::Yes) return;

    BusRepository repo;
    repo.remove(m_buses[row].id);
    refreshBuses();
}

void AdminPage::onCancelTicket()
{
    int row = m_ticketTable->currentRow();
    if (row < 0 || row >= m_tickets.size()) {
        QMessageBox::information(this, QStringLiteral("Info"),
                                 QStringLiteral("Select a ticket first."));
        return;
    }

    auto answer = QMessageBox::question(this, QStringLiteral("Confirm"),
        QStringLiteral("Cancel ticket PNR: %1?").arg(m_tickets[row].pnr));
    if (answer != QMessageBox::Yes) return;

    BookingService svc;
    auto [ok, err] = svc.cancelTicket(m_tickets[row].id);
    if (!ok) {
        QMessageBox::warning(this, QStringLiteral("Error"), err);
        return;
    }
    refreshTickets();
}
