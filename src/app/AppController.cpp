#include "app/AppController.h"

#include "pricing/PricingStrategies.h"

#include <QDir>
#include <QStandardPaths>

AppController::AppController(QObject *parent)
    : QObject(parent)
    , m_reports(m_store)
    , m_workflow(m_store)
{
}

bool AppController::initialize(QString &error)
{
    QString dataDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(dataDir);
    const QString path = dataDir + QStringLiteral("/atelier.sqlite");
    if (!m_store.open(path, error))
        return false;
    reloadMaterials();
    reloadSupplies();
    reloadStaff();
    return true;
}

void AppController::setError(const QString &text)
{
    m_lastError = text;
    m_lastInfo.clear();
    emit lastErrorChanged();
    emit lastInfoChanged();
}

void AppController::setInfo(const QString &text)
{
    m_lastInfo = text;
    m_lastError.clear();
    emit lastErrorChanged();
    emit lastInfoChanged();
}

void AppController::clearMessages()
{
    m_lastError.clear();
    m_lastInfo.clear();
    emit lastErrorChanged();
    emit lastInfoChanged();
}

bool AppController::login(const QString &login, const QString &password)
{
    User user;
    QString error;
    if (!m_store.authenticate(login.trimmed(), password, user, error)) {
        setError(error);
        return false;
    }
    m_user = user;
    m_reportReady = false;
    m_reportTitle.clear();
    emit sessionChanged();
    emit reportChanged();
    reloadOrders({}, {}, {}, {});
    reloadMaterials();
    reloadSupplies();
    reloadStaff();
    clearMessages();
    return true;
}

void AppController::logout()
{
    m_user = {};
    m_draft = {};
    m_orderLines.setLines({});
    emit sessionChanged();
    emit currentOrderChanged();
    clearMessages();
}

QVariantMap AppController::currentOrder() const
{
    return {
        {QStringLiteral("id"), m_draft.id},
        {QStringLiteral("clientName"), m_draft.clientName},
        {QStringLiteral("productType"), m_draft.productType},
        {QStringLiteral("description"), m_draft.description},
        {QStringLiteral("deadline"), m_draft.deadline.isValid() ? m_draft.deadline.toString(Qt::ISODate) : QString()},
        {QStringLiteral("status"), m_draft.status},
        {QStringLiteral("statusTitle"), Catalog::statusTitle(m_draft.status)},
        {QStringLiteral("pricingStrategy"), m_draft.pricingStrategy},
        {QStringLiteral("regularClient"), m_draft.regularClient}
    };
}

bool AppController::currentOrderEditable() const
{
    if (m_draft.id == 0)
        return true;
    return OrderStateFactory::create(m_draft.status)->canEdit();
}

QVariantList AppController::allowedTransitions() const
{
    QVariantList list;
    if (m_draft.id == 0)
        return list;
    for (const auto &id : OrderStateFactory::create(m_draft.status)->allowedTransitions()) {
        list.append(QVariantMap{
            {QStringLiteral("id"), id},
            {QStringLiteral("title"), Catalog::statusTitle(id)}
        });
    }
    return list;
}

double AppController::previewPrice() const
{
    Order copy = m_draft;
    copy.lines = m_orderLines.lines();
    PricingStrategyFactory::apply(copy);
    return copy.totalCost;
}

void AppController::applyPreview()
{
    m_draft.lines = m_orderLines.lines();
    PricingStrategyFactory::apply(m_draft);
    emit currentOrderChanged();
}

void AppController::reloadStaff()
{
    m_staff.setUsers(m_store.staff());
}

bool AppController::createStaff(const QString &fullName, const QString &login, const QString &password)
{
    QString error;
    if (!m_store.createCutter(fullName, login, password, error)) {
        setError(error);
        return false;
    }
    reloadStaff();
    setInfo(QStringLiteral("Сотрудник добавлен."));
    return true;
}

bool AppController::updateStaff(int id, const QString &fullName, const QString &login, const QString &password)
{
    QString error;
    if (!m_store.updateCutter(id, fullName, login, password, error)) {
        setError(error);
        return false;
    }
    reloadStaff();
    setInfo(QStringLiteral("Данные сотрудника сохранены."));
    return true;
}

