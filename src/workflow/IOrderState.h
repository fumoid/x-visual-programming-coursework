#pragma once

#include "domain/Entities.h"

#include <QStringList>

class SqliteStore;

class IOrderState
{
public:
    virtual ~IOrderState() = default;
    virtual QString id() const = 0;
    virtual QStringList allowedTransitions() const = 0;
    virtual bool canEdit() const = 0;
    virtual bool enter(SqliteStore &store, Order &order, const QString &previousStatus, QString &error) = 0;
};
