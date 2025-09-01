#ifndef CONFIG_MANAGER_H
#define CONFIG_MANAGER_H

#include <QObject>
#include <QSettings>
#include <QVariant>
#include <QVariantMap>
#include <QJsonObject>
#include <QJsonDocument>
#include <QFileSystemWatcher>

class ConfigManager : public QObject
{
    Q_OBJECT

public:
    explicit ConfigManager(QObject *parent = nullptr);
    ~ConfigManager();

    // 初始化和保存
    bool initialize(const QString &configFilePath = QString());
    bool save();
    bool saveAs(const QString &filePath);

    // 配置读写
    void setValue(const QString &key, const QVariant &value);
    QVariant getValue(const QString &key, const QVariant &defaultValue = QVariant()) const;
    
    void setGroup(const QString &group, const QVariantMap &values);
    QVariantMap getGroup(const QString &group) const;

    // JSON配置支持
    void setJsonValue(const QString &key, const QJsonObject &value);
    QJsonObject getJsonValue(const QString &key) const;

    // 配置文件操作
    bool loadFromFile(const QString &filePath);
    bool exportToFile(const QString &filePath, const QString &format = "ini");
    bool importFromFile(const QString &filePath);

    // 配置验证
    bool validate() const;
    QStringList getValidationErrors() const;

    // 备份和恢复
    bool backup(const QString &backupPath = QString());
    bool restore(const QString &backupPath);

signals:
    void configChanged(const QString &key, const QVariant &value);
    void configFileChanged();
    void validationFailed(const QStringList &errors);

private slots:
    void onFileChanged(const QString &path);

private:
    void setupDefaults();
    void setupFileWatcher();
    bool validateConfiguration(QStringList &errors) const;

    QSettings* m_settings;
    QString m_configFilePath;
    QFileSystemWatcher* m_fileWatcher;
    bool m_initialized;
    mutable QStringList m_validationErrors;
};

#endif // CONFIG_MANAGER_H
