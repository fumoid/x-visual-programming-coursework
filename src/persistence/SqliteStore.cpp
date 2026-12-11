#include "persistence/SqliteStore.h"

#include "pricing/PricingStrategies.h"

#include <QCryptographicHash>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>

namespace {

bool bindExec(QSqlQuery &query, QString &error)
{
    if (!query.exec()) {
        error = query.lastError().text();
        return false;
    }
    return true;
}

} // namespace

QString SqliteStore::hashPassword(const QString &password)
{
    const QByteArray payload = QByteArrayLiteral("atelier-v22:") + password.toUtf8();
    return QString::fromLatin1(QCryptographicHash::hash(payload, QCryptographicHash::Sha256).toHex());
}

bool SqliteStore::open(const QString &path, QString &error)
{
    if (QSqlDatabase::contains(QStringLiteral("atelier")))
        m_db = QSqlDatabase::database(QStringLiteral("atelier"));
    else
        m_db = QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"), QStringLiteral("atelier"));

    m_db.setDatabaseName(path);
    if (!m_db.open()) {
        error = m_db.lastError().text();
        return false;
    }
    QSqlQuery pragma(m_db);
    pragma.exec(QStringLiteral("PRAGMA foreign_keys = ON"));
    return createSchema(error) && seedIfEmpty(error);
}

bool SqliteStore::exec(const QString &sql, QString &error)
{
    QSqlQuery query(m_db);
    if (!query.exec(sql)) {
        error = query.lastError().text();
        return false;
    }
    return true;
}

bool SqliteStore::createSchema(QString &error)
{
    const char *ddl[] = {
        "CREATE TABLE IF NOT EXISTS users ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "login TEXT UNIQUE NOT NULL,"
        "password_hash TEXT NOT NULL,"
        "full_name TEXT NOT NULL,"
        "role TEXT NOT NULL CHECK(role IN ('admin','cutter')),"
        "active INTEGER NOT NULL DEFAULT 1)",

        "CREATE TABLE IF NOT EXISTS materials ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "name TEXT NOT NULL,"
        "type TEXT NOT NULL CHECK(type IN ('fabric','fittings')),"
        "unit TEXT NOT NULL,"
        "stock REAL NOT NULL DEFAULT 0,"
        "price_per_unit REAL NOT NULL DEFAULT 0)",

        "CREATE TABLE IF NOT EXISTS supplies ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "material_id INTEGER NOT NULL REFERENCES materials(id),"
        "quantity REAL NOT NULL,"
        "unit_price REAL NOT NULL,"
        "supplied_at TEXT NOT NULL,"
        "note TEXT)",

        "CREATE TABLE IF NOT EXISTS orders ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "client_name TEXT NOT NULL,"
        "product_type TEXT NOT NULL,"
        "description TEXT,"
        "deadline TEXT NOT NULL,"
        "status TEXT NOT NULL,"
        "cutter_id INTEGER REFERENCES users(id),"
        "pricing_strategy TEXT NOT NULL DEFAULT 'standard',"
        "regular_client INTEGER NOT NULL DEFAULT 0,"
        "labor_cost REAL NOT NULL DEFAULT 0,"
        "materials_cost REAL NOT NULL DEFAULT 0,"
        "total_cost REAL NOT NULL DEFAULT 0,"
        "created_at TEXT NOT NULL)",

        "CREATE TABLE IF NOT EXISTS order_materials ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "order_id INTEGER NOT NULL REFERENCES orders(id) ON DELETE CASCADE,"
        "material_id INTEGER NOT NULL REFERENCES materials(id),"
        "quantity_needed REAL NOT NULL,"
        "quantity_written_off REAL NOT NULL DEFAULT 0)"
    };

    for (const char *sql : ddl) {
        if (!exec(QString::fromUtf8(sql), error))
            return false;
    }
    return true;
}

