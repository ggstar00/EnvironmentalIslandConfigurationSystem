#ifndef TOOLBOX_MANAGER_H
#define TOOLBOX_MANAGER_H

#include <QTreeWidget>
#include <QList>
#include <memory>
#include <vector>
#include "ToolboxCategory.h"

class DesulfurizationToolbox;
class DenitrificationToolbox;
class DustRemovalToolbox;
class MonitoringInstrumentsToolbox;

/**
 * @brief 工具箱管理器
 * 统一管理所有工具箱分类，负责初始化和界面创建
 */
class ToolboxManager
{
public:
    ToolboxManager();
    ~ToolboxManager();

    // 初始化所有工具箱
    void initializeToolboxes();

    // 创建工具箱树形控件
    void populateTreeWidget(QTreeWidget *treeWidget);

    // 获取所有工具箱分类
    const std::vector<std::unique_ptr<ToolboxCategory>> &getCategories() const { return m_categories; }

private:
    std::vector<std::unique_ptr<ToolboxCategory>> m_categories;

    void addBasicShapesCategory();
    void addControlElementsCategory();
    void addDataDisplayCategory();
    void addConnectionsCategory();
    void addUtilitySystemsCategory();
    void addProcessEquipmentCategory();
    void addElectricalEquipmentCategory();
};

#endif // TOOLBOX_MANAGER_H
