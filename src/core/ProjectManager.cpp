#include "ProjectManager.h"
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>
#include <QStandardPaths>
#include <QTimer>
#include <QDebug>
#include <QUuid>

// 静态成员初始化
ProjectManager* ProjectManagerFactory::s_instance = nullptr;

ProjectManager::ProjectManager(QObject *parent)
    : QObject(parent)
    , m_currentProject(nullptr)
    , m_modified(false)
    , m_autoSaveTimer(new QTimer(this))
    , m_autoSaveEnabled(false)
    , m_autoSaveInterval(5)
    , m_settings(new QSettings("SCADA", "ProjectManager", this))
{
    // 初始化自动保存定时器
    m_autoSaveTimer->setSingleShot(false);
    connect(m_autoSaveTimer, &QTimer::timeout, this, &ProjectManager::onAutoSaveTimer);
    
    // 加载设置
    loadSettings();
    loadRecentProjects();
    
    // 初始化模板
    initializeTemplates();
    
    qDebug() << "ProjectManager initialized";
}

bool ProjectManager::createProject(const QString& name, const QString& path, const QString& templateType) {
    if (name.isEmpty() || path.isEmpty()) {
        handleError("Create Project", "Project name and path cannot be empty");
        return false;
    }
    
    // 检查目录是否存在，不存在则创建
    QString projectDir = QDir(path).absoluteFilePath(name);
    if (!ensureDirectoryExists(projectDir)) {
        handleError("Create Project", "Failed to create project directory: " + projectDir);
        return false;
    }
    
    // 创建项目文件路径
    QString projectFilePath = QDir(projectDir).absoluteFilePath(name + ".scada");
    
    try {
        // 创建新项目
        m_currentProject = std::make_unique<ProjectFile::Project>();
        
        // 设置基本信息
        m_currentProject->metadata.name = name;
        m_currentProject->metadata.author = qgetenv("USERNAME"); // Windows环境变量
        m_currentProject->metadata.description = tr("New SCADA Project");
        m_currentProject->metadata.templateType = templateType;
        m_currentProject->metadata.created = QDateTime::currentDateTime();
        m_currentProject->metadata.modified = QDateTime::currentDateTime();
        
        // 根据模板类型创建项目内容
        if (templateType == "Standard") {
            createStandardTemplate(*m_currentProject);
        } else if (templateType == "Industrial") {
            createIndustrialTemplate(*m_currentProject);
        } else if (templateType == "Mobile") {
            createMobileTemplate(*m_currentProject);
        } else {
            createStandardTemplate(*m_currentProject); // 默认使用标准模板
        }
        
        // 保存项目文件
        if (!saveProjectToFile(projectFilePath)) {
            m_currentProject.reset();
            handleError("Create Project", "Failed to save project file");
            return false;
        }
        
        m_projectPath = projectFilePath;
        m_modified = false;
        
        // 更新最近项目列表
        updateRecentProjects(projectFilePath);
        
        emit projectCreated(projectFilePath);
        emit statusChanged(tr("Project '%1' created successfully").arg(name));
        
        logOperation("Create Project", true);
        return true;
        
    } catch (const std::exception& e) {
        m_currentProject.reset();
        handleError("Create Project", QString("Exception: %1").arg(e.what()));
        return false;
    }
}

