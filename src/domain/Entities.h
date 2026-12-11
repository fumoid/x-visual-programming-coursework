#pragma once

#include <QDate>
#include <QString>
#include <QVector>

struct User {
    int id = 0;
    QString login;
    QString passwordHash;
    QString fullName;
    QString role;
    bool active = true;
};

struct Material {
    int id = 0;
    QString name;
    QString type;
    QString unit;
    double stock = 0.0;
    double pricePerUnit = 0.0;
};

struct Supply {
    int id = 0;
    int materialId = 0;
    QString materialName;
    double quantity = 0.0;
    double unitPrice = 0.0;
    QDate suppliedAt;
    QString note;
};

struct OrderMaterial {
    int id = 0;
    int orderId = 0;
    int materialId = 0;
    QString materialName;
    QString unit;
    double quantityNeeded = 0.0;
    double quantityWrittenOff = 0.0;
    double pricePerUnit = 0.0;
};

struct Order {
    int id = 0;
    QString clientName;
    QString productType;
    QString description;
    QDate deadline;
    QString status;
    int cutterId = 0;
    QString cutterName;
    QString pricingStrategy;
    bool regularClient = false;
    double laborCost = 0.0;
    double materialsCost = 0.0;
    double totalCost = 0.0;
    QDate createdAt;
    QVector<OrderMaterial> lines;
};

struct OrderFilter {
    QString client;
    QString status;
    QString productType;
    QDate deadline;
};

struct ReportRow {
    QVector<QString> cells;
};

namespace Catalog {

struct LabeledId {
    QLatin1String id;
    QString title;
};

struct Product {
    QLatin1String id;
    QString title;
    double labor = 0.0;
};

template <typename Item>
inline QString titleFor(const QVector<Item> &items, const QString &id)
{
    for (const Item &item : items) {
        if (id == item.id)
            return item.title;
    }
    return id;
}

inline const QVector<Product> &products()
{
    static const QVector<Product> items = {
        {QLatin1String("dress"), QStringLiteral("Платье"), 4500.0},
        {QLatin1String("suit"), QStringLiteral("Костюм"), 8000.0},
        {QLatin1String("skirt"), QStringLiteral("Юбка"), 2500.0},
        {QLatin1String("shirt"), QStringLiteral("Рубашка"), 2200.0},
        {QLatin1String("coat"), QStringLiteral("Пальто"), 9500.0},
    };
    return items;
}

inline const QVector<LabeledId> &statuses()
{
    static const QVector<LabeledId> items = {
        {QLatin1String("new"), QStringLiteral("Новый")},
        {QLatin1String("in_progress"), QStringLiteral("В работе")},
        {QLatin1String("ready"), QStringLiteral("Готов")},
        {QLatin1String("issued"), QStringLiteral("Выдан")},
        {QLatin1String("cancelled"), QStringLiteral("Отменён")},
    };
    return items;
}

inline const QVector<LabeledId> &materialTypes()
{
    static const QVector<LabeledId> items = {
        {QLatin1String("fabric"), QStringLiteral("Ткань")},
        {QLatin1String("fittings"), QStringLiteral("Фурнитура")},
    };
    return items;
}

inline const QVector<LabeledId> &strategies()
{
    static const QVector<LabeledId> items = {
        {QLatin1String("standard"), QStringLiteral("Базовая")},
        {QLatin1String("rush"), QStringLiteral("Срочная")},
        {QLatin1String("discount"), QStringLiteral("Скидка клиенту")},
    };
    return items;
}

inline const QVector<LabeledId> &roles()
{
    static const QVector<LabeledId> items = {
        {QLatin1String("admin"), QStringLiteral("Администратор")},
        {QLatin1String("cutter"), QStringLiteral("Закройщик")},
    };
    return items;
}

inline QString productTitle(const QString &id)
{
    return titleFor(products(), id);
}

inline QString statusTitle(const QString &id)
{
    return titleFor(statuses(), id);
}

inline QString materialTypeTitle(const QString &id)
{
    return titleFor(materialTypes(), id);
}

inline QString strategyTitle(const QString &id)
{
    return titleFor(strategies(), id);
}

inline QString roleTitle(const QString &role)
{
    return titleFor(roles(), role);
}

inline double baseLabor(const QString &productType)
{
    for (const Product &item : products()) {
        if (productType == item.id)
            return item.labor;
    }
    return 3000.0;
}

} // namespace Catalog
