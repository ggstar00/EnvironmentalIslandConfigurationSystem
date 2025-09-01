#ifndef APPLICATION_MANAGER_H
#define APPLICATION_MANAGER_H

#include <QApplication>
#include <QObject>
#include <QMap>
#include <QTimer>
#include <QSettings>
#include <memory>

class DatabaseManager;
class CommunicationManager;
class HistorianManager;
class AlarmManager;
class ReverseControlManager;
class AlgorithmScheduler;

enum class SystemModule {
    Database,
    Communication,
    Historian,
    Alarm,
    ReverseControl,
    Algorithm,
    Designer,
    Reporting
};

class ApplicationManager : public QObject
{
    Q_OBJECT

public:
    explicit ApplicationManager(QObject *parent = nullptr);
    ~ApplicationManager();

    // 系统生命周期管理
    bool initialize();
    void shutdown();
    bool isInitialized() const { return m_initialized; }

    // 模块管理
    bool loadModule(SystemModule module);
    bool unloadModule(SystemModule module);
    QObject* getModule(SystemModule module) const;

    // 配置管理
    void setConfigValue(const QString &key, const QVariant &value);
    QVariant getConfigValue(const QString &key, const QVariant &defaultValue = QVariant()) const;

    // 状态监控
    void startSystemMonitor();
    void stopSystemMonitor();

    // 单例模式
    static ApplicationManager* instance();

signals:
    void systemInitialized();
    void systemShutdown();
    void moduleLoaded(SystemModule module);
    void moduleUnloaded(SystemModule module);
    void systemError(const QString &error);
    void systemStatusChanged(bool healthy);

private Q_SLOTS:
    void onSystemMonitorTimeout();
    void onModuleError(const QString &error);

private:
    void setupModules();
    void cleanupModules();
    bool checkSystemHealth();

    static ApplicationManager* s_instance;
    
    bool m_initialized;
    QMap<SystemModule, QObject*> m_modules;
    QTimer* m_systemMonitor;
    QSettings* m_settings;
    
    // 核心模块指针
    std::unique_ptr<DatabaseManager> m_databaseManager;
    std::unique_ptr<CommunicationManager> m_communicationManager;
    std::unique_ptr<HistorianManager> m_historianManager;
    std::unique_ptr<AlarmManager> m_alarmManager;
    std::unique_ptr<ReverseControlManager> m_reverseControlManager;
    std::unique_ptr<AlgorithmScheduler> m_algorithmScheduler;
};

#endif // APPLICATION_MANAGER_H