bool ProjectManager::openProject(const QString& filePath) {
    if (filePath.isEmpty() || !QFile::exists(filePath)) {
        handleError("Open Project", "Project file does not exist: " + filePath);
        return false;
    }
    
    // 如果有当前项目且已修改，询问用户是否保存
    if (m_currentProject && m_modified) {
        // 在实际应用中，这里应该弹出对话框询问用户
        qDebug() << "Current project has unsaved changes";
    }
    
    try {
        emit progressChanged(10);
        emit statusChanged(tr("Loading project file..."));
        
        // 加载项目文件
        if (!loadProjectFromFile(filePath)) {
            handleError("Open Project", "Failed to load project file: " + filePath);
            return false;
        }
        
        emit progressChanged(50);
        
        // 验证项目数据
        if (!m_currentProject || !m_currentProject->isValid()) {
            m_currentProject.reset();
            handleError("Open Project", "Invalid project file format");
            return false;
        }
        
        emit progressChanged(80);
        
        // 检查版本兼容性
        if (ProjectFile::ProjectVersion::needsUpgrade(m_currentProject->metadata.version)) {
            emit statusChanged(tr("Upgrading project to current version..."));
            if (!ProjectFile::ProjectVersion::upgradeProject(*m_currentProject, m_currentProject->metadata.version)) {
                handleError("Open Project", "Failed to upgrade project version");
                return false;
            }
            m_modified = true; // 标记为已修改，以便保存升级后的版本
        }
        
        m_projectPath = filePath;
        m_modified = false;
        
        // 更新最近项目列表
        updateRecentProjects(filePath);
        
        emit progressChanged(100);
        emit projectOpened(filePath);
        emit statusChanged(tr("Project '%1' opened successfully").arg(getProjectName()));
        
        logOperation("Open Project", true);
        return true;
        
    } catch (const std::exception& e) {
        m_currentProject.reset();
        handleError("Open Project", QString("Exception: %1").arg(e.what()));
        return false;
    }
}

bool ProjectManager::saveProject() {
    if (!m_currentProject) {
        handleError("Save Project", "No project to save");
        return false;
    }
    
    if (m_projectPath.isEmpty()) {
        handleError("Save Project", "Project path not set");
        return false;
    }
    
    return saveProjectToFile(m_projectPath);
}

bool ProjectManager::saveProjectAs(const QString& filePath) {
    if (!m_currentProject) {
        handleError("Save Project As", "No project to save");
        return false;
    }
    
    if (filePath.isEmpty()) {
        handleError("Save Project As", "File path cannot be empty");
        return false;
    }
    
    // 确保目录存在
    QFileInfo fileInfo(filePath);
    if (!ensureDirectoryExists(fileInfo.absolutePath())) {
        handleError("Save Project As", "Failed to create directory: " + fileInfo.absolutePath());
        return false;
    }
    
    if (saveProjectToFile(filePath)) {
        m_projectPath = filePath;
        updateRecentProjects(filePath);
        return true;
    }
    
    return false;
}

bool ProjectManager::closeProject() {
    if (!m_currentProject) {
        return true; // 没有项目需要关闭
    }
    
    // 如果项目已修改，应该询问用户是否保存
    if (m_modified) {
        qDebug() << "Project has unsaved changes";
        // 在实际应用中，这里应该弹出对话框
    }
    
    // 停止自动保存
    if (m_autoSaveTimer->isActive()) {
        m_autoSaveTimer->stop();
    }
    
    // 清理项目数据
    m_currentProject.reset();
    m_projectPath.clear();
    m_modified = false;
    
    emit projectClosed();
    emit statusChanged(tr("Project closed"));
    
    logOperation("Close Project", true);
    return true;
}

bool ProjectManager::importProject(const QString& filePath) {
    // 暂时使用openProject的逻辑，后续可以扩展支持其他格式
    return openProject(filePath);
}

bool ProjectManager::exportProject(const QString& filePath, ExportFormat format) {
    if (!m_currentProject) {
        handleError("Export Project", "No project to export");
        return false;
    }
    
    try {
        switch (format) {
        case ExportFormat::JSON: {
            QJsonDocument doc(m_currentProject->toJson());
            QFile file(filePath);
            if (!file.open(QIODevice::WriteOnly)) {
                handleError("Export Project", "Cannot open file for writing: " + filePath);
                return false;
            }
            file.write(doc.toJson());
            break;
        }
        case ExportFormat::XML:
            // TODO: 实现XML导出
            handleError("Export Project", "XML export not implemented yet");
            return false;
            
        case ExportFormat::ZIP_ARCHIVE:
            // TODO: 实现ZIP导出
            handleError("Export Project", "ZIP export not implemented yet");
            return false;
        }
        
        emit statusChanged(tr("Project exported to: %1").arg(filePath));
        logOperation("Export Project", true);
        return true;
        
    } catch (const std::exception& e) {
        handleError("Export Project", QString("Exception: %1").arg(e.what()));
        return false;
    }
}

