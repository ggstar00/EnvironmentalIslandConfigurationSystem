#ifndef OPCUADRIVER_H
#define OPCUADRIVER_H

#include "../CommunicationDriver.h"
#include <QString>
#include <QVariant>
#include <QUrl>
#include <QTimer>

// Forward declarations for OPC UA types
class QOpcUaClient;
class QOpcUaNode;

class OPCUADriver : public CommunicationDriver
{
    Q_OBJECT

public:
    enum SecurityPolicy {
        None = 0,
        Basic128Rsa15,
        Basic256,
        Basic256Sha256
    };

    enum MessageMode {
        Invalid = 0,
        SignAndEncrypt,
        Sign
    };

    explicit OPCUADriver(QObject *parent = nullptr);
    virtual ~OPCUADriver();    // CommunicationDriver interface
    bool connectToDevice() override;    void disconnectFromDevice() override;
    bool isConnected() const override;
    QVariant readValue(const QString &address) override;
    bool writeValue(const QString &address, const QVariant &value) override;
    QString getLastError() const override;

    // OPC UA specific methods
    bool connectToServer(const QUrl &serverUrl);
    void disconnectFromServer();

    // Security configuration
    void setSecurityPolicy(SecurityPolicy policy) { m_securityPolicy = policy; }
    SecurityPolicy securityPolicy() const { return m_securityPolicy; }

    void setMessageMode(MessageMode mode) { m_messageMode = mode; }
    MessageMode messageMode() const { return m_messageMode; }

    void setUserCredentials(const QString &username, const QString &password);

    // Node operations
    QVariant readNodeValue(const QString &nodeId);
    bool writeNodeValue(const QString &nodeId, const QVariant &value);
    
    // Subscription management
    bool subscribeToNode(const QString &nodeId, int publishingInterval = 1000);
    bool unsubscribeFromNode(const QString &nodeId);

    // Browse operations
    QStringList browseChildren(const QString &nodeId);
    QString getNodeDisplayName(const QString &nodeId);

signals:
    void connected();
    void disconnected();
    void errorOccurred(const QString &error);
    void nodeValueChanged(const QString &nodeId, const QVariant &value);
    void subscriptionEstablished(const QString &nodeId);

private Q_SLOTS:
    void onClientStateChanged();
    void onClientError();
    void onNodeValueChanged();

private:
    QOpcUaClient *m_client;
    QUrl m_serverUrl;
    SecurityPolicy m_securityPolicy;
    MessageMode m_messageMode;
    QString m_username;
    QString m_password;
    bool m_connected;

    QHash<QString, QOpcUaNode*> m_subscribedNodes;
    
    void setupClient();
    void cleanupClient();
    QOpcUaNode* getNode(const QString &nodeId);
};

#endif // OPCUADRIVER_H
