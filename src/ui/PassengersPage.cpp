/**
 * @file PassengersPage.cpp
 * @brief Passenger management page implementation.
 */

#include "PassengersPage.h"
#include "../services/PassengerService.h"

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
#include <QComboBox>

PassengersPage::PassengersPage(QWidget* parent)
    : QWidget(parent)
{
    auto* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(24, 24, 24, 24);
    mainLayout->setSpacing(16);

    auto* title = new QLabel(QStringLiteral("👥 Yolcu Yönetimi"), this);
    title->setObjectName(QStringLiteral("pageTitle"));
    QFont tf(QStringLiteral("Segoe UI"), 22, QFont::Bold);
    title->setFont(tf);
    mainLayout->addWidget(title);

    // Toolbar
    auto* toolbar = new QHBoxLayout;
    m_searchEdit = new QLineEdit(this);
    m_searchEdit->setPlaceholderText(QStringLiteral("🔍 İsim veya TC Kimlik ile ara..."));
    m_searchEdit->setMinimumHeight(36);
    toolbar->addWidget(m_searchEdit, 1);

    auto* addBtn = new QPushButton(QStringLiteral("➕ Ekle"), this);
    addBtn->setObjectName(QStringLiteral("primaryButton"));
    addBtn->setMinimumHeight(36);
    auto* editBtn = new QPushButton(QStringLiteral("✏️ Düzenle"), this);
    editBtn->setObjectName(QStringLiteral("secondaryButton"));
    editBtn->setMinimumHeight(36);
    auto* delBtn = new QPushButton(QStringLiteral("🗑️ Sil"), this);
    delBtn->setObjectName(QStringLiteral("dangerButton"));
    delBtn->setMinimumHeight(36);

    toolbar->addWidget(addBtn);
    toolbar->addWidget(editBtn);
    toolbar->addWidget(delBtn);
    mainLayout->addLayout(toolbar);

    m_table = new QTableWidget(this);
    m_table->setObjectName(QStringLiteral("dataTable"));
    m_table->setColumnCount(6);
    m_table->setHorizontalHeaderLabels({
        QStringLiteral("Ad"), QStringLiteral("Soyad"),
        QStringLiteral("TC Kimlik"), QStringLiteral("Email"),
        QStringLiteral("Telefon"), QStringLiteral("Cinsiyet")
    });
    m_table->horizontalHeader()->setStretchLastSection(true);
    m_table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setAlternatingRowColors(true);
    m_table->verticalHeader()->setVisible(false);
    mainLayout->addWidget(m_table);

    connect(addBtn,  &QPushButton::clicked, this, &PassengersPage::onAdd);
    connect(editBtn, &QPushButton::clicked, this, &PassengersPage::onEdit);
    connect(delBtn,  &QPushButton::clicked, this, &PassengersPage::onDelete);
    connect(m_searchEdit, &QLineEdit::textChanged, this, &PassengersPage::onSearchChanged);

    refresh();
}

void PassengersPage::refresh()
{
    PassengerService svc;
    m_passengers = svc.getAllPassengers();
    populateTable(m_passengers);
}

void PassengersPage::populateTable(const QVector<Passenger>& list)
{
    m_table->setRowCount(list.size());
    for (int i = 0; i < list.size(); ++i) {
        const Passenger& p = list[i];
        m_table->setItem(i, 0, new QTableWidgetItem(p.firstName));
        m_table->setItem(i, 1, new QTableWidgetItem(p.lastName));
        m_table->setItem(i, 2, new QTableWidgetItem(p.idNumber));
        m_table->setItem(i, 3, new QTableWidgetItem(p.email));
        m_table->setItem(i, 4, new QTableWidgetItem(p.phone));
        m_table->setItem(i, 5, new QTableWidgetItem(genderToString(p.gender)));
    }
}

void PassengersPage::onSearchChanged(const QString& text)
{
    if (text.trimmed().isEmpty()) {
        populateTable(m_passengers);
        return;
    }
    PassengerService svc;
    populateTable(svc.searchPassengers(text));
}