QString ProjectManager::getProjectName() const {
    if (m_currentProject) {
        return m_currentProject->metadata.name;
    }
    return QString();
}

QString ProjectManager::getProjectDirectory() const {
    if (!m_projectPath.isEmpty()) {
        return QFileInfo(m_projectPath).absolutePath();
    }
    return QString();
}

void ProjectManager::addToRecentProjects(const QString& filePath) {
    updateRecentProjects(filePath);
}

void ProjectManager::removeFromRecentProjects(const QString& filePath) {
    if (m_recentProjects.removeAll(filePath) > 0) {
        saveRecentProjects();
        emit recentProjectsChanged();
    }
}

void ProjectManager::clearRecentProjects() {
    if (!m_recentProjects.isEmpty()) {
        m_recentProjects.clear();
        saveRecentProjects();
        emit recentProjectsChanged();
    }
}

bool ProjectManager::isValidProjectFile(const QString& filePath) const {
    try {
        QFile file(filePath);
        if (!file.open(QIODevice::ReadOnly)) {
            return false;
        }
        
        QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
        if (doc.isNull() || !doc.isObject()) {
            return false;
        }
        
        QJsonObject obj = doc.object();
        return obj.contains("fileFormat") && 
               obj["fileFormat"].toString() == "SCADA_Project" &&
               obj.contains("formatVersion") &&
               ProjectFile::ProjectVersion::isVersionSupported(obj["formatVersion"].toString());
               
    } catch (...) {
        return false;
    }
}

QString ProjectManager::getProjectFileVersion(const QString& filePath) const {
    try {
        QFile file(filePath);
        if (!file.open(QIODevice::ReadOnly)) {
            return QString();
        }
        
        QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
        if (doc.isNull() || !doc.isObject()) {
            return QString();
        }
        
        return doc.object()["formatVersion"].toString();
        
    } catch (...) {
        return QString();
    }
}

void ProjectManager::markProjectAsModified() {
    if (m_currentProject && !m_modified) {
        m_modified = true;
        m_currentProject->metadata.modified = QDateTime::currentDateTime();
        emit projectModified();
    }
}

void ProjectManager::markProjectAsSaved() {
    if (m_modified) {
        m_modified = false;
        emit statusChanged(tr("Project saved"));
    }
}

QStringList ProjectManager::getAvailableTemplates() const {
    return QStringList() << "Standard" << "Industrial" << "Mobile";
}

bool ProjectManager::createProjectFromTemplate(const QString& templateName, const QString& projectName, const QString& projectPath) {
    return createProject(projectName, projectPath, templateName);
}

ProjectManager::ProjectStats ProjectManager::getProjectStatistics() const {
    ProjectStats stats = {};
    
    if (m_currentProject) {
        stats.screenCount = m_currentProject->getScreenCount();
        stats.tagCount = m_currentProject->getTagCount();
        stats.communicationCount = m_currentProject->getCommunicationCount();
        stats.alarmCount = m_currentProject->alarms.size();
        stats.scriptCount = m_currentProject->scripts.size();
        stats.lastModified = m_currentProject->metadata.modified;
        
        // 计算文件大小
        if (!m_projectPath.isEmpty() && QFile::exists(m_projectPath)) {
            QFileInfo fileInfo(m_projectPath);
            stats.fileSize = fileInfo.size();
        }
    }
    
    return stats;
}

