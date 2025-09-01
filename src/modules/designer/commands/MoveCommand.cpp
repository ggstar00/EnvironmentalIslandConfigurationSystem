#include "MoveCommand.h"
#include "../GraphicElement.h"
#include "../HMIDesigner.h"

MoveCommand::MoveCommand(HMIDesigner *designer,
                         const QList<GraphicElement *> &elements,
                         const QList<QPointF> &oldPositions,
                         const QList<QPointF> &newPositions,
                         QUndoCommand *parent)
    : BaseCommand(designer, parent), m_elements(elements), m_oldPositions(oldPositions), m_newPositions(newPositions), m_firstRedo(true)
{
    if (elements.size() == 1)
    {
        setText(QObject::tr("Move %1").arg(elements.first()->objectName()));
    }
    else
    {
        setText(QObject::tr("Move %1 elements").arg(elements.size()));
    }
}

void MoveCommand::undo()
{
    applyPositions(m_oldPositions);
    updateSelection(m_elements);

    for (GraphicElement *element : m_elements)
    {
        emitElementChanged(element);
    }
}

void MoveCommand::redo()
{
    // 第一次重做时，位置已经设置，不需要再次应用
    if (!m_firstRedo)
    {
        applyPositions(m_newPositions);
        updateSelection(m_elements);

        for (GraphicElement *element : m_elements)
        {
            emitElementChanged(element);
        }
    }
    m_firstRedo = false;
}

void MoveCommand::applyPositions(const QList<QPointF> &positions)
{
    for (int i = 0; i < m_elements.size() && i < positions.size(); ++i)
    {
        GraphicElement *element = m_elements[i];
        const QPointF &position = positions[i];

        if (element && m_scene && m_scene->items().contains(element))
        {
            element->setPos(position);
        }
    }
}
