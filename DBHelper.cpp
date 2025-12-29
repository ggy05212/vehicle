// DBHelper.cpp
#include "DBHelper.h"

DBHelper* DBHelper::m_instance = nullptr;

DBHelper::DBHelper()
{
    // SQLite驱动初始化
    m_db = QSqlDatabase::addDatabase("QSQLITE");
}

DBHelper::~DBHelper()
{
    closeConnection();
}

DBHelper* DBHelper::getInstance()
{
    if (m_instance == nullptr) {
        m_instance = new DBHelper();
    }
    return m_instance;
}

bool DBHelper::openConnection(const QString& dbPath)
{
    if (m_db.isOpen()) {
        return true;
    }

    // 设置SQLite数据库文件路径
    m_db.setDatabaseName(dbPath);

    // 打开数据库
    if (!m_db.open()) {
        qDebug() << "SQLite连接失败：" << m_db.lastError().text();
        return false;
    }

    // 启用外键约束（SQLite默认关闭）
    QSqlQuery query(m_db);
    if (!query.exec("PRAGMA foreign_keys = ON;")) {
        qDebug() << "启用外键失败：" << query.lastError().text();
    }

    // 首次运行时初始化表结构
    if (!QFile::exists(dbPath)) {
        if (!initDatabaseSchema()) {
            closeConnection();
            return false;
        }
        qDebug() << "数据库表结构初始化完成";
    }

    qDebug() << "SQLite连接成功，文件路径：" << dbPath;
    return true;
}

void DBHelper::closeConnection()
{
    if (m_db.isOpen()) {
        m_db.close();
    }
}

QSqlDatabase DBHelper::getDatabase()
{
    return m_db;
}

// 初始化SQLite表结构（适配SQLite语法）
// DBHelper.cpp 中 initDatabaseSchema 函数补充检查
bool DBHelper::initDatabaseSchema()
{
    QSqlQuery query(m_db);

    // 1. 创建车型表（示例插入测试数据）
    QString createVehicleModel = R"(
        CREATE TABLE IF NOT EXISTS vehicle_model (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            brand TEXT NOT NULL,
            series TEXT NOT NULL,
            model_year INTEGER NOT NULL,
            model_code TEXT UNIQUE NOT NULL,
            engine_type TEXT DEFAULT '',
            create_time DATETIME DEFAULT CURRENT_TIMESTAMP,
            update_time DATETIME DEFAULT CURRENT_TIMESTAMP
        );
    )";
    if (!query.exec(createVehicleModel)) {
        qDebug() << "创建车型表失败：" << query.lastError().text();
        return false;
    }

    // 插入测试车型数据（确保关联查询有数据）
    query.exec(R"(
        INSERT OR IGNORE INTO vehicle_model (brand, series, model_year, model_code) VALUES
        ('比亚迪', '汉EV', 2024, 'BYD-HAN-2024'),
        ('特斯拉', 'Model 3', 2024, 'TSL-M3-2024');
    )");

    // 2. 创建故障状态表 + 插入测试数据
    QString createFaultStatus = R"(
        CREATE TABLE IF NOT EXISTS fault_status (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            status_code TEXT UNIQUE NOT NULL,
            status_name TEXT NOT NULL,
            sort INTEGER DEFAULT 0,
            is_valid INTEGER DEFAULT 1
        );
    )";
    if (!query.exec(createFaultStatus)) {
        qDebug() << "创建故障状态表失败：" << query.lastError().text();
        return false;
    }
    query.exec(R"(
        INSERT OR IGNORE INTO fault_status (status_code, status_name, sort) VALUES
        ('PENDING', '待排查', 1),
        ('REPAIRED', '已修复', 4);
    )");

    // 3. 创建故障类型表 + 插入测试数据
    QString createFaultType = R"(
        CREATE TABLE IF NOT EXISTS fault_type (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            parent_id INTEGER DEFAULT 0,
            type_name TEXT NOT NULL,
            type_code TEXT UNIQUE NOT NULL,
            is_valid INTEGER DEFAULT 1
        );
    )";
    if (!query.exec(createFaultType)) {
        qDebug() << "创建故障类型表失败：" << query.lastError().text();
        return false;
    }
    query.exec(R"(
        INSERT OR IGNORE INTO fault_type (parent_id, type_name, type_code) VALUES
        (0, '动力系统', 'POWER'),
        (1, '电池故障', 'BATTERY');
    )");

    // 4. 创建故障主表
    QString createFaultInfo = R"(
        CREATE TABLE IF NOT EXISTS fault_info (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            fault_no TEXT UNIQUE NOT NULL,
            vehicle_model_id INTEGER NOT NULL,
            fault_type_id INTEGER NOT NULL,
            fault_status_id INTEGER NOT NULL,
            fault_desc TEXT NOT NULL,
            fault_reason TEXT DEFAULT '',
            solution TEXT DEFAULT '',
            occur_mileage REAL DEFAULT 0.00,
            occur_time DATETIME,
            reporter TEXT DEFAULT '',
            handler TEXT DEFAULT '',
            remark TEXT DEFAULT '',
            create_time DATETIME DEFAULT CURRENT_TIMESTAMP,
            update_time DATETIME DEFAULT CURRENT_TIMESTAMP,
            FOREIGN KEY (vehicle_model_id) REFERENCES vehicle_model(id),
            FOREIGN KEY (fault_type_id) REFERENCES fault_type(id),
            FOREIGN KEY (fault_status_id) REFERENCES fault_status(id)
        );
    )";
    if (!query.exec(createFaultInfo)) {
        qDebug() << "创建故障主表失败：" << query.lastError().text();
        return false;
    }

    // 插入测试故障数据（确保查询有结果）
    query.exec(R"(
        INSERT OR IGNORE INTO fault_info (fault_no, vehicle_model_id, fault_type_id, fault_status_id, fault_desc, occur_mileage, occur_time) VALUES
        ('FAULT-20251229-001', 1, 2, 1, '电池续航骤降', 1200.50, '2025-12-29 10:00:00'),
        ('FAULT-20251229-002', 2, 2, 2, 'Model 3电池报警', 800.00, '2025-12-29 11:00:00');
    )");

    return true;
}
