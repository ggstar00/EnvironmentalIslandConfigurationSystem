#include "modules/communication/CommunicationManager.h"
#include "modules/communication/drivers/ModbusDriver.h"
#include "modules/communication/drivers/OPCUADriver.h"
#include "modules/communication/drivers/MQTTDriver.h"
#include <QDebug>

CommunicationManager::CommunicationManager(QObject *parent)
    : QObject(parent)
    , m_masterScanTimer(new QTimer(this))
    , m_initialized(false)
    , m_scanning(false)
{
    m_masterScanTimer->setInterval(1000); // 1秒主扫描周期
    connect(m_masterScanTimer, &QTimer::timeout, this, &CommunicationManager::onScanTimerTimeout);
}

CommunicationManager::~CommunicationManager()
{
    shutdown();
}

bool CommunicationManager::initialize()
{
    if (m_initialized) {
        return true;
    }
    
    qDebug() << "Initializing CommunicationManager...";
    
    setupDrivers();
    
    m_initialized = true;
    qDebug() << "CommunicationManager initialized successfully";
    return true;
}

void CommunicationManager::shutdown()
{
    if (!m_initialized) {
        return;
    }
    
    qDebug() << "Shutting down CommunicationManager...";
    
    stopScanning();
    cleanupDrivers();
    
    m_initialized = false;
    qDebug() << "CommunicationManager shutdown complete";
}

bool CommunicationManager::isHealthy() const
{
    return m_initialized;
}

bool CommunicationManager::addDevice(const DeviceConfig &config)
{
    QMutexLocker locker(&m_mutex);
    
    if (m_devices.contains(config.deviceId)) {
        return false; // 设备已存在
    }
    
    m_devices[config.deviceId] = config;
    
    // 创建对应的驱动
    // TODO: 实现驱动创建逻辑
    
    return true;
}

bool CommunicationManager::removeDevice(const QString &deviceId)
{
    QMutexLocker locker(&m_mutex);
    
    if (!m_devices.contains(deviceId)) {
        return false;
    }
    
    // 停止扫描该设备
    if (m_scanTimers.contains(deviceId)) {
        m_scanTimers[deviceId]->stop();
        delete m_scanTimers[deviceId];        m_scanTimers.remove(deviceId);
    }
    
    // 移除驱动（使用erase而不是remove）
    auto it = m_drivers.find(deviceId);
    if (it != m_drivers.end()) {
        m_drivers.erase(it);
    }
    
    m_devices.remove(deviceId);
    return true;
}

bool CommunicationManager::addDataPoint(const QString &deviceId, const DataPoint &dataPoint)
{
    QMutexLocker locker(&m_mutex);
    
    if (!m_devices.contains(deviceId)) {
        return false; // 设备不存在
    }
    
    m_dataPoints[dataPoint.tagName] = dataPoint;
    return true;
}

bool CommunicationManager::readData(const QString &tagName)
{
    // TODO: 实现单个数据点读取
    return false;
}

bool CommunicationManager::writeData(const QString &tagName, const QVariant &value)
{
    // TODO: 实现单个数据点写入
    emit dataWritten(tagName, value, false);
    return false;
}

void CommunicationManager::startScanning()
{
    if (!m_scanning) {
        m_scanning = true;
        m_masterScanTimer->start();
        qDebug() << "Communication scanning started";
    }
}

void CommunicationManager::stopScanning()
{
    if (m_scanning) {
        m_scanning = false;
        m_masterScanTimer->stop();
        
        // 停止所有设备扫描定时器
        for (auto timer : m_scanTimers) {
            timer->stop();
        }
        
        qDebug() << "Communication scanning stopped";
    }
}

bool CommunicationManager::isScanning() const
{
    return m_scanning;
}

QVariantMap CommunicationManager::getStatistics() const
{
    QVariantMap stats;
    stats["totalReads"] = static_cast<qint64>(m_statistics.totalReads);
    stats["totalWrites"] = static_cast<qint64>(m_statistics.totalWrites);
    stats["failedReads"] = static_cast<qint64>(m_statistics.failedReads);
    stats["failedWrites"] = static_cast<qint64>(m_statistics.failedWrites);
    stats["lastUpdate"] = m_statistics.lastUpdate;
    return stats;
}

void CommunicationManager::setupDrivers()
{
    // TODO: 设置驱动程序
}

void CommunicationManager::cleanupDrivers()
{
    m_drivers.clear();
    
    for (auto timer : m_scanTimers) {
        timer->stop();
        delete timer;
    }
    m_scanTimers.clear();
}

void CommunicationManager::onScanTimerTimeout()
{
    // 主扫描定时器处理
    updateStatistics();
    emit statisticsUpdated();
}

void CommunicationManager::onDriverDataReceived(const QString &tagName, const QVariant &value, const QDateTime &timestamp)
{
    emit dataReceived(tagName, value, timestamp);
    m_statistics.totalReads++;
}

void CommunicationManager::onDriverError(const QString &error)
{
    emit this->error(error);
    m_statistics.failedReads++;
}

void CommunicationManager::onDriverConnected()
{
    // TODO: 处理驱动连接
}

void CommunicationManager::onDriverDisconnected()
{
    // TODO: 处理驱动断开
}

void CommunicationManager::updateStatistics()
{
    m_statistics.lastUpdate = QDateTime::currentDateTime();
}
