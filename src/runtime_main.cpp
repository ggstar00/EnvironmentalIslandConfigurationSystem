#include <QApplication>
#include <QStyleFactory>
#include <QDir>
#include <QMessageBox>
#include <QSplashScreen>
#include <QPixmap>
#include <QPainter>
#include <QTimer>
#include <QDebug>
#include <QTranslator>
#include <QLocale>
#include <QStandardPaths>
#include <QCommandLineParser>

#include "core/ApplicationManager.h"
#include "ui/RuntimeWindow.h"

void setupApplication(QApplication &app)
{
    // 设置应用程序信息
    app.setApplicationName("SCADA Runtime");
    app.setApplicationDisplayName("工业组态运行环境");
    app.setApplicationVersion("1.0.0");
    app.setOrganizationName("Industrial Automation Solutions");
    app.setOrganizationDomain("industrial-scada.com");

    // 设置样式
    app.setStyle(QStyleFactory::create("Fusion"));

    // 设置运行端主题（更加简洁）
    QPalette runtimePalette;
    runtimePalette.setColor(QPalette::Window, QColor(40, 40, 40));
    runtimePalette.setColor(QPalette::WindowText, Qt::white);
    runtimePalette.setColor(QPalette::Base, QColor(30, 30, 30));
    runtimePalette.setColor(QPalette::AlternateBase, QColor(40, 40, 40));
    runtimePalette.setColor(QPalette::ToolTipBase, Qt::white);
    runtimePalette.setColor(QPalette::ToolTipText, Qt::white);
    runtimePalette.setColor(QPalette::Text, Qt::white);
    runtimePalette.setColor(QPalette::Button, QColor(40, 40, 40));
    runtimePalette.setColor(QPalette::ButtonText, Qt::white);
    runtimePalette.setColor(QPalette::BrightText, Qt::red);
    runtimePalette.setColor(QPalette::Link, QColor(42, 130, 218));
    runtimePalette.setColor(QPalette::Highlight, QColor(42, 130, 218));
    runtimePalette.setColor(QPalette::HighlightedText, Qt::black);
    app.setPalette(runtimePalette);

    // 运行端样式表（全屏友好）
    QString styleSheet = R"(
        QMainWindow {
            background-color: #282828;
        }
        QMenuBar {
            background-color: #1e1e1e;
            color: white;
            height: 0px; /* 隐藏菜单栏 */
        }
        QToolBar {
            background-color: #1e1e1e;
            border: none;
            height: 0px; /* 隐藏工具栏 */
        }
        QStatusBar {
            background-color: #1e1e1e;
            color: white;
            height: 20px;
        }
    )";
    app.setStyleSheet(styleSheet);
}

bool checkSystemRequirements()
{
    // 检查系统要求
    QStringList missingComponents;

    // 检查必要的目录
    QString dataDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    if (!QDir().mkpath(dataDir))
    {
        missingComponents << "无法创建数据目录";
    }

    // 检查项目目录
    QString projectsDir = dataDir + "/Projects";
    if (!QDir().mkpath(projectsDir))
    {
        missingComponents << "无法创建项目目录";
    }

    if (!missingComponents.isEmpty())
    {
        QString message = "系统检查失败，缺少以下组件：\n" + missingComponents.join("\n");
        QMessageBox::critical(nullptr, "系统错误", message);
        return false;
    }

    return true;
}

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // 初始化Qt资源
    Q_INIT_RESOURCE(resources);

    // 设置应用程序
    setupApplication(app);

    // 命令行参数解析
    QCommandLineParser parser;
    parser.setApplicationDescription("工业组态运行环境 - 用于运行SCADA项目");
    parser.addHelpOption();
    parser.addVersionOption();

    QCommandLineOption projectOption(QStringList() << "p" << "project",
                                     "运行指定的项目文件",
                                     "project-file");
    parser.addOption(projectOption);

    QCommandLineOption fullscreenOption(QStringList() << "f" << "fullscreen",
                                        "全屏模式运行");
    parser.addOption(fullscreenOption);

    parser.process(app);

    // 显示启动画面
    QPixmap splashPixmap(600, 400);
    splashPixmap.fill(QColor(40, 40, 40));

    QPainter painter(&splashPixmap);
    painter.setPen(Qt::white);
    painter.setFont(QFont("Arial", 24, QFont::Bold));
    painter.drawText(splashPixmap.rect(), Qt::AlignCenter,
                     "工业组态运行环境\nSCADA Runtime\n\n正在启动...");

    QSplashScreen splash(splashPixmap);
    splash.show();
    app.processEvents();

    try
    {
        // 检查系统要求
        splash.showMessage("检查系统要求...", Qt::AlignBottom | Qt::AlignCenter, Qt::white);
        app.processEvents();

        if (!checkSystemRequirements())
        {
            return -1;
        }

        // 初始化应用程序管理器
        splash.showMessage("初始化运行环境...", Qt::AlignBottom | Qt::AlignCenter, Qt::white);
        app.processEvents();

        qDebug() << "Starting SCADA Runtime...";
        ApplicationManager appManager;
        if (!appManager.initialize())
        {
            QMessageBox::critical(nullptr, "初始化错误", "运行环境初始化失败，请检查配置文件和数据库连接。");
            return -1;
        }

        // 创建运行时主窗口
        splash.showMessage("加载运行界面...", Qt::AlignBottom | Qt::AlignCenter, Qt::white);
        app.processEvents();

        RuntimeWindow runtimeWindow;

        // 检查是否有命令行指定的项目文件
        if (parser.isSet(projectOption))
        {
            QString projectFile = parser.value(projectOption);
            qDebug() << "Loading project from command line:" << projectFile;
            // TODO: 加载并运行项目文件
        }

        // 检查是否全屏模式
        bool isFullscreen = parser.isSet(fullscreenOption);

        // 延时显示主窗口
        QTimer::singleShot(2000, [&]()
                           {
            splash.finish(&runtimeWindow);
            if (isFullscreen) {
                runtimeWindow.showFullScreen();
            } else {
                runtimeWindow.show();
            } });

        // 连接应用程序管理器信号
        QObject::connect(&appManager, &ApplicationManager::systemError,
                         [&](const QString &error)
                         {
                             QMessageBox::warning(&runtimeWindow, "运行时警告", error);
                         });

        qDebug() << "SCADA Runtime started successfully";

        // 运行应用程序
        int result = app.exec();

        // 清理资源
        qDebug() << "Shutting down SCADA Runtime...";
        appManager.shutdown();

        qDebug() << "SCADA Runtime shutdown complete";
        return result;
    }
    catch (const std::exception &e)
    {
        QString errorMsg = QString("运行环境启动失败：%1").arg(e.what());
        QMessageBox::critical(nullptr, "启动错误", errorMsg);
        qCritical() << errorMsg;
        return -1;
    }
    catch (...)
    {
        QString errorMsg = "运行环境启动时发生未知错误";
        QMessageBox::critical(nullptr, "启动错误", errorMsg);
        qCritical() << errorMsg;
        return -1;
    }
}
