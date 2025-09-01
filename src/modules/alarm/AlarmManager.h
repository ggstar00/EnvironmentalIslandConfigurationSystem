#ifndef ALARM_MANAGER_H
#define ALARM_MANAGER_H

#include <QObject>
#include <QMap>
#include <QDateTime>
#include <QVariant>
#include <QTimer>
#include <QMutex>
#include <QSoundEffect>
#include <memory>

// 报警类型
enum class AlarmType {
    HighAlarm,      // 高报警
    HighHighAlarm,  // 高高报警
    LowAlarm,       // 低报警
    LowLowAlarm,    // 低低报警
    StateAlarm,     // 状态报警
    CommunicationAlarm, // 通讯报警
    SystemAlarm,    // 系统报警
    CustomAlarm     // 自定义报警
};

// 报警等级
enum class AlarmSeverity {
    Critical = 1,   // 严重
    Major = 2,      // 主要
    Minor = 3,      // 次要
    Warning = 4,    // 警告
    Info = 5        // 信息
};

// 报警状态
enum class AlarmState {
    Normal,         // 正常
    Active,         // 激活
    Acknowledged,   // 已确认
    Suppressed,     // 已抑制
    Cleared         // 已清除
};

// 前向声明
struct AlarmRule {
    QString tagName;
    AlarmType type;
    double threshold;
    AlarmSeverity severity;
};

struct AlarmConfig;

// 报警配置
struct AlarmConfig {
    QString alarmId;
    QString tagName;        // 监控的数据点
    QString description;
    AlarmType type;
    AlarmSeverity severity;
    bool enabled;
    
    // 阈值配置
    QVariant highThreshold;
    QVariant lowThreshold;
    QVariant highHighThreshold;
    QVariant lowLowThreshold;
    
    // 状态报警配置
    QVariant triggerValue;  // 触发值
    QString triggerCondition; // 触发条件表达式
    
    // 延时配置
    int activationDelay;    // 激活延时(秒)
    int deactivationDelay;  // 去激活延时(秒)
    
    // 通知配置
    bool soundEnabled;
    QString soundFile;
    bool emailEnabled;
    QStringList emailRecipients;
    bool smsEnabled;
    QStringList smsRecipients;
    
    // 抑制配置
    bool suppressible;
    int suppressDuration;   // 抑制时长(秒)
    QStringList suppressConditions; // 抑制条件
};

// 报警实例
struct AlarmInstance {
    QString instanceId;
    QString alarmId;
    QString tagName;
    QString description;
    AlarmType type;
    AlarmSeverity severity;
    AlarmState state;
    
    QVariant triggerValue;  // 触发值
    QVariant currentValue;  // 当前值
    QDateTime activationTime;
    QDateTime acknowledgmentTime;
    QDateTime clearTime;
    QString acknowledgedBy;
    QString comments;
    
    // 统计信息
    int activationCount;    // 激活次数
    qint64 totalDuration;   // 总持续时间(秒)
};

// 报警统计
struct AlarmStatistics {
    QDateTime period;
    int totalAlarms;
    int activeAlarms;
    int acknowledgedAlarms;
    int clearedAlarms;
    QMap<AlarmSeverity, int> alarmsBySeverity;
    QMap<AlarmType, int> alarmsByType;
    qint64 averageResponseTime; // 平均响应时间(秒)
    QString mostFrequentAlarm;
};

class AlarmManager : public QObject
{
    Q_OBJECT

public:
    explicit AlarmManager(QObject *parent = nullptr);
    ~AlarmManager();

    // 初始化和关闭
    bool initialize();
    void shutdown();
    bool isHealthy() const;    // 报警配置管理
    bool addAlarmConfig(const AlarmConfig &config);
    void addAlarmRule(const AlarmRule &rule);
    bool removeAlarmConfig(const QString &alarmId);
    bool updateAlarmConfig(const AlarmConfig &config);
    QList<AlarmConfig> getAlarmConfigs() const;
    AlarmConfig getAlarmConfig(const QString &alarmId) const;

