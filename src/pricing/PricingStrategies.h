#pragma once

#include "pricing/IPricingStrategy.h"

#include <memory>

class StandardPricingStrategy final : public IPricingStrategy
{
public:
    QString id() const override { return QStringLiteral("standard"); }
    QString title() const override { return QStringLiteral("Базовая"); }
    double calculateLabor(const Order &order) const override;
    double calculateMaterials(const Order &order) const override;
};

class RushPricingStrategy final : public IPricingStrategy
{
public:
    QString id() const override { return QStringLiteral("rush"); }
    QString title() const override { return QStringLiteral("Срочная"); }
    double calculateLabor(const Order &order) const override;
    double calculateMaterials(const Order &order) const override;
};

class DiscountPricingStrategy final : public IPricingStrategy
{
public:
    QString id() const override { return QStringLiteral("discount"); }
    QString title() const override { return QStringLiteral("Скидка клиенту"); }
    double calculateLabor(const Order &order) const override;
    double calculateMaterials(const Order &order) const override;
};

class PricingStrategyFactory
{
public:
    static std::unique_ptr<IPricingStrategy> create(const QString &id);
    static double materialsCost(const Order &order);
    static void apply(Order &order);
};
