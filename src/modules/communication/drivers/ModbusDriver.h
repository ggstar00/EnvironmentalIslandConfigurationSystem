#ifndef MODBUSDRIVER_H
#define MODBUSDRIVER_H

#include "../CommunicationDriver.h"
#include <QString>
#include <QVariant>
#include <QTcpSocket>
#include <QSerialPort>
#include <QTimer>

class ModbusDriver : public CommunicationDriver
{
    Q_OBJECT

public:
    enum ModbusMode {
        TCP = 0,
        RTU,
        ASCII
    };

    enum FunctionCode {
        ReadCoils = 1,
        ReadDiscreteInputs = 2,
        ReadHoldingRegisters = 3,
        ReadInputRegisters = 4,
        WriteSingleCoil = 5,
        WriteSingleRegister = 6,
        WriteMultipleCoils = 15,
        WriteMultipleRegisters = 16
    };    explicit ModbusDriver(QObject *parent = nullptr);
    virtual ~ModbusDriver();
    
    // Connection management
    bool connectToDevice() override;
    void disconnectFromDevice() override;
    bool isConnected() const override;
    
    // Data operations
    QVariant readValue(const QString &address) override;
    bool writeValue(const QString &address, const QVariant &value) override;
    
    QString getLastError() const override;

    // Modbus specific methods
    bool connectDevice(const QString &host, int port = 502);
    bool connectSerial(const QString &portName, int baudRate = 9600);

    // Configuration
    void setSlaveId(int id) { m_slaveId = id; }
    int slaveId() const { return m_slaveId; }

    void setTimeout(int ms) { m_timeout = ms; }
    int timeout() const { return m_timeout; }

    void setMode(ModbusMode mode) { m_mode = mode; }
    ModbusMode mode() const { return m_mode; }

    // Read operations
    QVector<bool> readCoils(int address, int count);
    QVector<bool> readDiscreteInputs(int address, int count);
    QVector<quint16> readHoldingRegisters(int address, int count);
    QVector<quint16> readInputRegisters(int address, int count);

    // Write operations
    bool writeSingleCoil(int address, bool value);
    bool writeSingleRegister(int address, quint16 value);
    bool writeMultipleCoils(int address, const QVector<bool> &values);
    bool writeMultipleRegisters(int address, const QVector<quint16> &values);

signals:
    void connected();
    void disconnected();
    void errorOccurred(const QString &error);
    void dataReceived(int address, const QVariant &value);

private Q_SLOTS:
    void onTcpConnected();
    void onTcpDisconnected();
    void onTcpError();
    void onSerialError();
    void onTimeout();

private:
    ModbusMode m_mode;
    int m_slaveId;
    int m_timeout;
    
    QTcpSocket *m_tcpSocket;
    QSerialPort *m_serialPort;
    QTimer *m_timeoutTimer;
    
    bool m_connected;
    quint16 m_transactionId;

    QByteArray buildRequest(FunctionCode function, int address, int count, const QVariant &data = QVariant());
    bool parseResponse(const QByteArray &response, QVariant &result);
    quint16 calculateCRC(const QByteArray &data);
};

#endif // MODBUSDRIVER_H