bool SqliteStore::seedIfEmpty(QString &error)
{
    QSqlQuery count(m_db);
    if (!count.exec(QStringLiteral("SELECT COUNT(*) FROM users")) || !count.next()) {
        error = count.lastError().text();
        return false;
    }
    if (count.value(0).toInt() > 0)
        return true;

    auto addUser = [&](const QString &login, const QString &password, const QString &name, const QString &role) {
        QSqlQuery q(m_db);
        q.prepare(QStringLiteral("INSERT INTO users(login,password_hash,full_name,role,active) VALUES(?,?,?,?,1)"));
        q.addBindValue(login);
        q.addBindValue(hashPassword(password));
        q.addBindValue(name);
        q.addBindValue(role);
        return bindExec(q, error);
    };

    if (!addUser(QStringLiteral("admin"), QStringLiteral("admin"), QStringLiteral("Олег Соколов"), QStringLiteral("admin")))
        return false;
    if (!addUser(QStringLiteral("cutter"), QStringLiteral("cutter"), QStringLiteral("Анна Петрова"), QStringLiteral("cutter")))
        return false;
    if (!addUser(QStringLiteral("maria"), QStringLiteral("maria"), QStringLiteral("Мария Орлова"), QStringLiteral("cutter")))
        return false;

    struct SeedMat { const char *name; const char *type; const char *unit; double stock; double price; };
    const SeedMat mats[] = {
        {"Шёлк айвори", "fabric", "м", 18.5, 1200},
        {"Шерсть графит", "fabric", "м", 12.0, 980},
        {"Молния 60 см", "fittings", "шт", 40, 80},
        {"Пуговицы перламутр", "fittings", "шт", 120, 15}
    };
    for (const auto &m : mats) {
        QSqlQuery q(m_db);
        q.prepare(QStringLiteral("INSERT INTO materials(name,type,unit,stock,price_per_unit) VALUES(?,?,?,?,?)"));
        q.addBindValue(QString::fromUtf8(m.name));
        q.addBindValue(QString::fromLatin1(m.type));
        q.addBindValue(QString::fromUtf8(m.unit));
        q.addBindValue(m.stock);
        q.addBindValue(m.price);
        if (!bindExec(q, error))
            return false;
    }

    QSqlQuery supply(m_db);
    supply.prepare(QStringLiteral("INSERT INTO supplies(material_id,quantity,unit_price,supplied_at,note) VALUES(?,?,?,?,?)"));
    supply.addBindValue(1);
    supply.addBindValue(20);
    supply.addBindValue(1200);
    supply.addBindValue(QStringLiteral("2026-11-02"));
    supply.addBindValue(QStringLiteral("Поставка «Текстиль-Сибирь»"));
    if (!bindExec(supply, error))
        return false;

    auto insertOrder = [&](const Order &order) {
        Order copy = order;
        PricingStrategyFactory::apply(copy);
        QSqlQuery q(m_db);
        q.prepare(QStringLiteral(
            "INSERT INTO orders(client_name,product_type,description,deadline,status,cutter_id,"
            "pricing_strategy,regular_client,labor_cost,materials_cost,total_cost,created_at)"
            " VALUES(?,?,?,?,?,?,?,?,?,?,?,?)"));
        q.addBindValue(copy.clientName);
        q.addBindValue(copy.productType);
        q.addBindValue(copy.description);
        q.addBindValue(copy.deadline.toString(Qt::ISODate));
        q.addBindValue(copy.status);
        q.addBindValue(copy.cutterId);
        q.addBindValue(copy.pricingStrategy);
        q.addBindValue(copy.regularClient ? 1 : 0);
        q.addBindValue(copy.laborCost);
        q.addBindValue(copy.materialsCost);
        q.addBindValue(copy.totalCost);
        q.addBindValue(copy.createdAt.toString(Qt::ISODate));
        if (!bindExec(q, error))
            return false;
        const int orderId = q.lastInsertId().toInt();
        for (const auto &line : copy.lines) {
            QSqlQuery lq(m_db);
            lq.prepare(QStringLiteral(
                "INSERT INTO order_materials(order_id,material_id,quantity_needed,quantity_written_off) VALUES(?,?,?,?)"));
            lq.addBindValue(orderId);
            lq.addBindValue(line.materialId);
            lq.addBindValue(line.quantityNeeded);
            lq.addBindValue(line.quantityWrittenOff);
            if (!bindExec(lq, error))
                return false;
        }
        return true;
    };

    Order o1;
    o1.clientName = QStringLiteral("Елена Крылова");
    o1.productType = QStringLiteral("dress");
    o1.description = QStringLiteral("Вечернее платье, кружевной верх");
    o1.deadline = QDate(2026, 12, 20);
    o1.status = QStringLiteral("in_progress");
    o1.cutterId = 2;
    o1.pricingStrategy = QStringLiteral("standard");
    o1.createdAt = QDate(2026, 12, 1);
    o1.lines = {{0, 0, 1, {}, {}, 3.2, 0, 1200}, {0, 0, 3, {}, {}, 1, 0, 80}};
    if (!insertOrder(o1))
        return false;

    Order o2;
    o2.clientName = QStringLiteral("Игорь Белов");
    o2.productType = QStringLiteral("suit");
    o2.description = QStringLiteral("Классический костюм, рост 182");
    o2.deadline = QDate(2026, 12, 14);
    o2.status = QStringLiteral("new");
    o2.cutterId = 2;
    o2.pricingStrategy = QStringLiteral("rush");
    o2.regularClient = true;
    o2.createdAt = QDate(2026, 12, 5);
    o2.lines = {{0, 0, 2, {}, {}, 4.5, 0, 980}, {0, 0, 4, {}, {}, 8, 0, 15}};
    if (!insertOrder(o2))
        return false;

    Order o3;
    o3.clientName = QStringLiteral("Ольга Н.");
    o3.productType = QStringLiteral("skirt");
    o3.description = QStringLiteral("Юбка-карандаш");
    o3.deadline = QDate(2026, 11, 28);
    o3.status = QStringLiteral("ready");
    o3.cutterId = 3;
    o3.pricingStrategy = QStringLiteral("discount");
    o3.regularClient = true;
    o3.createdAt = QDate(2026, 11, 18);
    o3.lines = {{0, 0, 2, {}, {}, 1.4, 1.4, 980}};
    return insertOrder(o3);
}

