/**
 * @file SeatMapWidget.h
 * @brief Custom widget for interactive bus seat layout visualization.
 */

#ifndef SEATMAPWIDGET_H
#define SEATMAPWIDGET_H

#include <QWidget>
#include <QSet>

/**
 * @class SeatMapWidget
 * @brief Renders a 2+2 bus seat grid with interactive selection.
 *
 * Seat states:
 *  - Available (green)
 *  - Occupied (red, non-clickable)
 *  - Selected (blue, user's choice)
 */
class SeatMapWidget : public QWidget {
    Q_OBJECT

public:
    explicit SeatMapWidget(QWidget* parent = nullptr);

    void setCapacity(int capacity);
    void setOccupiedSeats(const QSet<int>& seats);
    void clearSelection();
    int  selectedSeat() const { return m_selectedSeat; }

signals:
    void seatSelected(int seatNumber);

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;

private:
    int        m_capacity     = 40;
    int        m_selectedSeat = -1;
    QSet<int>  m_occupied;

    static constexpr int kCols = 4;       // 2+2 layout
    static constexpr int kAisle = 1;      // Aisle gap between cols 1-2
    static constexpr int kSeatW = 48;
    static constexpr int kSeatH = 42;
    static constexpr int kGap   = 6;
    static constexpr int kPadding = 16;

    QRect seatRect(int seatNumber) const;
    int   seatAtPos(const QPoint& pos) const;
    int   rowCount() const;
};

#endif // SEATMAPWIDGET_H