void ProjectManager::enableAutoSave(bool enable, int intervalMinutes) {
    m_autoSaveEnabled = enable;
    m_autoSaveInterval = intervalMinutes;
    
    if (enable && m_currentProject) {
        m_autoSaveTimer->start(intervalMinutes * 60 * 1000); // 转换为毫秒
    } else {
        m_autoSaveTimer->stop();
    }
    
    saveSettings();
}

void ProjectManager::performAutoSave() {
    if (m_currentProject && m_modified && !m_projectPath.isEmpty()) {
        // 创建备份文件名
        QString backupPath = m_projectPath + ".autosave";
        
        if (saveProjectToFile(backupPath)) {
            qDebug() << "Auto-save completed:" << backupPath;
            emit statusChanged(tr("Auto-saved"));
        } else {
            qWarning() << "Auto-save failed";
        }
    }
}

void ProjectManager::onAutoSaveTimer() {
    performAutoSave();
}

// 私有方法实现
bool ProjectManager::loadProjectFromFile(const QString& filePath) {
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        return false;
    }
    
    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    if (doc.isNull() || !doc.isObject()) {
        return false;
    }
    
    m_currentProject = std::make_unique<ProjectFile::Project>();
    return m_currentProject->fromJson(doc.object());
}

bool ProjectManager::saveProjectToFile(const QString& filePath) {
    if (!m_currentProject) {
        return false;
    }
    
    try {
        // 确保目录存在
        QFileInfo fileInfo(filePath);
        if (!ensureDirectoryExists(fileInfo.absolutePath())) {
            return false;
        }
        
        // 更新修改时间
        m_currentProject->metadata.modified = QDateTime::currentDateTime();
        
        // 序列化项目数据
        QJsonDocument doc(m_currentProject->toJson());
        
        // 写入文件
        QFile file(filePath);
        if (!file.open(QIODevice::WriteOnly)) {
            return false;
        }
        
        file.write(doc.toJson());
        
        m_modified = false;
        emit projectSaved(filePath);
        emit statusChanged(tr("Project saved: %1").arg(QFileInfo(filePath).fileName()));
        
        logOperation("Save Project", true);
        return true;
        
    } catch (const std::exception& e) {
        handleError("Save Project", QString("Exception: %1").arg(e.what()));
        return false;
    }
}

void ProjectManager::updateRecentProjects(const QString& filePath) {
    // 移除已存在的项目路径
    m_recentProjects.removeAll(filePath);
    
    // 添加到列表开头
    m_recentProjects.prepend(filePath);
    
    // 限制列表长度
    while (m_recentProjects.size() > MAX_RECENT_PROJECTS) {
        m_recentProjects.removeLast();
    }
    
    // 移除不存在的文件
    auto it = m_recentProjects.begin();
    while (it != m_recentProjects.end()) {
        if (!QFile::exists(*it)) {
            it = m_recentProjects.erase(it);
        } else {
            ++it;
        }
    }
    
    saveRecentProjects();
    emit recentProjectsChanged();
}

void ProjectManager::loadRecentProjects() {
    m_recentProjects = m_settings->value("RecentProjects").toStringList();
    
    // 移除不存在的文件
    auto it = m_recentProjects.begin();
    while (it != m_recentProjects.end()) {
        if (!QFile::exists(*it)) {
            it = m_recentProjects.erase(it);
        } else {
            ++it;
        }
    }
}

void ProjectManager::saveRecentProjects() {
    m_settings->setValue("RecentProjects", m_recentProjects);
}

void ProjectManager::loadSettings() {
    m_autoSaveEnabled = m_settings->value("AutoSave/Enabled", false).toBool();
    m_autoSaveInterval = m_settings->value("AutoSave/IntervalMinutes", 5).toInt();
}

void ProjectManager::saveSettings() {
    m_settings->setValue("AutoSave/Enabled", m_autoSaveEnabled);
    m_settings->setValue("AutoSave/IntervalMinutes", m_autoSaveInterval);
}

bool ProjectManager::ensureDirectoryExists(const QString& dirPath) {
    QDir dir;
    return dir.mkpath(dirPath);
}

