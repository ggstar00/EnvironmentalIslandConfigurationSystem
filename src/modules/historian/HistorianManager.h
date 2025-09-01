#ifndef HISTORIAN_MANAGER_H
#define HISTORIAN_MANAGER_H

#include <QObject>
#include <QMap>
#include <QDateTime>
#include <QVariant>
#include <QTimer>
#include <QMutex>
#include <QThread>
#include <memory>

// 历史数据存储类型
enum class StorageType {
    SQLite,
    PostgreSQL,
    MySQL,
    SQLServer,
    InfluxDB,
    TimescaleDB
};

// 数据压缩算法
enum class CompressionType {
    None,
    Deflate,     // 变化存储
    Swinging,    // 摆动门压缩
    Deadband,    // 死区压缩
    BoxCar,      // 盒车压缩
    Custom       // 自定义压缩
};

// 历史数据配置
struct HistorianConfig {
    QString tagName;
    QString description;
    bool enabled;
    
    // 采集配置
    int scanRate;           // 扫描周期(毫秒)
    CompressionType compression;
    double compressionDeviation; // 压缩偏差
    int compressionTimeout;      // 压缩超时(秒)
    
    // 存储配置
    StorageType storageType;
    int retentionDays;      // 保留天数
    bool archiveEnabled;    // 归档功能
    QString archivePath;    // 归档路径
    
    // 质量控制
    bool qualityFilter;     // 质量过滤
    double minValue;        // 最小值
    double maxValue;        // 最大值
    double changeThreshold; // 变化阈值
};

// 历史数据点
struct HistoricalData {
    QString tagName;
    QVariant value;
    QVariant quality;
    QDateTime timestamp;
    QVariantMap annotations; // 注释信息
};

// 查询条件
struct QueryCondition {
    QString tagName;
    QDateTime startTime;
    QDateTime endTime;
    int maxPoints;          // 最大点数
    int interval;           // 采样间隔(秒)
    QString aggregation;    // 聚合方式(avg, min, max, sum, count)
    QVariantMap filters;    // 过滤条件
};

// 统计信息
struct HistorianStatistics {
    qint64 totalPoints;
    qint64 pointsToday;
    qint64 storageSize;     // 存储大小(字节)
    double compressionRatio;
    QDateTime oldestData;
    QDateTime newestData;
    QMap<QString, qint64> pointsByTag;
};

class HistorianManager : public QObject
{
    Q_OBJECT

public:
    explicit HistorianManager(QObject *parent = nullptr);
    ~HistorianManager();

    // 初始化和关闭
    bool initialize();
    void shutdown();
    bool isHealthy() const;

    // 配置管理
    bool addHistorianConfig(const HistorianConfig &config);
    bool removeHistorianConfig(const QString &tagName);
    bool updateHistorianConfig(const HistorianConfig &config);
    QList<HistorianConfig> getHistorianConfigs() const;
    HistorianConfig getHistorianConfig(const QString &tagName) const;

    // 数据采集控制
    bool enableDataCollection(const QString &tagName);
    bool disableDataCollection(const QString &tagName);
    bool isDataCollectionEnabled(const QString &tagName) const;
    void startDataCollection();
    void stopDataCollection();    // 数据写入
    bool insertData(const HistoricalData &data);
    bool insertDataBatch(const QList<HistoricalData> &dataList);
    void storeData(const QString &tagName, const QVariant &value, const QDateTime &timestamp);
    
    // 数据查询
    QList<HistoricalData> queryData(const QueryCondition &condition);
    QVariantList queryData(const QString &tagName, const QDateTime &startTime, const QDateTime &endTime);
    QList<HistoricalData> queryRawData(const QString &tagName, const QDateTime &startTime, const QDateTime &endTime);
    QList<HistoricalData> queryInterpolatedData(const QString &tagName, const QDateTime &startTime, const QDateTime &endTime, int interval);
    QList<HistoricalData> queryAggregatedData(const QString &tagName, const QDateTime &startTime, const QDateTime &endTime, const QString &aggregation, int interval);

    // 数据导出
    bool exportToCSV(const QueryCondition &condition, const QString &filePath);
    bool exportToExcel(const QueryCondition &condition, const QString &filePath);
    bool exportToJSON(const QueryCondition &condition, const QString &filePath);

    // 数据管理
    bool deleteData(const QString &tagName, const QDateTime &startTime, const QDateTime &endTime);
    bool archiveData(const QString &tagName, const QDateTime &beforeTime);
    bool optimizeStorage();
    bool rebuildIndex();

    // 统计信息
    HistorianStatistics getStatistics() const;
    QVariantMap getTagStatistics(const QString &tagName) const;
    qint64 getStorageSize() const;
    double getCompressionRatio() const;

    // 数据库设置
    void setStorageConfig(StorageType type, const QVariantMap &config);
    QVariantMap getStorageConfig() const;

signals:
    void dataInserted(const HistoricalData &data);
    void dataDeleted(const QString &tagName, const QDateTime &startTime, const QDateTime &endTime);
    void statisticsUpdated();
    void storageOptimized();
    void error(const QString &error);

private Q_SLOTS:
    void onDataReceived(const QString &tagName, const QVariant &value, const QDateTime &timestamp);
    void onCompressionTimerTimeout();
    void onArchiveTimerTimeout();
    void onStatisticsTimerTimeout();

private:
    void setupStorage();
    void cleanupStorage();
    void setupCompression();
    void setupArchiving();
    
    // 数据压缩
    bool shouldCompressData(const QString &tagName, const HistoricalData &newData);
    QList<HistoricalData> compressData(const QString &tagName, const QList<HistoricalData> &dataList);
    QList<HistoricalData> deflateCompress(const QList<HistoricalData> &dataList, double deviation);
    QList<HistoricalData> swingingDoorCompress(const QList<HistoricalData> &dataList, double deviation);
    QList<HistoricalData> deadbandCompress(const QList<HistoricalData> &dataList, double deviation);
    
    // 数据存储
    bool storeToDatabase(const HistoricalData &data);
    bool storeToTimeSeries(const HistoricalData &data);
    
    // 数据查询优化
    QList<HistoricalData> optimizedQuery(const QueryCondition &condition);
    QList<HistoricalData> performAggregation(const QList<HistoricalData> &dataList, const QString &aggregation, int interval);
    
    // 归档管理
    void performArchiving();
    bool archiveToFile(const QString &tagName, const QList<HistoricalData> &dataList, const QString &filePath);
    
    QMap<QString, HistorianConfig> m_configs;
    QMap<QString, QList<HistoricalData>> m_compressionBuffers;
    QMap<QString, HistoricalData> m_lastValues;
    
    QTimer* m_compressionTimer;
    QTimer* m_archiveTimer;
    QTimer* m_statisticsTimer;
    
    QMutex m_mutex;
    bool m_initialized;
    bool m_dataCollectionEnabled;
    
    // 存储配置
    StorageType m_storageType;
    QVariantMap m_storageConfig;
    
    // 数据库连接
    class QSqlDatabase* m_database;
    
    // 时序数据库连接
    class InfluxDBClient* m_influxClient;
    
    // 统计信息
    mutable HistorianStatistics m_statistics;
    QDateTime m_lastStatisticsUpdate;
    
    // 线程池
    class QThreadPool* m_threadPool;
};

// 数据写入任务
class DataWriteTask : public QObject
{
    Q_OBJECT

public:
    DataWriteTask(const HistoricalData &data, HistorianManager* manager);
    void run();

signals:
    void finished(bool success);

private:
    HistoricalData m_data;
    HistorianManager* m_manager;
};

#endif // HISTORIAN_MANAGER_H
