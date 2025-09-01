#ifndef MQTTDRIVER_H
#define MQTTDRIVER_H

#include "../CommunicationDriver.h"
#include <QString>
#include <QVariant>
#include <QByteArray>
#include <QTimer>
#include <QTcpSocket>
#include <QSslConfiguration>

// 前向声明，使用QTcpSocket代替QMqttClient
class QTcpSocket;

class MQTTDriver : public CommunicationDriver
{
    Q_OBJECT

public:
    enum QoSLevel {
        AtMostOnce = 0,
        AtLeastOnce = 1,
        ExactlyOnce = 2
    };    explicit MQTTDriver(QObject *parent = nullptr);
    virtual ~MQTTDriver();
    
    // CommunicationDriver interface
    bool connectToDevice() override;
    void disconnectFromDevice() override;
    bool isConnected() const override;
    QVariant readValue(const QString &address) override;
    bool writeValue(const QString &address, const QVariant &value) override;
    QString getLastError() const override;

    // MQTT specific methods
    bool connectToBroker(const QString &host, int port = 1883);
    void disconnectFromBroker();

    // Authentication
    void setClientId(const QString &clientId);
    QString clientId() const;

    void setCredentials(const QString &username, const QString &password);
    void setKeepAlive(int seconds);
    void setCleanSession(bool clean);

    // SSL/TLS configuration
    void setSslConfiguration(const QSslConfiguration &config);
    void setWillMessage(const QString &topic, const QByteArray &message, QoSLevel qos = AtMostOnce, bool retain = false);

    // Publishing
    bool publish(const QString &topic, const QByteArray &message, QoSLevel qos = AtMostOnce, bool retain = false);
    bool publish(const QString &topic, const QString &message, QoSLevel qos = AtMostOnce, bool retain = false);
    bool publish(const QString &topic, const QVariant &value, QoSLevel qos = AtMostOnce, bool retain = false);

    // Subscription
    bool subscribe(const QString &topic, QoSLevel qos = AtMostOnce);
    bool unsubscribe(const QString &topic);
    QStringList subscribedTopics() const;

    // Status
    QString lastError() const { return m_lastError; }
    int connectionState() const;

signals:
    void connected();
    void disconnected();
    void errorOccurred(const QString &error);
    void messageReceived(const QString &topic, const QByteArray &message);
    void subscriptionSucceeded(const QString &topic);
    void subscriptionFailed(const QString &topic);

private Q_SLOTS:
    void onStateChanged();
    void onErrorChanged();
    void onMessageReceived(const QByteArray &message, const QString &topic);
    void onSubscriptionStateChanged();

private:
    QTcpSocket *m_socket;
    QString m_host;
    int m_port;
    QString m_clientId;
    QString m_username;
    QString m_password;
    QString m_lastError;
    bool m_connected;

    QHash<QString, bool> m_subscriptions;

    void setupSocket();
    void cleanupSocket();
    QByteArray variantToByteArray(const QVariant &value);
};

#endif // MQTTDRIVER_H
