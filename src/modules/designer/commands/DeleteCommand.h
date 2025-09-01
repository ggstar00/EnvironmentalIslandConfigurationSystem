#ifndef DELETE_COMMAND_H
#define DELETE_COMMAND_H

#include "BaseCommand.h"
#include <QMap>
#include <QPointF>

class GraphicElement;

/**
 * @brief 删除元素命令
 *
 * 支持删除多个元素，可撤销/重做
 */
class DeleteCommand : public BaseCommand
{
public:
    /**
     * @brief 构造删除命令
     * @param designer 设计器引用
     * @param elements 要删除的元素列表
     * @param parent 父命令
     */
    DeleteCommand(HMIDesigner *designer,
                  const QList<GraphicElement *> &elements,
                  QUndoCommand *parent = nullptr);

    ~DeleteCommand();

    void undo() override;
    void redo() override;

private:
    struct ElementInfo
    {
        GraphicElement *element;
        QPointF position;
        bool selected;
    };

    QList<ElementInfo> m_elementInfos; ///< 删除的元素信息
    bool m_firstRedo;                  ///< 是否首次重做
};

#endif // DELETE_COMMAND_H
