#include "ApplicationManager.h"
#include "DatabaseManager.h"
#include "../modules/communication/CommunicationManager.h"
#include "../modules/historian/HistorianManager.h"
#include "../modules/alarm/AlarmManager.h"
#include "../modules/control/ReverseControlManager.h"
#include "../modules/algorithm/AlgorithmScheduler.h"

#include <QDebug>
#include <QStandardPaths>
#include <QDir>
#include <QCoreApplication>

ApplicationManager* ApplicationManager::s_instance = nullptr;

ApplicationManager::ApplicationManager(QObject *parent)
    : QObject(parent)
    , m_initialized(false)
    , m_systemMonitor(new QTimer(this))
    , m_settings(nullptr)
{
    s_instance = this;
    
    // 初始化配置
    QString configPath = QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation);
    QDir().mkpath(configPath);
    m_settings = new QSettings(configPath + "/config.ini", QSettings::IniFormat, this);
    
    // 设置系统监控定时器
    m_systemMonitor->setInterval(5000); // 5秒检查一次
    connect(m_systemMonitor, &QTimer::timeout, this, &ApplicationManager::onSystemMonitorTimeout);
}

ApplicationManager::~ApplicationManager()
{
    shutdown();
    s_instance = nullptr;
}

ApplicationManager* ApplicationManager::instance()
{
    return s_instance;
}

bool ApplicationManager::initialize()
{
    if (m_initialized) {
        return true;
    }

    qDebug() << "Initializing Industrial SCADA System...";    try {
        // 创建核心模块
        qDebug() << "Creating core modules...";
        setupModules();
        qDebug() << "Core modules created successfully";
        
        // 初始化数据库管理器
        qDebug() << "Initializing database manager...";
        if (!m_databaseManager->initialize()) {
            throw std::runtime_error("Failed to initialize database manager");
        }
        qDebug() << "Database manager initialized";
        
        // 初始化通讯管理器
        qDebug() << "Initializing communication manager...";
        if (!m_communicationManager->initialize()) {
            throw std::runtime_error("Failed to initialize communication manager");
        }
        qDebug() << "Communication manager initialized";
        
        // 初始化历史数据管理器
        qDebug() << "Initializing historian manager...";
        if (!m_historianManager->initialize()) {
            throw std::runtime_error("Failed to initialize historian manager");
        }
        qDebug() << "Historian manager initialized";
        
        // 初始化报警管理器
        qDebug() << "Initializing alarm manager...";
        if (!m_alarmManager->initialize()) {
            throw std::runtime_error("Failed to initialize alarm manager");
        }
        qDebug() << "Alarm manager initialized";
        
        // 初始化反向控制管理器
        qDebug() << "Initializing reverse control manager...";
        if (!m_reverseControlManager->initialize()) {
            throw std::runtime_error("Failed to initialize reverse control manager");
        }
        qDebug() << "Reverse control manager initialized";        
        // 初始化算法调度器
        qDebug() << "Initializing algorithm scheduler...";
        if (!m_algorithmScheduler->initialize()) {
            throw std::runtime_error("Failed to initialize algorithm scheduler");
        }
        qDebug() << "Algorithm scheduler initialized";
        
        m_initialized = true;
        qDebug() << "Starting system monitor...";
        startSystemMonitor();
        qDebug() << "System monitor started";
          emit systemInitialized();
        qDebug() << "System initialized successfully";
        
        return true;
        
    } catch (const std::exception& e) {
        qCritical() << "System initialization failed:" << e.what();
        emit systemError(QString("System initialization failed: %1").arg(e.what()));
        shutdown();
        return false;
    }
}

void ApplicationManager::shutdown()
{
    if (!m_initialized) {
        return;
    }
    
    qDebug() << "Shutting down Industrial SCADA System...";
    
    stopSystemMonitor();
    cleanupModules();
    
    m_initialized = false;
    emit systemShutdown();
    
    qDebug() << "System shutdown complete";
}

bool ApplicationManager::loadModule(SystemModule module)
{
    if (m_modules.contains(module)) {
        return true; // Already loaded
    }
    
    QObject* moduleObj = nullptr;
    
    switch (module) {
        case SystemModule::Database:
            moduleObj = m_databaseManager.get();
            break;
        case SystemModule::Communication:
            moduleObj = m_communicationManager.get();
            break;
        case SystemModule::Historian:
            moduleObj = m_historianManager.get();
            break;
        case SystemModule::Alarm:
            moduleObj = m_alarmManager.get();
            break;
        case SystemModule::ReverseControl:
            moduleObj = m_reverseControlManager.get();
            break;
        case SystemModule::Algorithm:
            moduleObj = m_algorithmScheduler.get();
            break;
        default:
            qWarning() << "Unknown module type:" << static_cast<int>(module);
            return false;
    }
    
    if (moduleObj) {
        m_modules[module] = moduleObj;
        emit moduleLoaded(module);
        return true;
    }
    
    return false;
}

