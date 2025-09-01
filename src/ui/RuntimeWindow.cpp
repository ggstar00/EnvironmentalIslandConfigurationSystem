#include "RuntimeWindow.h"
#include "../core/ProjectManager.h"
#include "../core/ProjectFile.h"
#include <QApplication>
#include <QMenuBar>
#include <QToolBar>
#include <QStatusBar>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QComboBox>
#include <QTableWidget>
#include <QTextEdit>
#include <QGroupBox>
#include <QKeyEvent>
#include <QCloseEvent>
#include <QSplitter>
#include <QMessageBox>
#include <QFileDialog>
#include <QTimer>
#include <QAction>
#include <QDebug>

RuntimeWindow::RuntimeWindow(QWidget *parent)
    : QMainWindow(parent), m_projectManager(new ProjectManager(this)), m_currentProject(nullptr), m_updateTimer(new QTimer(this))
{
    setWindowTitle("工业组态监控系统 - 运行端 v1.0");
    setMinimumSize(1000, 700);
    resize(1200, 800);

    setupUI();
    setupMenus();
    setupToolbars();
    setupStatusBar();
    setupConnections();

    // 设置更新定时器
    m_updateTimer->setInterval(1000); // 1秒更新一次
    connect(m_updateTimer, &QTimer::timeout, this, &RuntimeWindow::updateRuntimeData);

    qDebug() << "RuntimeWindow created successfully";
}

RuntimeWindow::~RuntimeWindow()
{
    stopRuntime();
    qDebug() << "RuntimeWindow destroyed";
}

void RuntimeWindow::setupUI()
{
    // 创建中央窗口部件
    QWidget *centralWidget = new QWidget;
    setCentralWidget(centralWidget);

    // 创建主分割器
    QSplitter *mainSplitter = new QSplitter(Qt::Horizontal, centralWidget);

    // 创建运行时画面区域
    setupRuntimeArea(mainSplitter);

    // 创建状态监控面板
    setupMonitorPanel(mainSplitter);

    // 设置分割器比例
    mainSplitter->setStretchFactor(0, 1); // 运行区域可伸缩
    mainSplitter->setStretchFactor(1, 0); // 监控面板固定

    // 设置布局
    QVBoxLayout *layout = new QVBoxLayout(centralWidget);
    layout->addWidget(mainSplitter);
    layout->setContentsMargins(2, 2, 2, 2);
}

void RuntimeWindow::setupRuntimeArea(QSplitter *parent)
{
    // 创建运行时画面区域
    m_runtimeArea = new QWidget;
    m_runtimeArea->setMinimumSize(600, 400);
    m_runtimeArea->setStyleSheet("background-color: #f0f0f0; border: 1px solid gray;");

    // 创建默认布局
    QVBoxLayout *runtimeLayout = new QVBoxLayout(m_runtimeArea);

    QLabel *titleLabel = new QLabel("运行时画面");
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet("font-size: 18px; font-weight: bold; margin: 20px;");

    QLabel *statusLabel = new QLabel("请加载项目文件开始运行");
    statusLabel->setAlignment(Qt::AlignCenter);
    statusLabel->setStyleSheet("color: gray; font-size: 14px;");

    runtimeLayout->addWidget(titleLabel);
    runtimeLayout->addWidget(statusLabel);
    runtimeLayout->addStretch();

    parent->addWidget(m_runtimeArea);
}

void RuntimeWindow::setupMonitorPanel(QSplitter *parent)
{
    // 创建监控面板
    QWidget *monitorWidget = new QWidget;
    monitorWidget->setFixedWidth(350);

    QVBoxLayout *monitorLayout = new QVBoxLayout(monitorWidget);

    // 数据监控
    QGroupBox *dataGroup = new QGroupBox("实时数据");
    QVBoxLayout *dataLayout = new QVBoxLayout(dataGroup);

    m_dataTable = new QTableWidget(0, 3);
    m_dataTable->setHorizontalHeaderLabels(QStringList() << "标签" << "值" << "时间");
    m_dataTable->horizontalHeader()->setStretchLastSection(true);
    m_dataTable->setMaximumHeight(200);
    dataLayout->addWidget(m_dataTable);

    monitorLayout->addWidget(dataGroup);

    // 报警监控
    QGroupBox *alarmGroup = new QGroupBox("报警信息");
    QVBoxLayout *alarmLayout = new QVBoxLayout(alarmGroup);

    m_alarmTable = new QTableWidget(0, 4);
    m_alarmTable->setHorizontalHeaderLabels(QStringList() << "时间" << "标签" << "级别" << "信息");
    m_alarmTable->horizontalHeader()->setStretchLastSection(true);
    m_alarmTable->setMaximumHeight(150);
    alarmLayout->addWidget(m_alarmTable);

    monitorLayout->addWidget(alarmGroup);

    // 系统状态
    QGroupBox *statusGroup = new QGroupBox("系统状态");
    QVBoxLayout *statusLayout = new QVBoxLayout(statusGroup);

    m_systemStatus = new QTextEdit;
    m_systemStatus->setMaximumHeight(120);
    m_systemStatus->setReadOnly(true);
    statusLayout->addWidget(m_systemStatus);

    monitorLayout->addWidget(statusGroup);
    monitorLayout->addStretch();

    parent->addWidget(monitorWidget);
}

