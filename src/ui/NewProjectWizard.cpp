#include "NewProjectWizard.h"
#include <QMessageBox>
#include <QStandardPaths>
#include <QDir>
#include <QFileInfo>
#include <QSplitter>
#include <QTreeWidget>
#include <QTreeWidgetItemIterator>
#include <QHeaderView>

// =============================================================================
// NewProjectWizard Implementation
// =============================================================================

NewProjectWizard::NewProjectWizard(QWidget *parent)
    : QWizard(parent)
{
    setWindowTitle(tr("新建项目"));
    setWindowIcon(QIcon(":/icons/new_project.png"));
    setPixmap(QWizard::WatermarkPixmap, QPixmap(":/images/watermark.png"));
    setWizardStyle(QWizard::ModernStyle);
    setOption(QWizard::HaveHelpButton, true);
    setOption(QWizard::HelpButtonOnRight, false);
    
    // 添加向导页面
    setPage(Page_Introduction, new IntroductionPage);
    setPage(Page_ProjectInfo, new ProjectInfoPage);
    setPage(Page_DisplayConfig, new DisplayConfigPage);
    setPage(Page_TemplateConfig, new TemplateConfigPage);
    setPage(Page_Conclusion, new ConclusionPage);
    
    setStartId(Page_Introduction);
    
    // 连接帮助按钮
    connect(this, &QWizard::helpRequested, this, &NewProjectWizard::showHelp);
    
    // 设置窗口属性
    resize(800, 600);
    setMinimumSize(700, 500);
}

ProjectCreationOptions NewProjectWizard::getProjectOptions() const
{
    ProjectCreationOptions options;
    
    // 从各个页面获取配置信息
    if (auto* projectInfoPage = qobject_cast<ProjectInfoPage*>(page(Page_ProjectInfo))) {
        options.projectName = projectInfoPage->getProjectName();
        options.projectPath = projectInfoPage->getProjectPath();
        options.description = projectInfoPage->getDescription();
        options.author = projectInfoPage->getAuthor();
        options.company = projectInfoPage->getCompany();
    }
    
    if (auto* displayPage = qobject_cast<DisplayConfigPage*>(page(Page_DisplayConfig))) {
        options.screenResolution = displayPage->getScreenResolution();
        options.colorDepth = displayPage->getColorDepth();
        options.enableFullScreen = displayPage->isFullScreenEnabled();
        options.refreshRate = displayPage->getRefreshRate();
    }
    
    if (auto* templatePage = qobject_cast<TemplateConfigPage*>(page(Page_TemplateConfig))) {
        options.templateType = templatePage->getSelectedTemplate();
        options.includeExamples = templatePage->includeExamples();
        options.enabledFeatures = templatePage->getEnabledFeatures();
    }
    
    return options;
}

void NewProjectWizard::showHelp()
{
    QString helpText;
    
    switch (currentId()) {
    case Page_Introduction:
        helpText = tr("欢迎使用SCADA项目向导。本向导将帮助您创建一个新的工业监控项目。");
        break;
    case Page_ProjectInfo:
        helpText = tr("请输入项目的基本信息，包括项目名称、保存路径、描述等。\n"
                     "项目名称将用作文件夹名称，请确保名称有效。");
        break;
    case Page_DisplayConfig:
        helpText = tr("配置项目的显示参数，包括屏幕分辨率、颜色深度、刷新率等。\n"
                     "这些设置将影响运行时的显示效果。");
        break;
    case Page_TemplateConfig:
        helpText = tr("选择项目模板和要包含的功能模块。\n"
                     "模板提供了预配置的界面和功能，可以加快开发进度。");
        break;
    case Page_Conclusion:
        helpText = tr("确认项目设置并完成创建。\n"
                     "点击'完成'按钮将创建项目文件夹和初始文件。");
        break;
    default:
        helpText = tr("新建项目向导帮助信息。");
        break;
    }
    
    QMessageBox::information(this, tr("帮助"), helpText);
}