bool AppController::setStaffActive(int id, bool active)
{
    QString error;
    if (!m_store.setCutterActive(id, active, error)) {
        setError(error);
        return false;
    }
    reloadStaff();
    setInfo(active ? QStringLiteral("Сотрудник включён.") : QStringLiteral("Сотрудник отключён."));
    return true;
}

void AppController::reloadOrders(const QString &client, const QString &status,
                                 const QString &productType, const QString &deadline)
{
    m_filter.client = client;
    m_filter.status = status;
    m_filter.productType = productType;
    m_filter.deadline = QDate::fromString(deadline, Qt::ISODate);
    m_orders.setOrders(m_store.orders(m_filter));
}

void AppController::syncDraftFromDb(const Order &order)
{
    m_draft = order;
    m_orderLines.setLines(order.lines);
    emit currentOrderChanged();
}

void AppController::newOrder()
{
    m_draft = {};
    m_draft.productType = QStringLiteral("dress");
    m_draft.status = QStringLiteral("new");
    m_draft.pricingStrategy = QStringLiteral("standard");
    m_draft.cutterId = m_user.id;
    m_orderLines.setLines({});
    emit currentOrderChanged();
}

void AppController::openOrder(int id)
{
    syncDraftFromDb(m_store.orderById(id));
}

void AppController::setCurrentOrderField(const QString &field, const QVariant &value)
{
    if (field == QLatin1String("clientName"))
        m_draft.clientName = value.toString();
    else if (field == QLatin1String("productType"))
        m_draft.productType = value.toString();
    else if (field == QLatin1String("description"))
        m_draft.description = value.toString();
    else if (field == QLatin1String("deadline"))
        m_draft.deadline = QDate::fromString(value.toString(), Qt::ISODate);
    else if (field == QLatin1String("pricingStrategy"))
        m_draft.pricingStrategy = value.toString();
    else if (field == QLatin1String("regularClient"))
        m_draft.regularClient = value.toBool();
    applyPreview();
}

void AppController::addOrderLine(int materialId, double quantity)
{
    if (quantity <= 0) {
        setError(QStringLiteral("Количество должно быть больше нуля."));
        return;
    }
    auto lines = m_orderLines.lines();
    const Material mat = m_store.materialById(materialId);
    OrderMaterial line;
    line.materialId = materialId;
    line.materialName = mat.name;
    line.unit = mat.unit;
    line.pricePerUnit = mat.pricePerUnit;
    line.quantityNeeded = quantity;
    lines.push_back(line);
    m_orderLines.setLines(lines);
    applyPreview();
}

void AppController::removeOrderLine(int row)
{
    auto lines = m_orderLines.lines();
    if (row < 0 || row >= lines.size())
        return;
    lines.removeAt(row);
    m_orderLines.setLines(lines);
    applyPreview();
}

bool AppController::saveCurrentOrder()
{
    m_draft.lines = m_orderLines.lines();
    if (m_draft.cutterId == 0)
        m_draft.cutterId = m_user.id;
    QString error;
    if (!m_store.saveOrder(m_draft, error)) {
        setError(error);
        return false;
    }
    syncDraftFromDb(m_store.orderById(m_draft.id));
    refreshAfterMutation();
    setInfo(QStringLiteral("Заказ сохранён. Остатки склада не изменены до перехода в статус «Готов»."));
    return true;
}

bool AppController::deleteCurrentOrder()
{
    QString error;
    if (!m_store.deleteOrder(m_draft.id, error)) {
        setError(error);
        return false;
    }
    m_draft = {};
    m_orderLines.setLines({});
    emit currentOrderChanged();
    refreshAfterMutation();
    setInfo(QStringLiteral("Заказ удалён."));
    return true;
}

bool AppController::transitionCurrentOrder(const QString &nextStatus)
{
    if (m_draft.id == 0) {
        setError(QStringLiteral("Сначала сохраните заказ."));
        return false;
    }
    QString error;
    if (!m_workflow.transition(m_draft.id, nextStatus, error)) {
        setError(error);
        return false;
    }
    syncDraftFromDb(m_store.orderById(m_draft.id));
    refreshAfterMutation();
    setInfo(QStringLiteral("Статус заказа: %1. Операция выполнена в одной транзакции.")
                .arg(Catalog::statusTitle(m_draft.status)));
    return true;
}

