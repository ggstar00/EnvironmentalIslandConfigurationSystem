#ifndef TOOLBOX_CATEGORY_H
#define TOOLBOX_CATEGORY_H

#include <QTreeWidget>
#include <QTreeWidgetItem>
#include <QString>
#include <QList>
#include "../GraphicElement.h"

/**
 * @brief 工具箱分类基类
 * 每个工具箱分类（如脱硫设备、脱硝设备等）都继承此类
 */
class ToolboxCategory
{
public:
    struct ToolItem
    {
        QString name;                     // 工具名称
        QString displayName;              // 显示名称（支持翻译）
        GraphicElement::ElementType type; // 元素类型
        QString iconPath;                 // 图标路径
        QString description;              // 描述信息
    };

    explicit ToolboxCategory(const QString &categoryName);
    virtual ~ToolboxCategory() = default;

    // 获取分类名称
    QString getCategoryName() const { return m_categoryName; }

    // 获取工具列表
    QList<ToolItem> getTools() const { return m_tools; }

    // 创建QTreeWidgetItem
    virtual QTreeWidgetItem *createTreeWidgetItem(QTreeWidget *parent) const;

    // 纯虚函数，子类必须实现
    virtual void initializeTools() = 0;

protected:
    // 添加工具到列表
    void addTool(const QString &name, const QString &displayName,
                 GraphicElement::ElementType type, const QString &iconPath = "",
                 const QString &description = "");

private:
    QString m_categoryName;
    QList<ToolItem> m_tools;
};

#endif // TOOLBOX_CATEGORY_H
