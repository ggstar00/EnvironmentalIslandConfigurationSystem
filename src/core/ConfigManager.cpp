#include "core/ConfigManager.h"
#include <QStandardPaths>
#include <QDir>
#include <QDebug>
#include <QJsonDocument>

ConfigManager::ConfigManager(QObject *parent)
    : QObject(parent)
    , m_settings(nullptr)
    , m_fileWatcher(new QFileSystemWatcher(this))
    , m_initialized(false)
{
    connect(m_fileWatcher, &QFileSystemWatcher::fileChanged, 
            this, &ConfigManager::onFileChanged);
}

ConfigManager::~ConfigManager()
{
    if (m_settings) {
        m_settings->sync();
    }
}

bool ConfigManager::initialize(const QString &configFilePath)
{
    if (m_initialized) {
        return true;
    }

    if (configFilePath.isEmpty()) {
        QString defaultPath = QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation);
        QDir().mkpath(defaultPath);
        m_configFilePath = defaultPath + "/config.ini";
    } else {
        m_configFilePath = configFilePath;
    }

    m_settings = new QSettings(m_configFilePath, QSettings::IniFormat, this);
    
    setupDefaults();
    setupFileWatcher();
    
    m_initialized = true;
    return true;
}

bool ConfigManager::save()
{
    if (m_settings) {
        m_settings->sync();
        return m_settings->status() == QSettings::NoError;
    }
    return false;
}

bool ConfigManager::saveAs(const QString &filePath)
{
    // Implementation for save as
    return false;
}

void ConfigManager::setValue(const QString &key, const QVariant &value)
{
    if (m_settings) {
        m_settings->setValue(key, value);
        emit configChanged(key, value);
    }
}

QVariant ConfigManager::getValue(const QString &key, const QVariant &defaultValue) const
{
    if (m_settings) {
        return m_settings->value(key, defaultValue);
    }
    return defaultValue;
}

void ConfigManager::setGroup(const QString &group, const QVariantMap &values)
{
    if (m_settings) {
        m_settings->beginGroup(group);
        for (auto it = values.begin(); it != values.end(); ++it) {
            m_settings->setValue(it.key(), it.value());
        }
        m_settings->endGroup();
    }
}

QVariantMap ConfigManager::getGroup(const QString &group) const
{
    QVariantMap result;
    if (m_settings) {
        m_settings->beginGroup(group);
        QStringList keys = m_settings->childKeys();
        for (const QString &key : keys) {
            result[key] = m_settings->value(key);
        }
        m_settings->endGroup();
    }
    return result;
}

void ConfigManager::setJsonValue(const QString &key, const QJsonObject &value)
{
    QJsonDocument doc(value);
    setValue(key, doc.toJson(QJsonDocument::Compact));
}

QJsonObject ConfigManager::getJsonValue(const QString &key) const
{
    QVariant value = getValue(key);
    if (value.isValid()) {
        QJsonDocument doc = QJsonDocument::fromJson(value.toByteArray());
        return doc.object();
    }
    return QJsonObject();
}

bool ConfigManager::validate() const
{
    QStringList errors;
    return validateConfiguration(errors);
}

QStringList ConfigManager::getValidationErrors() const
{
    return m_validationErrors;
}

void ConfigManager::setupDefaults()
{
    // 设置默认配置值
    if (!m_settings->contains("System/Language")) {
        setValue("System/Language", "zh_CN");
    }
    if (!m_settings->contains("System/Theme")) {
        setValue("System/Theme", "Dark");
    }
    if (!m_settings->contains("Database/Type")) {
        setValue("Database/Type", "SQLite");
    }
}

void ConfigManager::setupFileWatcher()
{
    if (!m_configFilePath.isEmpty()) {
        m_fileWatcher->addPath(m_configFilePath);
    }
}

bool ConfigManager::validateConfiguration(QStringList &errors) const
{
    errors.clear();
    
    // 基本验证逻辑
    QString dbType = getValue("Database/Type").toString();
    if (dbType.isEmpty()) {
        errors << "Database type not specified";
    }
    
    m_validationErrors = errors;
    return errors.isEmpty();
}

void ConfigManager::onFileChanged(const QString &path)
{
    Q_UNUSED(path)
    emit configFileChanged();
}
