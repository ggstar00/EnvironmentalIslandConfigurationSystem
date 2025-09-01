#include "DragMoveCommand.h"
#include "../GraphicElement.h"
#include "../HMIDesigner.h"
#include <QDebug>

DragMoveCommand::DragMoveCommand(HMIDesigner *designer,
                                 const QList<GraphicElement *> &elements,
                                 const QList<QPointF> &startPositions,
                                 const QList<QPointF> &endPositions)
    : BaseCommand(designer), m_elements(elements), m_startPositions(startPositions), m_endPositions(endPositions)
{
    if (!validateParameters())
    {
        qWarning() << "DragMoveCommand: Invalid parameters";
    }
}

void DragMoveCommand::undo()
{
    if (!validateParameters())
    {
        qWarning() << "DragMoveCommand::undo: Invalid parameters";
        return;
    }

    applyPositions(m_startPositions);
    qDebug() << "DragMoveCommand: Undo drag move for" << m_elements.size() << "elements";
}

void DragMoveCommand::redo()
{
    if (!validateParameters())
    {
        qWarning() << "DragMoveCommand::redo: Invalid parameters";
        return;
    }

    applyPositions(m_endPositions);
    qDebug() << "DragMoveCommand: Redo drag move for" << m_elements.size() << "elements";
}

void DragMoveCommand::applyPositions(const QList<QPointF> &positions)
{
    if (positions.size() != m_elements.size())
    {
        qWarning() << "DragMoveCommand::applyPositions: Size mismatch";
        return;
    }

    for (int i = 0; i < m_elements.size(); ++i)
    {
        if (m_elements[i])
        {
            m_elements[i]->setPos(positions[i]);
        }
    }

    // 通知设计器元素已更改
    for (GraphicElement *element : m_elements)
    {
        emitElementChanged(element);
    }
}

bool DragMoveCommand::validateParameters() const
{
    if (m_elements.isEmpty())
    {
        return false;
    }

    if (m_elements.size() != m_startPositions.size() ||
        m_elements.size() != m_endPositions.size())
    {
        return false;
    }

    // 检查是否有实际移动
    bool hasMoved = false;
    for (int i = 0; i < m_elements.size(); ++i)
    {
        if (m_startPositions[i] != m_endPositions[i])
        {
            hasMoved = true;
            break;
        }
    }

    return hasMoved;
}
