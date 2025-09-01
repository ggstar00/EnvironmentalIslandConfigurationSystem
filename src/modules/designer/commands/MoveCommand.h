#ifndef MOVE_COMMAND_H
#define MOVE_COMMAND_H

#include "BaseCommand.h"
#include <QPointF>

class GraphicElement;

/**
 * @brief 元素移动命令
 *
 * 支持单个或多个元素的移动操作，可撤销/重做
 */
class MoveCommand : public BaseCommand
{
public: /**
         * @brief 构造移动命令
         * @param designer 设计器引用
         * @param elements 要移动的元素列表
         * @param oldPositions 原始位置列表（与elements对应）
         * @param newPositions 新位置列表（与elements对应）
         * @param parent 父命令
         */
    MoveCommand(HMIDesigner *designer,
                const QList<GraphicElement *> &elements,
                const QList<QPointF> &oldPositions,
                const QList<QPointF> &newPositions,
                QUndoCommand *parent = nullptr);

    void undo() override;
    void redo() override;

private:
    QList<GraphicElement *> m_elements; ///< 移动的元素
    QList<QPointF> m_oldPositions;      ///< 原始位置
    QList<QPointF> m_newPositions;      ///< 新位置
    bool m_firstRedo;                   ///< 是否首次重做

    void applyPositions(const QList<QPointF> &positions);
};

#endif // MOVE_COMMAND_H
