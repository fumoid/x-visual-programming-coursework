#pragma once

#include "workflow/IOrderState.h"

#include <memory>

class NewState final : public IOrderState
{
public:
    QString id() const override { return QStringLiteral("new"); }
    QStringList allowedTransitions() const override
    {
        return {QStringLiteral("in_progress"), QStringLiteral("cancelled")};
    }
    bool canEdit() const override { return true; }
    bool enter(SqliteStore &store, Order &order, const QString &previousStatus, QString &error) override;
};

class InProgressState final : public IOrderState
{
public:
    QString id() const override { return QStringLiteral("in_progress"); }
    QStringList allowedTransitions() const override
    {
        return {QStringLiteral("ready"), QStringLiteral("cancelled")};
    }
    bool canEdit() const override { return true; }
    bool enter(SqliteStore &store, Order &order, const QString &previousStatus, QString &error) override;
};

class ReadyState final : public IOrderState
{
public:
    QString id() const override { return QStringLiteral("ready"); }
    QStringList allowedTransitions() const override
    {
        return {QStringLiteral("issued"), QStringLiteral("cancelled")};
    }
    bool canEdit() const override { return false; }
    bool enter(SqliteStore &store, Order &order, const QString &previousStatus, QString &error) override;
};

class IssuedState final : public IOrderState
{
public:
    QString id() const override { return QStringLiteral("issued"); }
    QStringList allowedTransitions() const override { return {}; }
    bool canEdit() const override { return false; }
    bool enter(SqliteStore &store, Order &order, const QString &previousStatus, QString &error) override;
};

class CancelledState final : public IOrderState
{
public:
    QString id() const override { return QStringLiteral("cancelled"); }
    QStringList allowedTransitions() const override { return {}; }
    bool canEdit() const override { return false; }
    bool enter(SqliteStore &store, Order &order, const QString &previousStatus, QString &error) override;
};

class OrderStateFactory
{
public:
    static std::unique_ptr<IOrderState> create(const QString &id);
};

class OrderWorkflow
{
public:
    explicit OrderWorkflow(SqliteStore &store);
    bool transition(int orderId, const QString &nextStatus, QString &error);

private:
    SqliteStore &m_store;
};
