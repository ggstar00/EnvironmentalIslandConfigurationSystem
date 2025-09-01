#ifndef ALIGN_COMMAND_H
#define ALIGN_COMMAND_H

#include "BaseCommand.h"
#include <QPointF>

class GraphicElement;

/**
 * @brief 对齐方式枚举
 */
enum class AlignmentType
{
    Left,    ///< 左对齐
    Right,   ///< 右对齐
    Top,     ///< 上对齐
    Bottom,  ///< 下对齐
    HCenter, ///< 水平居中
    VCenter  ///< 垂直居中
};

/**
 * @brief 元素对齐命令
 *
 * 支持多种对齐方式，可撤销/重做
 */
class AlignCommand : public BaseCommand
{
public: /**
         * @brief 构造对齐命令
         * @param designer 设计器引用
         * @param elements 要对齐的元素列表
         * @param oldPositions 原始位置列表（与elements对应）
         * @param alignType 对齐类型（0-5对应不同对齐方式）
         * @param parent 父命令
         */
    AlignCommand(HMIDesigner *designer,
                 const QList<GraphicElement *> &elements,
                 const QList<QPointF> &oldPositions,
                 int alignType,
                 QUndoCommand *parent = nullptr);

    void undo() override;
    void redo() override;

private:
    QList<GraphicElement *> m_elements; ///< 对齐的元素
    int m_alignType;                    ///< 对齐类型（0-5）
    QList<QPointF> m_oldPositions;      ///< 原始位置
    QList<QPointF> m_newPositions;      ///< 对齐后位置

    void calculateNewPositions();
    void applyPositions(const QList<QPointF> &positions);
    QString getAlignmentTypeName(int alignType);
};

#endif // ALIGN_COMMAND_H
