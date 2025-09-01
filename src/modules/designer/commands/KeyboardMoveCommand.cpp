#include "KeyboardMoveCommand.h"
#include "../GraphicElement.h"
#include "../HMIDesigner.h"
#include <QDebug>
#include <cmath>

KeyboardMoveCommand::KeyboardMoveCommand(HMIDesigner *designer,
                                         const QList<GraphicElement *> &elements,
                                         const QPointF &offset)
    : BaseCommand(designer), m_elements(elements), m_offset(offset)
{
    if (!validateParameters())
    {
        qWarning() << "KeyboardMoveCommand: Invalid parameters";
        return;
    }

    // 记录原始位置和计算新位置
    for (GraphicElement *element : m_elements)
    {
        if (element)
        {
            QPointF oldPos = element->pos();
            m_oldPositions.append(oldPos);
            m_newPositions.append(oldPos + m_offset);
        }
    }
}

void KeyboardMoveCommand::undo()
{
    if (!validateParameters())
    {
        qWarning() << "KeyboardMoveCommand::undo: Invalid parameters";
        return;
    }

    applyPositions(m_oldPositions);
    qDebug() << "KeyboardMoveCommand: Undo keyboard move for" << m_elements.size() << "elements";
}

void KeyboardMoveCommand::redo()
{
    if (!validateParameters())
    {
        qWarning() << "KeyboardMoveCommand::redo: Invalid parameters";
        return;
    }

    applyPositions(m_newPositions);
    qDebug() << "KeyboardMoveCommand: Redo keyboard move for" << m_elements.size() << "elements";
}

void KeyboardMoveCommand::applyPositions(const QList<QPointF> &positions)
{
    if (positions.size() != m_elements.size())
    {
        qWarning() << "KeyboardMoveCommand::applyPositions: Size mismatch";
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

bool KeyboardMoveCommand::validateParameters() const
{
    if (m_elements.isEmpty())
    {
        return false;
    }

    // 检查是否有实际移动
    if (m_offset.isNull())
    {
        return false;
    }

    return true;
}
