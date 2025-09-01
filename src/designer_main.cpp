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
#include "ui/DesignerWindow.h"

void setupApplication(QApplication &app)
{
    // 设置应用程序信息
    app.setApplicationName("SCADA Designer");
    app.setApplicationDisplayName("工业组态设计器");
    app.setApplicationVersion("1.0.0");
    app.setOrganizationName("Industrial Automation Solutions");
    app.setOrganizationDomain("industrial-scada.com");

    // 设置样式
    app.setStyle(QStyleFactory::create("Fusion"));

    // 设置深色主题
    QPalette darkPalette;
    darkPalette.setColor(QPalette::Window, QColor(53, 53, 53));
    darkPalette.setColor(QPalette::WindowText, Qt::white);
    darkPalette.setColor(QPalette::Base, QColor(25, 25, 25));
    darkPalette.setColor(QPalette::AlternateBase, QColor(53, 53, 53));
    darkPalette.setColor(QPalette::ToolTipBase, Qt::white);
    darkPalette.setColor(QPalette::ToolTipText, Qt::white);
    darkPalette.setColor(QPalette::Text, Qt::white);
    darkPalette.setColor(QPalette::Button, QColor(53, 53, 53));
    darkPalette.setColor(QPalette::ButtonText, Qt::white);
    darkPalette.setColor(QPalette::BrightText, Qt::red);
    darkPalette.setColor(QPalette::Link, QColor(42, 130, 218));
    darkPalette.setColor(QPalette::Highlight, QColor(42, 130, 218));
    darkPalette.setColor(QPalette::HighlightedText, Qt::black);
    app.setPalette(darkPalette);

    // 设置样式表
    QString styleSheet = R"(
        QMainWindow {
            background-color: #353535;
        }
        QMenuBar {
            background-color: #2b2b2b;
            color: white;
            border: 1px solid #1e1e1e;
        }
        QMenuBar::item {
            background-color: transparent;
            padding: 4px 8px;
        }
        QMenuBar::item:selected {
            background-color: #3c3c3c;
        }
        QToolBar {
            background-color: #2b2b2b;
            border: 1px solid #1e1e1e;
            spacing: 3px;
        }
        QStatusBar {
            background-color: #2b2b2b;
            color: white;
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

    QString configDir = QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation);
    if (!QDir().mkpath(configDir))
    {
        missingComponents << "无法创建配置目录";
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

    // 设置国际化
    QTranslator translator;
    QString locale = QLocale::system().name();
    QString translationPath = QApplication::applicationDirPath() + "/translations/";

    // 根据系统语言加载对应的翻译文件
    QString translationFile;
    if (locale.startsWith("zh"))
    {
        translationFile = translationPath + "scada_designer_zh_CN.qm";
    }
    else
    {
        translationFile = translationPath + "scada_designer_en_US.qm";
    }

    // 加载翻译文件
    if (QFile::exists(translationFile))
    {
        if (translator.load(translationFile))
        {
            app.installTranslator(&translator);
            qDebug() << "Loaded translation file:" << translationFile;
        }
        else
        {
            qDebug() << "Failed to load translation file:" << translationFile;
        }
    }
    else
    {
        qDebug() << "Translation file not found:" << translationFile;
    }

    // 设置应用程序
    setupApplication(app);

    // 命令行参数解析
    QCommandLineParser parser;
    parser.setApplicationDescription("工业组态设计器 - 用于创建和编辑SCADA项目");
    parser.addHelpOption();
    parser.addVersionOption();

    QCommandLineOption projectOption(QStringList() << "p" << "project",
                                     "打开指定的项目文件",
                                     "project-file");
    parser.addOption(projectOption);

    parser.process(app);

    // 显示启动画面
    QPixmap splashPixmap(600, 400);
    splashPixmap.fill(QColor(53, 53, 53));

    QPainter painter(&splashPixmap);
    painter.setPen(Qt::white);
    painter.setFont(QFont("Arial", 24, QFont::Bold));
    painter.drawText(splashPixmap.rect(), Qt::AlignCenter,
                     "工业组态设计器\nSCADA Designer\n\n正在启动...");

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
        splash.showMessage("初始化设计器核心...", Qt::AlignBottom | Qt::AlignCenter, Qt::white);
        app.processEvents();

        qDebug() << "Starting SCADA Designer...";
        ApplicationManager appManager;
        if (!appManager.initialize())
        {
            QMessageBox::critical(nullptr, "初始化错误", "设计器初始化失败，请检查配置文件和数据库连接。");
            return -1;
        }

        // 创建设计器主窗口
        splash.showMessage("加载设计器界面...", Qt::AlignBottom | Qt::AlignCenter, Qt::white);
        app.processEvents();
        qDebug() << "Creating DesignerWindow...";
        DesignerWindow designerWindow;
        qDebug() << "DesignerWindow created successfully";

        // 检查是否有命令行指定的项目文件
        if (parser.isSet(projectOption))
        {
            QString projectFile = parser.value(projectOption);
            qDebug() << "Opening project from command line:" << projectFile;
            // TODO: 加载项目文件
        }
        qDebug() << "Finishing splash screen...";
        splash.finish(&designerWindow);
        qDebug() << "Splash finished, about to show window...";

        try
        {
            designerWindow.show();
            qDebug() << "Window shown immediately for debugging";
            qDebug() << "Window visible:" << designerWindow.isVisible();
            qDebug() << "Window size:" << designerWindow.size();

            // 强制处理所有待处理的事件
            QApplication::processEvents();
            qDebug() << "Processed initial events";
        }
        catch (const std::exception &e)
        {
            qDebug() << "Exception while showing window:" << e.what();
            QMessageBox::critical(nullptr, "Error", QString("Failed to show window: %1").arg(e.what()));
        }
        catch (...)
        {
            qDebug() << "Unknown exception while showing window";
            QMessageBox::critical(nullptr, "Error", "Unknown error while showing window");
        }

        /*
        // 延时显示主窗口
        QTimer::singleShot(2000, [&]() {
            qDebug() << "Timer triggered - finishing splash and showing window";
            splash.finish(&designerWindow);
            designerWindow.show();
            qDebug() << "Window shown successfully";
        });
        */
        qDebug() << "Connecting application manager signals...";
        // 连接应用程序管理器信号
        QObject::connect(&appManager, &ApplicationManager::systemError,
                         [&](const QString &error)
                         {
                             QMessageBox::warning(&designerWindow, "系统警告", error);
                         });

        qDebug() << "SCADA Designer started successfully";

        qDebug() << "Starting event loop...";
        // 运行应用程序
        int result = app.exec();
        qDebug() << "Event loop exited with code:" << result;

        // 清理资源
        qDebug() << "Shutting down SCADA Designer...";
        appManager.shutdown();

        qDebug() << "SCADA Designer shutdown complete";
        return result;
    }
    catch (const std::exception &e)
    {
        QString errorMsg = QString("设计器启动失败：%1").arg(e.what());
        QMessageBox::critical(nullptr, "启动错误", errorMsg);
        qCritical() << errorMsg;
        return -1;
    }
    catch (...)
    {
        QString errorMsg = "设计器启动时发生未知错误";
        QMessageBox::critical(nullptr, "启动错误", errorMsg);
        qCritical() << errorMsg;
        return -1;
    }
}