// =============================================================================
// IntroductionPage Implementation
// =============================================================================

IntroductionPage::IntroductionPage(QWidget *parent)
    : QWizardPage(parent)
{
    setTitle(tr("新建SCADA项目"));
    setSubTitle(tr("欢迎使用工业监控系统项目向导"));
    setPixmap(QWizard::WatermarkPixmap, QPixmap(":/images/intro_watermark.png"));
    
    QVBoxLayout *layout = new QVBoxLayout;
    
    QLabel *label = new QLabel(tr(
        "<h3>欢迎使用SCADA项目创建向导</h3>"
        "<p>本向导将指导您创建一个新的工业监控项目。在接下来的步骤中，您将能够：</p>"
        "<ul>"
        "<li>配置项目基本信息</li>"
        "<li>设置显示参数</li>"
        "<li>选择项目模板</li>"
        "<li>启用所需功能模块</li>"
        "</ul>"
        "<p>整个过程只需几分钟，创建完成后您就可以开始设计监控界面了。</p>"
        "<p><b>提示：</b>您可以随时点击'帮助'按钮获取详细说明。</p>"
    ));
    label->setWordWrap(true);
    
    layout->addWidget(label);
    layout->addStretch();
    
    setLayout(layout);
}

// =============================================================================
// ProjectInfoPage Implementation
// =============================================================================

ProjectInfoPage::ProjectInfoPage(QWidget *parent)
    : QWizardPage(parent)
{
    setTitle(tr("项目信息"));
    setSubTitle(tr("请输入项目的基本信息"));
    
    setupUI();
    
    // 注册必填字段
    registerField("projectName*", m_projectNameEdit);
    registerField("projectPath*", m_projectPathEdit);
    
    // 设置默认值
    setDefaultValues();
}

void ProjectInfoPage::setupUI()
{
    QGridLayout *layout = new QGridLayout;
    
    // 项目名称
    layout->addWidget(new QLabel(tr("项目名称:")), 0, 0);
    m_projectNameEdit = new QLineEdit;
    m_projectNameEdit->setPlaceholderText(tr("输入项目名称"));
    layout->addWidget(m_projectNameEdit, 0, 1);
    
    // 项目路径
    layout->addWidget(new QLabel(tr("项目路径:")), 1, 0);
    QHBoxLayout *pathLayout = new QHBoxLayout;
    m_projectPathEdit = new QLineEdit;
    m_projectPathEdit->setPlaceholderText(tr("选择项目保存路径"));
    m_browseButton = new QPushButton(tr("浏览..."));
    pathLayout->addWidget(m_projectPathEdit);
    pathLayout->addWidget(m_browseButton);
    layout->addLayout(pathLayout, 1, 1);
    
    // 作者
    layout->addWidget(new QLabel(tr("作者:")), 2, 0);
    m_authorEdit = new QLineEdit;
    m_authorEdit->setPlaceholderText(tr("输入作者姓名"));
    layout->addWidget(m_authorEdit, 2, 1);
    
    // 公司
    layout->addWidget(new QLabel(tr("公司:")), 3, 0);
    m_companyEdit = new QLineEdit;
    m_companyEdit->setPlaceholderText(tr("输入公司名称"));
    layout->addWidget(m_companyEdit, 3, 1);
    
    // 描述
    layout->addWidget(new QLabel(tr("项目描述:")), 4, 0);
    m_descriptionEdit = new QTextEdit;
    m_descriptionEdit->setPlaceholderText(tr("输入项目描述（可选）"));
    m_descriptionEdit->setMaximumHeight(100);
    layout->addWidget(m_descriptionEdit, 4, 1);
    
    // 完整路径显示
    m_fullPathLabel = new QLabel;
    m_fullPathLabel->setStyleSheet("color: #666666; font-style: italic;");
    layout->addWidget(new QLabel(tr("完整路径:")), 5, 0);
    layout->addWidget(m_fullPathLabel, 5, 1);
    
    setLayout(layout);
    
    // 连接信号
    connect(m_browseButton, &QPushButton::clicked, this, &ProjectInfoPage::browseProjectPath);
    connect(m_projectNameEdit, &QLineEdit::textChanged, this, &ProjectInfoPage::updateFullPath);
    connect(m_projectPathEdit, &QLineEdit::textChanged, this, &ProjectInfoPage::updateFullPath);
}