bool SqliteStore::authenticate(const QString &login, const QString &password, User &user, QString &error)
{
    QSqlQuery q(m_db);
    q.prepare(QStringLiteral("SELECT id,login,password_hash,full_name,role,active FROM users WHERE login=?"));
    q.addBindValue(login);
    if (!bindExec(q, error))
        return false;
    if (!q.next()) {
        error = QStringLiteral("Неверный логин или пароль.");
        return false;
    }
    if (q.value(2).toString() != hashPassword(password)) {
        error = QStringLiteral("Неверный логин или пароль.");
        return false;
    }
    if (!q.value(5).toBool()) {
        error = QStringLiteral("Учётная запись отключена.");
        return false;
    }
    user.id = q.value(0).toInt();
    user.login = q.value(1).toString();
    user.fullName = q.value(3).toString();
    user.role = q.value(4).toString();
    user.active = true;
    return true;
}

QVector<User> SqliteStore::staff() const
{
    QVector<User> result;
    QSqlQuery q(m_db);
    q.exec(QStringLiteral("SELECT id,login,full_name,role,active FROM users ORDER BY role, full_name"));
    while (q.next()) {
        User u;
        u.id = q.value(0).toInt();
        u.login = q.value(1).toString();
        u.fullName = q.value(2).toString();
        u.role = q.value(3).toString();
        u.active = q.value(4).toBool();
        result.push_back(u);
    }
    return result;
}

bool SqliteStore::createCutter(const QString &fullName, const QString &login, const QString &password, QString &error)
{
    if (fullName.trimmed().isEmpty() || login.trimmed().isEmpty() || password.isEmpty()) {
        error = QStringLiteral("ФИО, логин и пароль обязательны.");
        return false;
    }
    QSqlQuery q(m_db);
    q.prepare(QStringLiteral("INSERT INTO users(login,password_hash,full_name,role,active) VALUES(?,?,?,'cutter',1)"));
    q.addBindValue(login.trimmed());
    q.addBindValue(hashPassword(password));
    q.addBindValue(fullName.trimmed());
    if (!bindExec(q, error)) {
        if (error.contains(QLatin1String("UNIQUE"), Qt::CaseInsensitive))
            error = QStringLiteral("Такой логин уже существует.");
        return false;
    }
    return true;
}

bool SqliteStore::updateCutter(int id, const QString &fullName, const QString &login, const QString &password, QString &error)
{
    QSqlQuery check(m_db);
    check.prepare(QStringLiteral("SELECT role FROM users WHERE id=?"));
    check.addBindValue(id);
    if (!bindExec(check, error) || !check.next() || check.value(0).toString() != QLatin1String("cutter")) {
        error = QStringLiteral("Можно изменять только закройщиков.");
        return false;
    }
    QSqlQuery q(m_db);
    if (password.isEmpty()) {
        q.prepare(QStringLiteral("UPDATE users SET full_name=?, login=? WHERE id=?"));
        q.addBindValue(fullName.trimmed());
        q.addBindValue(login.trimmed());
        q.addBindValue(id);
    } else {
        q.prepare(QStringLiteral("UPDATE users SET full_name=?, login=?, password_hash=? WHERE id=?"));
        q.addBindValue(fullName.trimmed());
        q.addBindValue(login.trimmed());
        q.addBindValue(hashPassword(password));
        q.addBindValue(id);
    }
    return bindExec(q, error);
}

bool SqliteStore::setCutterActive(int id, bool active, QString &error)
{
    QSqlQuery q(m_db);
    q.prepare(QStringLiteral("UPDATE users SET active=? WHERE id=? AND role='cutter'"));
    q.addBindValue(active ? 1 : 0);
    q.addBindValue(id);
    return bindExec(q, error);
}

QVector<Material> SqliteStore::materials() const
{
    QVector<Material> result;
    QSqlQuery q(m_db);
    q.exec(QStringLiteral("SELECT id,name,type,unit,stock,price_per_unit FROM materials ORDER BY name"));
    while (q.next()) {
        Material m;
        m.id = q.value(0).toInt();
        m.name = q.value(1).toString();
        m.type = q.value(2).toString();
        m.unit = q.value(3).toString();
        m.stock = q.value(4).toDouble();
        m.pricePerUnit = q.value(5).toDouble();
        result.push_back(m);
    }
    return result;
}

