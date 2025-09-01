#include "BaseCommand.h"
#include "../HMIDesigner.h"
#include "../GraphicElement.h"
#include "../DesignerGraphicsView.h"

BaseCommand::BaseCommand(HMIDesigner *designer, QUndoCommand *parent)
    : QUndoCommand(parent), m_designer(designer), m_scene(designer ? designer->getScene() : nullptr)
{
}

void BaseCommand::updateSelection(const QList<GraphicElement *> &elements)
{
    if (!m_scene || !m_designer)
    {
        return;
    }

    // 清除当前选择
    m_scene->clearSelection();

    // 选择指定元素
    for (GraphicElement *element : elements)
    {
        if (element && m_scene->items().contains(element))
        {
            element->setSelected(true);
        }
    }

    // 更新视图选择状态
    if (auto view = m_designer->getView())
    {
        view->selectionChanged();
    }
}

void BaseCommand::emitElementChanged(GraphicElement *element)
{
    if (m_designer && element)
    {
        emit m_designer->elementSelected(element);
        emit m_designer->projectChanged();
    }
}