void ProjectInfoPage::setDefaultValues()
{
    // 设置默认项目路径
    QString defaultPath = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
    defaultPath += "/SCADA Projects";
    m_projectPathEdit->setText(defaultPath);
    
    // 获取系统用户名作为默认作者
    QString userName = qgetenv("USERNAME");
    if (userName.isEmpty()) {
        userName = qgetenv("USER");
    }
    m_authorEdit->setText(userName);
}

void ProjectInfoPage::browseProjectPath()
{
    QString path = QFileDialog::getExistingDirectory(this, tr("选择项目路径"), 
                                                     m_projectPathEdit->text());
    if (!path.isEmpty()) {
        m_projectPathEdit->setText(path);
    }
}

void ProjectInfoPage::updateFullPath()
{
    QString basePath = m_projectPathEdit->text();
    QString projectName = m_projectNameEdit->text();
    
    if (!basePath.isEmpty() && !projectName.isEmpty()) {
        QString fullPath = QDir(basePath).absoluteFilePath(projectName);
        m_fullPathLabel->setText(fullPath);
        
        // 检查路径是否已存在
        if (QDir(fullPath).exists()) {
            m_fullPathLabel->setStyleSheet("color: red; font-style: italic;");
            m_fullPathLabel->setText(fullPath + tr(" (路径已存在)"));
        } else {
            m_fullPathLabel->setStyleSheet("color: #666666; font-style: italic;");
        }
    } else {
        m_fullPathLabel->clear();
    }
}

bool ProjectInfoPage::validatePage()
{
    QString projectName = m_projectNameEdit->text().trimmed();
    QString projectPath = m_projectPathEdit->text().trimmed();
    
    // 验证项目名称
    if (projectName.isEmpty()) {
        QMessageBox::warning(this, tr("错误"), tr("请输入项目名称。"));
        return false;
    }
    
    // 验证项目名称格式
    if (projectName.contains(QRegularExpression("[<>:\"/\\|?*]"))) {
        QMessageBox::warning(this, tr("错误"), 
                            tr("项目名称包含无效字符。请避免使用: < > : \" / \\ | ? *"));
        return false;
    }
    
    // 验证项目路径
    if (projectPath.isEmpty()) {
        QMessageBox::warning(this, tr("错误"), tr("请选择项目路径。"));
        return false;
    }
    
    // 检查路径是否存在且可写
    QDir baseDir(projectPath);
    if (!baseDir.exists()) {
        if (!baseDir.mkpath(projectPath)) {
            QMessageBox::warning(this, tr("错误"), tr("无法创建项目路径。"));
            return false;
        }
    }
    
    // 检查目标文件夹是否已存在
    QString fullPath = baseDir.absoluteFilePath(projectName);
    if (QDir(fullPath).exists()) {
        int ret = QMessageBox::question(this, tr("确认"), 
                                       tr("项目文件夹已存在，是否继续？\n这可能会覆盖现有文件。"),
                                       QMessageBox::Yes | QMessageBox::No);
        if (ret != QMessageBox::Yes) {
            return false;
        }
    }
    
    return true;
}

QString ProjectInfoPage::getProjectName() const
{
    return m_projectNameEdit->text().trimmed();
}

QString ProjectInfoPage::getProjectPath() const
{
    return QDir(m_projectPathEdit->text()).absoluteFilePath(m_projectNameEdit->text());
}

QString ProjectInfoPage::getDescription() const
{
    return m_descriptionEdit->toPlainText().trimmed();
}

