#ifndef ALGORITHM_SCHEDULER_H
#define ALGORITHM_SCHEDULER_H

#include <QObject>
#include <QMap>
#include <QVariant>
#include <QMetaType>
#include <QJsonObject>
#include <QTimer>
#include <QProcess>
#include <QMutex>
#include <QThread>
#include <memory>

// 算法类型
enum class AlgorithmType {
    CPP_Native,      // C/C++原生算法
    Python_Script,   // Python脚本算法
    External_Process // 外部进程算法
};

// 算法执行模式
enum class ExecutionMode {
    Synchronous,     // 同步执行
    Asynchronous,    // 异步执行
    Scheduled,       // 定时执行
    EventTriggered   // 事件触发执行
};

// 算法输入配置
struct AlgorithmInput {
    QString name;
    QString description;
    QMetaType::Type dataType;
    bool required;
    QVariant defaultValue;
    QString sourceTag;       // 数据源标签
    QString sourceDatabase;  // 数据源数据库
};

// 算法输出配置
struct AlgorithmOutput {
    QString name;
    QString description;
    QMetaType::Type dataType;
    QString targetTag;       // 目标标签
    QString targetDatabase;  // 目标数据库
};

// 算法配置
struct AlgorithmConfig {
    QString algorithmId;
    QString name;
    QString description;
    QString version;
    AlgorithmType type;
    ExecutionMode mode;
    bool enabled;
    
    // 执行配置
    QString executablePath;  // C/C++可执行文件路径或Python脚本路径
    QString workingDirectory;
    QStringList arguments;
    QVariantMap environment;
    
    // 调度配置
    int scheduleInterval;    // 调度间隔(秒)
    QString cronExpression;  // Cron表达式
    QStringList triggerTags; // 触发标签
    
    // 输入输出配置
    QList<AlgorithmInput> inputs;
    QList<AlgorithmOutput> outputs;
    
    // 性能配置
    int timeout;             // 超时时间(秒)
    int maxMemory;          // 最大内存(MB)
    int priority;           // 优先级(1-10)
    
    // 热更新配置
    bool hotReloadEnabled;
    QString watchDirectory;
    QStringList watchFiles;
};

// 算法执行结果
struct AlgorithmResult {
    QString algorithmId;
    bool success;
    QVariantMap outputs;
    QString errorMessage;
    qint64 executionTime;
    QDateTime startTime;
    QDateTime endTime;
    qint64 memoryUsed;
};

// 前向声明
class ScriptEngine;

class AlgorithmScheduler : public QObject
{
    Q_OBJECT

public:
    explicit AlgorithmScheduler(QObject *parent = nullptr);
    ~AlgorithmScheduler();

    // 初始化和关闭
    bool initialize();
    void shutdown();
    bool isHealthy() const;

    // 算法管理
    bool addAlgorithm(const AlgorithmConfig &config);
    bool removeAlgorithm(const QString &algorithmId);
    bool updateAlgorithm(const AlgorithmConfig &config);
    QList<AlgorithmConfig> getAlgorithms() const;
    AlgorithmConfig getAlgorithm(const QString &algorithmId) const;    // 算法执行控制
    bool loadAlgorithm(const AlgorithmConfig &config);
    bool enableAlgorithm(const QString &algorithmId);
    bool disableAlgorithm(const QString &algorithmId);
    bool isAlgorithmEnabled(const QString &algorithmId) const;

    // 算法执行
    bool executeAlgorithm(const QString &algorithmId);
    bool executeAlgorithm(const QString &algorithmId, const QVariantMap &inputs);
    bool executeAlgorithmAsync(const QString &algorithmId);
    bool executeAlgorithmWithInputs(const QString &algorithmId, const QVariantMap &inputs);

    // 算法检索和选择
    QStringList searchAlgorithms(const QString &keyword) const;
    QList<AlgorithmConfig> getAlgorithmsByType(AlgorithmType type) const;
    QList<AlgorithmConfig> getAlgorithmsByCategory(const QString &category) const;

    // 热更新功能
    bool enableHotReload(const QString &algorithmId);
    bool disableHotReload(const QString &algorithmId);
    bool reloadAlgorithm(const QString &algorithmId);

    // 结果查询
    AlgorithmResult getLastResult(const QString &algorithmId) const;
    QList<AlgorithmResult> getResults(const QString &algorithmId, int limit = 100) const;

    // 统计信息
    QVariantMap getStatistics() const;
    QVariantMap getAlgorithmStatistics(const QString &algorithmId) const;

signals:
    void algorithmStarted(const QString &algorithmId);
    void algorithmFinished(const QString &algorithmId, const AlgorithmResult &result);
    void algorithmError(const QString &algorithmId, const QString &error);
    void algorithmReloaded(const QString &algorithmId);
    void error(const QString &error);

private slots:
    void onScheduleTimerTimeout();
    void onDataPointChanged(const QString &tagName, const QVariant &value);
    void onFileChanged(const QString &filePath);
    void onProcessFinished(int exitCode, QProcess::ExitStatus exitStatus);
    void onProcessError(QProcess::ProcessError error);

private:
    void setupScheduler();
    void cleanupScheduler();
    void scheduleAlgorithm(const QString &algorithmId);
    void scheduleAlgorithm(const QString &algorithmId, int intervalSeconds);
    void unscheduleAlgorithm(const QString &algorithmId);
    
    // 执行算法的具体实现
    bool executeCppAlgorithm(const AlgorithmConfig &config, const QVariantMap &inputs);
    bool executePythonAlgorithm(const AlgorithmConfig &config, const QVariantMap &inputs);
    bool executeExternalProcess(const AlgorithmConfig &config, const QVariantMap &inputs);
    
    // 数据处理
    QVariantMap collectInputData(const AlgorithmConfig &config);
    bool distributeOutputData(const AlgorithmConfig &config, const QVariantMap &outputs);
    
    // 热更新相关
    void setupFileWatcher(const QString &algorithmId);
    void removeFileWatcher(const QString &algorithmId);
    
    QMap<QString, AlgorithmConfig> m_algorithms;
    QMap<QString, QTimer*> m_scheduleTimers;
    QMap<QString, QProcess*> m_runningProcesses;
    QMap<QString, AlgorithmResult> m_lastResults;
    QMap<QString, QList<AlgorithmResult>> m_resultHistory;
    
    std::unique_ptr<ScriptEngine> m_scriptEngine;
    QMutex m_mutex;
    bool m_initialized;
    
    // 文件监控器
    class QFileSystemWatcher* m_fileWatcher;
    QMap<QString, QString> m_watchedFiles; // 文件路径 -> 算法ID
    
    // 统计信息
    struct Statistics {
        qint64 totalExecutions;
        qint64 successfulExecutions;
        qint64 failedExecutions;
        qint64 totalExecutionTime;
        QDateTime lastUpdate;
    } m_statistics;
};

#endif // ALGORITHM_SCHEDULER_H
