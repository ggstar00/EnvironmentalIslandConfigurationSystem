#include "core/DatabaseManager.h"
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QMutexLocker>
#include <QStandardPaths>
#include <QDir>
#include <QUuid>

// 系统表SQL定义
const QString DatabaseManager::CREATE_TAGS_TABLE = R"(
CREATE TABLE IF NOT EXISTS tags (
    tag_name VARCHAR(255) PRIMARY KEY,
    description TEXT,
    data_type VARCHAR(50),
    address VARCHAR(255),
    device_id VARCHAR(255),
    enabled BOOLEAN DEFAULT true,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    updated_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);
)";

const QString DatabaseManager::CREATE_ALARM_LOG_TABLE = R"(
CREATE TABLE IF NOT EXISTS alarm_log (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    alarm_id VARCHAR(255),
    tag_name VARCHAR(255),
    alarm_type VARCHAR(50),
    severity VARCHAR(20),
    message TEXT,
    trigger_value TEXT,
    current_value TEXT,
    activation_time TIMESTAMP,
    acknowledgment_time TIMESTAMP,
    clear_time TIMESTAMP,
    acknowledged_by VARCHAR(100),
    state VARCHAR(20),
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);
)";

const QString DatabaseManager::CREATE_OPERATION_LOG_TABLE = R"(
CREATE TABLE IF NOT EXISTS operation_log (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    operation_type VARCHAR(50),
    user_name VARCHAR(100),
    target_object VARCHAR(255),
    operation_details TEXT,
    result VARCHAR(20),
    ip_address VARCHAR(45),
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);
)";

const QString DatabaseManager::CREATE_USER_TABLE = R"(
CREATE TABLE IF NOT EXISTS users (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    username VARCHAR(100) UNIQUE,
    password_hash VARCHAR(255),
    full_name VARCHAR(255),
    email VARCHAR(255),
    role VARCHAR(50),
    permissions TEXT,
    last_login TIMESTAMP,
    enabled BOOLEAN DEFAULT true,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    updated_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);
)";

const QString DatabaseManager::CREATE_PROJECTS_TABLE = R"(
CREATE TABLE IF NOT EXISTS projects (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    project_name VARCHAR(255) UNIQUE,
    description TEXT,
    file_path VARCHAR(500),
    version VARCHAR(50),
    created_by VARCHAR(100),
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    updated_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);
)";

DatabaseManager::DatabaseManager(QObject *parent)
    : QObject(parent)
    , m_connectionTimer(new QTimer(this))
    , m_initialized(false)
    , m_connected(false)
{
    m_connectionName = QString("SCADA_DB_%1").arg(QUuid::createUuid().toString());
    
    // 设置连接超时检查
    m_connectionTimer->setInterval(30000); // 30秒检查一次
    connect(m_connectionTimer, &QTimer::timeout, this, &DatabaseManager::onConnectionTimeout);
}

DatabaseManager::~DatabaseManager()
{
    shutdown();
}

bool DatabaseManager::initialize()
{
    if (m_initialized) {
        return true;
    }

    qDebug() << "Initializing DatabaseManager...";

    try {
        // 设置默认配置
        if (m_config.type == DatabaseType::SQLite) {
            m_config.database = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/scada.db";
            qDebug() << "SQLite database path:" << m_config.database;
            QDir().mkpath(QFileInfo(m_config.database).path());
        }

        qDebug() << "Setting up database connection...";
        setupDatabase();
        qDebug() << "Database connection setup complete";
        
        qDebug() << "Creating system tables...";
        if (createSystemTables()) {
            m_initialized = true;
            m_connectionTimer->start();
            qDebug() << "DatabaseManager initialized successfully";
            return true;
        } else {
            qCritical() << "Failed to create system tables";
        }
        
    } catch (const std::exception& e) {
        qCritical() << "Database initialization exception:" << e.what();
        emit error(QString("Database initialization failed: %1").arg(e.what()));
    }

    return false;
}

void DatabaseManager::shutdown()
{
    if (!m_initialized) {
        return;
    }

    qDebug() << "Shutting down DatabaseManager...";
    
    m_connectionTimer->stop();
    cleanupConnections();
    
    m_initialized = false;
    m_connected = false;
    
    qDebug() << "DatabaseManager shutdown complete";
}