QString ProjectInfoPage::getAuthor() const
{
    return m_authorEdit->text().trimmed();
}

QString ProjectInfoPage::getCompany() const
{
    return m_companyEdit->text().trimmed();
}

// =============================================================================
// DisplayConfigPage Implementation
// =============================================================================

DisplayConfigPage::DisplayConfigPage(QWidget *parent)
    : QWizardPage(parent)
{
    setTitle(tr("显示配置"));
    setSubTitle(tr("配置项目的显示参数"));
    
    setupUI();
    setDefaultValues();
}

void DisplayConfigPage::setupUI()
{
    QGridLayout *layout = new QGridLayout;
    
    // 屏幕分辨率
    layout->addWidget(new QLabel(tr("屏幕分辨率:")), 0, 0);
    m_resolutionCombo = new QComboBox;
    m_resolutionCombo->addItems({
        "1920x1080 (Full HD)",
        "1680x1050 (WSXGA+)",
        "1600x1200 (UXGA)",
        "1440x900 (WXGA+)",
        "1366x768 (WXGA)",
        "1280x1024 (SXGA)",
        "1280x800 (WXGA)",
        "1024x768 (XGA)",
        "800x600 (SVGA)",
        tr("自定义...")
    });
    layout->addWidget(m_resolutionCombo, 0, 1);
    
    // 自定义分辨率
    m_customResolutionWidget = new QWidget;
    QHBoxLayout *customLayout = new QHBoxLayout(m_customResolutionWidget);
    customLayout->setContentsMargins(0, 0, 0, 0);
    m_widthSpinBox = new QSpinBox;
    m_widthSpinBox->setRange(640, 7680);
    m_heightSpinBox = new QSpinBox;
    m_heightSpinBox->setRange(480, 4320);
    customLayout->addWidget(new QLabel(tr("宽度:")));
    customLayout->addWidget(m_widthSpinBox);
    customLayout->addWidget(new QLabel(tr("高度:")));
    customLayout->addWidget(m_heightSpinBox);
    customLayout->addStretch();
    m_customResolutionWidget->setVisible(false);
    layout->addWidget(m_customResolutionWidget, 1, 1);
    
    // 颜色深度
    layout->addWidget(new QLabel(tr("颜色深度:")), 2, 0);
    m_colorDepthCombo = new QComboBox;
    m_colorDepthCombo->addItems({
        "32位 (True Color)",
        "24位 (True Color)",
        "16位 (High Color)",
        "8位 (256色)"
    });
    layout->addWidget(m_colorDepthCombo, 2, 1);
    
    // 刷新率
    layout->addWidget(new QLabel(tr("刷新率:")), 3, 0);
    m_refreshRateSpinBox = new QSpinBox;
    m_refreshRateSpinBox->setRange(30, 144);
    m_refreshRateSpinBox->setSuffix(" Hz");
    layout->addWidget(m_refreshRateSpinBox, 3, 1);
    
    // 全屏模式
    m_fullScreenCheckBox = new QCheckBox(tr("启用全屏模式"));
    layout->addWidget(m_fullScreenCheckBox, 4, 0, 1, 2);
    
    // 抗锯齿
    m_antiAliasingCheckBox = new QCheckBox(tr("启用抗锯齿"));
    layout->addWidget(m_antiAliasingCheckBox, 5, 0, 1, 2);
    
    // 垂直同步
    m_vsyncCheckBox = new QCheckBox(tr("启用垂直同步"));
    layout->addWidget(m_vsyncCheckBox, 6, 0, 1, 2);
    
    setLayout(layout);
    
    // 连接信号
    connect(m_resolutionCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &DisplayConfigPage::onResolutionChanged);
}

