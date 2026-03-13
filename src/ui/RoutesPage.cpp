/**
 * @file RoutesPage.cpp
 * @brief Route management page with table, search, and add/edit/delete dialogs.
 */

#include "RoutesPage.h"
#include "../services/RouteService.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTableWidget>
#include <QHeaderView>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QMessageBox>
#include <QDialog>
#include <QFormLayout>
#include <QDateTimeEdit>
#include <QDoubleSpinBox>
#include <QComboBox>

RoutesPage::RoutesPage(QWidget* parent)
    : QWidget(parent)
{
    auto* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(24, 24, 24, 24);
    mainLayout->setSpacing(16);

    // Title
    auto* title = new QLabel(QStringLiteral("🚍 Sefer Yönetimi"), this);
    title->setObjectName(QStringLiteral("pageTitle"));
    QFont tf(QStringLiteral("Segoe UI"), 22, QFont::Bold);
    title->setFont(tf);
    mainLayout->addWidget(title);

    // Toolbar: search + buttons
    auto* toolbar = new QHBoxLayout;
    toolbar->setSpacing(10);

    m_searchEdit = new QLineEdit(this);
    m_searchEdit->setPlaceholderText(QStringLiteral("🔍 Şehre göre ara..."));
    m_searchEdit->setObjectName(QStringLiteral("searchEdit"));
    m_searchEdit->setMinimumHeight(36);
    toolbar->addWidget(m_searchEdit, 1);

    m_addBtn = new QPushButton(QStringLiteral("➕ Sefer Ekle"), this);
    m_addBtn->setObjectName(QStringLiteral("primaryButton"));
    m_addBtn->setMinimumHeight(36);

    m_editBtn = new QPushButton(QStringLiteral("✏️ Düzenle"), this);
    m_editBtn->setObjectName(QStringLiteral("secondaryButton"));
    m_editBtn->setMinimumHeight(36);

    m_deleteBtn = new QPushButton(QStringLiteral("🗑️ Sil"), this);
    m_deleteBtn->setObjectName(QStringLiteral("dangerButton"));
    m_deleteBtn->setMinimumHeight(36);

    toolbar->addWidget(m_addBtn);
    toolbar->addWidget(m_editBtn);
    toolbar->addWidget(m_deleteBtn);
    mainLayout->addLayout(toolbar);

    // Table
    m_table = new QTableWidget(this);
    m_table->setObjectName(QStringLiteral("dataTable"));
    m_table->setColumnCount(7);
    m_table->setHorizontalHeaderLabels({
        QStringLiteral("Kod"), QStringLiteral("Kalkış"),
        QStringLiteral("Varış"), QStringLiteral("Kalkış Zamanı"),
        QStringLiteral("Varış Zamanı"), QStringLiteral("Fiyat (₺)"),
        QStringLiteral("Durum")
    });
    m_table->horizontalHeader()->setStretchLastSection(true);
    m_table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setAlternatingRowColors(true);
    m_table->verticalHeader()->setVisible(false);
    mainLayout->addWidget(m_table);

    // Connections
    connect(m_addBtn,    &QPushButton::clicked, this, &RoutesPage::onAddRoute);
    connect(m_editBtn,   &QPushButton::clicked, this, &RoutesPage::onEditRoute);
    connect(m_deleteBtn, &QPushButton::clicked, this, &RoutesPage::onDeleteRoute);
    connect(m_searchEdit, &QLineEdit::textChanged, this, &RoutesPage::onSearchTextChanged);

    refresh();
}

void RoutesPage::refresh()
{
    RouteService svc;
    m_routes = svc.getAllRoutes();
    populateTable(m_routes);
}

void RoutesPage::populateTable(const QVector<Route>& routes)
{
    m_table->setRowCount(routes.size());
    for (int i = 0; i < routes.size(); ++i) {
        const Route& r = routes[i];
        m_table->setItem(i, 0, new QTableWidgetItem(r.routeCode));
        m_table->setItem(i, 1, new QTableWidgetItem(r.departureCity));
        m_table->setItem(i, 2, new QTableWidgetItem(r.arrivalCity));
        m_table->setItem(i, 3, new QTableWidgetItem(
            r.departureTime.toString(QStringLiteral("dd.MM.yyyy HH:mm"))));
        m_table->setItem(i, 4, new QTableWidgetItem(
            r.arrivalTime.toString(QStringLiteral("dd.MM.yyyy HH:mm"))));
        m_table->setItem(i, 5, new QTableWidgetItem(
            QString::number(r.price, 'f', 2)));
        m_table->setItem(i, 6, new QTableWidgetItem(routeStatusToString(r.status)));
    }
}

void RoutesPage::onSearchTextChanged(const QString& text)
{
    if (text.trimmed().isEmpty()) {
        populateTable(m_routes);
        return;
    }
    RouteService svc;
    auto results = svc.searchRoutes(text, text);
    populateTable(results);
}

