#include "CreateCommand.h"
#include "../GraphicElement.h"
#include "../HMIDesigner.h"

CreateCommand::CreateCommand(HMIDesigner *designer,
                             GraphicElement::ElementType elementType,
                             const QPointF &position,
                             QUndoCommand *parent)
    : BaseCommand(designer, parent), m_elementType(elementType), m_position(position), m_element(nullptr), m_firstRedo(true)
{
    setText(QObject::tr("Create %1").arg(getElementTypeName()));
}

CreateCommand::~CreateCommand()
{
    // 如果元素未在场景中，需要清理内存
    if (m_element && !m_scene->items().contains(m_element))
    {
        delete m_element;
    }
}

void CreateCommand::undo()
{
    if (m_element && m_scene->items().contains(m_element))
    {
        m_scene->removeItem(m_element);
        emit m_designer->elementRemoved(m_element);
    }

    // 清除选择
    updateSelection({});
}

void CreateCommand::redo()
{
    if (m_firstRedo)
    {
        // 第一次执行：创建元素
        m_element = new GraphicElement(m_elementType);
        qDebug() << "CreateCommand: Setting element position to:" << m_position;
        m_element->setPos(m_position);

        // 设置元素的基本属性
        m_element->setObjectName(QString("%1_%2")
                                     .arg(getElementTypeName())
                                     .arg(QDateTime::currentDateTime().toString("hhmmss")));

        qDebug() << "CreateCommand: Element position after setPos:" << m_element->pos();
    }

    if (m_element)
    {
        // 添加到场景
        m_scene->addItem(m_element);

        // 详细调试：验证元素在场景中的位置
        qDebug() << "CreateCommand: Final verification:";
        qDebug() << "  - Element position:" << m_element->pos();
        qDebug() << "  - Element scene position:" << m_element->scenePos();
        qDebug() << "  - Element bounding rect:" << m_element->boundingRect();
        qDebug() << "  - Element scene bounding rect:" << m_element->sceneBoundingRect();
        qDebug() << "  - Scene rect:" << m_scene->sceneRect();

        // 使用updateSelection来设置选择，这样更安全
        updateSelection({m_element});
        emitElementChanged(m_element);
        emit m_designer->elementAdded(m_element);
    }

    m_firstRedo = false;
}

QString CreateCommand::getElementTypeName() const
{
    switch (m_elementType)
    {
    case GraphicElement::ElementType::Button:
        return QObject::tr("Button");
    case GraphicElement::ElementType::Label:
        return QObject::tr("Label");
    case GraphicElement::ElementType::LineEdit:
        return QObject::tr("LineEdit");
    case GraphicElement::ElementType::Slider:
        return QObject::tr("Slider");
    case GraphicElement::ElementType::ProgressBar:
        return QObject::tr("ProgressBar");
    case GraphicElement::ElementType::Gauge:
        return QObject::tr("Gauge");
    case GraphicElement::ElementType::Chart:
        return QObject::tr("Chart");
    case GraphicElement::ElementType::Tank:
        return QObject::tr("Tank");
    case GraphicElement::ElementType::Pipe:
        return QObject::tr("Pipe");
    case GraphicElement::ElementType::Valve:
        return QObject::tr("Valve");
    case GraphicElement::ElementType::Motor:
        return QObject::tr("Motor");
    case GraphicElement::ElementType::Pump:
        return QObject::tr("Pump");
    case GraphicElement::ElementType::Rectangle:
        return QObject::tr("Rectangle");
    case GraphicElement::ElementType::Circle:
        return QObject::tr("Circle");
    case GraphicElement::ElementType::Line:
        return QObject::tr("Line");
    default:
        return QObject::tr("Element");
    }
}
