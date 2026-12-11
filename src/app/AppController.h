#pragma once

#include "domain/Entities.h"
#include "models/ListModels.h"
#include "persistence/SqliteStore.h"
#include "services/ReportManager.h"
#include "workflow/OrderStates.h"

#include <QObject>
#include <QVariantMap>
#include <QUrl>

class AppController : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool loggedIn READ loggedIn NOTIFY sessionChanged)
    Q_PROPERTY(QString currentUserName READ currentUserName NOTIFY sessionChanged)
    Q_PROPERTY(QString currentUserRole READ currentUserRole NOTIFY sessionChanged)
    Q_PROPERTY(QString lastError READ lastError NOTIFY lastErrorChanged)
    Q_PROPERTY(QString lastInfo READ lastInfo NOTIFY lastInfoChanged)
    Q_PROPERTY(OrderListModel *orders READ orders CONSTANT)
    Q_PROPERTY(MaterialListModel *materials READ materials CONSTANT)
    Q_PROPERTY(UserListModel *staff READ staff CONSTANT)
    Q_PROPERTY(SupplyListModel *supplies READ supplies CONSTANT)
    Q_PROPERTY(OrderLineListModel *orderLines READ orderLines CONSTANT)
    Q_PROPERTY(ReportTableModel *report READ report CONSTANT)
    Q_PROPERTY(QVariantMap currentOrder READ currentOrder NOTIFY currentOrderChanged)
    Q_PROPERTY(bool currentOrderEditable READ currentOrderEditable NOTIFY currentOrderChanged)
    Q_PROPERTY(QVariantList allowedTransitions READ allowedTransitions NOTIFY currentOrderChanged)
    Q_PROPERTY(double previewPrice READ previewPrice NOTIFY currentOrderChanged)
    Q_PROPERTY(QString reportTitle READ reportTitle NOTIFY reportChanged)
    Q_PROPERTY(bool reportReady READ reportReady NOTIFY reportChanged)

public:
    explicit AppController(QObject *parent = nullptr);

    bool initialize(QString &error);

    bool loggedIn() const { return m_user.id != 0; }
    QString currentUserName() const { return m_user.fullName; }
    QString currentUserRole() const { return m_user.role; }
    QString lastError() const { return m_lastError; }
    QString lastInfo() const { return m_lastInfo; }
    OrderListModel *orders() { return &m_orders; }
    MaterialListModel *materials() { return &m_materials; }
    UserListModel *staff() { return &m_staff; }
    SupplyListModel *supplies() { return &m_supplies; }
    OrderLineListModel *orderLines() { return &m_orderLines; }
    ReportTableModel *report() { return &m_report; }
    QVariantMap currentOrder() const;
    bool currentOrderEditable() const;
    QVariantList allowedTransitions() const;
    double previewPrice() const;
    QString reportTitle() const { return m_reportTitle; }
    bool reportReady() const { return m_reportReady; }

    Q_INVOKABLE bool login(const QString &login, const QString &password);
    Q_INVOKABLE void logout();
    Q_INVOKABLE void clearMessages();

    Q_INVOKABLE void reloadStaff();
    Q_INVOKABLE bool createStaff(const QString &fullName, const QString &login, const QString &password);
    Q_INVOKABLE bool updateStaff(int id, const QString &fullName, const QString &login, const QString &password);
    Q_INVOKABLE bool setStaffActive(int id, bool active);

    Q_INVOKABLE void reloadOrders(const QString &client, const QString &status,
                                  const QString &productType, const QString &deadline);
    Q_INVOKABLE void newOrder();
    Q_INVOKABLE void openOrder(int id);
    Q_INVOKABLE void setCurrentOrderField(const QString &field, const QVariant &value);
    Q_INVOKABLE void addOrderLine(int materialId, double quantity);
    Q_INVOKABLE void removeOrderLine(int row);
    Q_INVOKABLE bool saveCurrentOrder();
    Q_INVOKABLE bool deleteCurrentOrder();
    Q_INVOKABLE bool transitionCurrentOrder(const QString &nextStatus);

    Q_INVOKABLE void reloadMaterials();
    Q_INVOKABLE bool saveMaterial(int id, const QString &name, const QString &type,
                                  const QString &unit, double stock, double price);
    Q_INVOKABLE void reloadSupplies();
    Q_INVOKABLE bool addSupply(int materialId, double quantity, double price, const QString &note);

    Q_INVOKABLE void generateMaterialReport();
    Q_INVOKABLE void generateProfitReport();
    Q_INVOKABLE bool exportData(const QUrl &url);
    Q_INVOKABLE bool importData(const QUrl &url);

    Q_INVOKABLE QVariantList productTypeOptions() const;
    Q_INVOKABLE QVariantList statusOptions() const;
    Q_INVOKABLE QVariantList strategyOptions() const;

signals:
    void sessionChanged();
    void lastErrorChanged();
    void lastInfoChanged();
    void currentOrderChanged();
    void reportChanged();

private:
    QString toLocalPath(const QUrl &url) const;
    void setError(const QString &text);
    void setInfo(const QString &text);
    void refreshAfterMutation();
    void syncDraftFromDb(const Order &order);
    void applyPreview();

    SqliteStore m_store;
    ReportManager m_reports;
    OrderWorkflow m_workflow;
    User m_user;
    Order m_draft;
    OrderFilter m_filter;
    OrderListModel m_orders;
    MaterialListModel m_materials;
    UserListModel m_staff;
    SupplyListModel m_supplies;
    OrderLineListModel m_orderLines;
    ReportTableModel m_report;
    QString m_lastError;
    QString m_lastInfo;
    QString m_reportTitle;
    bool m_reportReady = false;
};