Material SqliteStore::materialById(int id) const
{
    QSqlQuery q(m_db);
    q.prepare(QStringLiteral("SELECT id,name,type,unit,stock,price_per_unit FROM materials WHERE id=?"));
    q.addBindValue(id);
    q.exec();
    Material m;
    if (q.next()) {
        m.id = q.value(0).toInt();
        m.name = q.value(1).toString();
        m.type = q.value(2).toString();
        m.unit = q.value(3).toString();
        m.stock = q.value(4).toDouble();
        m.pricePerUnit = q.value(5).toDouble();
    }
    return m;
}

bool SqliteStore::upsertMaterial(Material &material, QString &error)
{
    if (material.name.trimmed().isEmpty()) {
        error = QStringLiteral("Название материала обязательно.");
        return false;
    }
    QSqlQuery q(m_db);
    if (material.id == 0) {
        q.prepare(QStringLiteral("INSERT INTO materials(name,type,unit,stock,price_per_unit) VALUES(?,?,?,?,?)"));
        q.addBindValue(material.name.trimmed());
        q.addBindValue(material.type);
        q.addBindValue(material.unit);
        q.addBindValue(material.stock);
        q.addBindValue(material.pricePerUnit);
        if (!bindExec(q, error))
            return false;
        material.id = q.lastInsertId().toInt();
        return true;
    }
    q.prepare(QStringLiteral("UPDATE materials SET name=?, type=?, unit=?, price_per_unit=? WHERE id=?"));
    q.addBindValue(material.name.trimmed());
    q.addBindValue(material.type);
    q.addBindValue(material.unit);
    q.addBindValue(material.pricePerUnit);
    q.addBindValue(material.id);
    return bindExec(q, error);
}

QVector<Supply> SqliteStore::supplies() const
{
    QVector<Supply> result;
    QSqlQuery q(m_db);
    q.exec(QStringLiteral(
        "SELECT s.id,s.material_id,m.name,s.quantity,s.unit_price,s.supplied_at,s.note "
        "FROM supplies s JOIN materials m ON m.id=s.material_id ORDER BY s.supplied_at DESC, s.id DESC"));
    while (q.next()) {
        Supply s;
        s.id = q.value(0).toInt();
        s.materialId = q.value(1).toInt();
        s.materialName = q.value(2).toString();
        s.quantity = q.value(3).toDouble();
        s.unitPrice = q.value(4).toDouble();
        s.suppliedAt = QDate::fromString(q.value(5).toString(), Qt::ISODate);
        s.note = q.value(6).toString();
        result.push_back(s);
    }
    return result;
}

bool SqliteStore::addSupply(Supply &supply, QString &error)
{
    if (supply.quantity <= 0) {
        error = QStringLiteral("Количество поставки должно быть больше нуля.");
        return false;
    }
    return transaction([&](QString &inner) {
        QSqlQuery q(m_db);
        q.prepare(QStringLiteral(
            "INSERT INTO supplies(material_id,quantity,unit_price,supplied_at,note) VALUES(?,?,?,?,?)"));
        q.addBindValue(supply.materialId);
        q.addBindValue(supply.quantity);
        q.addBindValue(supply.unitPrice);
        q.addBindValue(supply.suppliedAt.toString(Qt::ISODate));
        q.addBindValue(supply.note);
        if (!bindExec(q, inner))
            return false;
        supply.id = q.lastInsertId().toInt();
        QSqlQuery up(m_db);
        up.prepare(QStringLiteral("UPDATE materials SET stock = stock + ? WHERE id=?"));
        up.addBindValue(supply.quantity);
        up.addBindValue(supply.materialId);
        return bindExec(up, inner);
    }, error);
}

Order SqliteStore::hydrateOrder(const QSqlQuery &query) const
{
    Order o;
    o.id = query.value(0).toInt();
    o.clientName = query.value(1).toString();
    o.productType = query.value(2).toString();
    o.description = query.value(3).toString();
    o.deadline = QDate::fromString(query.value(4).toString(), Qt::ISODate);
    o.status = query.value(5).toString();
    o.cutterId = query.value(6).toInt();
    o.pricingStrategy = query.value(7).toString();
    o.regularClient = query.value(8).toBool();
    o.laborCost = query.value(9).toDouble();
    o.materialsCost = query.value(10).toDouble();
    o.totalCost = query.value(11).toDouble();
    o.createdAt = QDate::fromString(query.value(12).toString(), Qt::ISODate);
    o.cutterName = query.value(13).toString();
    return o;
}

void SqliteStore::attachLines(Order &order) const
{
    order.lines = orderLines(order.id);
}

