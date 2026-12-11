#pragma once

#include "domain/Entities.h"

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QString>
#include <functional>

class SqliteStore
{
public:
    bool open(const QString &path, QString &error);

    static QString hashPassword(const QString &password);

    bool authenticate(const QString &login, const QString &password, User &user, QString &error);
    QVector<User> staff() const;
    bool createCutter(const QString &fullName, const QString &login, const QString &password, QString &error);
    bool updateCutter(int id, const QString &fullName, const QString &login, const QString &password, QString &error);
    bool setCutterActive(int id, bool active, QString &error);

    QVector<Material> materials() const;
    Material materialById(int id) const;
    bool upsertMaterial(Material &material, QString &error);

    QVector<Supply> supplies() const;
    bool addSupply(Supply &supply, QString &error);

    QVector<Order> orders(const OrderFilter &filter) const;
    Order orderById(int id) const;
    QVector<OrderMaterial> orderLines(int orderId) const;
    bool saveOrder(Order &order, QString &error);
    bool deleteOrder(int id, QString &error);
    bool updateOrderStatusAndCosts(const Order &order, QString &error);

    bool writeOff(int orderId, QString &error);
    bool restoreWrittenOff(int orderId, QString &error);

    QVector<ReportRow> materialConsumptionReport() const;
    QVector<ReportRow> profitReport() const;

    bool exportJson(const QString &path, QString &error) const;
    bool importJson(const QString &path, QString &error);

    bool transaction(const std::function<bool(QString &)> &fn, QString &error);

private:
    bool createSchema(QString &error);
    bool seedIfEmpty(QString &error);
    bool exec(const QString &sql, QString &error);
    Order hydrateOrder(const QSqlQuery &query) const;
    void attachLines(Order &order) const;

    QSqlDatabase m_db;
};
