#include "pricing/PricingStrategies.h"

double PricingStrategyFactory::materialsCost(const Order &order)
{
    double sum = 0.0;
    for (const auto &line : order.lines)
        sum += line.pricePerUnit * line.quantityNeeded;
    return sum;
}

void PricingStrategyFactory::apply(Order &order)
{
    auto strategy = create(order.pricingStrategy);
    order.laborCost = strategy->calculateLabor(order);
    order.materialsCost = strategy->calculateMaterials(order);
    order.totalCost = strategy->calculateTotal(order);
}

double StandardPricingStrategy::calculateLabor(const Order &order) const
{
    return Catalog::baseLabor(order.productType);
}

double StandardPricingStrategy::calculateMaterials(const Order &order) const
{
    return PricingStrategyFactory::materialsCost(order);
}

double RushPricingStrategy::calculateLabor(const Order &order) const
{
    return Catalog::baseLabor(order.productType) * 1.35;
}

double RushPricingStrategy::calculateMaterials(const Order &order) const
{
    return PricingStrategyFactory::materialsCost(order);
}

double DiscountPricingStrategy::calculateLabor(const Order &order) const
{
    return Catalog::baseLabor(order.productType) * 0.90;
}

double DiscountPricingStrategy::calculateMaterials(const Order &order) const
{
    return PricingStrategyFactory::materialsCost(order);
}

std::unique_ptr<IPricingStrategy> PricingStrategyFactory::create(const QString &id)
{
    if (id == QLatin1String("rush"))
        return std::make_unique<RushPricingStrategy>();
    if (id == QLatin1String("discount"))
        return std::make_unique<DiscountPricingStrategy>();
    return std::make_unique<StandardPricingStrategy>();
}