QVector<OrderMaterial> SqliteStore::orderLines(int orderId) const
{
    QVector<OrderMaterial> lines;
    QSqlQuery q(m_db);
    q.prepare(QStringLiteral(
        "SELECT om.id,om.order_id,om.material_id,m.name,m.unit,om.quantity_needed,om.quantity_written_off,m.price_per_unit "
        "FROM order_materials om JOIN materials m ON m.id=om.material_id WHERE om.order_id=?"));
    q.addBindValue(orderId);
    q.exec();
    while (q.next()) {
        OrderMaterial line;
        line.id = q.value(0).toInt();
        line.orderId = q.value(1).toInt();
        line.materialId = q.value(2).toInt();
        line.materialName = q.value(3).toString();
        line.unit = q.value(4).toString();
        line.quantityNeeded = q.value(5).toDouble();
        line.quantityWrittenOff = q.value(6).toDouble();
        line.pricePerUnit = q.value(7).toDouble();
        lines.push_back(line);
    }
    return lines;
}

QVector<Order> SqliteStore::orders(const OrderFilter &filter) const
{
    QString sql = QStringLiteral(
        "SELECT o.id,o.client_name,o.product_type,o.description,o.deadline,o.status,o.cutter_id,"
        "o.pricing_strategy,o.regular_client,o.labor_cost,o.materials_cost,o.total_cost,o.created_at,u.full_name "
        "FROM orders o LEFT JOIN users u ON u.id=o.cutter_id WHERE 1=1");
    QVariantList binds;
    if (!filter.client.trimmed().isEmpty()) {
        sql += QStringLiteral(" AND o.client_name LIKE ?");
        binds << QStringLiteral("%") + filter.client.trimmed() + QStringLiteral("%");
    }
    if (!filter.status.isEmpty()) {
        sql += QStringLiteral(" AND o.status=?");
        binds << filter.status;
    }
    if (!filter.productType.isEmpty()) {
        sql += QStringLiteral(" AND o.product_type=?");
        binds << filter.productType;
    }
    if (filter.deadline.isValid()) {
        sql += QStringLiteral(" AND o.deadline=?");
        binds << filter.deadline.toString(Qt::ISODate);
    }
    sql += QStringLiteral(" ORDER BY o.deadline, o.id");

    QSqlQuery q(m_db);
    q.prepare(sql);
    for (const auto &b : binds)
        q.addBindValue(b);
    q.exec();
    QVector<Order> result;
    while (q.next()) {
        Order o = hydrateOrder(q);
        attachLines(o);
        result.push_back(o);
    }
    return result;
}

Order SqliteStore::orderById(int id) const
{
    QSqlQuery q(m_db);
    q.prepare(QStringLiteral(
        "SELECT o.id,o.client_name,o.product_type,o.description,o.deadline,o.status,o.cutter_id,"
        "o.pricing_strategy,o.regular_client,o.labor_cost,o.materials_cost,o.total_cost,o.created_at,u.full_name "
        "FROM orders o LEFT JOIN users u ON u.id=o.cutter_id WHERE o.id=?"));
    q.addBindValue(id);
    q.exec();
    Order o;
    if (q.next()) {
        o = hydrateOrder(q);
        attachLines(o);
    }
    return o;
}

