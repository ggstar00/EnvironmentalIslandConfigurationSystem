#include "DeleteCommand.h"
#include "../GraphicElement.h"
#include "../HMIDesigner.h"

DeleteCommand::DeleteCommand(HMIDesigner *designer,
                             const QList<GraphicElement *> &elements,
                             QUndoCommand *parent)
    : BaseCommand(designer, parent), m_firstRedo(true)
{
    if (elements.size() == 1)
    {
        setText(QObject::tr("Delete %1").arg(elements.first()->objectName()));
    }
    else
    {
        setText(QObject::tr("Delete %1 elements").arg(elements.size()));
    }

    // 保存元素信息
    for (GraphicElement *element : elements)
    {
        if (element)
        {
            ElementInfo info;
            info.element = element;
            info.position = element->pos();
            info.selected = element->isSelected();
            m_elementInfos.append(info);
        }
    }
}

DeleteCommand::~DeleteCommand()
{
    // 如果命令被销毁且元素已删除，需要清理内存
    for (const ElementInfo &info : m_elementInfos)
    {
        if (info.element && !m_scene->items().contains(info.element))
        {
            delete info.element;
        }
    }
}

void DeleteCommand::undo()
{
    // 重新添加元素到场景
    QList<GraphicElement *> restoredElements;

    for (const ElementInfo &info : m_elementInfos)
    {
        if (info.element)
        {
            m_scene->addItem(info.element);
            info.element->setPos(info.position);
            info.element->setSelected(info.selected);
            restoredElements.append(info.element);

            emitElementChanged(info.element);
            emit m_designer->elementAdded(info.element);
        }
    }

    updateSelection(restoredElements);
}

void DeleteCommand::redo()
{
    if (!m_firstRedo)
    {
        // 从场景中移除元素
        for (const ElementInfo &info : m_elementInfos)
        {
            if (info.element && m_scene->items().contains(info.element))
            {
                m_scene->removeItem(info.element);
                emit m_designer->elementRemoved(info.element);
            }
        }
    }
    m_firstRedo = false;

    // 清除选择
    updateSelection({});
}
