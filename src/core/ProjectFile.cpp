#include "ProjectFile.h"
#include <QJsonDocument>
#include <QUuid>
#include <QDebug>

namespace ProjectFile {

// ProjectFile::Metadata 实现
QJsonObject Metadata::toJson() const {
    QJsonObject json;
    json["name"] = name;
    json["version"] = version;
    json["author"] = author;
    json["created"] = created.toString(Qt::ISODate);
    json["modified"] = modified.toString(Qt::ISODate);
    json["description"] = description;
    json["templateType"] = templateType;
    return json;
}

bool Metadata::fromJson(const QJsonObject& json) {
    if (!json.contains("name") || !json.contains("version")) {
        return false;
    }
    
    name = json["name"].toString();
    version = json["version"].toString();
    author = json["author"].toString();
    created = QDateTime::fromString(json["created"].toString(), Qt::ISODate);
    modified = QDateTime::fromString(json["modified"].toString(), Qt::ISODate);
    description = json["description"].toString();
    templateType = json["templateType"].toString();
    
    return true;
}

// ProjectFile::Configuration 实现
Configuration::Configuration() {
    // 设置默认值
    resolution = QSize(1920, 1080);
    refreshRate = 100;  // 100ms
    defaultFont = "Arial";
    defaultFontSize = 12;
    backgroundColor = QColor(240, 240, 240);
    theme = "Default";
    enableAntiAliasing = true;
    enableAnimation = true;
}

QJsonObject Configuration::toJson() const {
    QJsonObject json;
    json["resolution"] = QJsonObject{{"width", resolution.width()}, {"height", resolution.height()}};
    json["refreshRate"] = refreshRate;
    json["defaultFont"] = defaultFont;
    json["defaultFontSize"] = defaultFontSize;
    json["backgroundColor"] = backgroundColor.name();
    json["theme"] = theme;
    json["enableAntiAliasing"] = enableAntiAliasing;
    json["enableAnimation"] = enableAnimation;
    return json;
}

bool Configuration::fromJson(const QJsonObject& json) {
    if (json.contains("resolution")) {
        QJsonObject resObj = json["resolution"].toObject();
        resolution = QSize(resObj["width"].toInt(1920), resObj["height"].toInt(1080));
    }
    
    refreshRate = json["refreshRate"].toInt(100);
    defaultFont = json["defaultFont"].toString("Arial");
    defaultFontSize = json["defaultFontSize"].toInt(12);
    backgroundColor = QColor(json["backgroundColor"].toString("#F0F0F0"));
    theme = json["theme"].toString("Default");
    enableAntiAliasing = json["enableAntiAliasing"].toBool(true);
    enableAnimation = json["enableAnimation"].toBool(true);
    
    return true;
}

// ProjectFile::ScreenInfo 实现
QJsonObject ScreenInfo::toJson() const {
    QJsonObject json;
    json["id"] = id;
    json["name"] = name;
    json["filePath"] = filePath;
    json["size"] = QJsonObject{{"width", size.width()}, {"height", size.height()}};
    json["category"] = category;
    json["isMainScreen"] = isMainScreen;
    json["displayOrder"] = displayOrder;
    return json;
}

bool ScreenInfo::fromJson(const QJsonObject& json) {
    if (!json.contains("id") || !json.contains("name")) {
        return false;
    }
    
    id = json["id"].toString();
    name = json["name"].toString();
    filePath = json["filePath"].toString();
    
    if (json.contains("size")) {
        QJsonObject sizeObj = json["size"].toObject();
        size = QSize(sizeObj["width"].toInt(), sizeObj["height"].toInt());
    }
    
    category = json["category"].toString();
    isMainScreen = json["isMainScreen"].toBool(false);
    displayOrder = json["displayOrder"].toInt(0);
    
    return true;
}

// ProjectFile::TagInfo 实现
QJsonObject TagInfo::toJson() const {
    QJsonObject json;
    json["id"] = id;
    json["name"] = name;
    json["address"] = address;
    json["dataType"] = dataType;
    json["description"] = description;
    json["minValue"] = minValue;
    json["maxValue"] = maxValue;
    json["unit"] = unit;
    json["isAlarmEnabled"] = isAlarmEnabled;
    return json;
}

bool TagInfo::fromJson(const QJsonObject& json) {
    if (!json.contains("id") || !json.contains("name")) {
        return false;
    }
    
    id = json["id"].toString();
    name = json["name"].toString();
    address = json["address"].toString();
    dataType = json["dataType"].toString();
    description = json["description"].toString();
    minValue = json["minValue"].toDouble(0.0);
    maxValue = json["maxValue"].toDouble(100.0);
    unit = json["unit"].toString();
    isAlarmEnabled = json["isAlarmEnabled"].toBool(false);
    
    return true;
}

// ProjectFile::CommunicationInfo 实现
QJsonObject CommunicationInfo::toJson() const {
    QJsonObject json;
    json["id"] = id;
    json["name"] = name;
    json["protocol"] = protocol;
    json["connectionString"] = connectionString;
    json["parameters"] = parameters;
    json["autoConnect"] = autoConnect;
    json["reconnectInterval"] = reconnectInterval;
    return json;
}

bool CommunicationInfo::fromJson(const QJsonObject& json) {
    if (!json.contains("id") || !json.contains("name")) {
        return false;
    }
    
    id = json["id"].toString();
    name = json["name"].toString();
    protocol = json["protocol"].toString();
    connectionString = json["connectionString"].toString();
    parameters = json["parameters"].toObject();
    autoConnect = json["autoConnect"].toBool(true);
    reconnectInterval = json["reconnectInterval"].toInt(5);
    
    return true;
}

// ProjectFile::Project 实现
Project::Project() {
    // 初始化基本信息
    metadata.created = QDateTime::currentDateTime();
    metadata.modified = QDateTime::currentDateTime();
    metadata.version = ProjectVersion::CURRENT_VERSION;
}

bool Project::isValid() const {
    return !metadata.name.isEmpty() && 
           !metadata.version.isEmpty() &&
           ProjectVersion::isVersionSupported(metadata.version);
}

bool Project::isEmpty() const {
    return screens.isEmpty() && 
           tags.isEmpty() && 
           communications.isEmpty() &&
           alarms.isEmpty() && 
           scripts.isEmpty() && 
           reports.isEmpty();
}

void Project::clear() {
    metadata = Metadata();
    config = Configuration();
    screens.clear();
    tags.clear();
    communications.clear();
    alarms = QJsonArray();
    scripts = QJsonArray();
    reports = QJsonArray();
}

QJsonObject Project::toJson() const {
    QJsonObject json;
    
    // 添加文件格式标识
    json["fileFormat"] = "SCADA_Project";
    json["formatVersion"] = ProjectVersion::CURRENT_VERSION;
    
    // 基本信息
    json["metadata"] = metadata.toJson();
    json["configuration"] = config.toJson();
    
    // 画面信息
    QJsonArray screenArray;
    for (const auto& screen : screens) {
        screenArray.append(screen.toJson());
    }
    json["screens"] = screenArray;
    
    // 标签信息
    QJsonArray tagArray;
    for (const auto& tag : tags) {
        tagArray.append(tag.toJson());
    }
    json["tags"] = tagArray;
    
    // 通讯配置
    QJsonArray commArray;
    for (const auto& comm : communications) {
        commArray.append(comm.toJson());
    }
    json["communications"] = commArray;
    
    // 其他配置
    json["alarms"] = alarms;
    json["scripts"] = scripts;
    json["reports"] = reports;
    
    return json;
}

bool Project::fromJson(const QJsonObject& json) {
    // 检查文件格式
    if (json["fileFormat"].toString() != "SCADA_Project") {
        qWarning() << "Invalid project file format";
        return false;
    }
    
    // 检查版本兼容性
    QString version = json["formatVersion"].toString();
    if (!ProjectVersion::isVersionSupported(version)) {
        qWarning() << "Unsupported project version:" << version;
        return false;
    }
    
    // 清空现有数据
    clear();
    
    // 解析基本信息
    if (!metadata.fromJson(json["metadata"].toObject())) {
        qWarning() << "Failed to parse project metadata";
        return false;
    }
    
    config.fromJson(json["configuration"].toObject());
    
    // 解析画面信息
    QJsonArray screenArray = json["screens"].toArray();
    for (const auto& value : screenArray) {
        ScreenInfo screen;
        if (screen.fromJson(value.toObject())) {
            screens.append(screen);
        }
    }
    
    // 解析标签信息
    QJsonArray tagArray = json["tags"].toArray();
    for (const auto& value : tagArray) {
        TagInfo tag;
        if (tag.fromJson(value.toObject())) {
            tags.append(tag);
        }
    }
    
    // 解析通讯配置
    QJsonArray commArray = json["communications"].toArray();
    for (const auto& value : commArray) {
        CommunicationInfo comm;
        if (comm.fromJson(value.toObject())) {
            communications.append(comm);
        }
    }
    
    // 解析其他配置
    alarms = json["alarms"].toArray();
    scripts = json["scripts"].toArray();
    reports = json["reports"].toArray();
    
    return true;
}

// 查找功能实现
ScreenInfo* Project::findScreen(const QString& id) {
    for (auto& screen : screens) {
        if (screen.id == id) {
            return &screen;
        }
    }
    return nullptr;
}

TagInfo* Project::findTag(const QString& id) {
    for (auto& tag : tags) {
        if (tag.id == id) {
            return &tag;
        }
    }
    return nullptr;
}

CommunicationInfo* Project::findCommunication(const QString& id) {
    for (auto& comm : communications) {
        if (comm.id == id) {
            return &comm;
        }
    }
    return nullptr;
}

// 添加/删除功能实现
bool Project::addScreen(const ScreenInfo& screen) {
    if (!isScreenIdUnique(screen.id)) {
        return false;
    }
    screens.append(screen);
    metadata.modified = QDateTime::currentDateTime();
    return true;
}

bool Project::removeScreen(const QString& id) {
    for (int i = 0; i < screens.size(); ++i) {
        if (screens[i].id == id) {
            screens.removeAt(i);
            metadata.modified = QDateTime::currentDateTime();
            return true;
        }
    }
    return false;
}

bool Project::addTag(const TagInfo& tag) {
    if (!isTagIdUnique(tag.id)) {
        return false;
    }
    tags.append(tag);
    metadata.modified = QDateTime::currentDateTime();
    return true;
}

bool Project::removeTag(const QString& id) {
    for (int i = 0; i < tags.size(); ++i) {
        if (tags[i].id == id) {
            tags.removeAt(i);
            metadata.modified = QDateTime::currentDateTime();
            return true;
        }
    }
    return false;
}

bool Project::addCommunication(const CommunicationInfo& comm) {
    if (!isCommunicationIdUnique(comm.id)) {
        return false;
    }
    communications.append(comm);
    metadata.modified = QDateTime::currentDateTime();
    return true;
}

bool Project::removeCommunication(const QString& id) {
    for (int i = 0; i < communications.size(); ++i) {
        if (communications[i].id == id) {
            communications.removeAt(i);
            metadata.modified = QDateTime::currentDateTime();
            return true;
        }
    }
    return false;
}

// ID唯一性验证
bool Project::isScreenIdUnique(const QString& id) const {
    for (const auto& screen : screens) {
        if (screen.id == id) {
            return false;
        }
    }
    return true;
}

bool Project::isTagIdUnique(const QString& id) const {
    for (const auto& tag : tags) {
        if (tag.id == id) {
            return false;
        }
    }
    return true;
}

bool Project::isCommunicationIdUnique(const QString& id) const {
    for (const auto& comm : communications) {
        if (comm.id == id) {
            return false;
        }
    }
    return true;
}

// ProjectFile::ProjectVersion 实现
const QString ProjectVersion::CURRENT_VERSION = "1.0.0";
const QString ProjectVersion::MIN_SUPPORTED_VERSION = "1.0.0";

bool ProjectVersion::isVersionSupported(const QString& version) {
    // 简单的版本比较实现
    return version >= MIN_SUPPORTED_VERSION && version <= CURRENT_VERSION;
}

bool ProjectVersion::needsUpgrade(const QString& version) {
    return version < CURRENT_VERSION;
}

bool ProjectVersion::upgradeProject(Project& project, const QString& fromVersion) {
    // 版本升级逻辑
    if (fromVersion == CURRENT_VERSION) {
        return true; // 无需升级
    }
    
    // 在这里添加版本升级逻辑
    qDebug() << "Upgrading project from version" << fromVersion << "to" << CURRENT_VERSION;
    
    // 更新版本号
    project.metadata.version = CURRENT_VERSION;
    project.metadata.modified = QDateTime::currentDateTime();
    
    return true;
}

} // namespace ProjectFile
