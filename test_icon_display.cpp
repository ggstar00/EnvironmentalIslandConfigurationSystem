// 测试图标加载的简单程序
#include <QApplication>
#include <QTreeWidget>
#include <QTreeWidgetItem>
#include <QIcon>
#include <QDebug>
#include <QVBoxLayout>
#include <QWidget>
#include <QLabel>

class IconTestWidget : public QWidget
{
public:
    IconTestWidget(QWidget *parent = nullptr) : QWidget(parent)
    {
        setWindowTitle("SVG Icon Loading Test");
        setMinimumSize(400, 600);

        QVBoxLayout *layout = new QVBoxLayout(this);

        // 添加标题
        QLabel *title = new QLabel("SVG图标加载测试", this);
        title->setAlignment(Qt::AlignCenter);
        layout->addWidget(title);

        // 创建树形控件
        QTreeWidget *tree = new QTreeWidget(this);
        tree->setHeaderHidden(true);
        tree->setIconSize(QSize(24, 24));
        layout->addWidget(tree);

        // 测试所有图标
        QStringList iconTests = {
            "脱硫设备/FGD吸收塔::/icons/fgd_tower.svg",
            "脱硫设备/循环泵::/icons/circulation_pump.svg",
            "脱硫设备/储罐::/icons/storage_tank.svg",
            "脱硝设备/SCR反应器::/icons/scr_reactor.svg",
            "脱硝设备/氨储罐::/icons/ammonia_tank.svg",
            "除尘设备/电除尘器::/icons/esp_field.svg",
            "除尘设备/布袋除尘器::/icons/bag_filter.svg",
            "监测仪表/SO2分析仪::/icons/so2_analyzer.svg",
            "监测仪表/NOx分析仪::/icons/nox_analyzer.svg",
            "基本图形/矩形::/icons/rectangle.svg",
            "基本图形/圆形::/icons/circle.svg",
            "控制元件/按钮::/icons/button.svg",
            "控制元件/标签::/icons/label.svg"};

        QMap<QString, QTreeWidgetItem *> categories;

        for (const QString &test : iconTests)
        {
            QStringList parts = test.split(":");
            if (parts.size() != 3)
                continue;

            QString categoryName = parts[0];
            QString itemName = parts[1];
            QString iconPath = parts[2];

            // 创建分类（如果不存在）
            if (!categories.contains(categoryName))
            {
                QTreeWidgetItem *categoryItem = new QTreeWidgetItem(tree);
                categoryItem->setText(0, categoryName);
                categoryItem->setExpanded(true);
                categories[categoryName] = categoryItem;
            }

            // 创建工具项
            QTreeWidgetItem *toolItem = new QTreeWidgetItem(categories[categoryName]);
            toolItem->setText(0, itemName);

            // 尝试加载图标
            QIcon icon(iconPath);
            if (!icon.isNull())
            {
                toolItem->setIcon(0, icon);
                toolItem->setToolTip(0, QString("图标加载成功: %1").arg(iconPath));
                qDebug() << "✓" << iconPath << "加载成功";
            }
            else
            {
                toolItem->setToolTip(0, QString("图标加载失败: %1").arg(iconPath));
                qDebug() << "✗" << iconPath << "加载失败";
            }
        }

        qDebug() << "=== 图标测试完成 ===";
    }
};

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    IconTestWidget widget;
    widget.show();

    return app.exec();
}

#include "test_icon_display.moc"