bool SqliteStore::saveOrder(Order &order, QString &error)
{
    if (order.clientName.trimmed().isEmpty() || !order.deadline.isValid()) {
        error = QStringLiteral("Укажите клиента и срок выполнения.");
        return false;
    }
    for (auto &line : order.lines) {
        const Material mat = materialById(line.materialId);
        if (mat.id == 0) {
            error = QStringLiteral("Неизвестный материал в составе заказа.");
            return false;
        }
        line.pricePerUnit = mat.pricePerUnit;
        line.materialName = mat.name;
        line.unit = mat.unit;
    }
    PricingStrategyFactory::apply(order);

    return transaction([&](QString &inner) {
        QSqlQuery q(m_db);
        if (order.id == 0) {
            q.prepare(QStringLiteral(
                "INSERT INTO orders(client_name,product_type,description,deadline,status,cutter_id,"
                "pricing_strategy,regular_client,labor_cost,materials_cost,total_cost,created_at)"
                " VALUES(?,?,?,?,?,?,?,?,?,?,?,?)"));
            q.addBindValue(order.clientName.trimmed());
            q.addBindValue(order.productType);
            q.addBindValue(order.description);
            q.addBindValue(order.deadline.toString(Qt::ISODate));
            q.addBindValue(order.status.isEmpty() ? QStringLiteral("new") : order.status);
            q.addBindValue(order.cutterId);
            q.addBindValue(order.pricingStrategy);
            q.addBindValue(order.regularClient ? 1 : 0);
            q.addBindValue(order.laborCost);
            q.addBindValue(order.materialsCost);
            q.addBindValue(order.totalCost);
            q.addBindValue(QDate::currentDate().toString(Qt::ISODate));
            if (!bindExec(q, inner))
                return false;
            order.id = q.lastInsertId().toInt();
            order.status = QStringLiteral("new");
            order.createdAt = QDate::currentDate();
        } else {
            q.prepare(QStringLiteral(
                "UPDATE orders SET client_name=?, product_type=?, description=?, deadline=?,"
                "pricing_strategy=?, regular_client=?, labor_cost=?, materials_cost=?, total_cost=? WHERE id=?"));
            q.addBindValue(order.clientName.trimmed());
            q.addBindValue(order.productType);
            q.addBindValue(order.description);
            q.addBindValue(order.deadline.toString(Qt::ISODate));
            q.addBindValue(order.pricingStrategy);
            q.addBindValue(order.regularClient ? 1 : 0);
            q.addBindValue(order.laborCost);
            q.addBindValue(order.materialsCost);
            q.addBindValue(order.totalCost);
            q.addBindValue(order.id);
            if (!bindExec(q, inner))
                return false;
            QSqlQuery del(m_db);
            del.prepare(QStringLiteral("DELETE FROM order_materials WHERE order_id=?"));
            del.addBindValue(order.id);
            if (!bindExec(del, inner))
                return false;
        }
        for (auto &line : order.lines) {
            QSqlQuery lq(m_db);
            lq.prepare(QStringLiteral(
                "INSERT INTO order_materials(order_id,material_id,quantity_needed,quantity_written_off) VALUES(?,?,?,?)"));
            lq.addBindValue(order.id);
            lq.addBindValue(line.materialId);
            lq.addBindValue(line.quantityNeeded);
            lq.addBindValue(line.quantityWrittenOff);
            if (!bindExec(lq, inner))
                return false;
            line.id = lq.lastInsertId().toInt();
            line.orderId = order.id;
        }
        return true;
    }, error);
}

bool SqliteStore::deleteOrder(int id, QString &error)
{
    QSqlQuery check(m_db);
    check.prepare(QStringLiteral("SELECT status FROM orders WHERE id=?"));
    check.addBindValue(id);
    if (!bindExec(check, error) || !check.next()) {
        error = QStringLiteral("Заказ не найден.");
        return false;
    }
    if (check.value(0).toString() != QLatin1String("new")) {
        error = QStringLiteral("Удалить можно только новый заказ.");
        return false;
    }
    QSqlQuery q(m_db);
    q.prepare(QStringLiteral("DELETE FROM orders WHERE id=?"));
    q.addBindValue(id);
    return bindExec(q, error);
}

bool SqliteStore::updateOrderStatusAndCosts(const Order &order, QString &error)
{
    QSqlQuery q(m_db);
    q.prepare(QStringLiteral(
        "UPDATE orders SET status=?, labor_cost=?, materials_cost=?, total_cost=? WHERE id=?"));
    q.addBindValue(order.status);
    q.addBindValue(order.laborCost);
    q.addBindValue(order.materialsCost);
    q.addBindValue(order.totalCost);
    q.addBindValue(order.id);
    return bindExec(q, error);
}

bool SqliteStore::writeOff(int orderId, QString &error)
{
    const auto lines = orderLines(orderId);
    if (lines.isEmpty()) {
        error = QStringLiteral("Нельзя завершить заказ без норм материалов.");
        return false;
    }
    for (const auto &line : lines) {
        const Material mat = materialById(line.materialId);
        if (mat.stock + 1e-9 < line.quantityNeeded) {
            error = QStringLiteral("Недостаточно материала «%1». Нужно %2 %3, на складе %4. Статус не изменён.")
                        .arg(mat.name)
                        .arg(line.quantityNeeded)
                        .arg(mat.unit)
                        .arg(mat.stock);
            return false;
        }
    }
    for (const auto &line : lines) {
        QSqlQuery up(m_db);
        up.prepare(QStringLiteral("UPDATE materials SET stock = stock - ? WHERE id=?"));
        up.addBindValue(line.quantityNeeded);
        up.addBindValue(line.materialId);
        if (!bindExec(up, error))
            return false;
        QSqlQuery lineUp(m_db);
        lineUp.prepare(QStringLiteral("UPDATE order_materials SET quantity_written_off=? WHERE id=?"));
        lineUp.addBindValue(line.quantityNeeded);
        lineUp.addBindValue(line.id);
        if (!bindExec(lineUp, error))
            return false;
    }
    return true;
}

bool SqliteStore::restoreWrittenOff(int orderId, QString &error)
{
    for (const auto &line : orderLines(orderId)) {
        if (line.quantityWrittenOff <= 0)
            continue;
        QSqlQuery up(m_db);
        up.prepare(QStringLiteral("UPDATE materials SET stock = stock + ? WHERE id=?"));
        up.addBindValue(line.quantityWrittenOff);
        up.addBindValue(line.materialId);
        if (!bindExec(up, error))
            return false;
        QSqlQuery lineUp(m_db);
        lineUp.prepare(QStringLiteral("UPDATE order_materials SET quantity_written_off=0 WHERE id=?"));
        lineUp.addBindValue(line.id);
        if (!bindExec(lineUp, error))
            return false;
    }
    return true;
}