bool RoutesPage::showRouteDialog(Route& route, const QString& dialogTitle)
{
    QDialog dlg(this);
    dlg.setWindowTitle(dialogTitle);
    dlg.setMinimumWidth(400);

    auto* form = new QFormLayout(&dlg);
    form->setSpacing(12);
    form->setContentsMargins(20, 20, 20, 20);

    auto* codeEdit = new QLineEdit(route.routeCode, &dlg);
    auto* depEdit  = new QLineEdit(route.departureCity, &dlg);
    auto* arrEdit  = new QLineEdit(route.arrivalCity, &dlg);

    auto* depTime = new QDateTimeEdit(route.departureTime.isValid()
        ? route.departureTime : QDateTime::currentDateTime(), &dlg);
    depTime->setCalendarPopup(true);
    depTime->setDisplayFormat(QStringLiteral("dd.MM.yyyy HH:mm"));

    auto* arrTime = new QDateTimeEdit(route.arrivalTime.isValid()
        ? route.arrivalTime : QDateTime::currentDateTime().addSecs(3600), &dlg);
    arrTime->setCalendarPopup(true);
    arrTime->setDisplayFormat(QStringLiteral("dd.MM.yyyy HH:mm"));

    auto* priceSpin = new QDoubleSpinBox(&dlg);
    priceSpin->setRange(0.01, 99999.99);
    priceSpin->setDecimals(2);
    priceSpin->setSuffix(QStringLiteral(" ₺"));
    priceSpin->setValue(route.price > 0 ? route.price : 100.0);

    auto* statusCombo = new QComboBox(&dlg);
    statusCombo->addItem(QStringLiteral("Planlandı"),   static_cast<int>(RouteStatus::Planned));
    statusCombo->addItem(QStringLiteral("Satışta"),    static_cast<int>(RouteStatus::OnSale));
    statusCombo->addItem(QStringLiteral("Yolda"), static_cast<int>(RouteStatus::InTransit));
    statusCombo->addItem(QStringLiteral("Tamamlandı"),  static_cast<int>(RouteStatus::Completed));
    statusCombo->addItem(QStringLiteral("İptal Edildi"),  static_cast<int>(RouteStatus::Cancelled));
    statusCombo->setCurrentIndex(static_cast<int>(route.status));

    form->addRow(QStringLiteral("Sefer Kodu:"), codeEdit);
    form->addRow(QStringLiteral("Kalkış Şehri:"), depEdit);
    form->addRow(QStringLiteral("Varış Şehri:"), arrEdit);
    form->addRow(QStringLiteral("Kalkış Zamanı:"), depTime);
    form->addRow(QStringLiteral("Varış Zamanı:"), arrTime);
    form->addRow(QStringLiteral("Fiyat:"), priceSpin);
    form->addRow(QStringLiteral("Durum:"), statusCombo);

    auto* btnLayout = new QHBoxLayout;
    auto* saveBtn   = new QPushButton(QStringLiteral("💾 Kaydet"), &dlg);
    saveBtn->setObjectName(QStringLiteral("primaryButton"));
    auto* cancelBtn = new QPushButton(QStringLiteral("İptal"), &dlg);
    btnLayout->addStretch();
    btnLayout->addWidget(cancelBtn);
    btnLayout->addWidget(saveBtn);
    form->addRow(btnLayout);

    connect(saveBtn,   &QPushButton::clicked, &dlg, &QDialog::accept);
    connect(cancelBtn, &QPushButton::clicked, &dlg, &QDialog::reject);

    if (dlg.exec() != QDialog::Accepted) return false;

    route.routeCode     = codeEdit->text();
    route.departureCity = depEdit->text();
    route.arrivalCity   = arrEdit->text();
    route.departureTime = depTime->dateTime();
    route.arrivalTime   = arrTime->dateTime();
    route.price         = priceSpin->value();
    route.status        = static_cast<RouteStatus>(statusCombo->currentData().toInt());

    return true;
}

void RoutesPage::onAddRoute()
{
    Route route;
    if (!showRouteDialog(route, QStringLiteral("Yeni Sefer Ekle"))) return;

    RouteService svc;
    auto [id, error] = svc.createRoute(route);
    if (id < 0) {
        QMessageBox::warning(this, QStringLiteral("Hata"), error);
        return;
    }
    refresh();
    emit dataChanged();
}

void RoutesPage::onEditRoute()
{
    int row = m_table->currentRow();
    if (row < 0 || row >= m_routes.size()) {
        QMessageBox::information(this, QStringLiteral("Bilgi"),
                                 QStringLiteral("Lütfen düzenlemek için bir sefer seçin."));
        return;
    }

    Route route = m_routes[row];
    if (!showRouteDialog(route, QStringLiteral("Seferi Düzenle"))) return;

    RouteService svc;
    auto [ok, error] = svc.updateRoute(route);
    if (!ok) {
        QMessageBox::warning(this, QStringLiteral("Hata"), error);
        return;
    }
    refresh();
    emit dataChanged();
}

void RoutesPage::onDeleteRoute()
{
    int row = m_table->currentRow();
    if (row < 0 || row >= m_routes.size()) {
        QMessageBox::information(this, QStringLiteral("Bilgi"),
                                 QStringLiteral("Lütfen silinecek bir sefer seçin."));
        return;
    }

    auto answer = QMessageBox::question(
        this, QStringLiteral("Silmeyi Onayla"),
        QStringLiteral("'%1' numaralı seferi silmek istediğinizden emin misiniz?")
            .arg(m_routes[row].routeCode));
    if (answer != QMessageBox::Yes) return;

    RouteService svc;
    svc.deleteRoute(m_routes[row].id);
    refresh();
    emit dataChanged();
}
