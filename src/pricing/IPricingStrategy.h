#pragma once

#include "domain/Entities.h"

class IPricingStrategy
{
public:
    virtual ~IPricingStrategy() = default;
    virtual QString id() const = 0;
    virtual QString title() const = 0;
    virtual double calculateLabor(const Order &order) const = 0;
    virtual double calculateMaterials(const Order &order) const = 0;
    virtual double calculateTotal(const Order &order) const
    {
        return calculateLabor(order) + calculateMaterials(order);
    }
};