void AppController::refreshAfterMutation()
{
    reloadOrders(m_filter.client, m_filter.status, m_filter.productType,
                 m_filter.deadline.isValid() ? m_filter.deadline.toString(Qt::ISODate) : QString());
    reloadMaterials();
    reloadSupplies();
    m_reportReady = false;
    m_reportTitle.clear();
    m_report.setReport({}, {});
    emit reportChanged();
}

void AppController::reloadMaterials()
{
    m_materials.setMaterials(m_store.materials());
}

bool AppController::saveMaterial(int id, const QString &name, const QString &type,
                                 const QString &unit, double stock, double price)
{
    Material m;
    m.id = id;
    m.name = name;
    m.type = type;
    m.unit = unit;
    m.stock = stock;
    m.pricePerUnit = price;
    QString error;
    if (!m_store.upsertMaterial(m, error)) {
        setError(error);
        return false;
    }
    reloadMaterials();
    setInfo(QStringLiteral("Материал сохранён."));
    return true;
}

void AppController::reloadSupplies()
{
    m_supplies.setSupplies(m_store.supplies());
}

bool AppController::addSupply(int materialId, double quantity, double price, const QString &note)
{
    Supply s;
    s.materialId = materialId;
    s.quantity = quantity;
    s.unitPrice = price;
    s.suppliedAt = QDate::currentDate();
    s.note = note;
    QString error;
    if (!m_store.addSupply(s, error)) {
        setError(error);
        return false;
    }
    reloadSupplies();
    reloadMaterials();
    setInfo(QStringLiteral("Поставка проведена, остаток увеличен."));
    return true;
}

void AppController::generateMaterialReport()
{
    m_report.setReport({QStringLiteral("Материал"), QStringLiteral("Списано"), QStringLiteral("Остаток")},
                       m_reports.materialConsumption());
    m_reportTitle = QStringLiteral("Расход материалов");
    m_reportReady = true;
    emit reportChanged();
    setInfo(QStringLiteral("Отчёт сформирован по текущему снимку базы."));
}

void AppController::generateProfitReport()
{
    m_report.setReport({QStringLiteral("Заказ"), QStringLiteral("Клиент"), QStringLiteral("Статус"), QStringLiteral("Сумма")},
                       m_reports.profit());
    m_reportTitle = QStringLiteral("Прибыль по заказам");
    m_reportReady = true;
    emit reportChanged();
    setInfo(QStringLiteral("Отчёт по прибыли сформирован по запросу."));
}

QString AppController::toLocalPath(const QUrl &url) const
{
    return url.isLocalFile() ? url.toLocalFile() : url.toString();
}

bool AppController::exportData(const QUrl &url)
{
    QString error;
    if (!m_store.exportJson(toLocalPath(url), error)) {
        setError(error);
        return false;
    }
    setInfo(QStringLiteral("Данные экспортированы. Персонал в файл не входит."));
    return true;
}

bool AppController::importData(const QUrl &url)
{
    QString error;
    if (!m_store.importJson(toLocalPath(url), error)) {
        setError(error);
        return false;
    }
    refreshAfterMutation();
    setInfo(QStringLiteral("Данные импортированы. Сформируйте отчёты заново."));
    return true;
}

namespace {

template <typename Item>
QVariantList catalogOptions(const QVector<Item> &items)
{
    QVariantList list;
    list.reserve(items.size());
    for (const auto &item : items) {
        list.append(QVariantMap{{QStringLiteral("id"), QString(item.id)},
                                {QStringLiteral("title"), item.title}});
    }
    return list;
}

} // namespace

QVariantList AppController::productTypeOptions() const
{
    return catalogOptions(Catalog::products());
}

QVariantList AppController::statusOptions() const
{
    return catalogOptions(Catalog::statuses());
}

QVariantList AppController::strategyOptions() const
{
    return catalogOptions(Catalog::strategies());
}
