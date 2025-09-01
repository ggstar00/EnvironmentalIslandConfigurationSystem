#ifndef COMMUNICATIONDRIVER_H
#define COMMUNICATIONDRIVER_H

#include <QObject>
#include <QString>
#include <QVariant>

class CommunicationDriver : public QObject
{
    Q_OBJECT

public:
    explicit CommunicationDriver(QObject *parent = nullptr) : QObject(parent) {}
    virtual ~CommunicationDriver() = default;

    // Pure virtual methods that derived classes must implement
    virtual bool connectToDevice() = 0;
    virtual void disconnectFromDevice() = 0;
    virtual bool isConnected() const = 0;
    
    virtual QVariant readValue(const QString &address) = 0;
    virtual bool writeValue(const QString &address, const QVariant &value) = 0;
    
    virtual QString getLastError() const = 0;

signals:
    void connected();
    void disconnected();
    void errorOccurred(const QString &error);
    void dataReceived(const QString &address, const QVariant &value);
};

#endif // COMMUNICATIONDRIVER_H
