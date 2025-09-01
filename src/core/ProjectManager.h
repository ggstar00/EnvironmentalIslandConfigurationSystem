#ifndef PROJECTMANAGER_H
#define PROJECTMANAGER_H

#include <QObject>
#include <QString>
#include <QStringList>
#include <QSettings>
#include <QTimer>
#include <memory>
#include "ProjectFile.h"

/**
 * @brief 项目管理器
 * 
 * 负责项目的创建、打开、保存、关闭等生命周期管理
 * 提供项目文件的序列化和反序列化功能
 * 管理最近打开的项目列表
 */
class ProjectManager : public QObject {
    Q_OBJECT

public:
    enum class ExportFormat {
        JSON,           // JSON格式
        XML,            // XML格式
        ZIP_ARCHIVE     // 压缩包格式
    };

    explicit ProjectManager(QObject *parent = nullptr);
    ~ProjectManager() = default;

    // 项目生命周期管理
    bool createProject(const QString& name, const QString& path, const QString& templateType = "Standard");
    bool openProject(const QString& filePath);
    bool saveProject();
    bool saveProjectAs(const QString& filePath);
    bool closeProject();
    
    // 项目导入/导出
    bool importProject(const QString& filePath);
    bool exportProject(const QString& filePath, ExportFormat format = ExportFormat::JSON);
    
    // 项目信息访问
    ProjectFile::Project* getCurrentProject() const { return m_currentProject.get(); }
    bool hasProject() const { return m_currentProject != nullptr; }
    bool isProjectModified() const { return m_modified; }
    QString getProjectPath() const { return m_projectPath; }
    QString getProjectName() const;
    QString getProjectDirectory() const;
    
    // 最近项目管理
    QStringList getRecentProjects() const { return m_recentProjects; }
    void addToRecentProjects(const QString& filePath);
    void removeFromRecentProjects(const QString& filePath);
    void clearRecentProjects();
    
    // 项目验证
    bool isValidProjectFile(const QString& filePath) const;
    QString getProjectFileVersion(const QString& filePath) const;
    
    // 项目操作
    void markProjectAsModified();
    void markProjectAsSaved();
    
    // 项目模板管理
    QStringList getAvailableTemplates() const;
    bool createProjectFromTemplate(const QString& templateName, const QString& projectName, const QString& projectPath);
    
    // 项目统计信息
    struct ProjectStats {
        int screenCount;
        int tagCount;
        int communicationCount;
        int alarmCount;
        int scriptCount;
        qint64 fileSize;
        QDateTime lastModified;
    };
    ProjectStats getProjectStatistics() const;

public slots:
    // 自动保存功能
    void enableAutoSave(bool enable, int intervalMinutes = 5);
    void performAutoSave();

signals:
    // 项目状态变化信号
    void projectCreated(const QString& projectPath);
    void projectOpened(const QString& projectPath);
    void projectSaved(const QString& projectPath);
    void projectClosed();
    void projectModified();
    
    // 错误和状态信号
    void errorOccurred(const QString& errorMessage);
    void statusChanged(const QString& statusMessage);
    void progressChanged(int percentage);
    
    // 最近项目变化信号
    void recentProjectsChanged();

private slots:
    void onAutoSaveTimer();

private:
    // 核心数据
    std::unique_ptr<ProjectFile::Project> m_currentProject;
    QString m_projectPath;
    bool m_modified;
    
    // 最近项目列表
    QStringList m_recentProjects;
    static const int MAX_RECENT_PROJECTS = 10;
    
    // 自动保存
    QTimer* m_autoSaveTimer;
    bool m_autoSaveEnabled;
    int m_autoSaveInterval;  // 分钟
    
    // 设置管理
    QSettings* m_settings;
    
    // 内部方法
    bool loadProjectFromFile(const QString& filePath);
    bool saveProjectToFile(const QString& filePath);
    
    void updateRecentProjects(const QString& filePath);
    void loadRecentProjects();
    void saveRecentProjects();
    
    void loadSettings();
    void saveSettings();
    
    // 文件操作辅助方法
    bool ensureDirectoryExists(const QString& dirPath);
    bool isFileWritable(const QString& filePath);
    QString generateUniqueFilePath(const QString& basePath);
    
    // 模板管理
    void initializeTemplates();
    QJsonObject loadTemplate(const QString& templateName) const;
    bool createStandardTemplate(ProjectFile::Project& project);
    bool createIndustrialTemplate(ProjectFile::Project& project);
    bool createMobileTemplate(ProjectFile::Project& project);
    
    // 项目验证
    bool validateProjectData(const ProjectFile::Project& project) const;
    bool repairProjectData(ProjectFile::Project& project);
    
    // 错误处理
    void handleError(const QString& operation, const QString& error);
    void logOperation(const QString& operation, bool success);
};

/**
 * @brief 项目创建选项
 */
struct ProjectCreationOptions {
    QString projectName;
    QString projectPath;
    QString description;
    QString author;
    QString company;
    QString templateType;
    QString screenResolution;
    int colorDepth;
    bool enableFullScreen;
    int refreshRate;
    bool includeExamples;
    QStringList enabledFeatures;
    
    ProjectCreationOptions() {
        screenResolution = "1920x1080";
        colorDepth = 32;
        enableFullScreen = true;
        refreshRate = 60;
        includeExamples = false;
        templateType = "empty";
    }
};

/**
 * @brief 项目管理器工厂类
 */
class ProjectManagerFactory {
public:
    static ProjectManager* createInstance(QObject* parent = nullptr);
    static ProjectManager* getInstance();
    
private:
    static ProjectManager* s_instance;
};

#endif // PROJECTMANAGER_H