bool DatabaseManager::isHealthy() const
{
    QMutexLocker locker(&m_mutex);
    return m_initialized && m_connected && m_database.isValid() && m_database.isOpen();
}

bool DatabaseManager::connectToDatabase(const DatabaseConfig &config)
{
    QMutexLocker locker(&m_mutex);
    
    qDebug() << "Connecting to database...";
    m_config = config;
    
    if (m_database.isOpen()) {
        qDebug() << "Closing existing database connection";
        m_database.close();
    }

    QString driverName;
    switch (config.type) {
        case DatabaseType::PostgreSQL:
            driverName = "QPSQL";
            break;
        case DatabaseType::MySQL:
            driverName = "QMYSQL";
            break;
        case DatabaseType::SQLServer:
            driverName = "QODBC";
            break;
        case DatabaseType::SQLite:
            driverName = "QSQLITE";
            qDebug() << "Using SQLite driver for database:" << config.database;
            break;
        default:
            qCritical() << "Unsupported database type";
            emit error("Unsupported database type");
            return false;
    }

    qDebug() << "Adding database with driver:" << driverName;
    m_database = QSqlDatabase::addDatabase(driverName, m_connectionName);
    
    if (config.type == DatabaseType::SQLite) {
        qDebug() << "Setting SQLite database name:" << config.database;
        m_database.setDatabaseName(config.database);
    } else {
        m_database.setHostName(config.host);
        m_database.setPort(config.port);
        m_database.setDatabaseName(config.database);
        m_database.setUserName(config.username);
        m_database.setPassword(config.password);
    }

    // 设置连接选项
    for (auto it = config.options.begin(); it != config.options.end(); ++it) {
        m_database.setConnectOptions(QString("%1=%2").arg(it.key(), it.value().toString()));
    }

    qDebug() << "Opening database connection...";
    if (m_database.open()) {
        m_connected = true;
        emit connected();
        qDebug() << "Database connected successfully";
        return true;
    } else {
        qCritical() << "Failed to open database:" << m_database.lastError().text();
        handleSqlError(m_database.lastError());
        return false;
    }
}

void DatabaseManager::disconnectFromDatabase()
{
    QMutexLocker locker(&m_mutex);
    
    if (m_database.isOpen()) {
        m_database.close();
    }
    
    m_connected = false;
    emit disconnected();
}

bool DatabaseManager::isConnected() const
{
    QMutexLocker locker(&m_mutex);
    return m_connected && m_database.isOpen();
}

bool DatabaseManager::executeQuery(const QString &sql, const QVariantList &params)
{
    if (!isConnected()) {
        return false;
    }

    QSqlQuery query(m_database);
    if (!query.prepare(sql)) {
        return false;
    }
    
    for (const auto &param : params) {
        query.addBindValue(param);
    }

    return query.exec();
}

QVariantList DatabaseManager::selectQuery(const QString &sql, const QVariantList &params)
{
    QMutexLocker locker(&m_mutex);
    QVariantList results;
    
    if (!isConnected()) {
        emit error("Database not connected");
        return results;
    }

    QSqlQuery query(m_database);
    query.prepare(sql);
    
    for (const auto &param : params) {
        query.addBindValue(param);
    }

    qint64 startTime = QDateTime::currentMSecsSinceEpoch();
    if (query.exec()) {
        qint64 executionTime = QDateTime::currentMSecsSinceEpoch() - startTime;
        emit queryExecuted(sql, executionTime);
        
        while (query.next()) {
            QVariantMap row;
            QSqlRecord record = query.record();
            for (int i = 0; i < record.count(); ++i) {
                row[record.fieldName(i)] = query.value(i);
            }
            results.append(row);
        }
    } else {
        handleSqlError(query.lastError());
    }

    return results;
}

bool DatabaseManager::insertRecord(const QString &table, const QVariantMap &data)
{
    if (data.isEmpty()) {
        return false;
    }

    QStringList columns = data.keys();
    QStringList placeholders;
    for (int i = 0; i < columns.size(); ++i) {
        placeholders << "?";
    }

    QString sql = QString("INSERT INTO %1 (%2) VALUES (%3)")
                      .arg(table, columns.join(", "), placeholders.join(", "));

    QVariantList values;
    for (const QString &column : columns) {
        values << data[column];
    }

    return executeQuery(sql, values);
}

