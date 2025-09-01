#include "ToolboxCategory.h"
#include <QApplication>
#include <QDebug>

ToolboxCategory::ToolboxCategory(const QString &categoryName)
    : m_categoryName(categoryName)
{
}

QTreeWidgetItem *ToolboxCategory::createTreeWidgetItem(QTreeWidget *parent) const
{
    QTreeWidgetItem *categoryItem = new QTreeWidgetItem(parent);
    categoryItem->setText(0, QApplication::translate("ToolboxCategory", m_categoryName.toUtf8().constData()));
    categoryItem->setExpanded(true);

    // 添加工具项
    for (const auto &tool : m_tools)
    {
        QTreeWidgetItem *toolItem = new QTreeWidgetItem(categoryItem);
        toolItem->setText(0, QApplication::translate("ToolboxCategory", tool.displayName.toUtf8().constData()));
        toolItem->setData(0, Qt::UserRole, static_cast<int>(tool.type));

        // 如果有图标，设置图标
        if (!tool.iconPath.isEmpty())
        {
            QIcon icon(tool.iconPath);
            qDebug() << "Loading icon:" << tool.iconPath << "isNull:" << icon.isNull() << "availableSizes:" << icon.availableSizes();

            // 为SVG图标添加明确的尺寸支持
            if (!icon.isNull() && icon.availableSizes().isEmpty())
            {
                // SVG图标需要明确的尺寸，添加常用尺寸
                icon.addPixmap(icon.pixmap(QSize(16, 16)), QIcon::Normal, QIcon::Off);
                icon.addPixmap(icon.pixmap(QSize(24, 24)), QIcon::Normal, QIcon::Off);
                icon.addPixmap(icon.pixmap(QSize(32, 32)), QIcon::Normal, QIcon::Off);
                qDebug() << "  Added explicit sizes for SVG icon, new availableSizes:" << icon.availableSizes();
            }

            toolItem->setIcon(0, icon);
        }

        // 设置工具提示
        if (!tool.description.isEmpty())
        {
            toolItem->setToolTip(0, QApplication::translate("ToolboxCategory", tool.description.toUtf8().constData()));
        }
    }

    return categoryItem;
}

void ToolboxCategory::addTool(const QString &name, const QString &displayName,
                              GraphicElement::ElementType type, const QString &iconPath,
                              const QString &description)
{
    ToolItem tool;
    tool.name = name;
    tool.displayName = displayName;
    tool.type = type;
    tool.iconPath = iconPath;
    tool.description = description;

    m_tools.append(tool);
}
