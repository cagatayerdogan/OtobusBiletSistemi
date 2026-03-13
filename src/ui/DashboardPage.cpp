/**
 * @file DashboardPage.cpp
 * @brief Dashboard showing statistics cards.
 */

#include "DashboardPage.h"
#include "../services/BookingService.h"

#include <QFont>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QVBoxLayout>

DashboardPage::DashboardPage(QWidget *parent) : QWidget(parent) {
  auto *mainLayout = new QVBoxLayout(this);
  mainLayout->setContentsMargins(24, 24, 24, 24);
  mainLayout->setSpacing(20);

  // Title
  auto *title = new QLabel(QStringLiteral("📊 Kontrol Paneli"), this);
  title->setObjectName(QStringLiteral("pageTitle"));
  QFont titleFont(QStringLiteral("Segoe UI"), 22, QFont::Bold);
  title->setFont(titleFont);
  mainLayout->addWidget(title);

  // Stats cards row
  auto *cardsLayout = new QHBoxLayout;
  cardsLayout->setSpacing(16);

  cardsLayout->addWidget(createStatCard(QStringLiteral("Toplam Sefer"),
                                        QStringLiteral("🚍"), m_routeCount));
  cardsLayout->addWidget(createStatCard(QStringLiteral("Satılan Bilet"),
                                        QStringLiteral("🎫"), m_ticketCount));
  cardsLayout->addWidget(createStatCard(
      QStringLiteral("Yolcular"), QStringLiteral("👥"), m_passengerCount));
  cardsLayout->addWidget(createStatCard(QStringLiteral("Gelir"),
                                        QStringLiteral("💰"), m_revenueLabel));

  mainLayout->addLayout(cardsLayout);

  // Welcome message
  auto *welcomeFrame = new QFrame(this);
  welcomeFrame->setObjectName(QStringLiteral("welcomeCard"));
  welcomeFrame->setFrameShape(QFrame::StyledPanel);
  auto *welcomeLayout = new QVBoxLayout(welcomeFrame);
  welcomeLayout->setContentsMargins(24, 20, 24, 20);

  auto *welcomeTitle = new QLabel(
      QStringLiteral("Otobüs Bilet Sistemine Hoş Geldiniz"), welcomeFrame);
  QFont wf(QStringLiteral("Segoe UI"), 16, QFont::Bold);
  welcomeTitle->setFont(wf);

  auto *welcomeDesc = new QLabel(
      QStringLiteral("Seferleri yönetin, biletleri ayırtın ve yolcuları takip "
                     "edin — hepsi tek bir yerde.\n"
                     "Başlamak için kenar çubuğu menüsünü kullanın."),
      welcomeFrame);
  QFont df(QStringLiteral("Segoe UI"), 11);
  welcomeDesc->setFont(df);
  welcomeDesc->setWordWrap(true);

  welcomeLayout->addWidget(welcomeTitle);
  welcomeLayout->addWidget(welcomeDesc);
  mainLayout->addWidget(welcomeFrame);

  mainLayout->addStretch();

  refresh();
}

QWidget *DashboardPage::createStatCard(const QString &title,
                                       const QString &icon,
                                       QLabel *&valueLabel) {
  auto *card = new QFrame(this);
  card->setObjectName(QStringLiteral("statCard"));
  card->setFrameShape(QFrame::StyledPanel);
  card->setMinimumSize(180, 120);

  auto *layout = new QVBoxLayout(card);
  layout->setContentsMargins(16, 16, 16, 16);
  layout->setSpacing(8);

  auto *iconLabel = new QLabel(icon, card);
  QFont iconFont(QStringLiteral("Segoe UI"), 24);
  iconLabel->setFont(iconFont);

  auto *titleLabel = new QLabel(title, card);
  titleLabel->setObjectName(QStringLiteral("statTitle"));
  QFont tf(QStringLiteral("Segoe UI"), 9);
  titleLabel->setFont(tf);

  valueLabel = new QLabel(QStringLiteral("0"), card);
  valueLabel->setObjectName(QStringLiteral("statValue"));
  QFont vf(QStringLiteral("Segoe UI"), 20, QFont::Bold);
  valueLabel->setFont(vf);

  layout->addWidget(iconLabel);
  layout->addWidget(titleLabel);
  layout->addWidget(valueLabel);
  layout->addStretch();

  return card;
}

void DashboardPage::refresh() {
  BookingService svc;
  DashboardStats stats = svc.getDashboardStats();

  m_routeCount->setText(QString::number(stats.totalRoutes));
  m_ticketCount->setText(QString::number(stats.totalTickets));
  m_passengerCount->setText(QString::number(stats.totalPassengers));
  m_revenueLabel->setText(
      QStringLiteral("%1 ₺").arg(stats.totalRevenue, 0, 'f', 2));
}
