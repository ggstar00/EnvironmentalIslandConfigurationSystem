#ifndef DISTRIBUTECOMMAND_H
#define DISTRIBUTECOMMAND_H

#include "BaseCommand.h"
#include <QList>
#include <QPointF>

class GraphicElement;

/**
 * @brief 分布命令类
 *
 * 处理图形元素分布排列的撤销/重做操作
 */
class DistributeCommand : public BaseCommand
{
public:
    /**
     * @brief 分布类型枚举
     */
    enum DistributeType
    {
        DistributeHorizontally = 0, // 水平分布
        DistributeVertically = 1,   // 垂直分布
        DistributeHSpacing = 2,     // 水平等距分布
        DistributeVSpacing = 3      // 垂直等距分布
    };

    /**
     * @brief 构造函数
     * @param designer HMI设计器实例
     * @param elements 要分布的元素列表
     * @param oldPositions 原始位置列表
     * @param distributeType 分布类型
     */
    DistributeCommand(HMIDesigner *designer,
                      const QList<GraphicElement *> &elements,
                      const QList<QPointF> &oldPositions,
                      DistributeType distributeType);

    // 重写基类方法
    void undo() override;
    void redo() override;

private:
    QList<GraphicElement *> m_elements; // 要分布的元素
    QList<QPointF> m_oldPositions;      // 原始位置
    QList<QPointF> m_newPositions;      // 分布后位置
    DistributeType m_distributeType;    // 分布类型

    /**
     * @brief 应用位置到元素
     * @param positions 位置列表
     */
    void applyPositions(const QList<QPointF> &positions);

    /**
     * @brief 计算分布后的新位置
     * @return 计算的新位置列表
     */
    QList<QPointF> calculateNewPositions();

    /**
     * @brief 验证参数有效性
     * @return true if valid, false otherwise
     */
    bool validateParameters() const;

    /**
     * @brief 获取分布类型的显示名称
     * @return 分布类型名称
     */
    QString getDistributeTypeName() const;
};

#endif // DISTRIBUTECOMMAND_H
