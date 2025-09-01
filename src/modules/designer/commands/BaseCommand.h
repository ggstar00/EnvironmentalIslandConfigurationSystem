#ifndef BASE_COMMAND_H
#define BASE_COMMAND_H

#include <QUndoCommand>
#include <QGraphicsScene>
#include <QList>
#include <QPointF>

class GraphicElement;
class HMIDesigner;

/**
 * @brief 所有撤销/重做命令的基类
 *
 * 提供统一的命令接口和通用功能
 */
class BaseCommand : public QUndoCommand
{
public:
    explicit BaseCommand(HMIDesigner *designer, QUndoCommand *parent = nullptr);
    virtual ~BaseCommand() = default;

protected:
    HMIDesigner *m_designer; ///< 设计器引用
    QGraphicsScene *m_scene; ///< 图形场景引用

    // 辅助方法
    void updateSelection(const QList<GraphicElement *> &elements);
    void emitElementChanged(GraphicElement *element);
};

#endif // BASE_COMMAND_H