bool ProjectManager::isFileWritable(const QString& filePath) {
    QFileInfo fileInfo(filePath);
    return fileInfo.isWritable() || !fileInfo.exists();
}

QString ProjectManager::generateUniqueFilePath(const QString& basePath) {
    QString uniquePath = basePath;
    int counter = 1;
    
    while (QFile::exists(uniquePath)) {
        QFileInfo fileInfo(basePath);
        uniquePath = fileInfo.absolutePath() + "/" + 
                    fileInfo.baseName() + "_" + QString::number(counter) + 
                    "." + fileInfo.suffix();
        counter++;
    }
    
    return uniquePath;
}

void ProjectManager::initializeTemplates() {
    // 模板初始化逻辑将在模板方法中实现
}

QJsonObject ProjectManager::loadTemplate(const QString& templateName) const {
    // 从资源文件或配置文件加载模板
    // 暂时返回空对象，后续实现
    Q_UNUSED(templateName)
    return QJsonObject();
}

bool ProjectManager::createStandardTemplate(ProjectFile::Project& project) {
    // 创建标准模板内容
    project.config.resolution = QSize(1920, 1080);
    project.config.theme = "Default";
    
    // 添加示例画面
    ProjectFile::ScreenInfo mainScreen;
    mainScreen.id = QUuid::createUuid().toString(QUuid::WithoutBraces);
    mainScreen.name = "Main Screen";
    mainScreen.filePath = "screens/main.json";
    mainScreen.size = project.config.resolution;
    mainScreen.category = "Main";
    mainScreen.isMainScreen = true;
    mainScreen.displayOrder = 1;
    
    project.addScreen(mainScreen);
    
    return true;
}

bool ProjectManager::createIndustrialTemplate(ProjectFile::Project& project) {
    // 创建工业模板内容
    createStandardTemplate(project); // 基于标准模板
    
    project.config.theme = "Industrial";
    
    // 添加工业相关的示例标签
    ProjectFile::TagInfo temperatureTag;
    temperatureTag.id = QUuid::createUuid().toString(QUuid::WithoutBraces);
    temperatureTag.name = "Temperature_01";
    temperatureTag.address = "40001";
    temperatureTag.dataType = "Float";
    temperatureTag.description = "Temperature Sensor 1";
    temperatureTag.minValue = -50.0;
    temperatureTag.maxValue = 200.0;
    temperatureTag.unit = "°C";
    temperatureTag.isAlarmEnabled = true;
    
    project.addTag(temperatureTag);
    
    return true;
}

bool ProjectManager::createMobileTemplate(ProjectFile::Project& project) {
    // 创建移动设备模板内容
    createStandardTemplate(project); // 基于标准模板
    
    project.config.resolution = QSize(1366, 768);
    project.config.theme = "Mobile";
    project.config.defaultFontSize = 14; // 更大的字体适合移动设备
    
    return true;
}

bool ProjectManager::validateProjectData(const ProjectFile::Project& project) const {
    // 验证项目数据的完整性和一致性
    return project.isValid();
}

bool ProjectManager::repairProjectData(ProjectFile::Project& project) {
    // 修复项目数据中的错误
    Q_UNUSED(project)
    return true;
}

void ProjectManager::handleError(const QString& operation, const QString& error) {
    QString errorMsg = QString("%1: %2").arg(operation, error);
    qWarning() << errorMsg;
    emit errorOccurred(errorMsg);
}

void ProjectManager::logOperation(const QString& operation, bool success) {
    qDebug() << "ProjectManager::" << operation << (success ? "SUCCESS" : "FAILED");
}

// ProjectManagerFactory 实现
ProjectManager* ProjectManagerFactory::createInstance(QObject* parent) {
    if (!s_instance) {
        s_instance = new ProjectManager(parent);
    }
    return s_instance;
}

ProjectManager* ProjectManagerFactory::getInstance() {
    return s_instance;
}
