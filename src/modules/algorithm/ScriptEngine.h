#ifndef SCRIPT_ENGINE_H
#define SCRIPT_ENGINE_H

#include <QObject>
#include <QVariant>
#include <QVariantMap>
#include <QThread>
#include <QMutex>
#include <QProcess>
#include <QDateTime>
#include <memory>

// Python C API - Fix slots conflict
#ifdef PYTHON_ENABLED
#ifdef slots
#undef slots
#endif
#include <Python.h>
#ifdef Q_MOC_RUN
#define slots Q_SLOTS
#endif
#endif

// 脚本类型
enum class ScriptType {
    Python,
    JavaScript,
    Lua
};

// 脚本执行模式
enum class ScriptExecutionMode {
    Blocking,      // 阻塞执行
    NonBlocking,   // 非阻塞执行
    Threaded       // 线程执行
};

// 脚本配置
struct ScriptConfig {
    QString scriptId;
    QString scriptPath;
    QString scriptContent;
    ScriptType type;
    ScriptExecutionMode mode;
    QVariantMap parameters;
    QStringList requiredModules;
    int timeout;    // 超时时间(秒)
    int maxMemory;  // 最大内存(MB)
};

// 脚本执行结果
struct ScriptResult {
    QString scriptId;
    bool success;
    QVariant returnValue;
    QString output;
    QString errorMessage;
    qint64 executionTime;
    QDateTime timestamp;
};

class ScriptEngine : public QObject
{
    Q_OBJECT

public:
    explicit ScriptEngine(QObject *parent = nullptr);
    ~ScriptEngine();    // 初始化和关闭
    bool initialize();
    void shutdown();
    bool isInitialized() const { return m_initialized; }
    bool isHealthy() const;

    // 脚本执行
    ScriptResult executeScript(const ScriptConfig &config);
    ScriptResult executeScript(const ScriptConfig &config, const QVariantMap &inputs);
    QVariant executeScript(const QString &script, const QVariantMap &context);
    bool executeScriptAsync(const ScriptConfig &config, const QVariantMap &inputs = QVariantMap());

    // 脚本文件操作
    bool loadScriptFile(const QString &filePath);
    void setGlobalVariable(const QString &name, const QVariant &value);

    // Python特定功能
    bool initializePython();
    void shutdownPython();
    ScriptResult executePythonScript(const QString &script, const QVariantMap &inputs = QVariantMap());
    ScriptResult executePythonFile(const QString &filePath, const QVariantMap &inputs = QVariantMap());
    bool installPythonPackage(const QString &packageName);
    QStringList getInstalledPythonPackages();

    // JavaScript功能
    ScriptResult executeJavaScript(const QString &script, const QVariantMap &inputs = QVariantMap());

    // 脚本管理
    bool loadScript(const ScriptConfig &config);
    bool unloadScript(const QString &scriptId);
    bool reloadScript(const QString &scriptId);
    QStringList getLoadedScripts() const;

    // 工具函数
    bool validateScript(const ScriptConfig &config);
    QString getScriptSyntaxErrors(const ScriptConfig &config);
    QVariantMap getScriptInfo(const QString &scriptId) const;

signals:
    void scriptFinished(const QString &scriptId, const ScriptResult &result);
    void scriptError(const QString &scriptId, const QString &error);
    void scriptOutput(const QString &scriptId, const QString &output);
    void error(const QString &message);

private Q_SLOTS:
    void onProcessFinished(int exitCode, QProcess::ExitStatus exitStatus);
    void onProcessError(QProcess::ProcessError error);

private:
    // Python相关
    bool setupPythonEnvironment();
    void cleanupPythonEnvironment();
    PyObject* convertToPythonObject(const QVariant &value);
    QVariant convertFromPythonObject(PyObject* obj);
    QString getPythonErrorString();

    // JavaScript相关
    bool setupJavaScriptEngine();
    void cleanupJavaScriptEngine();

    // 脚本执行辅助函数
    ScriptResult executeInProcess(const ScriptConfig &config, const QVariantMap &inputs);
    ScriptResult executeInThread(const ScriptConfig &config, const QVariantMap &inputs);
    bool prepareScriptEnvironment(const ScriptConfig &config);
    void cleanupScriptEnvironment(const ScriptConfig &config);

    QMap<QString, ScriptConfig> m_loadedScripts;
    QMap<QString, QProcess*> m_runningProcesses;
    QMutex m_mutex;
    bool m_initialized;

#ifdef PYTHON_ENABLED
    bool m_pythonInitialized;
    PyObject* m_pythonMainModule;
    PyObject* m_pythonGlobalDict;
#endif

    // JavaScript引擎
    class QJSEngine* m_jsEngine;

    // 统计信息
    struct Statistics {
        qint64 totalExecutions;
        qint64 successfulExecutions;
        qint64 failedExecutions;
        qint64 totalExecutionTime;
    } m_statistics;
};

// 脚本执行线程
class ScriptExecutionThread : public QThread
{
    Q_OBJECT

public:
    ScriptExecutionThread(ScriptEngine* engine, const ScriptConfig &config, const QVariantMap &inputs, QObject *parent = nullptr);

protected:
    void run() override;

signals:
    void finished(const ScriptResult &result);

private:
    ScriptEngine* m_engine;
    ScriptConfig m_config;
    QVariantMap m_inputs;
};

#endif // SCRIPT_ENGINE_H