void DisplayConfigPage::setDefaultValues()
{
    m_resolutionCombo->setCurrentText("1920x1080 (Full HD)");
    m_colorDepthCombo->setCurrentText("32位 (True Color)");
    m_refreshRateSpinBox->setValue(60);
    m_fullScreenCheckBox->setChecked(true);
    m_antiAliasingCheckBox->setChecked(true);
    m_vsyncCheckBox->setChecked(false);
    
    m_widthSpinBox->setValue(1920);
    m_heightSpinBox->setValue(1080);
}

void DisplayConfigPage::onResolutionChanged(int index)
{
    bool isCustom = (index == m_resolutionCombo->count() - 1);
    m_customResolutionWidget->setVisible(isCustom);
    
    if (!isCustom) {
        // 解析预设分辨率
        QString resolution = m_resolutionCombo->currentText();
        QRegularExpression regex(R"((\d+)x(\d+))");
        QRegularExpressionMatch match = regex.match(resolution);
        if (match.hasMatch()) {
            m_widthSpinBox->setValue(match.captured(1).toInt());
            m_heightSpinBox->setValue(match.captured(2).toInt());
        }
    }
}

QString DisplayConfigPage::getScreenResolution() const
{
    if (m_resolutionCombo->currentIndex() == m_resolutionCombo->count() - 1) {
        // 自定义分辨率
        return QString("%1x%2").arg(m_widthSpinBox->value()).arg(m_heightSpinBox->value());
    } else {
        // 预设分辨率
        QString resolution = m_resolutionCombo->currentText();
        QRegularExpression regex(R"((\d+x\d+))");
        QRegularExpressionMatch match = regex.match(resolution);
        return match.hasMatch() ? match.captured(1) : "1920x1080";
    }
}

int DisplayConfigPage::getColorDepth() const
{
    QString colorDepth = m_colorDepthCombo->currentText();
    if (colorDepth.contains("32位")) return 32;
    if (colorDepth.contains("24位")) return 24;
    if (colorDepth.contains("16位")) return 16;
    if (colorDepth.contains("8位")) return 8;
    return 32;
}

bool DisplayConfigPage::isFullScreenEnabled() const
{
    return m_fullScreenCheckBox->isChecked();
}

int DisplayConfigPage::getRefreshRate() const
{
    return m_refreshRateSpinBox->value();
}

bool DisplayConfigPage::isAntiAliasingEnabled() const
{
    return m_antiAliasingCheckBox->isChecked();
}

bool DisplayConfigPage::isVSyncEnabled() const
{
    return m_vsyncCheckBox->isChecked();
}

// =============================================================================
// TemplateConfigPage Implementation
// =============================================================================

TemplateConfigPage::TemplateConfigPage(QWidget *parent)
    : QWizardPage(parent)
{
    setTitle(tr("模板配置"));
    setSubTitle(tr("选择项目模板和功能模块"));
    
    setupUI();
    setDefaultValues();
}

