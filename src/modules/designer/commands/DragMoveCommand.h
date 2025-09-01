#ifndef DRAGMOVECOMMAND_H
#define DRAGMOVECOMMAND_H

#include "BaseCommand.h"
#include <QList>
#include <QPointF>

class GraphicElement;

/**
 * @brief 拖拽移动命令类
 *
 * 处理通过鼠标拖拽移动图形元素的撤销/重做操作
 */
class DragMoveCommand : public BaseCommand
{
public:
    /**
     * @brief 构造函数
     * @param designer HMI设计器实例
     * @param elements 要移动的元素列表
     * @param startPositions 拖拽开始时的位置列表
     * @param endPositions 拖拽结束时的位置列表
     */
    DragMoveCommand(HMIDesigner *designer,
                    const QList<GraphicElement *> &elements,
                    const QList<QPointF> &startPositions,
                    const QList<QPointF> &endPositions);

    // 重写基类方法
    void undo() override;
    void redo() override;

private:
    QList<GraphicElement *> m_elements; // 要移动的元素
    QList<QPointF> m_startPositions;    // 拖拽开始位置
    QList<QPointF> m_endPositions;      // 拖拽结束位置

    /**
     * @brief 应用位置到元素
     * @param positions 位置列表
     */
    void applyPositions(const QList<QPointF> &positions);

    /**
     * @brief 验证参数有效性
     * @return true if valid, false otherwise
     */
    bool validateParameters() const;
};

#endif // DRAGMOVECOMMAND_H
