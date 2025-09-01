#ifndef REVERSE_CONTROL_MANAGER_H
#define REVERSE_CONTROL_MANAGER_H

#include <QObject>
#include <QMap>
#include <QVariant>
#include <QJsonObject>
#include <QJsonDocument>
#include <QTimer>
#include <QMutex>
#include <memory>

// MQTT客户端
class QTcpSocket;
class QMqttSubscription;

// Python脚本引擎
class ScriptEngine;

// 反向控制配置
struct ReverseControlConfig {
    QString configId;
    QString name;
    QString description;
    bool enabled;
    
    // MQTT配置
    QString mqttBroker;
    int mqttPort;
    QString mqttUsername;
    QString mqttPassword;
    QString subscribeTopic;
    QString publishTopic;
    
    // 控制类型
    enum Type {
        DirectMQTT,      // 直接MQTT写入
        PythonScript     // Python脚本处理
    } type;
    
    // Python脚本配置
    QString scriptPath;
    QString scriptContent;
    QVariantMap scriptParams;
    
    // 数据映射配置
    QVariantMap dataMappings;  // MQTT数据到内部标签的映射
};

class ReverseControlManager : public QObject
{
    Q_OBJECT

public:
    explicit ReverseControlManager(QObject *parent = nullptr);
    ~ReverseControlManager();

    // 初始化和关闭
    bool initialize();
    void shutdown();
    bool isHealthy() const;

    // 配置管理
    bool addControlConfig(const ReverseControlConfig &config);
    bool removeControlConfig(const QString &configId);
    bool updateControlConfig(const ReverseControlConfig &config);
    QList<ReverseControlConfig> getControlConfigs() const;
    ReverseControlConfig getControlConfig(const QString &configId) const;    // 控制操作
    bool writeValue(const QString &tagName, const QVariant &value, const QString &user);
    void setControlPermission(const QString &tagName, bool enabled);
    bool enableControl(const QString &configId);
    bool disableControl(const QString &configId);
    bool isControlEnabled(const QString &configId) const;

    // MQTT操作
    bool connectMqtt(const QString &configId);
    bool disconnectMqtt(const QString &configId);
    bool publishMqttMessage(const QString &configId, const QString &topic, const QJsonObject &message);

    // Python脚本操作
    bool loadPythonScript(const QString &configId, const QString &scriptPath);
    bool executePythonScript(const QString &configId, const QVariantMap &inputData);
    QVariant getPythonScriptResult(const QString &configId) const;

    // 数据写入
    bool writeDataToTag(const QString &tagName, const QVariant &value);
    bool writeDataBatch(const QMap<QString, QVariant> &data);

    // 统计信息
    QVariantMap getStatistics() const;

signals:
    void mqttMessageReceived(const QString &configId, const QString &topic, const QJsonObject &message);
    void dataWritten(const QString &tagName, const QVariant &value, bool success);
    void scriptExecuted(const QString &configId, bool success, const QVariant &result);
    void controlStatusChanged(const QString &configId, bool enabled);
    void error(const QString &error);

private Q_SLOTS:
    void onMqttConnected();
    void onMqttDisconnected();
    void onMqttMessageReceived(const QString &topic, const QByteArray &payload);
    void onMqttError(const QString &error);
    void onScriptFinished(const QString &configId, bool success, const QVariant &result);

private:
    void setupMqttClient(const QString &configId);
    void cleanupMqttClient(const QString &configId);
    void processMqttMessage(const QString &configId, const QString &topic, const QJsonObject &message);
    void processDirectMqttControl(const QString &configId, const QJsonObject &message);
    void processPythonScriptControl(const QString &configId, const QJsonObject &message);
    QVariantMap parseMessageToData(const QJsonObject &message, const QVariantMap &mappings);    QMap<QString, ReverseControlConfig> m_configs;
    QMap<QString, std::unique_ptr<QTcpSocket>> m_mqttClients;
    QMap<QString, QObject*> m_mqttSubscriptions;
    
    std::unique_ptr<ScriptEngine> m_scriptEngine;
    QMutex m_mutex;
    bool m_initialized;
    
    // 统计信息
    struct Statistics {
        qint64 totalMessagesReceived;
        qint64 totalScriptsExecuted;
        qint64 totalDataWrites;
        qint64 failedOperations;
        QDateTime lastUpdate;
    } m_statistics;
};

#endif // REVERSE_CONTROL_MANAGER_H