void TemplateConfigPage::setupUI()
{
    QHBoxLayout *mainLayout = new QHBoxLayout;
    
    // 左侧模板选择
    QVBoxLayout *leftLayout = new QVBoxLayout;
    leftLayout->addWidget(new QLabel(tr("项目模板:")));
    
    m_templateList = new QListWidget;
    m_templateList->addItem(createTemplateItem("empty", tr("空白项目"), 
                                              tr("创建一个空白的SCADA项目，包含基本框架")));
    m_templateList->addItem(createTemplateItem("basic", tr("基础监控项目"), 
                                              tr("包含基本的HMI界面和数据采集功能")));
    m_templateList->addItem(createTemplateItem("advanced", tr("高级监控项目"), 
                                              tr("包含完整的监控功能、报警、历史数据等")));
    m_templateList->addItem(createTemplateItem("industrial", tr("工业自动化项目"), 
                                              tr("针对工业自动化场景的完整解决方案")));
    m_templateList->setCurrentRow(0);
    
    leftLayout->addWidget(m_templateList);
    
    // 包含示例数据
    m_includeExamplesCheckBox = new QCheckBox(tr("包含示例数据"));
    leftLayout->addWidget(m_includeExamplesCheckBox);
    
    // 右侧功能模块选择
    QVBoxLayout *rightLayout = new QVBoxLayout;
    rightLayout->addWidget(new QLabel(tr("功能模块:")));
    
    m_featureTree = new QTreeWidget;
    m_featureTree->setHeaderLabels({tr("功能模块"), tr("描述")});
    m_featureTree->header()->setStretchLastSection(true);
    
    setupFeatureTree();
    
    rightLayout->addWidget(m_featureTree);
    
    // 添加到主布局
    QWidget *leftWidget = new QWidget;
    leftWidget->setLayout(leftLayout);
    leftWidget->setMaximumWidth(300);
    
    QWidget *rightWidget = new QWidget;
    rightWidget->setLayout(rightLayout);
    
    QSplitter *splitter = new QSplitter(Qt::Horizontal);
    splitter->addWidget(leftWidget);
    splitter->addWidget(rightWidget);
    splitter->setStretchFactor(0, 0);
    splitter->setStretchFactor(1, 1);
    
    mainLayout->addWidget(splitter);
    setLayout(mainLayout);
    
    // 连接信号
    connect(m_templateList, &QListWidget::currentRowChanged,
            this, &TemplateConfigPage::onTemplateChanged);
}

QListWidgetItem* TemplateConfigPage::createTemplateItem(const QString &id, 
                                                       const QString &name, 
                                                       const QString &description)
{
    QListWidgetItem *item = new QListWidgetItem(name);
    item->setData(Qt::UserRole, id);
    item->setToolTip(description);
    item->setData(Qt::UserRole + 1, description);
    return item;
}

