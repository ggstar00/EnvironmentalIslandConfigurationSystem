#include <QApplication>
#include <QIcon>
#include <QDebug>
#include <QResource>
#include <QDir>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    qDebug() << "=== 测试SVG图标加载 ===";
    
    // 检查资源系统是否正常工作
    qDebug() << "检查资源文件状态:";
    QResource::registerResource(":/");
    
    // 测试一些关键图标
    QStringList testIcons = {
        ":/icons/fgd_tower.svg",
        ":/icons/circulation_pump.svg", 
        ":/icons/scr_reactor.svg",
        ":/icons/esp_field.svg",
        ":/icons/so2_analyzer.svg",
        ":/icons/rectangle.svg",
        ":/icons/button.svg",
        ":/icons/pipe.svg",
        ":/icons/trend_chart.svg"
    };
    
    for (const QString &iconPath : testIcons) {
        QIcon icon(iconPath);
        qDebug() << "图标:" << iconPath << 
                    "是否为空:" << icon.isNull() << 
                    "可用大小:" << icon.availableSizes();
                    
        // 检查资源文件是否存在
        QResource resource(iconPath);
        qDebug() << "  资源存在:" << resource.isValid() << 
                    "大小:" << resource.size() << "字节";
    }
    
    // 列出所有资源
    qDebug() << "\n=== 所有可用资源 ===";
    QDir resourceDir(":/icons");
    if (resourceDir.exists()) {
        QStringList files = resourceDir.entryList(QDir::Files);
        qDebug() << "资源目录中的文件数量:" << files.size();
        for (const QString &file : files) {
            qDebug() << "  " << file;
        }
    } else {
        qDebug() << "错误: 资源目录 :/icons 不存在";
    }
    
    return 0;
}