QVector<ReportRow> SqliteStore::materialConsumptionReport() const
{
    QVector<ReportRow> rows;
    QSqlQuery q(m_db);
    q.exec(QStringLiteral(
        "SELECT m.name, m.unit, COALESCE(SUM(om.quantity_written_off),0), m.stock "
        "FROM materials m LEFT JOIN order_materials om ON om.material_id=m.id "
        "GROUP BY m.id ORDER BY m.name"));
    while (q.next()) {
        rows.push_back({{q.value(0).toString(),
                         QString::number(q.value(2).toDouble(), 'f', 2) + QLatin1Char(' ') + q.value(1).toString(),
                         QString::number(q.value(3).toDouble(), 'f', 2) + QLatin1Char(' ') + q.value(1).toString()}});
    }
    return rows;
}

QVector<ReportRow> SqliteStore::profitReport() const
{
    QVector<ReportRow> rows;
    QSqlQuery q(m_db);
    q.exec(QStringLiteral(
        "SELECT id, client_name, status, total_cost FROM orders "
        "WHERE status IN ('ready','issued') ORDER BY id"));
    while (q.next()) {
        rows.push_back({{QStringLiteral("№%1").arg(q.value(0).toInt()),
                         q.value(1).toString(),
                         Catalog::statusTitle(q.value(2).toString()),
                         QString::number(q.value(3).toDouble(), 'f', 0) + QStringLiteral(" ₽")}});
    }
    return rows;
}

bool SqliteStore::exportJson(const QString &path, QString &error) const
{
    QJsonObject root;
    QJsonArray materialsArr;
    for (const auto &m : materials()) {
        materialsArr.append(QJsonObject{
            {QStringLiteral("id"), m.id},
            {QStringLiteral("name"), m.name},
            {QStringLiteral("type"), m.type},
            {QStringLiteral("unit"), m.unit},
            {QStringLiteral("stock"), m.stock},
            {QStringLiteral("pricePerUnit"), m.pricePerUnit}
        });
    }
    QJsonArray suppliesArr;
    for (const auto &s : supplies()) {
        suppliesArr.append(QJsonObject{
            {QStringLiteral("materialId"), s.materialId},
            {QStringLiteral("quantity"), s.quantity},
            {QStringLiteral("unitPrice"), s.unitPrice},
            {QStringLiteral("suppliedAt"), s.suppliedAt.toString(Qt::ISODate)},
            {QStringLiteral("note"), s.note}
        });
    }
    QJsonArray ordersArr;
    for (const auto &o : orders({})) {
        QJsonArray lines;
        for (const auto &l : o.lines) {
            lines.append(QJsonObject{
                {QStringLiteral("materialId"), l.materialId},
                {QStringLiteral("quantityNeeded"), l.quantityNeeded},
                {QStringLiteral("quantityWrittenOff"), l.quantityWrittenOff}
            });
        }
        ordersArr.append(QJsonObject{
            {QStringLiteral("clientName"), o.clientName},
            {QStringLiteral("productType"), o.productType},
            {QStringLiteral("description"), o.description},
            {QStringLiteral("deadline"), o.deadline.toString(Qt::ISODate)},
            {QStringLiteral("status"), o.status},
            {QStringLiteral("cutterId"), o.cutterId},
            {QStringLiteral("pricingStrategy"), o.pricingStrategy},
            {QStringLiteral("regularClient"), o.regularClient},
            {QStringLiteral("laborCost"), o.laborCost},
            {QStringLiteral("materialsCost"), o.materialsCost},
            {QStringLiteral("totalCost"), o.totalCost},
            {QStringLiteral("createdAt"), o.createdAt.toString(Qt::ISODate)},
            {QStringLiteral("lines"), lines}
        });
    }
    root.insert(QStringLiteral("materials"), materialsArr);
    root.insert(QStringLiteral("supplies"), suppliesArr);
    root.insert(QStringLiteral("orders"), ordersArr);

    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        error = QStringLiteral("Не удалось записать файл экспорта.");
        return false;
    }
    file.write(QJsonDocument(root).toJson(QJsonDocument::Indented));
    return true;
}

