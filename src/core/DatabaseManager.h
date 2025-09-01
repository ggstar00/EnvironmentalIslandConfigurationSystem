#ifndef DATABASE_MANAGER_H
#define DATABASE_MANAGER_H

#include <QObject>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QSqlRecord>
#include <QDateTime>
#include <QVariantMap>
#include <QVariantList>
#include <QTimer>
#include <QMutex>
#include <memory>

// 数据库类型枚举
enum class DatabaseType {
    PostgreSQL,
    MySQL,
    SQLServer,
    SQLite,
    InfluxDB,      // 时序数据库
    TimescaleDB    // 时序数据库
};

// 数据库配置结构
struct DatabaseConfig {
    DatabaseType type;
    QString host;
    int port;
    QString database;
    QString username;
    QString password;
    QVariantMap options;
};

// 时序数据点结构
struct TimeSeriesData {
    QString tagName;
    QVariant value;
    QDateTime timestamp;
    QVariantMap metadata;
};

class DatabaseManager : public QObject
{
    Q_OBJECT

public:
    explicit DatabaseManager(QObject *parent = nullptr);
    ~DatabaseManager();

    // 初始化和关闭
    bool initialize();
    void shutdown();
    bool isHealthy() const;

    // 数据库连接管理
    bool connectToDatabase(const DatabaseConfig &config);
    void disconnectFromDatabase();
    bool isConnected() const;

    // 关系数据库操作
    bool executeQuery(const QString &sql, const QVariantList &params = QVariantList());
    QVariantList selectQuery(const QString &sql, const QVariantList &params = QVariantList());
    bool insertRecord(const QString &table, const QVariantMap &data);
    bool updateRecord(const QString &table, const QVariantMap &data, const QString &condition);
    bool deleteRecord(const QString &table, const QString &condition);

    // 时序数据库操作
    bool insertTimeSeriesData(const TimeSeriesData &data);
    bool insertTimeSeriesDataBatch(const QList<TimeSeriesData> &dataList);
    QList<TimeSeriesData> queryTimeSeriesData(const QString &tagName, 
                                               const QDateTime &startTime, 
                                               const QDateTime &endTime);

    // 数据库管理
    bool createTables();
    bool backupDatabase(const QString &filePath);
    bool restoreDatabase(const QString &filePath);
    bool optimizeDatabase();

    // 配置管理
    void setDatabaseConfig(const DatabaseConfig &config);
    DatabaseConfig getDatabaseConfig() const;

    // 连接池管理
    QString getConnectionName() const;
    bool testConnection();

signals:
    void connected();
    void disconnected();
    void error(const QString &error);
    void queryExecuted(const QString &sql, qint64 executionTime);

private slots:
    void onConnectionTimeout();

private:
    void setupDatabase();
    void cleanupConnections();
    QString buildConnectionString() const;
    bool createSystemTables();
    bool handleSqlError(const QSqlError &error);

    DatabaseConfig m_config;
    QSqlDatabase m_database;
    QString m_connectionName;
    QTimer* m_connectionTimer;
    mutable QMutex m_mutex;
    bool m_initialized;
    bool m_connected;

    // 系统表SQL
    static const QString CREATE_TAGS_TABLE;
    static const QString CREATE_ALARM_LOG_TABLE;
    static const QString CREATE_OPERATION_LOG_TABLE;
    static const QString CREATE_USER_TABLE;
    static const QString CREATE_PROJECTS_TABLE;
};

#endif // DATABASE_MANAGER_H