void RuntimeWindow::setupMenus()
{
    // 文件菜单
    QMenu *fileMenu = menuBar()->addMenu("文件(&F)");

    QAction *loadProjectAction = new QAction("加载项目(&L)", this);
    loadProjectAction->setShortcut(QKeySequence::Open);
    fileMenu->addAction(loadProjectAction);

    fileMenu->addSeparator();

    QAction *exitAction = new QAction("退出(&X)", this);
    exitAction->setShortcut(QKeySequence::Quit);
    fileMenu->addAction(exitAction);

    // 运行菜单
    QMenu *runMenu = menuBar()->addMenu("运行(&R)");

    QAction *startAction = new QAction("开始运行(&S)", this);
    startAction->setShortcut(QKeySequence("F5"));
    runMenu->addAction(startAction);

    QAction *stopAction = new QAction("停止运行(&T)", this);
    stopAction->setShortcut(QKeySequence("Shift+F5"));
    runMenu->addAction(stopAction);

    runMenu->addSeparator();
    runMenu->addAction("重新加载(&R)");

    // 视图菜单
    QMenu *viewMenu = menuBar()->addMenu("视图(&V)");
    viewMenu->addAction("全屏(&F)");
    viewMenu->addAction("数据监控(&D)");
    viewMenu->addAction("报警列表(&A)");

    // 工具菜单
    QMenu *toolsMenu = menuBar()->addMenu("工具(&T)");
    toolsMenu->addAction("数据导出(&E)");
    toolsMenu->addAction("历史查询(&H)");
    toolsMenu->addAction("系统设置(&S)");

    // 帮助菜单
    QMenu *helpMenu = menuBar()->addMenu("帮助(&H)");
    helpMenu->addAction("关于(&A)");

    // 连接信号
    connect(loadProjectAction, &QAction::triggered, this, &RuntimeWindow::onLoadProject);
    connect(startAction, &QAction::triggered, this, &RuntimeWindow::onStartRuntime);
    connect(stopAction, &QAction::triggered, this, &RuntimeWindow::onStopRuntime);
    connect(exitAction, &QAction::triggered, this, &QWidget::close);
}

void RuntimeWindow::setupToolbars()
{
    // 主工具栏
    QToolBar *mainToolBar = addToolBar("主工具栏");

    QPushButton *loadBtn = new QPushButton("加载项目");
    QPushButton *startBtn = new QPushButton("开始运行");
    QPushButton *stopBtn = new QPushButton("停止运行");

    mainToolBar->addWidget(loadBtn);
    mainToolBar->addSeparator();
    mainToolBar->addWidget(startBtn);
    mainToolBar->addWidget(stopBtn);

    // 连接按钮信号
    connect(loadBtn, &QPushButton::clicked, this, &RuntimeWindow::onLoadProject);
    connect(startBtn, &QPushButton::clicked, this, &RuntimeWindow::onStartRuntime);
    connect(stopBtn, &QPushButton::clicked, this, &RuntimeWindow::onStopRuntime);
}

void RuntimeWindow::setupStatusBar()
{
    m_statusLabel = new QLabel("就绪");
    statusBar()->addWidget(m_statusLabel);

    m_connectionLabel = new QLabel("离线");
    m_connectionLabel->setStyleSheet("color: red;");
    statusBar()->addPermanentWidget(m_connectionLabel);

    QLabel *timeLabel = new QLabel(QDateTime::currentDateTime().toString());
    statusBar()->addPermanentWidget(timeLabel);

    // 更新时间
    QTimer *timeTimer = new QTimer(this);
    connect(timeTimer, &QTimer::timeout, [timeLabel]()
            { timeLabel->setText(QDateTime::currentDateTime().toString()); });
    timeTimer->start(1000);
}

void RuntimeWindow::setupConnections()
{
    // 项目管理器信号
    connect(m_projectManager, &ProjectManager::projectOpened,
            this, [this](const QString &path)
            { onProjectLoaded(nullptr); });
    connect(m_projectManager, &ProjectManager::errorOccurred, this, &RuntimeWindow::onError);
}