void TemplateConfigPage::setupFeatureTree()
{
    // HMI功能
    QTreeWidgetItem *hmiItem = new QTreeWidgetItem(m_featureTree);
    hmiItem->setText(0, tr("HMI界面"));
    hmiItem->setText(1, tr("人机界面设计功能"));
    hmiItem->setFlags(hmiItem->flags() | Qt::ItemIsUserCheckable);
    hmiItem->setCheckState(0, Qt::Checked);
    hmiItem->setData(0, Qt::UserRole, "hmi");
    
    QTreeWidgetItem *hmiDesigner = new QTreeWidgetItem(hmiItem);
    hmiDesigner->setText(0, tr("界面设计器"));
    hmiDesigner->setText(1, tr("可视化界面设计工具"));
    hmiDesigner->setFlags(hmiDesigner->flags() | Qt::ItemIsUserCheckable);
    hmiDesigner->setCheckState(0, Qt::Checked);
    hmiDesigner->setData(0, Qt::UserRole, "hmi.designer");
    
    QTreeWidgetItem *hmiControls = new QTreeWidgetItem(hmiItem);
    hmiControls->setText(0, tr("控件库"));
    hmiControls->setText(1, tr("丰富的工业控件库"));
    hmiControls->setFlags(hmiControls->flags() | Qt::ItemIsUserCheckable);
    hmiControls->setCheckState(0, Qt::Checked);
    hmiControls->setData(0, Qt::UserRole, "hmi.controls");
    
    // 数据采集
    QTreeWidgetItem *dataItem = new QTreeWidgetItem(m_featureTree);
    dataItem->setText(0, tr("数据采集"));
    dataItem->setText(1, tr("实时数据采集和处理"));
    dataItem->setFlags(dataItem->flags() | Qt::ItemIsUserCheckable);
    dataItem->setCheckState(0, Qt::Checked);
    dataItem->setData(0, Qt::UserRole, "data");
    
    QTreeWidgetItem *dataOpcua = new QTreeWidgetItem(dataItem);
    dataOpcua->setText(0, tr("OPC UA客户端"));
    dataOpcua->setText(1, tr("支持OPC UA协议"));
    dataOpcua->setFlags(dataOpcua->flags() | Qt::ItemIsUserCheckable);
    dataOpcua->setCheckState(0, Qt::Checked);
    dataOpcua->setData(0, Qt::UserRole, "data.opcua");
    
    QTreeWidgetItem *dataModbus = new QTreeWidgetItem(dataItem);
    dataModbus->setText(0, tr("Modbus客户端"));
    dataModbus->setText(1, tr("支持Modbus TCP/RTU协议"));
    dataModbus->setFlags(dataModbus->flags() | Qt::ItemIsUserCheckable);
    dataModbus->setCheckState(0, Qt::Checked);
    dataModbus->setData(0, Qt::UserRole, "data.modbus");
    
    // 报警系统
    QTreeWidgetItem *alarmItem = new QTreeWidgetItem(m_featureTree);
    alarmItem->setText(0, tr("报警系统"));
    alarmItem->setText(1, tr("实时报警监控和管理"));
    alarmItem->setFlags(alarmItem->flags() | Qt::ItemIsUserCheckable);
    alarmItem->setCheckState(0, Qt::Checked);
    alarmItem->setData(0, Qt::UserRole, "alarm");
    
    // 历史数据
    QTreeWidgetItem *historyItem = new QTreeWidgetItem(m_featureTree);
    historyItem->setText(0, tr("历史数据"));
    historyItem->setText(1, tr("数据存储和历史查询"));
    historyItem->setFlags(historyItem->flags() | Qt::ItemIsUserCheckable);
    historyItem->setCheckState(0, Qt::Unchecked);
    historyItem->setData(0, Qt::UserRole, "history");
    
    // 报表系统
    QTreeWidgetItem *reportItem = new QTreeWidgetItem(m_featureTree);
    reportItem->setText(0, tr("报表系统"));
    reportItem->setText(1, tr("数据报表生成和打印"));
    reportItem->setFlags(reportItem->flags() | Qt::ItemIsUserCheckable);
    reportItem->setCheckState(0, Qt::Unchecked);
    reportItem->setData(0, Qt::UserRole, "report");
    
    // 用户管理
    QTreeWidgetItem *userItem = new QTreeWidgetItem(m_featureTree);
    userItem->setText(0, tr("用户管理"));
    userItem->setText(1, tr("用户权限和安全管理"));
    userItem->setFlags(userItem->flags() | Qt::ItemIsUserCheckable);
    userItem->setCheckState(0, Qt::Unchecked);
    userItem->setData(0, Qt::UserRole, "user");
    
    m_featureTree->expandAll();
}

void TemplateConfigPage::setDefaultValues()
{
    m_templateList->setCurrentRow(0);
    m_includeExamplesCheckBox->setChecked(true);
}

void TemplateConfigPage::onTemplateChanged(int index)
{
    if (index < 0) return;
    
    QListWidgetItem *item = m_templateList->item(index);
    QString templateId = item->data(Qt::UserRole).toString();
    
    // 根据模板类型自动调整功能模块选择
    updateFeatureSelection(templateId);
}

void TemplateConfigPage::updateFeatureSelection(const QString &templateId)
{
    QTreeWidgetItemIterator it(m_featureTree);
    while (*it) {
        QTreeWidgetItem *item = *it;
        QString featureId = item->data(0, Qt::UserRole).toString();
        
        if (!featureId.isEmpty()) {
            Qt::CheckState state = Qt::Unchecked;
            
            if (templateId == "empty") {
                // 空白项目只启用基本功能
                if (featureId == "hmi" || featureId.startsWith("hmi.")) {
                    state = Qt::Checked;
                }
            } else if (templateId == "basic") {
                // 基础项目启用HMI和数据采集
                if (featureId == "hmi" || featureId.startsWith("hmi.") ||
                    featureId == "data" || featureId.startsWith("data.")) {
                    state = Qt::Checked;
                }
            } else if (templateId == "advanced") {
                // 高级项目启用大部分功能
                if (featureId != "user") {
                    state = Qt::Checked;
                }
            } else if (templateId == "industrial") {
                // 工业项目启用所有功能
                state = Qt::Checked;
            }
            
            item->setCheckState(0, state);
        }
        ++it;
    }
}