bool DatabaseManager::updateRecord(const QString &table, const QVariantMap &data, const QString &condition)
{
    if (data.isEmpty()) {
        return false;
    }

    QStringList setParts;
    QVariantList values;
    
    for (auto it = data.begin(); it != data.end(); ++it) {
        setParts << QString("%1 = ?").arg(it.key());
        values << it.value();
    }

    QString sql = QString("UPDATE %1 SET %2").arg(table, setParts.join(", "));
    if (!condition.isEmpty()) {
        sql += " WHERE " + condition;
    }

    return executeQuery(sql, values);
}

bool DatabaseManager::deleteRecord(const QString &table, const QString &condition)
{
    QString sql = QString("DELETE FROM %1").arg(table);
    if (!condition.isEmpty()) {
        sql += " WHERE " + condition;
    }

    return executeQuery(sql);
}

void DatabaseManager::setupDatabase()
{
    // 默认使用SQLite进行开发
    DatabaseConfig defaultConfig;
    defaultConfig.type = DatabaseType::SQLite;
    defaultConfig.database = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/scada.db";
    
    connectToDatabase(defaultConfig);
}

void DatabaseManager::cleanupConnections()
{
    if (m_database.isOpen()) {
        m_database.close();
    }
    
    QSqlDatabase::removeDatabase(m_connectionName);
}

bool DatabaseManager::createSystemTables()
{
    qDebug() << "Starting to create system tables...";
    
    // 简化的表创建过程，避免复杂的SQL导致卡住
    QStringList simpleTables = {
        "CREATE TABLE IF NOT EXISTS tags (tag_name TEXT PRIMARY KEY, description TEXT, data_type TEXT, address TEXT, device_id TEXT, enabled INTEGER DEFAULT 1)",
        "CREATE TABLE IF NOT EXISTS alarm_log (id INTEGER PRIMARY KEY AUTOINCREMENT, alarm_id TEXT, tag_name TEXT, message TEXT, created_at TEXT)",
        "CREATE TABLE IF NOT EXISTS operation_log (id INTEGER PRIMARY KEY AUTOINCREMENT, operation_type TEXT, user_name TEXT, created_at TEXT)",
        "CREATE TABLE IF NOT EXISTS users (id INTEGER PRIMARY KEY AUTOINCREMENT, username TEXT UNIQUE, password_hash TEXT, role TEXT, enabled INTEGER DEFAULT 1)",
        "CREATE TABLE IF NOT EXISTS projects (id INTEGER PRIMARY KEY AUTOINCREMENT, project_name TEXT UNIQUE, description TEXT, file_path TEXT, created_at TEXT)"
    };

    for (int i = 0; i < simpleTables.size(); ++i) {
        const QString &tableSql = simpleTables[i];
        qDebug() << "Creating table" << (i+1) << "of" << simpleTables.size();
        
        if (!executeQuery(tableSql)) {
            qCritical() << "Failed to create table" << (i+1);
            return false;
        }
        qDebug() << "Table" << (i+1) << "created successfully";
    }

    qDebug() << "All system tables created successfully";
    return true;
}

bool DatabaseManager::handleSqlError(const QSqlError &sqlError)
{
    if (sqlError.isValid()) {
        QString errorMsg = QString("SQL Error: %1").arg(sqlError.text());
        qCritical() << errorMsg;
        emit error(errorMsg);
        return false;
    }
    return true;
}

void DatabaseManager::onConnectionTimeout()
{
    // 检查连接状态
    if (!testConnection()) {
        qWarning() << "Database connection lost, attempting to reconnect...";
        
        if (connectToDatabase(m_config)) {
            qInfo() << "Database reconnected successfully";
        } else {
            emit error("Failed to reconnect to database");
        }
    }
}

bool DatabaseManager::testConnection()
{
    QMutexLocker locker(&m_mutex);
    
    if (!m_database.isOpen()) {
        return false;
    }

    QSqlQuery query("SELECT 1", m_database);
    return query.exec();
}