void RuntimeWindow::loadProject(const QString &projectPath)
{
    qDebug() << "Loading runtime project:" << projectPath;

    if (m_projectManager->openProject(projectPath))
    {
        setCurrentProject(nullptr); // 简化处理
        m_statusLabel->setText("项目加载成功");
    }
    else
    {
        m_statusLabel->setText("项目加载失败");
    }
}

void RuntimeWindow::setCurrentProject(Project *project)
{
    m_currentProject = project;

    if (project)
    {
        QString projectName = m_projectManager->hasProject() ? m_projectManager->getProjectName() : "未命名项目";
        setWindowTitle(QString("工业组态监控系统 - 运行端 - %1").arg(projectName));
        m_statusLabel->setText(QString("运行项目: %1").arg(projectName));

        // 更新运行时界面
        updateRuntimeInterface();
    }
    else
    {
        setWindowTitle("工业组态监控系统 - 运行端");
        m_statusLabel->setText("无项目");
        // 清空界面
        // clearRuntimeInterface(); // 暂时注释
    }
}

void RuntimeWindow::updateRuntimeInterface()
{
    if (!m_currentProject)
        return;
    // 清空之前的界面
    // clearRuntimeInterface(); // 暂时注释

    // 创建项目信息显示
    QWidget *infoWidget = new QWidget;
    QVBoxLayout *infoLayout = new QVBoxLayout(infoWidget);

    if (m_projectManager->hasProject())
    {
        QString projectName = m_projectManager->getProjectName();
        QLabel *projectLabel = new QLabel(QString("项目: %1").arg(projectName));
        projectLabel->setFont(QFont("Arial", 12, QFont::Bold));
        infoLayout->addWidget(projectLabel);

        QLabel *descLabel = new QLabel(QString("描述: 运行时监控界面"));
        infoLayout->addWidget(descLabel);
    }

    infoWidget->setLayout(infoLayout);
    QVBoxLayout *layout = qobject_cast<QVBoxLayout *>(m_runtimeArea->layout());
    if (layout)
    {
        layout->addWidget(infoWidget);
    }
}

void RuntimeWindow::startRuntime()
{
    if (!m_currentProject)
    {
        QMessageBox::warning(this, "警告", "请先加载项目");
        return;
    }

    qDebug() << "Starting runtime...";

    // 启动数据更新定时器
    m_updateTimer->start();

    // 更新状态
    m_statusLabel->setText("运行中");
    m_connectionLabel->setText("在线");
    m_connectionLabel->setStyleSheet("color: green;");

    // 添加系统状态信息
    m_systemStatus->append(QString("[%1] 运行时启动成功")
                               .arg(QTime::currentTime().toString()));

    // TODO: 启动数据采集
    // TODO: 启动通讯服务
    // TODO: 启动报警监控
}

void RuntimeWindow::stopRuntime()
{
    qDebug() << "Stopping runtime...";

    // 停止数据更新定时器
    m_updateTimer->stop();

    // 更新状态
    m_statusLabel->setText("已停止");
    m_connectionLabel->setText("离线");
    m_connectionLabel->setStyleSheet("color: red;");

    // 添加系统状态信息
    m_systemStatus->append(QString("[%1] 运行时已停止")
                               .arg(QTime::currentTime().toString()));

    // TODO: 停止数据采集
    // TODO: 停止通讯服务
    // TODO: 停止报警监控
}

void RuntimeWindow::updateRuntimeData()
{
    if (!m_currentProject)
    {
        return;
    }

    // TODO: 更新实时数据
    // - 从数据采集模块获取最新数据
    // - 更新界面控件显示
    // - 检查报警条件

    // 暂时模拟一些数据更新
    static int counter = 0;
    counter++;

    // 模拟添加实时数据
    if (m_dataTable->rowCount() < 5)
    {
        int row = m_dataTable->rowCount();
        m_dataTable->insertRow(row);
        m_dataTable->setItem(row, 0, new QTableWidgetItem(QString("TAG_%1").arg(row + 1)));
        m_dataTable->setItem(row, 1, new QTableWidgetItem(QString::number(counter % 100)));
        m_dataTable->setItem(row, 2, new QTableWidgetItem(QTime::currentTime().toString()));
    }
    else
    {
        // 更新现有数据
        for (int i = 0; i < m_dataTable->rowCount(); ++i)
        {
            m_dataTable->setItem(i, 1, new QTableWidgetItem(QString::number((counter + i) % 100)));
            m_dataTable->setItem(i, 2, new QTableWidgetItem(QTime::currentTime().toString()));
        }
    }
}

