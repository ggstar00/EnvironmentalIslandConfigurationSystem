#ifndef KEYBOARDMOVECOMMAND_H
#define KEYBOARDMOVECOMMAND_H

#include "BaseCommand.h"
#include <QList>
#include <QPointF>

class GraphicElement;

/**
 * @brief 键盘移动命令类
 *
 * 处理通过方向键移动图形元素的撤销/重做操作
 */
class KeyboardMoveCommand : public BaseCommand
{
public:
    /**
     * @brief 构造函数
     * @param designer HMI设计器实例
     * @param elements 要移动的元素列表
     * @param offset 移动偏移量
     */
    KeyboardMoveCommand(HMIDesigner *designer,
                        const QList<GraphicElement *> &elements,
                        const QPointF &offset);

    // 重写基类方法
    void undo() override;
    void redo() override;

private:
    QList<GraphicElement *> m_elements; // 要移动的元素
    QList<QPointF> m_oldPositions;      // 原始位置
    QList<QPointF> m_newPositions;      // 移动后位置
    QPointF m_offset;                   // 移动偏移量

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

#endif // KEYBOARDMOVECOMMAND_H
