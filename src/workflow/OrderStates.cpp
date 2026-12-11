#include "workflow/OrderStates.h"

#include "persistence/SqliteStore.h"
#include "pricing/PricingStrategies.h"

bool NewState::enter(SqliteStore &store, Order &order, const QString &, QString &error)
{
    order.status = id();
    return store.updateOrderStatusAndCosts(order, error);
}

bool InProgressState::enter(SqliteStore &store, Order &order, const QString &, QString &error)
{
    order.status = id();
    return store.updateOrderStatusAndCosts(order, error);
}

bool ReadyState::enter(SqliteStore &store, Order &order, const QString &, QString &error)
{
    if (!store.writeOff(order.id, error))
        return false;
    order.lines = store.orderLines(order.id);
    PricingStrategyFactory::apply(order);
    order.status = id();
    return store.updateOrderStatusAndCosts(order, error);
}

bool IssuedState::enter(SqliteStore &store, Order &order, const QString &, QString &error)
{
    order.status = id();
    return store.updateOrderStatusAndCosts(order, error);
}

bool CancelledState::enter(SqliteStore &store, Order &order, const QString &previousStatus, QString &error)
{
    if (previousStatus == QLatin1String("ready") || previousStatus == QLatin1String("issued")) {
        if (!store.restoreWrittenOff(order.id, error))
            return false;
        order.lines = store.orderLines(order.id);
    }
    order.status = id();
    return store.updateOrderStatusAndCosts(order, error);
}

std::unique_ptr<IOrderState> OrderStateFactory::create(const QString &id)
{
    if (id == QLatin1String("in_progress"))
        return std::make_unique<InProgressState>();
    if (id == QLatin1String("ready"))
        return std::make_unique<ReadyState>();
    if (id == QLatin1String("issued"))
        return std::make_unique<IssuedState>();
    if (id == QLatin1String("cancelled"))
        return std::make_unique<CancelledState>();
    return std::make_unique<NewState>();
}

OrderWorkflow::OrderWorkflow(SqliteStore &store)
    : m_store(store)
{
}

bool OrderWorkflow::transition(int orderId, const QString &nextStatus, QString &error)
{
    Order order = m_store.orderById(orderId);
    if (order.id == 0) {
        error = QStringLiteral("Заказ не найден.");
        return false;
    }
    auto current = OrderStateFactory::create(order.status);
    if (!current->allowedTransitions().contains(nextStatus)) {
        error = QStringLiteral("Недопустимый переход: «%1» → «%2».")
                    .arg(Catalog::statusTitle(order.status), Catalog::statusTitle(nextStatus));
        return false;
    }
    auto next = OrderStateFactory::create(nextStatus);
    const QString previous = order.status;
    return m_store.transaction([&](QString &inner) {
        return next->enter(m_store, order, previous, inner);
    }, error);
}
