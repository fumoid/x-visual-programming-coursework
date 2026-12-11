#pragma once

#include "domain/Entities.h"
#include "persistence/SqliteStore.h"

class ReportManager
{
public:
    explicit ReportManager(SqliteStore &store)
        : m_store(store)
    {
    }

    QVector<ReportRow> materialConsumption() const { return m_store.materialConsumptionReport(); }
    QVector<ReportRow> profit() const { return m_store.profitReport(); }

private:
    SqliteStore &m_store;
};