bool SqliteStore::importJson(const QString &path, QString &error)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        error = QStringLiteral("Не удалось открыть файл импорта.");
        return false;
    }
    const auto doc = QJsonDocument::fromJson(file.readAll());
    if (!doc.isObject()) {
        error = QStringLiteral("Файл импорта должен содержать JSON-объект.");
        return false;
    }
    const auto root = doc.object();

    return transaction([&](QString &inner) {
        if (!exec(QStringLiteral("DELETE FROM order_materials"), inner)
            || !exec(QStringLiteral("DELETE FROM orders"), inner)
            || !exec(QStringLiteral("DELETE FROM supplies"), inner)
            || !exec(QStringLiteral("DELETE FROM materials"), inner))
            return false;

        QMap<int, int> materialMap;
        for (const auto &val : root.value(QStringLiteral("materials")).toArray()) {
            const auto obj = val.toObject();
            QSqlQuery q(m_db);
            q.prepare(QStringLiteral("INSERT INTO materials(name,type,unit,stock,price_per_unit) VALUES(?,?,?,?,?)"));
            q.addBindValue(obj.value(QStringLiteral("name")).toString());
            q.addBindValue(obj.value(QStringLiteral("type")).toString());
            q.addBindValue(obj.value(QStringLiteral("unit")).toString());
            q.addBindValue(obj.value(QStringLiteral("stock")).toDouble());
            q.addBindValue(obj.value(QStringLiteral("pricePerUnit")).toDouble());
            if (!bindExec(q, inner))
                return false;
            materialMap.insert(obj.value(QStringLiteral("id")).toInt(), q.lastInsertId().toInt());
        }
        for (const auto &val : root.value(QStringLiteral("supplies")).toArray()) {
            const auto obj = val.toObject();
            const int oldId = obj.value(QStringLiteral("materialId")).toInt();
            QSqlQuery q(m_db);
            q.prepare(QStringLiteral(
                "INSERT INTO supplies(material_id,quantity,unit_price,supplied_at,note) VALUES(?,?,?,?,?)"));
            q.addBindValue(materialMap.value(oldId));
            q.addBindValue(obj.value(QStringLiteral("quantity")).toDouble());
            q.addBindValue(obj.value(QStringLiteral("unitPrice")).toDouble());
            q.addBindValue(obj.value(QStringLiteral("suppliedAt")).toString());
            q.addBindValue(obj.value(QStringLiteral("note")).toString());
            if (!bindExec(q, inner))
                return false;
        }
        for (const auto &val : root.value(QStringLiteral("orders")).toArray()) {
            const auto obj = val.toObject();
            QSqlQuery q(m_db);
            q.prepare(QStringLiteral(
                "INSERT INTO orders(client_name,product_type,description,deadline,status,cutter_id,"
                "pricing_strategy,regular_client,labor_cost,materials_cost,total_cost,created_at)"
                " VALUES(?,?,?,?,?,?,?,?,?,?,?,?)"));
            q.addBindValue(obj.value(QStringLiteral("clientName")).toString());
            q.addBindValue(obj.value(QStringLiteral("productType")).toString());
            q.addBindValue(obj.value(QStringLiteral("description")).toString());
            q.addBindValue(obj.value(QStringLiteral("deadline")).toString());
            q.addBindValue(obj.value(QStringLiteral("status")).toString());
            q.addBindValue(obj.value(QStringLiteral("cutterId")).toInt());
            q.addBindValue(obj.value(QStringLiteral("pricingStrategy")).toString(QStringLiteral("standard")));
            q.addBindValue(obj.value(QStringLiteral("regularClient")).toBool() ? 1 : 0);
            q.addBindValue(obj.value(QStringLiteral("laborCost")).toDouble());
            q.addBindValue(obj.value(QStringLiteral("materialsCost")).toDouble());
            q.addBindValue(obj.value(QStringLiteral("totalCost")).toDouble());
            q.addBindValue(obj.value(QStringLiteral("createdAt")).toString());
            if (!bindExec(q, inner))
                return false;
            const int orderId = q.lastInsertId().toInt();
            for (const auto &lineVal : obj.value(QStringLiteral("lines")).toArray()) {
                const auto line = lineVal.toObject();
                QSqlQuery lq(m_db);
                lq.prepare(QStringLiteral(
                    "INSERT INTO order_materials(order_id,material_id,quantity_needed,quantity_written_off) VALUES(?,?,?,?)"));
                lq.addBindValue(orderId);
                lq.addBindValue(materialMap.value(line.value(QStringLiteral("materialId")).toInt()));
                lq.addBindValue(line.value(QStringLiteral("quantityNeeded")).toDouble());
                lq.addBindValue(line.value(QStringLiteral("quantityWrittenOff")).toDouble());
                if (!bindExec(lq, inner))
                    return false;
            }
        }
        return true;
    }, error);
}

bool SqliteStore::transaction(const std::function<bool(QString &)> &fn, QString &error)
{
    if (!m_db.transaction()) {
        error = m_db.lastError().text();
        return false;
    }
    if (!fn(error)) {
        m_db.rollback();
        return false;
    }
    if (!m_db.commit()) {
        error = m_db.lastError().text();
        m_db.rollback();
        return false;
    }
    return true;
}
