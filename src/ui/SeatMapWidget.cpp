/**
 * @file SeatMapWidget.cpp
 * @brief Custom QPainter-rendered 2+2 bus seat grid.
 */

#include "SeatMapWidget.h"

#include <QPainter>
#include <QMouseEvent>
#include <QPainterPath>

SeatMapWidget::SeatMapWidget(QWidget* parent)
    : QWidget(parent)
{
    setMouseTracking(true);
    setCursor(Qt::PointingHandCursor);
}

void SeatMapWidget::setCapacity(int capacity)
{
    m_capacity = qMax(1, capacity);
    m_selectedSeat = -1;
    update();
}

void SeatMapWidget::setOccupiedSeats(const QSet<int>& seats)
{
    m_occupied = seats;
    if (m_occupied.contains(m_selectedSeat)) {
        m_selectedSeat = -1;
    }
    update();
}

void SeatMapWidget::clearSelection()
{
    m_selectedSeat = -1;
    update();
}

int SeatMapWidget::rowCount() const
{
    return (m_capacity + kCols - 1) / kCols;
}

QSize SeatMapWidget::sizeHint() const
{
    const int rows = rowCount();
    const int w = kPadding * 2 + kCols * kSeatW + (kCols - 1 + kAisle) * kGap;
    const int h = kPadding * 2 + rows * kSeatH + (rows - 1) * kGap + 30; // +30 for legend
    return {w, h};
}

QSize SeatMapWidget::minimumSizeHint() const
{
    return sizeHint();
}

QRect SeatMapWidget::seatRect(int seatNumber) const
{
    if (seatNumber < 1 || seatNumber > m_capacity) return {};

    const int idx = seatNumber - 1;
    int col = idx % kCols;
    int row = idx / kCols;

    int x = kPadding + col * (kSeatW + kGap);
    // Add aisle gap after column 1 (between seats 2 and 3)
    if (col >= 2) {
        x += kGap * 2; // Extra aisle space
    }

    int y = kPadding + row * (kSeatH + kGap);

    return {x, y, kSeatW, kSeatH};
}

int SeatMapWidget::seatAtPos(const QPoint& pos) const
{
    for (int s = 1; s <= m_capacity; ++s) {
        if (seatRect(s).contains(pos)) {
            return s;
        }
    }
    return -1;
}

void SeatMapWidget::paintEvent(QPaintEvent* /*event*/)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    // Background
    p.fillRect(rect(), palette().window().color());

    // Draw driver area at top
    QFont driverFont(QStringLiteral("Segoe UI"), 8);
    p.setFont(driverFont);
    p.setPen(palette().text().color());

    for (int s = 1; s <= m_capacity; ++s) {
        QRect r = seatRect(s);
        if (r.isNull()) continue;

        QColor fillColor;
        QColor textColor(Qt::white);

        if (m_occupied.contains(s)) {
            fillColor = QColor(0xE5, 0x39, 0x35); // Red — occupied
        } else if (s == m_selectedSeat) {
            fillColor = QColor(0x1E, 0x88, 0xE5); // Blue — selected
        } else {
            fillColor = QColor(0x43, 0xA0, 0x47); // Green — available
        }

        // Draw rounded seat
        QPainterPath path;
        path.addRoundedRect(QRectF(r), 6, 6);
        p.fillPath(path, fillColor);

        // Seat number
        QFont seatFont(QStringLiteral("Segoe UI"), 10, QFont::Bold);
        p.setFont(seatFont);
        p.setPen(textColor);
        p.drawText(r, Qt::AlignCenter, QString::number(s));
    }

    // Legend
    const int legendY = kPadding + rowCount() * (kSeatH + kGap) + 10;
    QFont legendFont(QStringLiteral("Segoe UI"), 8);
    p.setFont(legendFont);

    auto drawLegendItem = [&](int x, const QColor& color, const QString& label) {
        p.setBrush(color);
        p.setPen(Qt::NoPen);
        p.drawRoundedRect(x, legendY, 14, 14, 3, 3);
        p.setPen(palette().text().color());
        p.drawText(x + 18, legendY, 80, 14, Qt::AlignLeft | Qt::AlignVCenter, label);
    };

    drawLegendItem(kPadding,       QColor(0x43, 0xA0, 0x47), QStringLiteral("Müsaıt"));
    drawLegendItem(kPadding + 100, QColor(0xE5, 0x39, 0x35), QStringLiteral("Dolu"));
    drawLegendItem(kPadding + 200, QColor(0x1E, 0x88, 0xE5), QStringLiteral("Seçili"));
}

void SeatMapWidget::mousePressEvent(QMouseEvent* event)
{
    const int s = seatAtPos(event->pos());
    if (s > 0 && !m_occupied.contains(s)) {
        m_selectedSeat = (m_selectedSeat == s) ? -1 : s;
        update();
        emit seatSelected(m_selectedSeat);
    }
}
