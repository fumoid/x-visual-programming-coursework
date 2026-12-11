#include "models/ListModels.h"

OrderListModel::OrderListModel(QObject *parent)
    : QAbstractListModel(parent)
{
}

int OrderListModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : m_orders.size();
}

QVariant OrderListModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= m_orders.size())
        return {};
    const auto &o = m_orders.at(index.row());
    switch (role) {
    case IdRole:
        return o.id;
    case ClientRole:
        return o.clientName;
    case ProductRole:
        return o.productType;
    case ProductTitleRole:
        return Catalog::productTitle(o.productType);
    case DeadlineRole:
        return o.deadline.toString(QStringLiteral("dd.MM.yyyy"));
    case StatusRole:
        return o.status;
    case StatusTitleRole:
        return Catalog::statusTitle(o.status);
    case TotalRole:
        return QString::number(o.totalCost, 'f', 0);
    case CutterRole:
        return o.cutterName;
    default:
        return {};
    }
}

QHash<int, QByteArray> OrderListModel::roleNames() const
{
    return {
        {IdRole, "orderId"},
        {ClientRole, "clientName"},
        {ProductRole, "productType"},
        {ProductTitleRole, "productTitle"},
        {DeadlineRole, "deadline"},
        {StatusRole, "status"},
        {StatusTitleRole, "statusTitle"},
        {TotalRole, "totalCost"},
        {CutterRole, "cutterName"}
    };
}

void OrderListModel::setOrders(const QVector<Order> &orders)
{
    beginResetModel();
    m_orders = orders;
    endResetModel();
}

MaterialListModel::MaterialListModel(QObject *parent)
    : QAbstractListModel(parent)
{
}

int MaterialListModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : m_materials.size();
}

QVariant MaterialListModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= m_materials.size())
        return {};
    const auto &m = m_materials.at(index.row());
    switch (role) {
    case IdRole:
        return m.id;
    case NameRole:
        return m.name;
    case TypeRole:
        return m.type;
    case TypeTitleRole:
        return Catalog::materialTypeTitle(m.type);
    case UnitRole:
        return m.unit;
    case StockRole:
        return m.stock;
    case PriceRole:
        return m.pricePerUnit;
    default:
        return {};
    }
}

QHash<int, QByteArray> MaterialListModel::roleNames() const
{
    return {
        {IdRole, "materialId"},
        {NameRole, "name"},
        {TypeRole, "type"},
        {TypeTitleRole, "typeTitle"},
        {UnitRole, "unit"},
        {StockRole, "stock"},
        {PriceRole, "price"}
    };
}

void MaterialListModel::setMaterials(const QVector<Material> &materials)
{
    beginResetModel();
    m_materials = materials;
    endResetModel();
}

Material MaterialListModel::at(int row) const
{
    if (row < 0 || row >= m_materials.size())
        return {};
    return m_materials.at(row);
}

UserListModel::UserListModel(QObject *parent)
    : QAbstractListModel(parent)
{
}

int UserListModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : m_users.size();
}

QVariant UserListModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= m_users.size())
        return {};
    const auto &u = m_users.at(index.row());
    switch (role) {
    case IdRole:
        return u.id;
    case LoginRole:
        return u.login;
    case NameRole:
        return u.fullName;
    case RoleRole:
        return u.role;
    case RoleTitleRole:
        return Catalog::roleTitle(u.role);
    case ActiveRole:
        return u.active;
    default:
        return {};
    }
}

QHash<int, QByteArray> UserListModel::roleNames() const
{
    return {
        {IdRole, "userId"},
        {LoginRole, "login"},
        {NameRole, "fullName"},
        {RoleRole, "role"},
        {RoleTitleRole, "roleTitle"},
        {ActiveRole, "active"}
    };
}

void UserListModel::setUsers(const QVector<User> &users)
{
    beginResetModel();
    m_users = users;
    endResetModel();
}

SupplyListModel::SupplyListModel(QObject *parent)
    : QAbstractListModel(parent)
{
}

int SupplyListModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : m_supplies.size();
}

QVariant SupplyListModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= m_supplies.size())
        return {};
    const auto &s = m_supplies.at(index.row());
    switch (role) {
    case IdRole:
        return s.id;
    case MaterialNameRole:
        return s.materialName;
    case QuantityRole:
        return s.quantity;
    case PriceRole:
        return s.unitPrice;
    case DateRole:
        return s.suppliedAt.toString(QStringLiteral("dd.MM.yyyy"));
    case NoteRole:
        return s.note;
    default:
        return {};
    }
}

QHash<int, QByteArray> SupplyListModel::roleNames() const
{
    return {
        {IdRole, "supplyId"},
        {MaterialNameRole, "materialName"},
        {QuantityRole, "quantity"},
        {PriceRole, "unitPrice"},
        {DateRole, "suppliedAt"},
        {NoteRole, "note"}
    };
}

void SupplyListModel::setSupplies(const QVector<Supply> &supplies)
{
    beginResetModel();
    m_supplies = supplies;
    endResetModel();
}

OrderLineListModel::OrderLineListModel(QObject *parent)
    : QAbstractListModel(parent)
{
}

int OrderLineListModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : m_lines.size();
}

QVariant OrderLineListModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= m_lines.size())
        return {};
    const auto &l = m_lines.at(index.row());
    switch (role) {
    case MaterialIdRole:
        return l.materialId;
    case MaterialNameRole:
        return l.materialName;
    case UnitRole:
        return l.unit;
    case NeedRole:
        return l.quantityNeeded;
    case WrittenRole:
        return l.quantityWrittenOff;
    case PriceRole:
        return l.pricePerUnit;
    default:
        return {};
    }
}

QHash<int, QByteArray> OrderLineListModel::roleNames() const
{
    return {
        {MaterialIdRole, "materialId"},
        {MaterialNameRole, "materialName"},
        {UnitRole, "unit"},
        {NeedRole, "need"},
        {WrittenRole, "writtenOff"},
        {PriceRole, "price"}
    };
}

void OrderLineListModel::setLines(const QVector<OrderMaterial> &lines)
{
    beginResetModel();
    m_lines = lines;
    endResetModel();
}

ReportTableModel::ReportTableModel(QObject *parent)
    : QAbstractTableModel(parent)
{
}

int ReportTableModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : m_rows.size();
}

int ReportTableModel::columnCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : m_headers.size();
}

QVariant ReportTableModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= m_rows.size())
        return {};
    if (role == Qt::DisplayRole || role == Qt::UserRole)
        return cell(index.row(), index.column());
    return {};
}

QVariant ReportTableModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (orientation == Qt::Horizontal && role == Qt::DisplayRole && section < m_headers.size())
        return m_headers.at(section);
    return {};
}

QHash<int, QByteArray> ReportTableModel::roleNames() const
{
    return {{Qt::DisplayRole, "display"}, {Qt::UserRole, "cellText"}};
}

QString ReportTableModel::cell(int row, int column) const
{
    if (row < 0 || row >= m_rows.size() || column < 0 || column >= m_rows.at(row).cells.size())
        return {};
    return m_rows.at(row).cells.at(column);
}

void ReportTableModel::setReport(const QStringList &headers, const QVector<ReportRow> &rows)
{
    beginResetModel();
    m_headers = headers;
    m_rows = rows;
    endResetModel();
    emit headersChanged();
}
