#ifndef NEWPROJECTWIZARD_H
#define NEWPROJECTWIZARD_H

#include <QtCore/qglobal.h>
#include <QWizard>
#include <QWizardPage>
#include <QLineEdit>
#include <QTextEdit>
#include <QComboBox>
#include <QSpinBox>
#include <QCheckBox>
#include <QLabel>
#include <QGroupBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QFormLayout>
#include <QPushButton>
#include <QFileDialog>
#include <QListWidget>
#include <QStackedWidget>
#include <QTreeWidget>
#include <QRegularExpression>
#include "../core/ProjectManager.h"

/**
 * @brief 新建项目向导
 * 
 * 提供用户友好的项目创建界面，包含多个步骤：
 * 1. 项目基本信息
 * 2. 显示和外观配置
 * 3. 模板选择和内容配置
 * 4. 完成确认
 */
class NewProjectWizard : public QWizard {
    Q_OBJECT

public:
    enum PageId {
        Page_Introduction,
        Page_ProjectInfo,
        Page_DisplayConfig,
        Page_TemplateConfig,
        Page_Conclusion
    };

    explicit NewProjectWizard(QWidget *parent = nullptr);
    ~NewProjectWizard() = default;
      // 获取用户配置的选项
    ProjectCreationOptions getProjectOptions() const;

public:
    void showHelp();

private:
    void setupPages();
    void connectSignals();
    bool validateOptions();
};

/**
 * @brief 介绍页面
 */
class IntroductionPage : public QWizardPage {
    Q_OBJECT

public:
    explicit IntroductionPage(QWidget *parent = nullptr);
};

/**
 * @brief 项目信息页面
 */
class ProjectInfoPage : public QWizardPage {
    Q_OBJECT

public:
    explicit ProjectInfoPage(QWidget *parent = nullptr);
    
    bool validatePage() override;

    QString getProjectName() const;
    QString getProjectPath() const;
    QString getDescription() const;    QString getAuthor() const;
    QString getCompany() const;

public:
    void browseProjectPath();
    void updateFullPath();

private:
    QLineEdit* m_projectNameEdit;
    QLineEdit* m_projectPathEdit;
    QPushButton* m_browseButton;
    QLineEdit* m_authorEdit;
    QLineEdit* m_companyEdit;
    QTextEdit* m_descriptionEdit;
    QLabel* m_fullPathLabel;
    
    void setupUI();
    void setDefaultValues();
};

/**
 * @brief 显示配置页面
 */
class DisplayConfigPage : public QWizardPage {
    Q_OBJECT

public:
    explicit DisplayConfigPage(QWidget *parent = nullptr);

    QString getScreenResolution() const;
    int getColorDepth() const;
    bool isFullScreenEnabled() const;
    int getRefreshRate() const;    bool isAntiAliasingEnabled() const;
    bool isVSyncEnabled() const;

public:
    void onResolutionChanged(int index);

private:
    QComboBox* m_resolutionCombo;
    QWidget* m_customResolutionWidget;
    QSpinBox* m_widthSpinBox;
    QSpinBox* m_heightSpinBox;
    QComboBox* m_colorDepthCombo;
    QSpinBox* m_refreshRateSpinBox;
    QCheckBox* m_fullScreenCheckBox;
    QCheckBox* m_antiAliasingCheckBox;
    QCheckBox* m_vsyncCheckBox;
    
    void setupUI();
    void setDefaultValues();
};

/**
 * @brief 模板配置页面
 */
class TemplateConfigPage : public QWizardPage {
    Q_OBJECT

public:
    explicit TemplateConfigPage(QWidget *parent = nullptr);
      QString getSelectedTemplate() const;    bool includeExamples() const;
    QStringList getEnabledFeatures() const;

public:
    void onTemplateChanged(int index);

private:
    QListWidget* m_templateList;
    QTreeWidget* m_featureTree;
    QCheckBox* m_includeExamplesCheckBox;
    
    void setupUI();
    void setupFeatureTree();
    void setDefaultValues();
    void updateFeatureSelection(const QString& templateId);
    QListWidgetItem* createTemplateItem(const QString& id, const QString& name, const QString& description);
};

/**
 * @brief 完成页面
 */
class ConclusionPage : public QWizardPage {
    Q_OBJECT

public:
    explicit ConclusionPage(QWidget *parent = nullptr);
    
    void initializePage() override;

private:
    QTextEdit* m_summaryText;
    
    void setupUI();
    QString getTemplateDisplayName(const QString& templateId) const;
};

#endif // NEWPROJECTWIZARD_H