// 槽函数实现
void RuntimeWindow::onLoadProject()
{
    QString fileName = QFileDialog::getOpenFileName(this,
                                                    "加载项目", "", "项目文件 (*.scada);;运行文件 (*.runtime)");

    if (!fileName.isEmpty())
    {
        loadProject(fileName);
    }
}

void RuntimeWindow::onStartRuntime()
{
    startRuntime();
}

void RuntimeWindow::onStopRuntime()
{
    stopRuntime();
}

void RuntimeWindow::onProjectLoaded(Project *project)
{
    setCurrentProject(project);
}

void RuntimeWindow::onError(const QString &message)
{
    QMessageBox::critical(this, "错误", message);
    m_statusLabel->setText("操作失败");

    m_systemStatus->append(QString("[%1] 错误: %2")
                               .arg(QTime::currentTime().toString())
                               .arg(message));
}

void RuntimeWindow::onCloseProject()
{
    if (m_currentProject)
    {
        setCurrentProject(nullptr);
        m_systemStatus->append(QString("[%1] 项目已关闭")
                                   .arg(QTime::currentTime().toString()));
    }
}

void RuntimeWindow::onShowDisplay()
{
    m_systemStatus->append(QString("[%1] 显示画面")
                               .arg(QTime::currentTime().toString()));
}

void RuntimeWindow::onPreviousDisplay()
{
    m_systemStatus->append(QString("[%1] 切换到上一个画面")
                               .arg(QTime::currentTime().toString()));
}

void RuntimeWindow::onNextDisplay()
{
    m_systemStatus->append(QString("[%1] 切换到下一个画面")
                               .arg(QTime::currentTime().toString()));
}

void RuntimeWindow::onShowAlarms()
{
    m_systemStatus->append(QString("[%1] 显示报警")
                               .arg(QTime::currentTime().toString()));
}

void RuntimeWindow::onAcknowledgeAlarm()
{
    m_systemStatus->append(QString("[%1] 确认报警")
                               .arg(QTime::currentTime().toString()));
}

void RuntimeWindow::onAcknowledgeAllAlarms()
{
    m_systemStatus->append(QString("[%1] 确认所有报警")
                               .arg(QTime::currentTime().toString()));
}

void RuntimeWindow::onShowTrends()
{
    m_systemStatus->append(QString("[%1] 显示趋势")
                               .arg(QTime::currentTime().toString()));
}

void RuntimeWindow::onShowHistory()
{
    m_systemStatus->append(QString("[%1] 显示历史")
                               .arg(QTime::currentTime().toString()));
}

void RuntimeWindow::onExportData()
{
    m_systemStatus->append(QString("[%1] 导出数据")
                               .arg(QTime::currentTime().toString()));
}

void RuntimeWindow::onUpdateDisplay()
{
    // 定时更新显示内容
    updateRuntimeData();
}

void RuntimeWindow::onAlarmStateChanged()
{
    m_systemStatus->append(QString("[%1] 报警状态变化")
                               .arg(QTime::currentTime().toString()));
}

void RuntimeWindow::onCommunicationError()
{
    m_systemStatus->append(QString("[%1] 通讯错误")
                               .arg(QTime::currentTime().toString()));
}

void RuntimeWindow::onSystemStatusUpdate()
{
    m_systemStatus->append(QString("[%1] 系统状态更新")
                               .arg(QTime::currentTime().toString()));
}

void RuntimeWindow::updateStatusBar()
{
    if (m_statusLabel)
    {
        QString status = "运行中";
        if (m_currentProject && m_projectManager->hasProject())
        {
            QString projectName = m_projectManager->getProjectName();
            status = QString("项目: %1 - 运行中").arg(projectName);
        }
        m_statusLabel->setText(status);
    }
}

void RuntimeWindow::keyPressEvent(QKeyEvent *event)
{
    // 处理快捷键
    switch (event->key())
    {
    case Qt::Key_F1:
        onShowAlarms();
        break;
    case Qt::Key_F2:
        onShowTrends();
        break;
    case Qt::Key_Escape:
        onCloseProject();
        break;
    default:
        QMainWindow::keyPressEvent(event);
        break;
    }
}

void RuntimeWindow::closeEvent(QCloseEvent *event)
{
    if (m_currentProject)
    {
        int ret = QMessageBox::question(this, "确认",
                                        "当前有项目正在运行，确定要退出吗？",
                                        QMessageBox::Yes | QMessageBox::No);

        if (ret == QMessageBox::No)
        {
            event->ignore();
            return;
        }
    }

    stopRuntime();
    event->accept();
}
