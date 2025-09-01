#include "DistributeCommand.h"
#include "../GraphicElement.h"
#include "../HMIDesigner.h"
#include <QDebug>
#include <algorithm>

DistributeCommand::DistributeCommand(HMIDesigner *designer,
                                     const QList<GraphicElement *> &elements,
                                     const QList<QPointF> &oldPositions,
                                     DistributeType distributeType)
    : BaseCommand(designer), m_elements(elements), m_oldPositions(oldPositions), m_distributeType(distributeType)
{
    if (!validateParameters())
    {
        qWarning() << "DistributeCommand: Invalid parameters";
        return;
    }

    m_newPositions = calculateNewPositions();
}

void DistributeCommand::undo()
{
    if (!validateParameters())
    {
        qWarning() << "DistributeCommand::undo: Invalid parameters";
        return;
    }

    applyPositions(m_oldPositions);
    qDebug() << "DistributeCommand: Undo" << getDistributeTypeName() << "for" << m_elements.size() << "elements";
}

void DistributeCommand::redo()
{
    if (!validateParameters())
    {
        qWarning() << "DistributeCommand::redo: Invalid parameters";
        return;
    }

    applyPositions(m_newPositions);
    qDebug() << "DistributeCommand: Redo" << getDistributeTypeName() << "for" << m_elements.size() << "elements";
}

void DistributeCommand::applyPositions(const QList<QPointF> &positions)
{
    if (positions.size() != m_elements.size())
    {
        qWarning() << "DistributeCommand::applyPositions: Size mismatch";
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

QList<QPointF> DistributeCommand::calculateNewPositions()
{
    QList<QPointF> newPositions = m_oldPositions;

    if (m_elements.size() < 3)
    {
        // 分布至少需要3个元素
        return newPositions;
    }

    switch (m_distributeType)
    {
    case DistributeHorizontally:
    {
        // 水平分布：按X坐标排序，然后等间距分布
        QList<QPair<qreal, int>> indexedPositions;
        for (int i = 0; i < m_oldPositions.size(); ++i)
        {
            indexedPositions.append(qMakePair(m_oldPositions[i].x(), i));
        }
        std::sort(indexedPositions.begin(), indexedPositions.end());

        qreal leftmost = indexedPositions.first().first;
        qreal rightmost = indexedPositions.last().first;
        qreal spacing = (rightmost - leftmost) / (m_elements.size() - 1);

        for (int i = 0; i < indexedPositions.size(); ++i)
        {
            int originalIndex = indexedPositions[i].second;
            newPositions[originalIndex].setX(leftmost + i * spacing);
        }
        break;
    }
    case DistributeVertically:
    {
        // 垂直分布：按Y坐标排序，然后等间距分布
        QList<QPair<qreal, int>> indexedPositions;
        for (int i = 0; i < m_oldPositions.size(); ++i)
        {
            indexedPositions.append(qMakePair(m_oldPositions[i].y(), i));
        }
        std::sort(indexedPositions.begin(), indexedPositions.end());

        qreal topmost = indexedPositions.first().first;
        qreal bottommost = indexedPositions.last().first;
        qreal spacing = (bottommost - topmost) / (m_elements.size() - 1);

        for (int i = 0; i < indexedPositions.size(); ++i)
        {
            int originalIndex = indexedPositions[i].second;
            newPositions[originalIndex].setY(topmost + i * spacing);
        }
        break;
    }
    case DistributeHSpacing:
    {
        // 水平等距分布：保持左右端点不变，中间元素等距分布
        QList<QPair<qreal, int>> indexedPositions;
        for (int i = 0; i < m_oldPositions.size(); ++i)
        {
            indexedPositions.append(qMakePair(m_oldPositions[i].x(), i));
        }
        std::sort(indexedPositions.begin(), indexedPositions.end());

        if (indexedPositions.size() >= 3)
        {
            qreal leftmost = indexedPositions.first().first;
            qreal rightmost = indexedPositions.last().first;
            qreal totalSpacing = rightmost - leftmost;
            qreal unitSpacing = totalSpacing / (m_elements.size() - 1);

            for (int i = 1; i < indexedPositions.size() - 1; ++i)
            {
                int originalIndex = indexedPositions[i].second;
                newPositions[originalIndex].setX(leftmost + i * unitSpacing);
            }
        }
        break;
    }
    case DistributeVSpacing:
    {
        // 垂直等距分布：保持上下端点不变，中间元素等距分布
        QList<QPair<qreal, int>> indexedPositions;
        for (int i = 0; i < m_oldPositions.size(); ++i)
        {
            indexedPositions.append(qMakePair(m_oldPositions[i].y(), i));
        }
        std::sort(indexedPositions.begin(), indexedPositions.end());

        if (indexedPositions.size() >= 3)
        {
            qreal topmost = indexedPositions.first().first;
            qreal bottommost = indexedPositions.last().first;
            qreal totalSpacing = bottommost - topmost;
            qreal unitSpacing = totalSpacing / (m_elements.size() - 1);

            for (int i = 1; i < indexedPositions.size() - 1; ++i)
            {
                int originalIndex = indexedPositions[i].second;
                newPositions[originalIndex].setY(topmost + i * unitSpacing);
            }
        }
        break;
    }
    }

    return newPositions;
}

bool DistributeCommand::validateParameters() const
{
    if (m_elements.isEmpty() || m_oldPositions.isEmpty())
    {
        return false;
    }

    if (m_elements.size() != m_oldPositions.size())
    {
        return false;
    }

    // 分布操作至少需要3个元素
    if (m_elements.size() < 3)
    {
        return false;
    }

    return true;
}

QString DistributeCommand::getDistributeTypeName() const
{
    switch (m_distributeType)
    {
    case DistributeHorizontally:
        return "水平分布";
    case DistributeVertically:
        return "垂直分布";
    case DistributeHSpacing:
        return "水平等距";
    case DistributeVSpacing:
        return "垂直等距";
    default:
        return "未知分布";
    }
}