QString TemplateConfigPage::getSelectedTemplate() const
{
    QListWidgetItem *item = m_templateList->currentItem();
    return item ? item->data(Qt::UserRole).toString() : "empty";
}

bool TemplateConfigPage::includeExamples() const
{
    return m_includeExamplesCheckBox->isChecked();
}

QStringList TemplateConfigPage::getEnabledFeatures() const
{
    QStringList features;
    
    QTreeWidgetItemIterator it(m_featureTree);
    while (*it) {
        QTreeWidgetItem *item = *it;
        QString featureId = item->data(0, Qt::UserRole).toString();
        
        if (!featureId.isEmpty() && item->checkState(0) == Qt::Checked) {
            features << featureId;
        }
        ++it;
    }
    
    return features;
}

// =============================================================================
// ConclusionPage Implementation
// =============================================================================

ConclusionPage::ConclusionPage(QWidget *parent)
    : QWizardPage(parent)
{
    setTitle(tr("完成"));
    setSubTitle(tr("准备创建项目"));
    
    setupUI();
}

void ConclusionPage::setupUI()
{
    QVBoxLayout *layout = new QVBoxLayout;
    
    QLabel *label = new QLabel(tr(
        "<h3>项目设置完成</h3>"
        "<p>您的项目配置已完成，点击'完成'按钮将创建项目。</p>"
        "<p>创建过程包括：</p>"
        "<ul>"
        "<li>创建项目文件夹和目录结构</li>"
        "<li>生成项目配置文件</li>"
        "<li>根据模板创建初始文件</li>"
        "<li>配置功能模块</li>"
        "</ul>"
        "<p><b>注意：</b>如果目标文件夹已存在，现有文件可能会被覆盖。</p>"
    ));
    label->setWordWrap(true);
    
    m_summaryText = new QTextEdit;
    m_summaryText->setReadOnly(true);
    m_summaryText->setMaximumHeight(200);
    
    layout->addWidget(label);
    layout->addWidget(new QLabel(tr("项目配置摘要:")));
    layout->addWidget(m_summaryText);
    layout->addStretch();
    
    setLayout(layout);
}

void ConclusionPage::initializePage()
{
    // 显示项目配置摘要
    NewProjectWizard *wizard = qobject_cast<NewProjectWizard*>(this->wizard());
    if (!wizard) return;
    
    ProjectCreationOptions options = wizard->getProjectOptions();
    
    QString summary = QString(
        tr("项目名称: %1\n"
           "项目路径: %2\n"
           "作者: %3\n"
           "公司: %4\n"
           "屏幕分辨率: %5\n"
           "颜色深度: %6位\n"
           "全屏模式: %7\n"
           "项目模板: %8\n"
           "包含示例: %9\n"
           "启用功能: %10")
    ).arg(options.projectName)
     .arg(options.projectPath)
     .arg(options.author.isEmpty() ? tr("未指定") : options.author)
     .arg(options.company.isEmpty() ? tr("未指定") : options.company)
     .arg(options.screenResolution)
     .arg(options.colorDepth)
     .arg(options.enableFullScreen ? tr("是") : tr("否"))
     .arg(getTemplateDisplayName(options.templateType))
     .arg(options.includeExamples ? tr("是") : tr("否"))
     .arg(options.enabledFeatures.join(", "));
    
    m_summaryText->setPlainText(summary);
}

QString ConclusionPage::getTemplateDisplayName(const QString &templateId) const
{
    if (templateId == "empty") return tr("空白项目");
    if (templateId == "basic") return tr("基础监控项目");
    if (templateId == "advanced") return tr("高级监控项目");
    if (templateId == "industrial") return tr("工业自动化项目");
    return templateId;
}
