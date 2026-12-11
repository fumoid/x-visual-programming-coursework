#pragma once

#include "domain/Entities.h"

#include <QAbstractListModel>
#include <QAbstractTableModel>
#include <QStringList>

class OrderListModel : public QAbstractListModel
{
    Q_OBJECT
public:
    enum Roles {
        IdRole = Qt::UserRole + 1,
        ClientRole,
        ProductRole,
        ProductTitleRole,
        DeadlineRole,
        StatusRole,
        StatusTitleRole,
        TotalRole,
        CutterRole
    };

    explicit OrderListModel(QObject *parent = nullptr);
    int rowCount(const QModelIndex &parent = {}) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;
    void setOrders(const QVector<Order> &orders);

private:
    QVector<Order> m_orders;
};

class MaterialListModel : public QAbstractListModel
{
    Q_OBJECT
public:
    enum Roles {
        IdRole = Qt::UserRole + 1,
        NameRole,
        TypeRole,
        TypeTitleRole,
        UnitRole,
        StockRole,
        PriceRole
    };

    explicit MaterialListModel(QObject *parent = nullptr);
    int rowCount(const QModelIndex &parent = {}) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;
    void setMaterials(const QVector<Material> &materials);
    Material at(int row) const;

private:
    QVector<Material> m_materials;
};

class UserListModel : public QAbstractListModel
{
    Q_OBJECT
public:
    enum Roles {
        IdRole = Qt::UserRole + 1,
        LoginRole,
        NameRole,
        RoleRole,
        RoleTitleRole,
        ActiveRole
    };

    explicit UserListModel(QObject *parent = nullptr);
    int rowCount(const QModelIndex &parent = {}) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;
    void setUsers(const QVector<User> &users);

private:
    QVector<User> m_users;
};

class SupplyListModel : public QAbstractListModel
{
    Q_OBJECT
public:
    enum Roles {
        IdRole = Qt::UserRole + 1,
        MaterialNameRole,
        QuantityRole,
        PriceRole,
        DateRole,
        NoteRole
    };

    explicit SupplyListModel(QObject *parent = nullptr);
    int rowCount(const QModelIndex &parent = {}) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;
    void setSupplies(const QVector<Supply> &supplies);

private:
    QVector<Supply> m_supplies;
};

class OrderLineListModel : public QAbstractListModel
{
    Q_OBJECT
public:
    enum Roles {
        MaterialIdRole = Qt::UserRole + 1,
        MaterialNameRole,
        UnitRole,
        NeedRole,
        WrittenRole,
        PriceRole
    };

    explicit OrderLineListModel(QObject *parent = nullptr);
    int rowCount(const QModelIndex &parent = {}) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;
    void setLines(const QVector<OrderMaterial> &lines);
    QVector<OrderMaterial> lines() const { return m_lines; }

private:
    QVector<OrderMaterial> m_lines;
};

class ReportTableModel : public QAbstractTableModel
{
    Q_OBJECT
    Q_PROPERTY(QStringList headers READ headers NOTIFY headersChanged)
    Q_PROPERTY(int columns READ columns NOTIFY headersChanged)
public:
    explicit ReportTableModel(QObject *parent = nullptr);
    int rowCount(const QModelIndex &parent = {}) const override;
    int columnCount(const QModelIndex &parent = {}) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role) const override;
    QHash<int, QByteArray> roleNames() const override;
    QStringList headers() const { return m_headers; }
    int columns() const { return m_headers.size(); }
    Q_INVOKABLE QString cell(int row, int column) const;
    void setReport(const QStringList &headers, const QVector<ReportRow> &rows);

signals:
    void headersChanged();

private:
    QStringList m_headers;
    QVector<ReportRow> m_rows;
};
