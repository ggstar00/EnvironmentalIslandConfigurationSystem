#include "AlignCommand.h"
#include "../GraphicElement.h"
#include "../HMIDesigner.h"
#include <QRectF>
#include <algorithm>

AlignCommand::AlignCommand(HMIDesigner *designer,
                           const QList<GraphicElement *> &elements,
                           const QList<QPointF> &oldPositions,
                           int alignType,
                           QUndoCommand *parent)
    : BaseCommand(designer, parent), m_elements(elements), m_alignType(alignType), m_oldPositions(oldPositions)
{
    QString alignName = getAlignmentTypeName(alignType);
    setText(QObject::tr("Align %1 (%2 elements)")
                .arg(alignName)
                .arg(elements.size()));

    // 计算新位置
    calculateNewPositions();
}

void AlignCommand::undo()
{
    applyPositions(m_oldPositions);
    updateSelection(m_elements);

    for (GraphicElement *element : m_elements)
    {
        emitElementChanged(element);
    }
}

void AlignCommand::redo()
{
    applyPositions(m_newPositions);
    updateSelection(m_elements);

    for (GraphicElement *element : m_elements)
    {
        emitElementChanged(element);
    }
}

void AlignCommand::calculateNewPositions()
{
    if (m_elements.isEmpty())
    {
        return;
    }

    m_newPositions.clear();

    // 以第一个元素为基准
    GraphicElement *reference = m_elements.first();
    if (!reference)
        return;

    QRectF refRect = reference->boundingRect().translated(reference->pos());

    for (GraphicElement *element : m_elements)
    {
        if (!element)
            continue;

        QPointF newPos = element->pos();
        QRectF elemRect = element->boundingRect().translated(element->pos());

        switch (m_alignType)
        {
        case 0: // 左对齐
            newPos.setX(refRect.left() - element->boundingRect().left());
            break;
        case 1: // 右对齐
            newPos.setX(refRect.right() - element->boundingRect().right());
            break;
        case 2: // 上对齐
            newPos.setY(refRect.top() - element->boundingRect().top());
            break;
        case 3: // 下对齐
            newPos.setY(refRect.bottom() - element->boundingRect().bottom());
            break;
        case 4: // 水平居中
            newPos.setX(refRect.center().x() - element->boundingRect().center().x());
            break;
        case 5: // 垂直居中
            newPos.setY(refRect.center().y() - element->boundingRect().center().y());
            break;
        }

        m_newPositions.append(newPos);
    }
}

void AlignCommand::applyPositions(const QList<QPointF> &positions)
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

QString AlignCommand::getAlignmentTypeName(int alignType)
{
    switch (alignType)
    {
    case 0:
        return QObject::tr("Left");
    case 1:
        return QObject::tr("Right");
    case 2:
        return QObject::tr("Top");
    case 3:
        return QObject::tr("Bottom");
    case 4:
        return QObject::tr("Horizontal Center");
    case 5:
        return QObject::tr("Vertical Center");
    default:
        return QObject::tr("Unknown");
    }
}
