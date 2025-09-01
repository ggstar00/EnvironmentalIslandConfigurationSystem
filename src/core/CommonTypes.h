#ifndef COMMONTYPES_H
#define COMMONTYPES_H

#include <QString>
#include <QVariantMap>

// 数据源协议类型
enum class ProtocolType {
    PLC_Modbus,        // PLC Modbus协议
    PLC_EthernetIP,    // PLC Ethernet/IP协议
    PLC_Profinet,      // PLC PROFINET协议
    DCS_OPC_UA,        // DCS OPC UA协议
    DCS_OPC_DA,        // DCS OPC DA协议
    DCS_Proprietary,   // DCS专有协议
    MQTT,              // MQTT协议
    Database,          // 数据库
    HTTP_API,          // HTTP API
    Custom             // 自定义协议
};

// 数据源配置
struct DataSourceConfig {
    ProtocolType protocol;
    QString name;              // 数据源名称
    QString connectionString;  // 连接字符串
    QString description;       // 描述
    QVariantMap parameters;    // 协议参数
    bool enabled;              // 是否启用
};

#endif // COMMONTYPES_H
