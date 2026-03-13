/**
 * @file RoutesPage.h
 * @brief Route management page with table view and CRUD dialogs.
 */

#ifndef ROUTESPAGE_H
#define ROUTESPAGE_H

#include <QWidget>
#include "../core/Models.h"

class QTableWidget;
class QLineEdit;
class QPushButton;

class RoutesPage : public QWidget {
    Q_OBJECT

public:
    explicit RoutesPage(QWidget* parent = nullptr);

signals:
    void dataChanged();

public slots:
    void refresh();

private slots:
    void onAddRoute();
    void onEditRoute();
    void onDeleteRoute();
    void onSearchTextChanged(const QString& text);

private:
    QTableWidget* m_table    = nullptr;
    QLineEdit*    m_searchEdit = nullptr;
    QPushButton*  m_addBtn   = nullptr;
    QPushButton*  m_editBtn  = nullptr;
    QPushButton*  m_deleteBtn= nullptr;

    QVector<Route> m_routes;
    void populateTable(const QVector<Route>& routes);
    bool showRouteDialog(Route& route, const QString& dialogTitle);
};

#endif // ROUTESPAGE_H