    // 报警检查和控制
    void checkAlarms();
    bool enableAlarm(const QString &alarmId);
    bool disableAlarm(const QString &alarmId);
    bool isAlarmEnabled(const QString &alarmId) const;

    // 报警实例管理
    QList<AlarmInstance> getActiveAlarms() const;
    QList<AlarmInstance> getAlarmHistory(const QDateTime &startTime, const QDateTime &endTime) const;
    AlarmInstance getAlarmInstance(const QString &instanceId) const;    // 报警操作
    bool acknowledgeAlarm(const QString &instanceId, const QString &user = QString(), const QString &comments = QString());
    void acknowledgeAlarm(const QString &alarmId, const QString &user);
    bool acknowledgeAlarms(const QStringList &instanceIds, const QString &user = QString(), const QString &comments = QString());
    bool suppressAlarm(const QString &instanceId, int duration = -1);
    bool suppressAlarms(const QStringList &instanceIds, int duration = -1);
    bool clearAlarm(const QString &instanceId);

    // 报警查询和过滤
    QList<AlarmInstance> filterAlarms(AlarmSeverity severity) const;
    QList<AlarmInstance> filterAlarms(AlarmState state) const;
    QList<AlarmInstance> filterAlarms(const QString &tagName) const;
    QList<AlarmInstance> searchAlarms(const QString &keyword) const;

    // 报警统计
    AlarmStatistics getStatistics(const QDateTime &startTime, const QDateTime &endTime) const;
    QMap<QString, int> getAlarmFrequency(const QDateTime &startTime, const QDateTime &endTime) const;

    // 通知设置
    void setSoundEnabled(bool enabled);
    bool isSoundEnabled() const;
    void setSoundFile(const QString &filePath);
    QString getSoundFile() const;

signals:
    void alarmActivated(const AlarmInstance &alarm);
    void alarmDeactivated(const AlarmInstance &alarm);
    void alarmAcknowledged(const AlarmInstance &alarm);
    void alarmSuppressed(const AlarmInstance &alarm);
    void alarmCleared(const AlarmInstance &alarm);
    void statisticsUpdated();
    void error(const QString &error);

private slots:
    void onDataPointChanged(const QString &tagName, const QVariant &value, const QDateTime &timestamp);
    void onDelayTimerTimeout();
    void onSuppressionTimerTimeout();
    void onStatisticsTimerTimeout();

private:
    void processDataChange(const QString &tagName, const QVariant &value, const QDateTime &timestamp);
    bool evaluateAlarmCondition(const AlarmConfig &config, const QVariant &value);
    void activateAlarm(const AlarmConfig &config, const QVariant &value, const QDateTime &timestamp);
    void deactivateAlarm(const QString &alarmId);
    
    void sendNotifications(const AlarmInstance &alarm);
    void playSoundNotification();
    void sendEmailNotification(const AlarmInstance &alarm);
    void sendSmsNotification(const AlarmInstance &alarm);
    
    void updateStatistics();
    QString generateInstanceId() const;
    
    QMap<QString, AlarmConfig> m_alarmConfigs;
    QMap<QString, AlarmInstance> m_activeAlarms;
    QMap<QString, AlarmInstance> m_alarmHistory;
    
    // 延时定时器
    QMap<QString, QTimer*> m_activationTimers;
    QMap<QString, QTimer*> m_deactivationTimers;
    QMap<QString, QTimer*> m_suppressionTimers;
    
    QTimer* m_statisticsTimer;
    QMutex m_mutex;
    bool m_initialized;
    
    // 通知设置
    bool m_soundEnabled;
    QString m_soundFile;
    std::unique_ptr<QSoundEffect> m_sound;
    
    // 统计信息
    AlarmStatistics m_currentStatistics;
    QMap<QDateTime, AlarmStatistics> m_historicalStatistics;
};

#endif // ALARM_MANAGER_H