bool PassengersPage::showPassengerDialog(Passenger& p, const QString& dialogTitle)
{
    QDialog dlg(this);
    dlg.setWindowTitle(dialogTitle);
    dlg.setMinimumWidth(380);

    auto* form = new QFormLayout(&dlg);
    form->setSpacing(12);
    form->setContentsMargins(20, 20, 20, 20);

    auto* fnEdit = new QLineEdit(p.firstName);
    auto* lnEdit = new QLineEdit(p.lastName);
    auto* tcEdit = new QLineEdit(p.idNumber);
    auto* emEdit = new QLineEdit(p.email);
    auto* phEdit = new QLineEdit(p.phone);

    auto* genderCombo = new QComboBox;
    genderCombo->addItem(QStringLiteral("Erkek"),        static_cast<int>(Gender::Male));
    genderCombo->addItem(QStringLiteral("Kadın"),      static_cast<int>(Gender::Female));
    genderCombo->addItem(QStringLiteral("Belirtilmemiş"), static_cast<int>(Gender::Unspecified));
    genderCombo->setCurrentIndex(static_cast<int>(p.gender));

    form->addRow(QStringLiteral("Ad *:"), fnEdit);
    form->addRow(QStringLiteral("Soyad *:"), lnEdit);
    form->addRow(QStringLiteral("TC Kimlik *:"), tcEdit);
    form->addRow(QStringLiteral("Email:"), emEdit);
    form->addRow(QStringLiteral("Telefon:"), phEdit);
    form->addRow(QStringLiteral("Cinsiyet:"), genderCombo);

    auto* btnLayout = new QHBoxLayout;
    auto* saveBtn   = new QPushButton(QStringLiteral("💾 Kaydet"));
    saveBtn->setObjectName(QStringLiteral("primaryButton"));
    auto* cancelBtn = new QPushButton(QStringLiteral("İptal"));
    btnLayout->addStretch();
    btnLayout->addWidget(cancelBtn);
    btnLayout->addWidget(saveBtn);
    form->addRow(btnLayout);

    connect(saveBtn,   &QPushButton::clicked, &dlg, &QDialog::accept);
    connect(cancelBtn, &QPushButton::clicked, &dlg, &QDialog::reject);

    if (dlg.exec() != QDialog::Accepted) return false;

    p.firstName = fnEdit->text();
    p.lastName  = lnEdit->text();
    p.idNumber  = tcEdit->text();
    p.email     = emEdit->text();
    p.phone     = phEdit->text();
    p.gender    = static_cast<Gender>(genderCombo->currentData().toInt());
    return true;
}

void PassengersPage::onAdd()
{
    Passenger p;
    if (!showPassengerDialog(p, QStringLiteral("Yolcu Ekle"))) return;

    PassengerService svc;
    auto [id, err] = svc.createPassenger(p);
    if (id < 0) {
        QMessageBox::warning(this, QStringLiteral("Hata"), err);
        return;
    }
    refresh();
}

void PassengersPage::onEdit()
{
    int row = m_table->currentRow();
    if (row < 0 || row >= m_passengers.size()) {
        QMessageBox::information(this, QStringLiteral("Bilgi"),
                                 QStringLiteral("Önce bir yolcu seçin."));
        return;
    }
    Passenger p = m_passengers[row];
    if (!showPassengerDialog(p, QStringLiteral("Yolcuyu Düzenle"))) return;

    PassengerService svc;
    auto [ok, err] = svc.updatePassenger(p);
    if (!ok) {
        QMessageBox::warning(this, QStringLiteral("Hata"), err);
        return;
    }
    refresh();
}

void PassengersPage::onDelete()
{
    int row = m_table->currentRow();
    if (row < 0 || row >= m_passengers.size()) {
        QMessageBox::information(this, QStringLiteral("Bilgi"),
                                 QStringLiteral("Önce bir yolcu seçin."));
        return;
    }
    auto answer = QMessageBox::question(this, QStringLiteral("Onay"),
        QStringLiteral("'%1 %2' isimli yolcuyu silmek istediğinizden emin misiniz?")
            .arg(m_passengers[row].firstName, m_passengers[row].lastName));
    if (answer != QMessageBox::Yes) return;

    PassengerService svc;
    svc.deletePassenger(m_passengers[row].id);
    refresh();
}