bool ApplicationManager::unloadModule(SystemModule module)
{
    if (!m_modules.contains(module)) {
        return true; // Already unloaded
    }
    
    m_modules.remove(module);
    emit moduleUnloaded(module);
    return true;
}

QObject* ApplicationManager::getModule(SystemModule module) const
{
    return m_modules.value(module, nullptr);
}

void ApplicationManager::setConfigValue(const QString &key, const QVariant &value)
{
    if (m_settings) {
        m_settings->setValue(key, value);
        m_settings->sync();
    }
}

QVariant ApplicationManager::getConfigValue(const QString &key, const QVariant &defaultValue) const
{
    if (m_settings) {
        return m_settings->value(key, defaultValue);
    }
    return defaultValue;
}

void ApplicationManager::startSystemMonitor()
{
    if (!m_systemMonitor->isActive()) {
        m_systemMonitor->start();
    }
}

void ApplicationManager::stopSystemMonitor()
{
    if (m_systemMonitor->isActive()) {
        m_systemMonitor->stop();
    }
}

void ApplicationManager::setupModules()
{
    // 创建核心模块实例
    m_databaseManager = std::make_unique<DatabaseManager>(this);
    m_communicationManager = std::make_unique<CommunicationManager>(this);
    m_historianManager = std::make_unique<HistorianManager>(this);
    m_alarmManager = std::make_unique<AlarmManager>(this);
    m_reverseControlManager = std::make_unique<ReverseControlManager>(this);
    m_algorithmScheduler = std::make_unique<AlgorithmScheduler>(this);
    
    // 连接错误信号
    connect(m_databaseManager.get(), &DatabaseManager::error, this, &ApplicationManager::onModuleError);
    connect(m_communicationManager.get(), &CommunicationManager::error, this, &ApplicationManager::onModuleError);
    connect(m_historianManager.get(), &HistorianManager::error, this, &ApplicationManager::onModuleError);
    connect(m_alarmManager.get(), &AlarmManager::error, this, &ApplicationManager::onModuleError);
    connect(m_reverseControlManager.get(), &ReverseControlManager::error, this, &ApplicationManager::onModuleError);
    connect(m_algorithmScheduler.get(), &AlgorithmScheduler::error, this, &ApplicationManager::onModuleError);
    
    // 加载模块
    loadModule(SystemModule::Database);
    loadModule(SystemModule::Communication);
    loadModule(SystemModule::Historian);
    loadModule(SystemModule::Alarm);
    loadModule(SystemModule::ReverseControl);
    loadModule(SystemModule::Algorithm);
}

void ApplicationManager::cleanupModules()
{
    // 停止所有模块
    if (m_algorithmScheduler) {
        m_algorithmScheduler->shutdown();
    }
    if (m_reverseControlManager) {
        m_reverseControlManager->shutdown();
    }
    if (m_alarmManager) {
        m_alarmManager->shutdown();
    }
    if (m_historianManager) {
        m_historianManager->shutdown();
    }
    if (m_communicationManager) {
        m_communicationManager->shutdown();
    }
    if (m_databaseManager) {
        m_databaseManager->shutdown();
    }
    
    // 清空模块映射
    m_modules.clear();
}

bool ApplicationManager::checkSystemHealth()
{
    // 检查各个模块的健康状态
    bool healthy = true;
    
    if (m_databaseManager && !m_databaseManager->isHealthy()) {
        healthy = false;
    }
    if (m_communicationManager && !m_communicationManager->isHealthy()) {
        healthy = false;
    }
    if (m_historianManager && !m_historianManager->isHealthy()) {
        healthy = false;
    }
    if (m_alarmManager && !m_alarmManager->isHealthy()) {
        healthy = false;
    }
    if (m_reverseControlManager && !m_reverseControlManager->isHealthy()) {
        healthy = false;
    }
    if (m_algorithmScheduler && !m_algorithmScheduler->isHealthy()) {
        healthy = false;
    }
    
    return healthy;
}

void ApplicationManager::onSystemMonitorTimeout()
{
    bool healthy = checkSystemHealth();
    emit systemStatusChanged(healthy);
    
    if (!healthy) {
        qWarning() << "System health check failed";
    }
}

void ApplicationManager::onModuleError(const QString &error)
{
    QObject* sender = this->sender();
    QString moduleName = sender ? sender->metaObject()->className() : "Unknown";
    
    QString fullError = QString("[%1] %2").arg(moduleName, error);
    qCritical() << fullError;
    emit systemError(fullError);
}
