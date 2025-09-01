#ifndef CREATE_COMMAND_H
#define CREATE_COMMAND_H

#include "BaseCommand.h"
#include "../HMIDesigner.h"

class GraphicElement;

/**
 * @brief 创建元素命令
 *
 * 支持创建新元素，可撤销/重做
 */
class CreateCommand : public BaseCommand
{
public:
    /**
     * @brief 构造创建命令
     * @param designer 设计器引用
     * @param elementType 元素类型
     * @param position 创建位置
     * @param parent 父命令
     */
    CreateCommand(HMIDesigner *designer,
                  GraphicElement::ElementType elementType,
                  const QPointF &position,
                  QUndoCommand *parent = nullptr);

    ~CreateCommand();

    void undo() override;
    void redo() override;

private:
    GraphicElement::ElementType m_elementType; ///< 元素类型
    QPointF m_position;                        ///< 创建位置
    GraphicElement *m_element;                 ///< 创建的元素
    bool m_firstRedo;                          ///< 是否首次重做

    QString getElementTypeName() const;
};

#endif // CREATE_COMMAND_H
