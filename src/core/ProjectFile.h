#ifndef PROJECTFILE_H
#define PROJECTFILE_H

#include <QString>
#include <QDateTime>
#include <QSize>
#include <QColor>
#include <QJsonObject>
#include <QJsonArray>
#include <memory>

/**
 * @brief 项目文件结构定义
 * 
 * 定义了完整的SCADA项目文件格式，包含元数据、配置、画面、标签等所有信息
 */
namespace ProjectFile {

    /**
     * @brief 项目元数据结构
     */
    struct Metadata {
        QString name;           // 项目名称
        QString version;        // 项目版本
        QString author;         // 创建者
        QDateTime created;      // 创建时间
        QDateTime modified;     // 修改时间
        QString description;    // 项目描述
        QString templateType;   // 项目模板类型
        
        // 序列化支持
        QJsonObject toJson() const;
        bool fromJson(const QJsonObject& json);
    };

    /**
     * @brief 项目配置结构
     */
    struct Configuration {
        QSize resolution;           // 画面分辨率
        int refreshRate;           // 刷新频率(ms)
        QString defaultFont;       // 默认字体
        int defaultFontSize;       // 默认字体大小
        QColor backgroundColor;    // 背景色
        QString theme;             // 主题名称
        bool enableAntiAliasing;   // 抗锯齿
        bool enableAnimation;      // 动画效果
        
        // 默认构造函数
        Configuration();
        
        // 序列化支持
        QJsonObject toJson() const;
        bool fromJson(const QJsonObject& json);
    };

    /**
     * @brief 画面信息结构
     */
    struct ScreenInfo {
        QString id;                // 画面唯一ID
        QString name;              // 画面名称
        QString filePath;          // 画面文件路径
        QSize size;               // 画面尺寸
        QString category;          // 画面分类
        bool isMainScreen;         // 是否主画面
        int displayOrder;          // 显示顺序
        
        // 序列化支持
        QJsonObject toJson() const;
        bool fromJson(const QJsonObject& json);
    };

    /**
     * @brief 数据标签信息结构
     */
    struct TagInfo {
        QString id;                // 标签唯一ID
        QString name;              // 标签名称
        QString address;           // 数据地址
        QString dataType;          // 数据类型
        QString description;       // 描述
        double minValue;           // 最小值
        double maxValue;           // 最大值
        QString unit;              // 单位
        bool isAlarmEnabled;       // 是否启用报警
        
        // 序列化支持
        QJsonObject toJson() const;
        bool fromJson(const QJsonObject& json);
    };

    /**
     * @brief 通讯配置信息结构
     */
    struct CommunicationInfo {
        QString id;                // 配置唯一ID
        QString name;              // 配置名称
        QString protocol;          // 协议类型 (Modbus, OPC UA, MQTT等)
        QString connectionString;  // 连接字符串
        QJsonObject parameters;    // 协议参数
        bool autoConnect;          // 自动连接
        int reconnectInterval;     // 重连间隔(秒)
        
        // 序列化支持
        QJsonObject toJson() const;
        bool fromJson(const QJsonObject& json);
    };

    /**
     * @brief 完整项目文件结构
     */
    class Project {
    public:
        Project();
        ~Project() = default;

        // 基本信息
        Metadata metadata;
        Configuration config;
        
        // 项目内容
        QList<ScreenInfo> screens;
        QList<TagInfo> tags;
        QList<CommunicationInfo> communications;
        QJsonArray alarms;         // 报警配置
        QJsonArray scripts;        // 脚本集合
        QJsonArray reports;        // 报表配置
        
        // 项目操作
        bool isValid() const;
        bool isEmpty() const;
        void clear();
        
        // 序列化支持
        QJsonObject toJson() const;
        bool fromJson(const QJsonObject& json);
        
        // 项目统计信息
        int getScreenCount() const { return screens.size(); }
        int getTagCount() const { return tags.size(); }
        int getCommunicationCount() const { return communications.size(); }
        
        // 查找功能
        ScreenInfo* findScreen(const QString& id);
        TagInfo* findTag(const QString& id);
        CommunicationInfo* findCommunication(const QString& id);
        
        // 添加/删除功能
        bool addScreen(const ScreenInfo& screen);
        bool removeScreen(const QString& id);
        bool addTag(const TagInfo& tag);
        bool removeTag(const QString& id);
        bool addCommunication(const CommunicationInfo& comm);
        bool removeCommunication(const QString& id);
        
    private:
        // 验证ID唯一性
        bool isScreenIdUnique(const QString& id) const;
        bool isTagIdUnique(const QString& id) const;
        bool isCommunicationIdUnique(const QString& id) const;
    };

    // 项目文件版本管理
    class ProjectVersion {
    public:
        static const QString CURRENT_VERSION;
        static const QString MIN_SUPPORTED_VERSION;
        
        static bool isVersionSupported(const QString& version);
        static bool needsUpgrade(const QString& version);
        static bool upgradeProject(Project& project, const QString& fromVersion);
    };

} // namespace ProjectFile

#endif // PROJECTFILE_H
