#ifndef COMMUNICATION_MANAGER_H
#define COMMUNICATION_MANAGER_H

#include <QObject>
#include <QMap>
#include <QTimer>
#include <QVariant>
#include <QMetaType>
#include <QDateTime>
#include <QMutex>
#include <memory>
#include <map>
#include <QString>

#include "core/CommonTypes.h"
#include "CommunicationDriver.h"

// 数据点定义
struct DataPoint {
    QString tagName;          // 标签名
    QString address;          // 设备地址
    QMetaType::Type dataType;  // 数据类型
    QVariant value;           // 当前值
    QVariant quality;         // 数据质量
    QDateTime timestamp;      // 时间戳
    bool isWritable;          // 是否可写
    QString description;      // 描述
    QVariantMap properties;   // 扩展属性
};

// 设备配置
struct DeviceConfig {
    QString deviceId;
    QString deviceName;
    ProtocolType protocol;
    QString connectionString;
    int scanRate;             // 扫描周期(ms)
    bool enabled;
    QVariantMap parameters;
};

// 前向声明
class CommunicationDriver;

class CommunicationManager : public QObject
{
    Q_OBJECT

public:
    explicit CommunicationManager(QObject *parent = nullptr);
    ~CommunicationManager();

    // 初始化和关闭
    bool initialize();
    void shutdown();
    bool isHealthy() const;

    // 设备管理
    bool addDevice(const DeviceConfig &config);
    bool removeDevice(const QString &deviceId);
    bool updateDevice(const DeviceConfig &config);
    QList<DeviceConfig> getDevices() const;
    DeviceConfig getDevice(const QString &deviceId) const;

    // 数据点管理
    bool addDataPoint(const QString &deviceId, const DataPoint &dataPoint);
    bool removeDataPoint(const QString &tagName);
    bool updateDataPoint(const DataPoint &dataPoint);
    QList<DataPoint> getDataPoints() const;
    DataPoint getDataPoint(const QString &tagName) const;

    // 数据读写
    bool readData(const QString &tagName);
    bool readDataBatch(const QStringList &tagNames);
    bool writeData(const QString &tagName, const QVariant &value);
    bool writeDataBatch(const QMap<QString, QVariant> &data);

    // 连接管理
    bool connectDevice(const QString &deviceId);
    bool disconnectDevice(const QString &deviceId);
    bool isDeviceConnected(const QString &deviceId) const;

    // 扫描控制
    void startScanning();
    void stopScanning();
    bool isScanning() const;
    void setScanRate(const QString &deviceId, int scanRate);

    // 统计信息
    QVariantMap getStatistics() const;
    QVariantMap getDeviceStatistics(const QString &deviceId) const;

signals:
    void dataReceived(const QString &tagName, const QVariant &value, const QDateTime &timestamp);
    void dataWritten(const QString &tagName, const QVariant &value, bool success);
    void deviceConnected(const QString &deviceId);
    void deviceDisconnected(const QString &deviceId);
    void error(const QString &error);
    void statisticsUpdated();

private Q_SLOTS:
    void onScanTimerTimeout();
    void onDriverDataReceived(const QString &tagName, const QVariant &value, const QDateTime &timestamp);
    void onDriverError(const QString &error);
    void onDriverConnected();
    void onDriverDisconnected();

private:
    void setupDrivers();
    void cleanupDrivers();
    CommunicationDriver* createDriver(ProtocolType protocol);
    void scanDeviceData(const QString &deviceId);
    void updateStatistics();    QMap<QString, DeviceConfig> m_devices;
    QMap<QString, DataPoint> m_dataPoints;
    std::map<QString, std::unique_ptr<CommunicationDriver>> m_drivers;
    QMap<QString, QTimer*> m_scanTimers;
    
    QTimer* m_masterScanTimer;
    QMutex m_mutex;
    bool m_initialized;
    bool m_scanning;
    
    // 统计信息
    struct Statistics {
        qint64 totalReads;
        qint64 totalWrites;
        qint64 failedReads;
        qint64 failedWrites;
        QDateTime lastUpdate;
    } m_statistics;
};

#endif // COMMUNICATION_MANAGER_H
