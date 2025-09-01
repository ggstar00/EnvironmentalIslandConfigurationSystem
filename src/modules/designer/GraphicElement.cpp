#include "GraphicElement.h"
#include <QPainter>
#include <QStyleOptionGraphicsItem>
#include <QGraphicsSceneMouseEvent>
#include <QGraphicsSceneContextMenuEvent>
#include <QMenu>
#include <QAction>
#include <QKeySequence>
#include <QDebug>
#include <qmath.h>
#include <QSvgRenderer> // 新增：SVG渲染器支持

GraphicElement::GraphicElement(ElementType type, QGraphicsItem *parent)
    : QGraphicsItem(parent), m_type(type), m_animated(false), m_svgRenderer(nullptr)
{
    // 设置默认图标路径
    m_iconPath = getDefaultIconPath(type);

    // 如果有有效的图标路径，创建SVG渲染器
    if (!m_iconPath.isEmpty())
    {
        m_svgRenderer = new QSvgRenderer(m_iconPath, this);
    }

    // 根据元素类型设置合适的默认大小
    switch (type)
    {
    case Button:
        m_size = QSizeF(80, 30); // 按钮 - 扁平
        break;
    case Label:
    case LineEdit:
        m_size = QSizeF(80, 25); // 文本 - 扁平
        break;
    case Slider:
        m_size = QSizeF(120, 20); // 滑块 - 横向长条
        break;
    case ProgressBar:
        m_size = QSizeF(150, 20); // 进度条 - 横向长条
        break;
    case Gauge:
        m_size = QSizeF(100, 100); // 仪表 - 圆形
        break;
    case Chart:
        m_size = QSizeF(200, 150); // 图表 - 大尺寸
        break;
    case Trend:
        m_size = QSizeF(200, 120); // 趋势图 - 大尺寸
        break;
    case Tank:
        m_size = QSizeF(60, 100); // 储罐 - 竖直长方形
        break;
    case Pipe:
        m_size = QSizeF(100, 16); // 管道 - 横向长条
        break;
    case Valve:
        m_size = QSizeF(30, 30); // 阀门 - 小方形
        break;
    case Motor:
    case Pump:
        m_size = QSizeF(50, 50); // 泵/电机 - 中等正方形
        break;
    case Indicator:
        m_size = QSizeF(30, 30); // 指示器 - 小方形
        break;
    case Image:
        m_size = QSizeF(100, 80); // 图片 - 略宽
        break;
    case Rectangle:
        m_size = QSizeF(120, 80); // 矩形 - 较宽
        break;
    case Circle:
        m_size = QSizeF(80, 80); // 圆形 - 正方形
        break;
    case Line:
        m_size = QSizeF(100, 2); // 线条 - 很细
        break;
    case Polygon:
        m_size = QSizeF(100, 80); // 多边形 - 中等大小
        break;
    case Group:
        m_size = QSizeF(120, 100); // 组合 - 较大
        break;

    // 脱硫设备大小设置
    case FGDTower:
        m_size = QSizeF(80, 150); // 脱硫塔 - 高瘦
        break;
    case CirculationPump:
    case RecirculationPump:
    case DosingPump:
    case SCRDosingPump:
        m_size = QSizeF(60, 60); // 泵类 - 正方形
        break;
    case StorageTank:
    case OxidationTank:
    case AmmoniaTank:
    case UreaTank:
    case MixingTank:
        m_size = QSizeF(70, 110); // 储罐类 - 竖直长方形
        break;
    case DewateringSystem:
        m_size = QSizeF(100, 70); // 脱水系统 - 略宽
        break;
    case BoosterFan:
        m_size = QSizeF(70, 70); // 风机 - 正方形
        break;
    case MistEliminator:
        m_size = QSizeF(90, 60); // 除雾器 - 略宽
        break;
    case Agitator:
        m_size = QSizeF(50, 80); // 搅拌器 - 竖直
        break;

    // 脱硝设备大小设置
    case SCRReactor:
        m_size = QSizeF(100, 120); // SCR反应器 - 较大
        break;
    case CatalystModule:
        m_size = QSizeF(80, 100); // 催化剂模块 - 中等
        break;
    case InjectionGrid:
        m_size = QSizeF(120, 30); // 喷射格栅 - 扁平
        break;
    case SootBlower:
        m_size = QSizeF(60, 40); // 吹灰器 - 小型
        break;
    case SCRHeater:
        m_size = QSizeF(80, 60); // SCR加热器 - 中等
        break;

    // 除尘设备大小设置
    case ESPField:
        m_size = QSizeF(120, 100); // 电除尘器 - 较大
        break;
    case BagFilter:
        m_size = QSizeF(90, 120); // 袋式除尘器 - 高
        break;
    case AshHopper:
        m_size = QSizeF(80, 60); // 灰斗 - 中等
        break;
    case AshConveyor:
    case ScrewConveyor:
        m_size = QSizeF(140, 40); // 输送设备 - 扁长
        break;
    case DustCollector:
        m_size = QSizeF(100, 100); // 除尘收集器 - 正方形
        break;
    case CycloneSeparator:
        m_size = QSizeF(60, 100); // 旋风分离器 - 高瘦
        break;
    case WetScrubber:
        m_size = QSizeF(80, 120); // 湿式洗涤器 - 高
        break;
    case FilterBag:
        m_size = QSizeF(40, 80); // 滤袋 - 瘦长
        break;
    case PulseValve:
        m_size = QSizeF(30, 30); // 脉冲阀 - 小正方形
        break;
    case SprayGrid:
        m_size = QSizeF(100, 60); // 喷射格栅 - 扁宽
        break;
    case Conveyor:
        m_size = QSizeF(140, 40); // 输送设备 - 扁长
        break;

    // 监测仪表设备
    case Flowmeter:
        m_size = QSizeF(60, 60); // 流量计 - 圆形
        break;
    case PressureGauge:
        m_size = QSizeF(60, 60); // 压力计 - 圆形
        break;
    case Thermometer:
        m_size = QSizeF(30, 80); // 温度计 - 瘦长
        break;
    case LevelGauge:
        m_size = QSizeF(50, 100); // 液位计 - 高瘦
        break;
    case SO2Analyzer:
        m_size = QSizeF(80, 60); // SO2分析仪 - 标准
        break;
    case NOxAnalyzer:
        m_size = QSizeF(80, 60); // NOx分析仪 - 标准
        break;
    case DustMeter:
        m_size = QSizeF(80, 60); // 粉尘计 - 标准
        break;
    case TemperatureSensor:
        m_size = QSizeF(40, 60); // 温度传感器 - 较窄
        break;
    case PHMeter:
        m_size = QSizeF(60, 60); // pH计 - 方形
        break;
    case COAnalyzer:
        m_size = QSizeF(80, 60); // CO分析仪 - 标准
        break;
    case O2Analyzer:
        m_size = QSizeF(80, 60); // O2分析仪 - 标准
        break;
    case OpacityMeter:
        m_size = QSizeF(90, 60); // 烟气浊度计 - 稍宽
        break;
    case LevelTransmitter:
        m_size = QSizeF(50, 80); // 液位变送器 - 瘦高
        break;
    case DPTransmitter:
        m_size = QSizeF(70, 50); // 差压变送器 - 扁宽
        break;

    // 工艺设备大小设置
    case ChemicalReactor:
        m_size = QSizeF(80, 120); // 化学反应器 - 高瘦
        break;
    case GasLiquidSeparator:
        m_size = QSizeF(70, 110); // 气液分离器 - 竖直长方形
        break;
    case ProcessFilter:
        m_size = QSizeF(90, 70); // 工艺过滤器 - 略宽
        break;
    case Crystallizer:
        m_size = QSizeF(75, 105); // 结晶器 - 竖直
        break;
    case Centrifuge:
        m_size = QSizeF(80, 80); // 离心机 - 正方形
        break;
    case RotaryDryer:
        m_size = QSizeF(120, 60); // 回转干燥器 - 横向长方形
        break;

    // 电气设备大小设置
    case Transformer:
        m_size = QSizeF(70, 90); // 变压器 - 竖直
        break;
    case MotorControlCenter:
        m_size = QSizeF(100, 120); // 电机控制中心 - 较大
        break;
    case Switchgear:
        m_size = QSizeF(80, 100); // 开关柜 - 竖直
        break;
    case UPSSystem:
        m_size = QSizeF(90, 70); // UPS系统 - 略宽
        break;
    case EmergencyGenerator:
        m_size = QSizeF(100, 80); // 应急发电机 - 略宽
        break;

    // 公用系统大小设置
    case AirCompressor:
        m_size = QSizeF(80, 80); // 空气压缩机 - 正方形
        break;
    case CoolingTower:
        m_size = QSizeF(90, 130); // 冷却塔 - 高
        break;
    case HeatExchanger:
        m_size = QSizeF(100, 70); // 换热器 - 横向
        break;
    case WaterTank:
        m_size = QSizeF(70, 110); // 水箱 - 竖直长方形
        break;
    case ChemicalDosingPump:
        m_size = QSizeF(60, 60); // 化学加药泵 - 中等正方形
        break;
    case SteamGenerator:
        m_size = QSizeF(80, 120); // 蒸汽发生器 - 高
        break;
    case WasteWaterTank:
        m_size = QSizeF(75, 105); // 废水箱 - 竖直
        break;
    case Clarifier:
        m_size = QSizeF(100, 100); // 澄清池 - 大正方形
        break;
    case NeutralizationTank:
        m_size = QSizeF(70, 110); // 中和罐 - 竖直长方形
        break;
    case SludgePump:
        m_size = QSizeF(60, 60); // 污泥泵 - 中等正方形
        break;

    default:
        m_size = QSizeF(80, 60); // 默认大小
        break;
    }
    setFlag(QGraphicsItem::ItemIsMovable, true);
    setFlag(QGraphicsItem::ItemIsSelectable, true);
    setFlag(QGraphicsItem::ItemSendsGeometryChanges, true);
}

GraphicElement::~GraphicElement()
{
}

void GraphicElement::setValue(const QVariant &value)
{
    if (m_value != value)
    {
        m_value = value;
        update();
        emit valueChanged(value);
    }
}

QRectF GraphicElement::boundingRect() const
{
    return QRectF(0, 0, m_size.width(), m_size.height());
}

void GraphicElement::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(widget)

    QRectF rect = boundingRect();

    // 使用SVG优先的绘制方法
    paintWithSVGFallback(painter, rect);

    // 如果元素被选中，绘制选择框
    if (isSelected())
    {
        paintControlPoints(painter, rect);
    }
}

void GraphicElement::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    QGraphicsItem::mousePressEvent(event);
    emit clicked();
}

void GraphicElement::mouseDoubleClickEvent(QGraphicsSceneMouseEvent *event)
{
    QGraphicsItem::mouseDoubleClickEvent(event);
    emit doubleClicked();
}

void GraphicElement::updateAppearance()
{
    update();
}

void GraphicElement::paintRectangle(QPainter *painter, const QRectF &rect)
{
    painter->setBrush(QBrush(Qt::lightGray));
    painter->setPen(QPen(Qt::black, 1));
    painter->drawRect(rect);

    // Draw text if available
    if (!m_name.isEmpty())
    {
        painter->setPen(Qt::black);
        painter->drawText(rect, Qt::AlignCenter, m_name);
    }
}

void GraphicElement::paintCircle(QPainter *painter, const QRectF &rect)
{
    painter->setBrush(QBrush(QColor(173, 216, 230))); // lightBlue color
    painter->setPen(QPen(Qt::blue, 1));
    painter->drawEllipse(rect);

    if (!m_name.isEmpty())
    {
        painter->setPen(Qt::black);
        painter->drawText(rect, Qt::AlignCenter, m_name);
    }
}

void GraphicElement::paintGauge(QPainter *painter, const QRectF &rect)
{
    painter->setBrush(QBrush(Qt::white));
    painter->setPen(QPen(Qt::black, 2));
    painter->drawEllipse(rect);

    // Draw scale
    QPointF center = rect.center();
    qreal radius = qMin(rect.width(), rect.height()) / 2 - 10;

    // Draw needle based on current value
    qreal angle = -135; // Default position
    if (m_value.isValid())
    {
        qreal value = m_value.toDouble();
        angle = -135 + (270 * value / 100.0); // Assuming 0-100 range
    }

    qreal radian = qDegreesToRadians(angle);
    QPointF needleEnd(center.x() + radius * qCos(radian),
                      center.y() + radius * qSin(radian));

    painter->setPen(QPen(Qt::red, 3));
    painter->drawLine(center, needleEnd);
}

void GraphicElement::paintValve(QPainter *painter, const QRectF &rect)
{
    painter->setBrush(QBrush(Qt::yellow));
    painter->setPen(QPen(Qt::darkYellow, 2));

    // Draw valve symbol - diamond shape
    QPointF center = rect.center();
    qreal halfWidth = rect.width() / 2;
    qreal halfHeight = rect.height() / 2;

    QPolygonF valve;
    valve << QPointF(center.x(), rect.top())
          << QPointF(rect.right(), center.y())
          << QPointF(center.x(), rect.bottom())
          << QPointF(rect.left(), center.y());

    painter->drawPolygon(valve);
}

void GraphicElement::paintPump(QPainter *painter, const QRectF &rect)
{
    painter->setBrush(QBrush(Qt::green));
    painter->setPen(QPen(Qt::darkGreen, 2));
    painter->drawEllipse(rect);

    // Draw pump impeller
    QPointF center = rect.center();
    qreal radius = qMin(rect.width(), rect.height()) / 4;

    for (int i = 0; i < 4; ++i)
    {
        qreal angle = i * 90;
        qreal radian = qDegreesToRadians(angle);
        QPointF start(center.x() + radius * qCos(radian),
                      center.y() + radius * qSin(radian));
        QPointF end(center.x() + radius * 1.5 * qCos(radian),
                    center.y() + radius * 1.5 * qSin(radian));
        painter->drawLine(start, end);
    }
}

void GraphicElement::paintTank(QPainter *painter, const QRectF &rect)
{
    painter->setBrush(QBrush(Qt::cyan));
    painter->setPen(QPen(Qt::blue, 2));
    painter->drawRect(rect);

    // Draw liquid level if value is available
    if (m_value.isValid())
    {
        qreal level = m_value.toDouble() / 100.0; // Assuming percentage
        QRectF liquidRect = rect;
        liquidRect.setTop(rect.bottom() - level * rect.height());
        painter->fillRect(liquidRect, QBrush(Qt::blue));
    }
}

void GraphicElement::paintLine(QPainter *painter, const QRectF &rect)
{
    painter->setPen(QPen(Qt::black, 2));
    painter->drawLine(rect.topLeft(), rect.bottomRight());
}

void GraphicElement::paintText(QPainter *painter, const QRectF &rect)
{
    painter->setBrush(QBrush(Qt::white));
    painter->setPen(QPen(Qt::black, 1));
    painter->drawRect(rect);

    QString text = m_name.isEmpty() ? "Text" : m_name;
    painter->setPen(Qt::black);
    painter->drawText(rect, Qt::AlignCenter, text);
}

void GraphicElement::paintImage(QPainter *painter, const QRectF &rect)
{
    painter->setBrush(QBrush(Qt::lightGray));
    painter->setPen(QPen(Qt::gray, 1, Qt::DashLine));
    painter->drawRect(rect);

    // Draw image placeholder
    painter->setPen(Qt::darkGray);
    painter->drawText(rect, Qt::AlignCenter, "Image");

    // Draw X to indicate image
    painter->drawLine(rect.topLeft(), rect.bottomRight());
    painter->drawLine(rect.topRight(), rect.bottomLeft());
}

void GraphicElement::paintButton(QPainter *painter, const QRectF &rect)
{
    // Draw button with 3D effect
    painter->setBrush(QBrush(QColor(220, 220, 220)));
    painter->setPen(QPen(Qt::darkGray, 1));
    painter->drawRect(rect);

    // Draw highlight
    painter->setPen(QPen(Qt::white, 1));
    painter->drawLine(rect.topLeft(), rect.topRight());
    painter->drawLine(rect.topLeft(), rect.bottomLeft());

    // Draw shadow
    painter->setPen(QPen(Qt::gray, 1));
    painter->drawLine(rect.topRight(), rect.bottomRight());
    painter->drawLine(rect.bottomLeft(), rect.bottomRight());

    QString text = m_name.isEmpty() ? "Button" : m_name;
    painter->setPen(Qt::black);
    painter->drawText(rect, Qt::AlignCenter, text);
}

void GraphicElement::paintChart(QPainter *painter, const QRectF &rect)
{
    painter->setBrush(QBrush(Qt::white));
    painter->setPen(QPen(Qt::black, 1));
    painter->drawRect(rect);

    // Draw simple chart lines
    qreal margin = 10;
    QRectF chartArea = rect.adjusted(margin, margin, -margin, -margin);

    // Draw axes
    painter->setPen(QPen(Qt::black, 2));
    painter->drawLine(chartArea.bottomLeft(), chartArea.topLeft());     // Y axis
    painter->drawLine(chartArea.bottomLeft(), chartArea.bottomRight()); // X axis

    // Draw sample data line
    painter->setPen(QPen(Qt::blue, 2));
    QPointF p1(chartArea.left() + chartArea.width() * 0.2, chartArea.bottom() - chartArea.height() * 0.3);
    QPointF p2(chartArea.left() + chartArea.width() * 0.5, chartArea.bottom() - chartArea.height() * 0.7);
    QPointF p3(chartArea.left() + chartArea.width() * 0.8, chartArea.bottom() - chartArea.height() * 0.5);

    painter->drawLine(p1, p2);
    painter->drawLine(p2, p3);

    // Draw points
    painter->setBrush(QBrush(Qt::blue));
    painter->drawEllipse(p1, 3, 3);
    painter->drawEllipse(p2, 3, 3);
    painter->drawEllipse(p3, 3, 3);
}

void GraphicElement::paintPipe(QPainter *painter, const QRectF &rect)
{
    painter->setBrush(QBrush(Qt::gray));
    painter->setPen(QPen(Qt::darkGray, 2));
    painter->drawRect(rect);

    // Draw flow direction arrows
    qreal arrowSpacing = rect.width() / 4;
    qreal arrowHeight = rect.height() * 0.6;
    qreal arrowY = rect.center().y();

    painter->setPen(QPen(Qt::white, 2));
    for (int i = 1; i < 4; ++i)
    {
        qreal arrowX = rect.left() + i * arrowSpacing;
        QPointF tip(arrowX + 10, arrowY);
        QPointF left(arrowX, arrowY - arrowHeight / 2);
        QPointF right(arrowX, arrowY + arrowHeight / 2);

        painter->drawLine(left, tip);
        painter->drawLine(right, tip);
    }
}

void GraphicElement::contextMenuEvent(QGraphicsSceneContextMenuEvent *event)
{
    QMenu contextMenu;
    QAction *deleteAction = contextMenu.addAction(tr("Delete"));
    deleteAction->setShortcut(QKeySequence::Delete);

    QAction *propertiesAction = contextMenu.addAction(tr("Properties"));

    contextMenu.addSeparator();

    QAction *copyAction = contextMenu.addAction(tr("Copy"));
    copyAction->setShortcut(QKeySequence::Copy);

    QAction *cutAction = contextMenu.addAction(tr("Cut"));
    cutAction->setShortcut(QKeySequence::Cut);

    QAction *selectedAction = contextMenu.exec(event->screenPos());

    if (selectedAction == deleteAction)
    {
        emit deleteRequested();
    }
    else if (selectedAction == propertiesAction)
    {
        // TODO: 显示属性对话框
        emit doubleClicked(); // 暂时使用双击事件
    }
    else if (selectedAction == copyAction)
    {
        // TODO: 复制功能
    }
    else if (selectedAction == cutAction)
    {
        // TODO: 剪切功能
    }
}

void GraphicElement::paintControlPoints(QPainter *painter, const QRectF &rect)
{
    const qreal handleSize = 6.0;            // 控制点大小
    QColor handleColor(0, 120, 215);         // Windows 10 风格蓝色
    QColor handleBorderColor(255, 255, 255); // 白色边框

    painter->save();

    // 控制点位置
    QPointF handles[8] = {
        rect.topLeft(),                            // 左上
        QPointF(rect.center().x(), rect.top()),    // 上中
        rect.topRight(),                           // 右上
        QPointF(rect.right(), rect.center().y()),  // 右中
        rect.bottomRight(),                        // 右下
        QPointF(rect.center().x(), rect.bottom()), // 下中
        rect.bottomLeft(),                         // 左下
        QPointF(rect.left(), rect.center().y())    // 左中
    };

    // 绘制控制点
    for (int i = 0; i < 8; ++i)
    {
        QRectF handleRect(handles[i].x() - handleSize / 2,
                          handles[i].y() - handleSize / 2,
                          handleSize, handleSize);

        // 绘制控制点填充
        painter->setBrush(QBrush(handleColor));
        painter->setPen(QPen(handleBorderColor, 1));
        painter->drawRect(handleRect);
    }

    painter->restore();
}

// 脱硫塔绘制
void GraphicElement::paintFGDTower(QPainter *painter, const QRectF &rect)
{
    painter->save();

    // 塔身主体
    QRectF tower = rect.adjusted(rect.width() * 0.2, rect.height() * 0.1,
                                 -rect.width() * 0.2, -rect.height() * 0.3);
    painter->setBrush(QBrush(QColor(200, 200, 200)));
    painter->setPen(QPen(Qt::black, 2));
    painter->drawRoundedRect(tower, 5, 5);

    // 塔顶
    QRectF top = QRectF(tower.left(), tower.top() - tower.height() * 0.15,
                        tower.width(), tower.height() * 0.15);
    painter->setBrush(QBrush(QColor(150, 150, 150)));
    painter->drawEllipse(top);

    // 内部结构线
    for (int i = 1; i <= 3; i++)
    {
        qreal y = tower.top() + tower.height() * i / 4;
        painter->drawLine(tower.left() + 10, y, tower.right() - 10, y);
    }

    // 进气管道
    QRectF inlet = QRectF(tower.left() - 20, tower.center().y() - 8, 20, 16);
    painter->setBrush(QBrush(QColor(100, 100, 100)));
    painter->drawRect(inlet);

    // 出气管道
    QRectF outlet = QRectF(tower.right(), tower.center().y() - 8, 20, 16);
    painter->drawRect(outlet);

    // 排浆管道
    QRectF drain = QRectF(tower.center().x() - 8, tower.bottom(), 16, 20);
    painter->drawRect(drain);

    // 标签
    if (!m_name.isEmpty())
    {
        painter->setPen(Qt::black);
        painter->drawText(rect.adjusted(5, 5, -5, -5), Qt::AlignCenter, m_name);
    }

    painter->restore();
}

// 循环泵绘制
void GraphicElement::paintCirculationPump(QPainter *painter, const QRectF &rect)
{
    painter->save();

    // 泵体（圆形）
    QRectF body = rect.adjusted(rect.width() * 0.15, rect.height() * 0.15,
                                -rect.width() * 0.15, -rect.height() * 0.15);
    painter->setBrush(QBrush(QColor(100, 150, 200)));
    painter->setPen(QPen(Qt::black, 2));
    painter->drawEllipse(body);

    // 叶轮
    painter->setBrush(QBrush(QColor(50, 100, 150)));
    QRectF impeller = body.adjusted(body.width() * 0.3, body.height() * 0.3,
                                    -body.width() * 0.3, -body.height() * 0.3);
    painter->drawEllipse(impeller);

    // 入口管道
    QRectF inlet = QRectF(rect.left(), body.center().y() - 8,
                          body.left() - rect.left(), 16);
    painter->setBrush(QBrush(QColor(120, 120, 120)));
    painter->drawRect(inlet);

    // 出口管道
    QRectF outlet = QRectF(body.right(), body.center().y() - 8,
                           rect.right() - body.right(), 16);
    painter->drawRect(outlet);

    // 电机轮廓
    QRectF motor = QRectF(body.center().x() - 15, rect.top(),
                          30, body.top() - rect.top());
    painter->setBrush(QBrush(QColor(80, 80, 80)));
    painter->drawRect(motor);

    // 标签
    if (!m_name.isEmpty())
    {
        painter->setPen(Qt::black);
        painter->drawText(rect.adjusted(2, 2, -2, -2), Qt::AlignBottom | Qt::AlignCenter, m_name);
    }

    painter->restore();
}

// 储罐绘制
void GraphicElement::paintStorageTank(QPainter *painter, const QRectF &rect)
{
    painter->save();

    // 储罐主体
    QRectF tank = rect.adjusted(rect.width() * 0.1, rect.height() * 0.1,
                                -rect.width() * 0.1, -rect.height() * 0.1);
    painter->setBrush(QBrush(QColor(220, 220, 220)));
    painter->setPen(QPen(Qt::black, 2));
    painter->drawRoundedRect(tank, 5, 5);

    // 储罐顶部
    QRectF top = QRectF(tank.left(), tank.top() - 10, tank.width(), 10);
    painter->setBrush(QBrush(QColor(180, 180, 180)));
    painter->drawEllipse(top);

    // 液位指示
    qreal level = 0.6; // 60%液位
    QRectF liquid = QRectF(tank.left() + 5, tank.top() + tank.height() * (1 - level),
                           tank.width() - 10, tank.height() * level - 5);
    painter->setBrush(QBrush(QColor(100, 150, 255, 150)));
    painter->drawRect(liquid);

    // 进料管道
    QRectF inlet = QRectF(tank.center().x() - 8, tank.top() - 20, 16, 20);
    painter->setBrush(QBrush(QColor(100, 100, 100)));
    painter->drawRect(inlet);

    // 出料管道
    QRectF outlet = QRectF(tank.center().x() - 8, tank.bottom(), 16, 15);
    painter->drawRect(outlet);

    // 标签
    if (!m_name.isEmpty())
    {
        painter->setPen(Qt::black);
        painter->drawText(rect.adjusted(5, 5, -5, -5), Qt::AlignCenter, m_name);
    }

    painter->restore();
}

// 脱水系统绘制
void GraphicElement::paintDewateringSystem(QPainter *painter, const QRectF &rect)
{
    painter->save();

    // 主机壳体
    QRectF housing = rect.adjusted(rect.width() * 0.05, rect.height() * 0.2,
                                   -rect.width() * 0.05, -rect.height() * 0.2);
    painter->setBrush(QBrush(QColor(200, 200, 200)));
    painter->setPen(QPen(Qt::black, 2));
    painter->drawRect(housing);

    // 滤带
    for (int i = 0; i < 3; i++)
    {
        qreal x = housing.left() + housing.width() * (i + 1) / 4;
        painter->setPen(QPen(QColor(150, 100, 50), 3));
        painter->drawLine(x, housing.top(), x, housing.bottom());
    }

    // 压辊
    for (int i = 0; i < 2; i++)
    {
        qreal y = housing.top() + housing.height() * (i + 1) / 3;
        QRectF roller = QRectF(housing.left() + 10, y - 5, housing.width() - 20, 10);
        painter->setBrush(QBrush(QColor(80, 80, 80)));
        painter->drawEllipse(roller);
    }

    // 标签
    if (!m_name.isEmpty())
    {
        painter->setPen(Qt::black);
        painter->drawText(rect.adjusted(5, 5, -5, -5), Qt::AlignCenter, m_name);
    }

    painter->restore();
}

// 增压风机绘制
void GraphicElement::paintBoosterFan(QPainter *painter, const QRectF &rect)
{
    painter->save();

    // 风机外壳
    QRectF housing = rect.adjusted(rect.width() * 0.1, rect.height() * 0.1,
                                   -rect.width() * 0.1, -rect.height() * 0.1);
    painter->setBrush(QBrush(QColor(160, 160, 160)));
    painter->setPen(QPen(Qt::black, 2));
    painter->drawEllipse(housing);

    // 叶轮
    QPointF center = housing.center();
    qreal radius = housing.width() * 0.3;
    for (int i = 0; i < 6; i++)
    {
        qreal angle = i * 60 * M_PI / 180;
        QPointF blade1(center.x() + radius * cos(angle), center.y() + radius * sin(angle));
        painter->setPen(QPen(Qt::blue, 2));
        painter->drawLine(center, blade1);
    }

    // 进气管道
    QRectF inlet = QRectF(rect.left(), housing.center().y() - 10, housing.left() - rect.left(), 20);
    painter->setBrush(QBrush(QColor(120, 120, 120)));
    painter->drawRect(inlet);

    // 出气管道
    QRectF outlet = QRectF(housing.right(), housing.center().y() - 10, rect.right() - housing.right(), 20);
    painter->drawRect(outlet);

    // 电机
    QRectF motor = QRectF(center.x() - 8, rect.bottom() - 25, 16, 25);
    painter->setBrush(QBrush(QColor(80, 80, 80)));
    painter->drawRect(motor);

    // 标签
    if (!m_name.isEmpty())
    {
        painter->setPen(Qt::black);
        painter->drawText(rect.adjusted(2, 2, -2, -2), Qt::AlignBottom | Qt::AlignCenter, m_name);
    }

    painter->restore();
}

// 再循环泵绘制
void GraphicElement::paintRecirculationPump(QPainter *painter, const QRectF &rect)
{
    painter->save();

    // 泵体（圆形） - 绿色系
    QRectF body = rect.adjusted(rect.width() * 0.15, rect.height() * 0.15,
                                -rect.width() * 0.15, -rect.height() * 0.15);
    painter->setBrush(QBrush(QColor(100, 200, 150)));
    painter->setPen(QPen(Qt::black, 2));
    painter->drawEllipse(body);

    // 叶轮
    painter->setBrush(QBrush(QColor(50, 150, 100)));
    QRectF impeller = body.adjusted(body.width() * 0.3, body.height() * 0.3,
                                    -body.width() * 0.3, -body.height() * 0.3);
    painter->drawEllipse(impeller);

    // 入口管道
    QRectF inlet = QRectF(rect.left(), body.center().y() - 8,
                          body.left() - rect.left(), 16);
    painter->setBrush(QBrush(QColor(120, 120, 120)));
    painter->drawRect(inlet);

    // 出口管道
    QRectF outlet = QRectF(body.right(), body.center().y() - 8,
                           rect.right() - body.right(), 16);
    painter->drawRect(outlet);

    // 标签
    if (!m_name.isEmpty())
    {
        painter->setPen(Qt::black);
        painter->drawText(rect.adjusted(2, 2, -2, -2), Qt::AlignBottom | Qt::AlignCenter, m_name);
    }

    painter->restore();
}

// 催化剂模块绘制
void GraphicElement::paintCatalystModule(QPainter *painter, const QRectF &rect)
{
    painter->save();

    // 模块外框
    QRectF module = rect.adjusted(rect.width() * 0.05, rect.height() * 0.1,
                                  -rect.width() * 0.05, -rect.height() * 0.1);
    painter->setBrush(QBrush(QColor(200, 160, 120)));
    painter->setPen(QPen(Qt::black, 2));
    painter->drawRect(module);

    // 催化剂网格
    int rows = 4, cols = 3;
    for (int i = 1; i < rows; i++)
    {
        qreal y = module.top() + module.height() * i / rows;
        painter->drawLine(module.left(), y, module.right(), y);
    }
    for (int j = 1; j < cols; j++)
    {
        qreal x = module.left() + module.width() * j / cols;
        painter->drawLine(x, module.top(), x, module.bottom());
    }

    // 标签
    if (!m_name.isEmpty())
    {
        painter->setPen(Qt::black);
        painter->drawText(module.adjusted(5, 5, -5, -5), Qt::AlignCenter, m_name);
    }

    painter->restore();
}
void GraphicElement::paintFlowmeter(QPainter *painter, const QRectF &rect)
{
    painter->save();

    // 表体
    QRectF body = rect.adjusted(rect.width() * 0.2, rect.height() * 0.2,
                                -rect.width() * 0.2, -rect.height() * 0.2);
    painter->setBrush(QBrush(QColor(200, 200, 255)));
    painter->setPen(QPen(Qt::black, 2));
    painter->drawEllipse(body);

    // 表盘
    QRectF dial = body.adjusted(body.width() * 0.2, body.height() * 0.2,
                                -body.width() * 0.2, -body.height() * 0.2);
    painter->setBrush(QBrush(Qt::white));
    painter->drawEllipse(dial);

    // 指针
    QPointF center = dial.center();
    qreal angle = 45 * M_PI / 180; // 45度角
    QPointF needle(center.x() + dial.width() * 0.3 * cos(angle),
                   center.y() + dial.height() * 0.3 * sin(angle));
    painter->setPen(QPen(Qt::red, 2));
    painter->drawLine(center, needle);

    // 连接管道
    QRectF inlet = QRectF(rect.left(), body.center().y() - 5, body.left() - rect.left(), 10);
    QRectF outlet = QRectF(body.right(), body.center().y() - 5, rect.right() - body.right(), 10);
    painter->setBrush(QBrush(QColor(120, 120, 120)));
    painter->drawRect(inlet);
    painter->drawRect(outlet);

    // 标签
    if (!m_name.isEmpty())
    {
        painter->setPen(Qt::black);
        painter->drawText(rect.adjusted(2, 2, -2, -2), Qt::AlignBottom | Qt::AlignCenter, m_name);
    }

    painter->restore();
}

// 灰斗绘制
void GraphicElement::paintAshHopper(QPainter *painter, const QRectF &rect)
{
    painter->save();

    // 灰斗主体（梯形）
    QRectF top = QRectF(rect.left() + rect.width() * 0.1, rect.top(),
                        rect.width() * 0.8, rect.height() * 0.3);
    QRectF bottom = QRectF(rect.left() + rect.width() * 0.3, rect.top() + rect.height() * 0.3,
                           rect.width() * 0.4, rect.height() * 0.5);

    painter->setBrush(QBrush(QColor(180, 180, 180)));
    painter->setPen(QPen(Qt::black, 2));
    painter->drawRect(top);
    painter->drawRect(bottom);

    // 连接线
    painter->drawLine(top.bottomLeft(), bottom.topLeft());
    painter->drawLine(top.bottomRight(), bottom.topRight());

    // 排料口
    QRectF outlet = QRectF(bottom.center().x() - 8, bottom.bottom(), 16, 15);
    painter->setBrush(QBrush(QColor(100, 100, 100)));
    painter->drawRect(outlet);

    // 标签
    if (!m_name.isEmpty())
    {
        painter->setPen(Qt::black);
        painter->drawText(rect.adjusted(5, 5, -5, -5), Qt::AlignCenter, m_name);
    }

    painter->restore();
}

// 压力计绘制
void GraphicElement::paintPressureGauge(QPainter *painter, const QRectF &rect)
{
    painter->save();

    // 表体
    QRectF body = rect.adjusted(rect.width() * 0.15, rect.height() * 0.15,
                                -rect.width() * 0.15, -rect.height() * 0.15);
    painter->setBrush(QBrush(QColor(255, 200, 200)));
    painter->setPen(QPen(Qt::black, 2));
    painter->drawEllipse(body);

    // 表盘
    QRectF dial = body.adjusted(body.width() * 0.2, body.height() * 0.2,
                                -body.width() * 0.2, -body.height() * 0.2);
    painter->setBrush(QBrush(Qt::white));
    painter->drawEllipse(dial);

    // 指针
    QPointF center = dial.center();
    qreal radius = dial.width() / 2;
    qreal needleAngle = -90 * M_PI / 180;
    QPointF needle(center.x() + radius * 0.7 * cos(needleAngle),
                   center.y() + radius * 0.7 * sin(needleAngle));
    painter->setPen(QPen(Qt::red, 2));
    painter->drawLine(center, needle);

    // 标签
    if (!m_name.isEmpty())
    {
        painter->setPen(Qt::black);
        painter->drawText(rect.adjusted(2, 2, -2, -2), Qt::AlignBottom | Qt::AlignCenter, m_name);
    }

    painter->restore();
}

// 温度计绘制
void GraphicElement::paintThermometer(QPainter *painter, const QRectF &rect)
{
    painter->save();

    // 温度计主体
    QRectF tube = QRectF(rect.center().x() - 8, rect.top() + 10,
                         16, rect.height() - 30);
    painter->setBrush(QBrush(QColor(200, 255, 200)));
    painter->setPen(QPen(Qt::black, 2));
    painter->drawRoundedRect(tube, 8, 8);

    // 温度球
    QRectF bulb = QRectF(rect.center().x() - 12, rect.bottom() - 24,
                         24, 24);
    painter->setBrush(QBrush(QColor(255, 100, 100)));
    painter->drawEllipse(bulb);

    // 标签
    if (!m_name.isEmpty())
    {
        painter->setPen(Qt::black);
        painter->drawText(rect.adjusted(2, 2, -2, -2), Qt::AlignBottom | Qt::AlignCenter, m_name);
    }

    painter->restore();
}

// 液位计绘制
void GraphicElement::paintLevelGauge(QPainter *painter, const QRectF &rect)
{
    painter->save();

    // 液位计主体
    QRectF body = rect.adjusted(rect.width() * 0.2, rect.height() * 0.1,
                                -rect.width() * 0.2, -rect.height() * 0.1);
    painter->setBrush(QBrush(QColor(220, 220, 255)));
    painter->setPen(QPen(Qt::black, 2));
    painter->drawRect(body);

    // 液位指示
    qreal level = 0.7; // 70%液位
    QRectF liquid = QRectF(body.left() + 5, body.top() + body.height() * (1 - level),
                           body.width() - 10, body.height() * level - 5);
    painter->setBrush(QBrush(QColor(100, 150, 255, 180)));
    painter->drawRect(liquid);

    // 标签
    if (!m_name.isEmpty())
    {
        painter->setPen(Qt::black);
        painter->drawText(rect.adjusted(2, 2, -2, -2), Qt::AlignBottom | Qt::AlignCenter, m_name);
    }

    painter->restore();
}

// SO2分析仪绘制
void GraphicElement::paintSO2Analyzer(QPainter *painter, const QRectF &rect)
{
    painter->save();

    // 分析仪主体
    QRectF body = rect.adjusted(rect.width() * 0.1, rect.height() * 0.1,
                                -rect.width() * 0.1, -rect.height() * 0.1);
    painter->setBrush(QBrush(QColor(255, 230, 230))); // 淡红色
    painter->setPen(QPen(Qt::black, 2));
    painter->drawRoundedRect(body, 5, 5);

    // 显示屏
    QRectF screen = QRectF(body.left() + body.width() * 0.1, body.top() + body.height() * 0.15,
                           body.width() * 0.8, body.height() * 0.3);
    painter->setBrush(QBrush(QColor(50, 50, 50)));
    painter->drawRect(screen);

    // SO2标识
    painter->setPen(Qt::white);
    painter->drawText(screen, Qt::AlignCenter, "SO₂");

    // 标签
    if (!m_name.isEmpty())
    {
        painter->setPen(Qt::black);
        painter->drawText(rect.adjusted(2, 2, -2, -2), Qt::AlignBottom | Qt::AlignCenter, m_name);
    }

    painter->restore();
}

// NOx分析仪绘制
void GraphicElement::paintNOxAnalyzer(QPainter *painter, const QRectF &rect)
{
    painter->save();

    // 分析仪主体
    QRectF body = rect.adjusted(rect.width() * 0.1, rect.height() * 0.1,
                                -rect.width() * 0.1, -rect.height() * 0.1);
    painter->setBrush(QBrush(QColor(230, 255, 230))); // 淡绿色
    painter->setPen(QPen(Qt::black, 2));
    painter->drawRoundedRect(body, 5, 5);

    // 显示屏
    QRectF screen = QRectF(body.left() + body.width() * 0.1, body.top() + body.height() * 0.15,
                           body.width() * 0.8, body.height() * 0.3);
    painter->setBrush(QBrush(QColor(50, 50, 50)));
    painter->drawRect(screen);

    // NOx标识
    painter->setPen(Qt::white);
    painter->drawText(screen, Qt::AlignCenter, "NOₓ");

    // 标签
    if (!m_name.isEmpty())
    {
        painter->setPen(Qt::black);
        painter->drawText(rect.adjusted(2, 2, -2, -2), Qt::AlignBottom | Qt::AlignCenter, m_name);
    }

    painter->restore();
}

// 粉尘计绘制
void GraphicElement::paintDustMeter(QPainter *painter, const QRectF &rect)
{
    painter->save();

    // 粉尘计主体
    QRectF body = rect.adjusted(rect.width() * 0.1, rect.height() * 0.1,
                                -rect.width() * 0.1, -rect.height() * 0.1);
    painter->setBrush(QBrush(QColor(240, 240, 200))); // 淡黄色
    painter->setPen(QPen(Qt::black, 2));
    painter->drawRoundedRect(body, 5, 5);

    // 显示屏
    QRectF screen = QRectF(body.left() + body.width() * 0.1, body.top() + body.height() * 0.15,
                           body.width() * 0.8, body.height() * 0.3);
    painter->setBrush(QBrush(QColor(50, 50, 50)));
    painter->drawRect(screen);

    // PM标识
    painter->setPen(Qt::white);
    painter->drawText(screen, Qt::AlignCenter, "PM");

    // 标签
    if (!m_name.isEmpty())
    {
        painter->setPen(Qt::black);
        painter->drawText(rect.adjusted(2, 2, -2, -2), Qt::AlignBottom | Qt::AlignCenter, m_name);
    }

    painter->restore();
}

// 温度传感器绘制
void GraphicElement::paintTemperatureSensor(QPainter *painter, const QRectF &rect)
{
    painter->save();

    // 传感器主体
    QRectF body = rect.adjusted(rect.width() * 0.2, rect.height() * 0.1,
                                -rect.width() * 0.2, -rect.height() * 0.3);
    painter->setBrush(QBrush(QColor(200, 200, 255))); // 淡蓝色
    painter->setPen(QPen(Qt::black, 2));
    painter->drawRect(body);

    // 感温头
    QRectF sensor = QRectF(body.left() + body.width() * 0.25, body.bottom(),
                           body.width() * 0.5, rect.height() * 0.2);
    painter->setBrush(QBrush(QColor(180, 180, 180)));
    painter->drawEllipse(sensor);

    // 连线
    painter->drawLine(body.center().x(), body.bottom(), sensor.center().x(), sensor.top());

    // 标签
    if (!m_name.isEmpty())
    {
        painter->setPen(Qt::black);
        painter->drawText(rect.adjusted(2, 2, -2, -2), Qt::AlignTop | Qt::AlignCenter, m_name);
    }

    painter->restore();
}

// pH计绘制
void GraphicElement::paintPHMeter(QPainter *painter, const QRectF &rect)
{
    painter->save();

    // pH计主体
    QRectF body = rect.adjusted(rect.width() * 0.1, rect.height() * 0.1,
                                -rect.width() * 0.1, -rect.height() * 0.1);
    painter->setBrush(QBrush(QColor(255, 240, 255))); // 淡紫色
    painter->setPen(QPen(Qt::black, 2));
    painter->drawRoundedRect(body, 8, 8);

    // 显示屏
    QRectF screen = QRectF(body.left() + body.width() * 0.15, body.top() + body.height() * 0.2,
                           body.width() * 0.7, body.height() * 0.4);
    painter->setBrush(QBrush(QColor(50, 50, 50)));
    painter->drawRect(screen);

    // pH标识
    painter->setPen(Qt::white);
    painter->drawText(screen, Qt::AlignCenter, "pH");

    // 标签
    if (!m_name.isEmpty())
    {
        painter->setPen(Qt::black);
        painter->drawText(rect.adjusted(2, 2, -2, -2), Qt::AlignBottom | Qt::AlignCenter, m_name);
    }

    painter->restore();
}

// CO分析仪绘制
void GraphicElement::paintCOAnalyzer(QPainter *painter, const QRectF &rect)
{
    painter->save();

    // 分析仪主体
    QRectF body = rect.adjusted(rect.width() * 0.1, rect.height() * 0.1,
                                -rect.width() * 0.1, -rect.height() * 0.1);
    painter->setBrush(QBrush(QColor(255, 235, 200))); // 淡橙色
    painter->setPen(QPen(Qt::black, 2));
    painter->drawRoundedRect(body, 5, 5);

    // 显示屏
    QRectF screen = QRectF(body.left() + body.width() * 0.1, body.top() + body.height() * 0.15,
                           body.width() * 0.8, body.height() * 0.3);
    painter->setBrush(QBrush(QColor(50, 50, 50)));
    painter->drawRect(screen);

    // CO标识
    painter->setPen(Qt::white);
    painter->drawText(screen, Qt::AlignCenter, "CO");

    // 标签
    if (!m_name.isEmpty())
    {
        painter->setPen(Qt::black);
        painter->drawText(rect.adjusted(2, 2, -2, -2), Qt::AlignBottom | Qt::AlignCenter, m_name);
    }

    painter->restore();
}

// O2分析仪绘制
void GraphicElement::paintO2Analyzer(QPainter *painter, const QRectF &rect)
{
    painter->save();

    // 分析仪主体
    QRectF body = rect.adjusted(rect.width() * 0.1, rect.height() * 0.1,
                                -rect.width() * 0.1, -rect.height() * 0.1);
    painter->setBrush(QBrush(QColor(230, 240, 255))); // 淡青色
    painter->setPen(QPen(Qt::black, 2));
    painter->drawRoundedRect(body, 5, 5);

    // 显示屏
    QRectF screen = QRectF(body.left() + body.width() * 0.1, body.top() + body.height() * 0.15,
                           body.width() * 0.8, body.height() * 0.3);
    painter->setBrush(QBrush(QColor(50, 50, 50)));
    painter->drawRect(screen);

    // O2标识
    painter->setPen(Qt::white);
    painter->drawText(screen, Qt::AlignCenter, "O₂");

    // 标签
    if (!m_name.isEmpty())
    {
        painter->setPen(Qt::black);
        painter->drawText(rect.adjusted(2, 2, -2, -2), Qt::AlignBottom | Qt::AlignCenter, m_name);
    }

    painter->restore();
}

// 烟气浊度计绘制
void GraphicElement::paintOpacityMeter(QPainter *painter, const QRectF &rect)
{
    painter->save();

    // 浊度计主体
    QRectF body = rect.adjusted(rect.width() * 0.05, rect.height() * 0.1,
                                -rect.width() * 0.05, -rect.height() * 0.1);
    painter->setBrush(QBrush(QColor(240, 240, 240))); // 浅灰色
    painter->setPen(QPen(Qt::black, 2));
    painter->drawRoundedRect(body, 5, 5);

    // 显示屏
    QRectF screen = QRectF(body.left() + body.width() * 0.1, body.top() + body.height() * 0.15,
                           body.width() * 0.8, body.height() * 0.3);
    painter->setBrush(QBrush(QColor(50, 50, 50)));
    painter->drawRect(screen);

    // 透明度标识
    painter->setPen(Qt::white);
    painter->drawText(screen, Qt::AlignCenter, "OPAC");

    // 标签
    if (!m_name.isEmpty())
    {
        painter->setPen(Qt::black);
        painter->drawText(rect.adjusted(2, 2, -2, -2), Qt::AlignBottom | Qt::AlignCenter, m_name);
    }

    painter->restore();
}

// 液位变送器绘制
void GraphicElement::paintLevelTransmitter(QPainter *painter, const QRectF &rect)
{
    painter->save();

    // 变送器主体
    QRectF body = rect.adjusted(rect.width() * 0.15, rect.height() * 0.1,
                                -rect.width() * 0.15, -rect.height() * 0.2);
    painter->setBrush(QBrush(QColor(220, 255, 220))); // 淡绿色
    painter->setPen(QPen(Qt::black, 2));
    painter->drawRoundedRect(body, 5, 5);

    // 探头
    QRectF probe = QRectF(body.left() + body.width() * 0.3, body.bottom(),
                          body.width() * 0.4, rect.height() * 0.1);
    painter->setBrush(QBrush(QColor(180, 180, 180)));
    painter->drawRect(probe);

    // 连线
    painter->drawLine(body.center().x(), body.bottom(), probe.center().x(), probe.top());

    // LT标识
    painter->setPen(Qt::black);
    painter->drawText(body, Qt::AlignCenter, "LT");

    // 标签
    if (!m_name.isEmpty())
    {
        painter->drawText(rect.adjusted(2, 2, -2, -2), Qt::AlignTop | Qt::AlignCenter, m_name);
    }

    painter->restore();
}

// 差压变送器绘制
void GraphicElement::paintDPTransmitter(QPainter *painter, const QRectF &rect)
{
    painter->save();

    // 变送器主体
    QRectF body = rect.adjusted(rect.width() * 0.1, rect.height() * 0.15,
                                -rect.width() * 0.1, -rect.height() * 0.15);
    painter->setBrush(QBrush(QColor(255, 220, 220))); // 淡红色
    painter->setPen(QPen(Qt::black, 2));
    painter->drawRoundedRect(body, 5, 5);

    // 压力接口
    QRectF port1 = QRectF(body.left() - 8, body.top() + body.height() * 0.25, 8, 8);
    QRectF port2 = QRectF(body.left() - 8, body.top() + body.height() * 0.75, 8, 8);
    painter->setBrush(QBrush(QColor(100, 100, 100)));
    painter->drawEllipse(port1);
    painter->drawEllipse(port2);

    // DP标识
    painter->setPen(Qt::black);
    painter->drawText(body, Qt::AlignCenter, "DP");

    // 标签
    if (!m_name.isEmpty())
    {
        painter->drawText(rect.adjusted(2, 2, -2, -2), Qt::AlignBottom | Qt::AlignCenter, m_name);
    }

    painter->restore();
}

// 喷射格栅绘制
void GraphicElement::paintSprayGrid(QPainter *painter, const QRectF &rect)
{
    painter->save();

    // 格栅框架
    QRectF grid = rect.adjusted(rect.width() * 0.1, rect.height() * 0.1,
                                -rect.width() * 0.1, -rect.height() * 0.1);
    painter->setBrush(QBrush(QColor(150, 150, 150)));
    painter->setPen(QPen(Qt::black, 2));
    painter->drawRect(grid);

    // 喷嘴
    int nozzleCount = 6;
    for (int i = 0; i < nozzleCount; i++)
    {
        qreal x = grid.left() + grid.width() * (i + 0.5) / nozzleCount;
        QRectF nozzle = QRectF(x - 3, grid.top() - 8, 6, 8);
        painter->setBrush(QBrush(QColor(80, 80, 80)));
        painter->drawEllipse(nozzle);
    }

    // 标签
    if (!m_name.isEmpty())
    {
        painter->setPen(Qt::black);
        painter->drawText(rect.adjusted(5, 5, -5, -5), Qt::AlignCenter, m_name);
    }

    painter->restore();
}

// 输送设备绘制
void GraphicElement::paintConveyor(QPainter *painter, const QRectF &rect)
{
    painter->save();

    // 输送带主体
    QRectF belt = rect.adjusted(rect.width() * 0.05, rect.height() * 0.3,
                                -rect.width() * 0.05, -rect.height() * 0.3);
    painter->setBrush(QBrush(QColor(120, 80, 40)));
    painter->setPen(QPen(Qt::black, 2));
    painter->drawRect(belt);

    // 滚筒
    qreal drumRadius = belt.height() / 2;
    QRectF leftDrum = QRectF(belt.left() - drumRadius, belt.center().y() - drumRadius,
                             drumRadius * 2, drumRadius * 2);
    QRectF rightDrum = QRectF(belt.right() - drumRadius, belt.center().y() - drumRadius,
                              drumRadius * 2, drumRadius * 2);

    painter->setBrush(QBrush(QColor(80, 80, 80)));
    painter->drawEllipse(leftDrum);
    painter->drawEllipse(rightDrum);

    // 标签
    if (!m_name.isEmpty())
    {
        painter->setPen(Qt::black);
        painter->drawText(rect.adjusted(5, 5, -5, -5), Qt::AlignCenter, m_name);
    }

    painter->restore();
}

// 缺失的除尘设备绘制方法
void GraphicElement::paintBagFilter(QPainter *painter, const QRectF &rect)
{
    painter->save();

    // 滤袋室外壳
    QRectF housing = rect.adjusted(rect.width() * 0.1, rect.height() * 0.1,
                                   -rect.width() * 0.1, -rect.height() * 0.1);
    painter->setBrush(QBrush(QColor(180, 180, 180)));
    painter->setPen(QPen(Qt::black, 2));
    painter->drawRect(housing);

    // 滤袋
    for (int i = 0; i < 4; i++)
    {
        qreal x = housing.left() + housing.width() * (i + 0.5) / 4;
        QRectF bag = QRectF(x - 8, housing.top() + 10, 16, housing.height() - 20);
        painter->setBrush(QBrush(QColor(200, 200, 150)));
        painter->drawRect(bag);
    }

    // 标签
    if (!m_name.isEmpty())
    {
        painter->setPen(Qt::black);
        painter->drawText(rect.adjusted(5, 5, -5, -5), Qt::AlignCenter, m_name);
    }

    painter->restore();
}

void GraphicElement::paintAshConveyor(QPainter *painter, const QRectF &rect)
{
    painter->save();

    // 输送机主体
    QRectF conveyor = rect.adjusted(rect.width() * 0.05, rect.height() * 0.3,
                                    -rect.width() * 0.05, -rect.height() * 0.3);
    painter->setBrush(QBrush(QColor(120, 120, 120)));
    painter->setPen(QPen(Qt::black, 2));
    painter->drawRect(conveyor);

    // 螺旋叶片
    for (int i = 0; i < 5; i++)
    {
        qreal x = conveyor.left() + conveyor.width() * i / 4;
        painter->setPen(QPen(Qt::darkGray, 2));
        painter->drawLine(x, conveyor.top(), x + 10, conveyor.bottom());
    }

    // 标签
    if (!m_name.isEmpty())
    {
        painter->setPen(Qt::black);
        painter->drawText(rect.adjusted(5, 5, -5, -5), Qt::AlignCenter, m_name);
    }

    painter->restore();
}

void GraphicElement::paintDustCollector(QPainter *painter, const QRectF &rect)
{
    painter->save();

    // 收集器主体
    QRectF collector = rect.adjusted(rect.width() * 0.1, rect.height() * 0.1,
                                     -rect.width() * 0.1, -rect.height() * 0.1);
    painter->setBrush(QBrush(QColor(160, 160, 160)));
    painter->setPen(QPen(Qt::black, 2));
    painter->drawRect(collector);

    // 收集斗
    QRectF hopper = QRectF(collector.left() + 20, collector.bottom() - 15,
                           collector.width() - 40, 15);
    painter->setBrush(QBrush(QColor(140, 140, 140)));
    painter->drawRect(hopper);

    // 标签
    if (!m_name.isEmpty())
    {
        painter->setPen(Qt::black);
        painter->drawText(collector.adjusted(5, 5, -5, -5), Qt::AlignCenter, m_name);
    }

    painter->restore();
}

void GraphicElement::paintCycloneSeparator(QPainter *painter, const QRectF &rect)
{
    painter->save();

    // 圆筒部分
    QRectF cylinder = rect.adjusted(rect.width() * 0.2, rect.height() * 0.1,
                                    -rect.width() * 0.2, -rect.height() * 0.4);
    painter->setBrush(QBrush(QColor(180, 180, 180)));
    painter->setPen(QPen(Qt::black, 2));
    painter->drawEllipse(cylinder);

    // 锥形部分
    QPointF topLeft(cylinder.left(), cylinder.bottom());
    QPointF topRight(cylinder.right(), cylinder.bottom());
    QPointF bottom(cylinder.center().x(), rect.bottom() - 10);
    QPolygonF cone;
    cone << topLeft << topRight << bottom;
    painter->drawPolygon(cone);

    // 标签
    if (!m_name.isEmpty())
    {
        painter->setPen(Qt::black);
        painter->drawText(rect.adjusted(5, 5, -5, -5), Qt::AlignCenter, m_name);
    }

    painter->restore();
}

void GraphicElement::paintWetScrubber(QPainter *painter, const QRectF &rect)
{
    painter->save();

    // 洗涤塔主体
    QRectF tower = rect.adjusted(rect.width() * 0.2, rect.height() * 0.1,
                                 -rect.width() * 0.2, -rect.height() * 0.1);
    painter->setBrush(QBrush(QColor(150, 180, 200)));
    painter->setPen(QPen(Qt::black, 2));
    painter->drawRect(tower);

    // 喷淋层
    for (int i = 1; i <= 3; i++)
    {
        qreal y = tower.top() + tower.height() * i / 4;
        painter->setPen(QPen(Qt::blue, 2));
        painter->drawLine(tower.left() + 5, y, tower.right() - 5, y);
    }

    // 标签
    if (!m_name.isEmpty())
    {
        painter->setPen(Qt::black);
        painter->drawText(rect.adjusted(5, 5, -5, -5), Qt::AlignCenter, m_name);
    }

    painter->restore();
}

void GraphicElement::paintFilterBag(QPainter *painter, const QRectF &rect)
{
    painter->save();

    // 滤袋主体
    QRectF bag = rect.adjusted(rect.width() * 0.3, rect.height() * 0.1,
                               -rect.width() * 0.3, -rect.height() * 0.1);
    painter->setBrush(QBrush(QColor(200, 200, 150)));
    painter->setPen(QPen(Qt::black, 2));
    painter->drawRect(bag);

    // 织物纹理
    for (int i = 1; i < 5; i++)
    {
        qreal y = bag.top() + bag.height() * i / 5;
        painter->setPen(QPen(Qt::gray, 1));
        painter->drawLine(bag.left(), y, bag.right(), y);
    }

    // 标签
    if (!m_name.isEmpty())
    {
        painter->setPen(Qt::black);
        painter->drawText(rect.adjusted(2, 2, -2, -2), Qt::AlignBottom | Qt::AlignCenter, m_name);
    }

    painter->restore();
}

void GraphicElement::paintPulseValve(QPainter *painter, const QRectF &rect)
{
    painter->save();

    // 阀体
    QRectF valve = rect.adjusted(rect.width() * 0.2, rect.height() * 0.2,
                                 -rect.width() * 0.2, -rect.height() * 0.2);
    painter->setBrush(QBrush(QColor(100, 100, 100)));
    painter->setPen(QPen(Qt::black, 2));
    painter->drawEllipse(valve);

    // 控制线
    painter->setPen(QPen(Qt::red, 2));
    painter->drawLine(valve.center().x(), rect.top(), valve.center().x(), valve.top());

    // 标签
    if (!m_name.isEmpty())
    {
        painter->setPen(Qt::black);
        painter->drawText(rect.adjusted(2, 2, -2, -2), Qt::AlignBottom | Qt::AlignCenter, m_name);
    }

    painter->restore();
}

void GraphicElement::paintScrewConveyor(QPainter *painter, const QRectF &rect)
{
    painter->save();

    // 输送机外壳
    QRectF housing = rect.adjusted(rect.width() * 0.05, rect.height() * 0.3,
                                   -rect.width() * 0.05, -rect.height() * 0.3);
    painter->setBrush(QBrush(QColor(120, 120, 120)));
    painter->setPen(QPen(Qt::black, 2));
    painter->drawRect(housing);

    // 螺旋轴
    painter->setPen(QPen(Qt::darkGray, 3));
    painter->drawLine(housing.left(), housing.center().y(), housing.right(), housing.center().y());

    // 螺旋叶片

    for (int i = 0; i < 8; i++)
    {
        qreal x = housing.left() + housing.width() * i / 7;
        painter->setPen(QPen(Qt::darkGray, 1));
        painter->drawLine(x, housing.top() + 2, x + 10, housing.bottom() - 2);
    }

    // 标签
    if (!m_name.isEmpty())
    {
        painter->setPen(Qt::black);
        painter->drawText(rect.adjusted(5, 5, -5, -5), Qt::AlignCenter, m_name);
    }

    painter->restore();
}

// 缺失的脱硝设备绘制方法
void GraphicElement::paintAmmoniaTank(QPainter *painter, const QRectF &rect)
{
    painter->save();

    // 储罐主体
    QRectF tank = rect.adjusted(rect.width() * 0.15, rect.height() * 0.1,
                                -rect.width() * 0.15, -rect.height() * 0.1);
    painter->setBrush(QBrush(QColor(200, 220, 180)));
    painter->setPen(QPen(Qt::black, 2));
    painter->drawRoundedRect(tank, 5, 5);

    // NH3标识
    painter->setPen(Qt::darkBlue);
    painter->setFont(QFont("Arial", 8, QFont::Bold));
    painter->drawText(tank.adjusted(5, 5, -5, -5), Qt::AlignCenter, "NH₃");

    // 标签
    if (!m_name.isEmpty())
    {
        painter->setPen(Qt::black);
        painter->setFont(QFont("Arial", 6));
        painter->drawText(rect.adjusted(2, 2, -2, -2), Qt::AlignBottom | Qt::AlignCenter, m_name);
    }

    painter->restore();
}

void GraphicElement::paintInjectionGrid(QPainter *painter, const QRectF &rect)
{
    painter->save();

    // 喷射格栅框架
    QRectF grid = rect.adjusted(rect.width() * 0.1, rect.height() * 0.2,
                                -rect.width() * 0.1, -rect.height() * 0.2);
    painter->setBrush(QBrush(QColor(180, 180, 180)));
    painter->setPen(QPen(Qt::black, 2));
    painter->drawRect(grid);

    // 喷射管
    int pipeCount = 5;
    for (int i = 0; i < pipeCount; i++)
    {
        qreal x = grid.left() + grid.width() * (i + 0.5) / pipeCount;
        painter->setPen(QPen(Qt::blue, 3));
        painter->drawLine(x, grid.top(), x, grid.bottom());
    }

    // 标签
    if (!m_name.isEmpty())
    {
        painter->setPen(Qt::black);
        painter->drawText(rect.adjusted(5, 5, -5, -5), Qt::AlignCenter, m_name);
    }

    painter->restore();
}

void GraphicElement::paintSootBlower(QPainter *painter, const QRectF &rect)
{
    painter->save();

    // 吹灰器主体
    QRectF body = rect.adjusted(rect.width() * 0.2, rect.height() * 0.2,
                                -rect.width() * 0.2, -rect.height() * 0.2);
    painter->setBrush(QBrush(QColor(150, 150, 150)));
    painter->setPen(QPen(Qt::black, 2));
    painter->drawEllipse(body);

    // 喷射管
    QRectF nozzle = QRectF(body.right(), body.center().y() - 5, 15, 10);
    painter->setBrush(QBrush(QColor(100, 100, 100)));
    painter->drawRect(nozzle);

    // 标签
    if (!m_name.isEmpty())
    {
        painter->setPen(Qt::black);
        painter->drawText(rect.adjusted(2, 2, -2, -2), Qt::AlignBottom | Qt::AlignCenter, m_name);
    }

    painter->restore();
}

void GraphicElement::paintUreaTank(QPainter *painter, const QRectF &rect)
{
    painter->save();

    // 尿素罐主体
    QRectF tank = rect.adjusted(rect.width() * 0.15, rect.height() * 0.1,
                                -rect.width() * 0.15, -rect.height() * 0.1);
    painter->setBrush(QBrush(QColor(220, 200, 180)));
    painter->setPen(QPen(Qt::black, 2));
    painter->drawRoundedRect(tank, 5, 5);

    // 尿素溶液指示
    qreal level = 0.5;
    QRectF liquid = QRectF(tank.left() + 5, tank.top() + tank.height() * (1 - level),
                           tank.width() - 10, tank.height() * level - 5);
    painter->setBrush(QBrush(QColor(200, 180, 160, 150)));
    painter->drawRect(liquid);

    // 标签
    if (!m_name.isEmpty())
    {
        painter->setPen(Qt::black);
        painter->drawText(rect.adjusted(2, 2, -2, -2), Qt::AlignBottom | Qt::AlignCenter, m_name);
    }

    painter->restore();
}

void GraphicElement::paintSCRHeater(QPainter *painter, const QRectF &rect)
{
    painter->save();

    // 加热器主体
    QRectF heater = rect.adjusted(rect.width() * 0.1, rect.height() * 0.2,
                                  -rect.width() * 0.1, -rect.height() * 0.2);
    painter->setBrush(QBrush(QColor(200, 150, 100)));
    painter->setPen(QPen(Qt::black, 2));
    painter->drawRect(heater);

    // 加热元件
    for (int i = 0; i < 3; i++)
    {
        qreal y = heater.top() + heater.height() * (i + 0.5) / 3;
        painter->setPen(QPen(Qt::red, 2));
        painter->drawLine(heater.left() + 5, y, heater.right() - 5, y);
    }

    // 标签
    if (!m_name.isEmpty())
    {
        painter->setPen(Qt::black);
        painter->drawText(rect.adjusted(5, 5, -5, -5), Qt::AlignCenter, m_name);
    }

    painter->restore();
}

void GraphicElement::paintDosingPump(QPainter *painter, const QRectF &rect)
{
    painter->save();

    // 计量泵主体
    QRectF pump = rect.adjusted(rect.width() * 0.2, rect.height() * 0.2,
                                -rect.width() * 0.2, -rect.height() * 0.2);
    painter->setBrush(QBrush(QColor(120, 160, 200)));
    painter->setPen(QPen(Qt::black, 2));
    painter->drawEllipse(pump);

    // 活塞
    QRectF piston = pump.adjusted(pump.width() * 0.3, pump.height() * 0.3,
                                  -pump.width() * 0.3, -pump.height() * 0.3);
    painter->setBrush(QBrush(QColor(80, 120, 160)));
    painter->drawRect(piston);

    // 标签
    if (!m_name.isEmpty())
    {
        painter->setPen(Qt::black);
        painter->drawText(rect.adjusted(2, 2, -2, -2), Qt::AlignBottom | Qt::AlignCenter, m_name);
    }

    painter->restore();
}

void GraphicElement::paintMixingTank(QPainter *painter, const QRectF &rect)
{
    painter->save();

    // 混合罐主体
    QRectF tank = rect.adjusted(rect.width() * 0.15, rect.height() * 0.1,
                                -rect.width() * 0.15, -rect.height() * 0.1);
    painter->setBrush(QBrush(QColor(200, 200, 220)));
    painter->setPen(QPen(Qt::black, 2));
    painter->drawRect(tank);

    // 搅拌器
    QPointF center = tank.center();
    painter->setPen(QPen(Qt::darkGray, 4));
    painter->drawLine(center.x(), tank.top() - 10, center.x(), tank.bottom());

    // 搅拌叶片
    painter->setPen(QPen(Qt::darkGray, 2));
    painter->drawLine(center.x() - 15, center.y(), center.x() + 15, center.y());
    painter->drawLine(center.x() - 10, center.y() - 10, center.x() + 10, center.y() + 10);

    // 标签
    if (!m_name.isEmpty())
    {
        painter->setPen(Qt::black);
        painter->drawText(rect.adjusted(5, 5, -5, -5), Qt::AlignCenter, m_name);
    }

    painter->restore();
}

// 缺失的脱硝设备绘制方法
void GraphicElement::paintOxidationTank(QPainter *painter, const QRectF &rect)
{
    painter->save();

    // 氧化池主体
    QRectF tank = rect.adjusted(rect.width() * 0.1, rect.height() * 0.1,
                                -rect.width() * 0.1, -rect.height() * 0.1);
    painter->setBrush(QBrush(QColor(180, 200, 220)));
    painter->setPen(QPen(Qt::black, 2));
    painter->drawRect(tank);

    // 液体
    qreal level = 0.7;
    QRectF liquid = QRectF(tank.left() + 5, tank.top() + tank.height() * (1 - level),
                           tank.width() - 10, tank.height() * level - 5);
    painter->setBrush(QBrush(QColor(120, 160, 200, 150)));
    painter->drawRect(liquid);

    // 曝气管
    for (int i = 0; i < 3; i++)
    {
        qreal x = tank.left() + tank.width() * (i + 1) / 4;
        painter->setPen(QPen(Qt::blue, 2));
        painter->drawLine(x, liquid.bottom() - 10, x, liquid.bottom());

        // 气泡效果
        for (int j = 0; j < 3; j++)
        {
            QRectF bubble(x - 2, liquid.bottom() - 10 - j * 8, 4, 4);
            painter->setBrush(QBrush(Qt::cyan));
            painter->drawEllipse(bubble);
        }
    }

    // 标签
    if (!m_name.isEmpty())
    {
        painter->setPen(Qt::black);
        painter->drawText(rect.adjusted(5, 5, -5, -5), Qt::AlignCenter, m_name);
    }

    painter->restore();
}

void GraphicElement::paintMistEliminator(QPainter *painter, const QRectF &rect)
{
    painter->save();

    // 除雾器主体
    QRectF housing = rect.adjusted(rect.width() * 0.15, rect.height() * 0.1,
                                   -rect.width() * 0.15, -rect.height() * 0.1);
    painter->setBrush(QBrush(QColor(160, 180, 200)));
    painter->setPen(QPen(Qt::black, 2));
    painter->drawRect(housing);

    // 除雾器叶片
    for (int i = 0; i < 4; i++)
    {
        qreal y = housing.top() + housing.height() * (i + 0.5) / 4;
        painter->setPen(QPen(Qt::darkBlue, 2));

        // 波浪形叶片
        for (int j = 0; j < 6; j++)
        {
            qreal x1 = housing.left() + housing.width() * j / 5;
            qreal x2 = housing.left() + housing.width() * (j + 1) / 5;
            qreal y1 = y + (j % 2 == 0 ? -3 : 3);
            qreal y2 = y + ((j + 1) % 2 == 0 ? -3 : 3);
            painter->drawLine(x1, y1, x2, y2);
        }
    }

    // 标签
    if (!m_name.isEmpty())
    {
        painter->setPen(Qt::black);
        painter->drawText(rect.adjusted(5, 5, -5, -5), Qt::AlignCenter, m_name);
    }

    painter->restore();
}

void GraphicElement::paintAgitator(QPainter *painter, const QRectF &rect)
{
    painter->save();

    // 搅拌器电机
    QRectF motor = QRectF(rect.center().x() - 15, rect.top(), 30, 20);
    painter->setBrush(QBrush(QColor(80, 80, 80)));
    painter->setPen(QPen(Qt::black, 2));
    painter->drawRect(motor);

    // 搅拌轴
    painter->setPen(QPen(Qt::darkGray, 4));
    painter->drawLine(rect.center().x(), motor.bottom(), rect.center().x(), rect.bottom() - 10);

    // 搅拌叶片
    QPointF center(rect.center().x(), rect.bottom() - 25);
    painter->setPen(QPen(Qt::darkGray, 3));

    // 主叶片
    painter->drawLine(center.x() - 20, center.y(), center.x() + 20, center.y());
    painter->drawLine(center.x() - 15, center.y() - 15, center.x() + 15, center.y() + 15);

    // 副叶片
    painter->drawLine(center.x() - 10, center.y() + 10, center.x() + 10, center.y() - 10);

    // 标签
    if (!m_name.isEmpty())
    {
        painter->setPen(Qt::black);
        painter->drawText(rect.adjusted(2, 2, -2, -2), Qt::AlignBottom | Qt::AlignCenter, m_name);
    }

    painter->restore();
}

// SCR反应器绘制
void GraphicElement::paintSCRReactor(QPainter *painter, const QRectF &rect)
{
    painter->save();

    // 反应器主体
    QRectF reactor = rect.adjusted(rect.width() * 0.1, rect.height() * 0.15,
                                   -rect.width() * 0.1, -rect.height() * 0.15);
    painter->setBrush(QBrush(QColor(220, 180, 140)));
    painter->setPen(QPen(Qt::black, 2));
    painter->drawRoundedRect(reactor, 8, 8);

    // 催化剂层
    for (int i = 1; i <= 2; i++)
    {
        qreal y = reactor.top() + reactor.height() * i / 3;
        QRectF layer = QRectF(reactor.left() + 10, y - 5, reactor.width() - 20, 10);
        painter->setBrush(QBrush(QColor(150, 120, 80)));
        painter->drawRect(layer);
    }

    // 进气管道
    QRectF inlet = QRectF(reactor.left() - 20, reactor.center().y() - 8, 20, 16);
    painter->setBrush(QBrush(QColor(100, 100, 100)));
    painter->drawRect(inlet);

    // 出气管道
    QRectF outlet = QRectF(reactor.right(), reactor.center().y() - 8, 20, 16);
    painter->drawRect(outlet);

    // 标签
    if (!m_name.isEmpty())
    {
        painter->setPen(Qt::black);
        painter->drawText(reactor.adjusted(5, 5, -5, -5), Qt::AlignCenter, m_name);
    }

    painter->restore();
}

// 除尘器绘制
void GraphicElement::paintESPField(QPainter *painter, const QRectF &rect)
{
    painter->save();

    // 除尘器外壳
    QRectF housing = rect.adjusted(rect.width() * 0.05, rect.height() * 0.1,
                                   -rect.width() * 0.05, -rect.height() * 0.1);
    painter->setBrush(QBrush(QColor(180, 180, 180)));
    painter->setPen(QPen(Qt::black, 2));
    painter->drawRect(housing);

    // 电场板
    for (int i = 1; i <= 3; i++)
    {
        qreal x = housing.left() + housing.width() * i / 4;
        painter->setPen(QPen(Qt::blue, 3));
        painter->drawLine(x, housing.top() + 10, x, housing.bottom() - 10);
    }

    // 进气管道
    QRectF inlet = QRectF(housing.left() - 15, housing.center().y() - 10, 15, 20);
    painter->setBrush(QBrush(QColor(120, 120, 120)));
    painter->drawRect(inlet);

    // 出气管道
    QRectF outlet = QRectF(housing.right(), housing.center().y() - 10, 15, 20);
    painter->drawRect(outlet);

    // 灰斗
    QRectF hopper = QRectF(housing.left() + 10, housing.bottom(), housing.width() - 20, 15);
    painter->setBrush(QBrush(QColor(150, 150, 150)));
    painter->drawRect(hopper);
}

// SVG相关方法实现
QString GraphicElement::getDefaultIconPath(ElementType type) const
{
    switch (type)
    {
    // 基本图形
    case Rectangle:
        return ":/icons/rectangle.svg";
    case Circle:
        return ":/icons/circle.svg";
    case Line:
        return ":/icons/line.svg";
    case Polygon:
        return ":/icons/polygon.svg";
    case Button:
        return ":/icons/button.svg";

    // 脱硫设备
    case FGDTower:
        return ":/icons/fgd_tower.svg";
    case CirculationPump:
        return ":/icons/circulation_pump.svg";
    case StorageTank:
        return ":/icons/storage_tank.svg";
    case DewateringSystem:
        return ":/icons/dewatering_system.svg";
    case BoosterFan:
        return ":/icons/booster_fan.svg";
    case OxidationTank:
        return ":/icons/oxidation_tank.svg";
    case RecirculationPump:
        return ":/icons/recirculation_pump.svg";
    case MistEliminator:
        return ":/icons/mist_eliminator.svg";
    case Agitator:
        return ":/icons/agitator.svg";

    // 脱硝设备
    case SCRReactor:
        return ":/icons/scr_reactor.svg";
    case AmmoniaTank:
        return ":/icons/ammonia_tank.svg";
    case CatalystModule:
        return ":/icons/catalyst_module.svg";
    case InjectionGrid:
        return ":/icons/injection_grid.svg";
    case SootBlower:
        return ":/icons/soot_blower.svg";
    case UreaTank:
        return ":/icons/urea_tank.svg";
    case SCRHeater:
        return ":/icons/scr_heater.svg";
    case DosingPump:
        return ":/icons/dosing_pump.svg";
    case SCRDosingPump:
        return ":/icons/dosing_pump_scr.svg";
    case MixingTank:
        return ":/icons/mixing_tank.svg";

    // 除尘设备
    case ESPField:
        return ":/icons/esp_field.svg";
    case BagFilter:
        return ":/icons/bag_filter.svg";
    case AshHopper:
        return ":/icons/ash_hopper.svg";
    case AshConveyor:
        return ":/icons/ash_conveyor.svg";
    case DustCollector:
        return ":/icons/dust_collector.svg";
    case CycloneSeparator:
        return ":/icons/cyclone_separator.svg";
    case WetScrubber:
        return ":/icons/wet_scrubber.svg";
    case FilterBag:
        return ":/icons/filter_bag.svg";
    case PulseValve:
        return ":/icons/pulse_valve.svg";
    case ScrewConveyor:
        return ":/icons/screw_conveyor.svg";

    // 监测仪表 - 修正枚举名称
    case Flowmeter:
        return ":/icons/flow_meter.svg"; // 对应枚举 Flowmeter
    case PressureGauge:
        return ":/icons/pressure_gauge.svg";
    case TemperatureSensor:
        return ":/icons/temperature_meter.svg"; // 对应枚举 TemperatureSensor
    case LevelGauge:
        return ":/icons/level_transmitter.svg";
    case SO2Analyzer:
        return ":/icons/so2_analyzer.svg";
    case NOxAnalyzer:
        return ":/icons/nox_analyzer.svg";
    case DustMeter:
        return ":/icons/dust_meter.svg";
    case PHMeter:
        return ":/icons/ph_meter.svg";
    case COAnalyzer:
        return ":/icons/co_analyzer.svg";
    case O2Analyzer:
        return ":/icons/o2_analyzer.svg";
    case OpacityMeter:
        return ":/icons/opacity_meter.svg";
    case LevelTransmitter:
        return ":/icons/level_transmitter.svg";
    case DPTransmitter:
        return ":/icons/dp_transmitter.svg";

    // 数据显示
    case Chart:
        return ":/icons/trend_chart.svg";
    case Indicator:
        return ":/icons/indicator.svg";

    // 连接元件
    case Pipe:
        return ":/icons/pipe.svg";
    case Valve:
        return ":/icons/valve.svg";

    // 控制元件
    case Label:
        return ":/icons/label.svg";
    case LineEdit:
        return ":/icons/input_field.svg";
    case Slider:
        return ":/icons/slider.svg";
    case ProgressBar:
        return ":/icons/progress_bar.svg";

    // 工艺设备
    case ChemicalReactor:
        return ":/icons/chemical_reactor.svg";
    case GasLiquidSeparator:
        return ":/icons/gas_liquid_separator.svg";
    case ProcessFilter:
        return ":/icons/process_filter.svg";
    case Crystallizer:
        return ":/icons/crystallizer.svg";
    case Centrifuge:
        return ":/icons/centrifuge.svg";
    case RotaryDryer:
        return ":/icons/rotary_dryer.svg";

    // 电气设备
    case Transformer:
        return ":/icons/transformer.svg";
    case MotorControlCenter:
        return ":/icons/mcc.svg";
    case Switchgear:
        return ":/icons/switchgear.svg";
    case UPSSystem:
        return ":/icons/ups.svg";
    case EmergencyGenerator:
        return ":/icons/generator.svg";

    // 公用系统
    case AirCompressor:
        return ":/icons/air_compressor.svg";
    case CoolingTower:
        return ":/icons/cooling_tower.svg";
    case HeatExchanger:
        return ":/icons/heat_exchanger.svg";
    case WaterTank:
        return ":/icons/water_tank.svg";
    case ChemicalDosingPump:
        return ":/icons/dosing_pump.svg";
    case SteamGenerator:
        return ":/icons/steam_generator.svg";
    case WasteWaterTank:
        return ":/icons/waste_water_tank.svg";
    case Clarifier:
        return ":/icons/clarifier.svg";
    case NeutralizationTank:
        return ":/icons/neutralization_tank.svg";
    case SludgePump:
        return ":/icons/sludge_pump.svg";

    // 控制元件
    case ControlValve:
        return ":/icons/control_valve.svg";
    case CheckValve:
        return ":/icons/check_valve.svg";
    case SafetyValve:
        return ":/icons/safety_valve.svg";
    case GateValve:
        return ":/icons/gate_valve.svg";
    case BallValve:
        return ":/icons/ball_valve.svg";
    case ButterflyValve:
        return ":/icons/butterfly_valve.svg";
    case ReliefValve:
        return ":/icons/relief_valve.svg";
    case Damper:
        return ":/icons/damper.svg";
    case VariableFrequencyDrive:
        return ":/icons/vfd.svg";
    case SoftStarter:
        return ":/icons/soft_starter.svg";
    case ContactorRelay:
        return ":/icons/contactor.svg";
    case MotorStarter:
        return ":/icons/motor_starter.svg";
    case CircuitBreaker:
        return ":/icons/circuit_breaker.svg";
    case DisconnectSwitch:
        return ":/icons/disconnect_switch.svg";
    case FuseBox:
        return ":/icons/fuse_box.svg";

    // 数据显示元件
    case TrendChart:
        return ":/icons/trend_chart.svg";
    case BarChart:
        return ":/icons/bar_chart.svg";
    case AlarmList:
        return ":/icons/alarm_list.svg";
    case StatusIndicator:
        return ":/icons/indicator.svg";

    // 连接元件
    case PipeConnection:
        return ":/icons/pipe.svg";
    case ValveConnection:
        return ":/icons/valve.svg";
    case DamperConnection:
        return ":/icons/dampers.svg";
    case Ductwork:
        return ":/icons/ductwork.svg";

    default:
        return "";
    }
}

void GraphicElement::paintSVGIcon(QPainter *painter, const QRectF &rect)
{
    if (m_svgRenderer && m_svgRenderer->isValid())
    {
        m_svgRenderer->render(painter, rect);
    }
}

void GraphicElement::paintWithSVGFallback(QPainter *painter, const QRectF &rect)
{
    // 优先使用SVG渲染
    if (m_svgRenderer && m_svgRenderer->isValid())
    {
        paintSVGIcon(painter, rect);
        return;
    }

    // 回退到原有的绘制方法
    switch (m_type)
    {
    case Button:
        paintButton(painter, rect);
        break;
    case Label:
    case LineEdit:
        paintText(painter, rect);
        break;
    case Slider:
    case ProgressBar:
    case Trend:
    case Indicator:
        paintRectangle(painter, rect);
        break;
    case Gauge:
        paintGauge(painter, rect);
        break;
    case Chart:
        paintChart(painter, rect);
        break;
    case Tank:
        paintTank(painter, rect);
        break;
    case Pipe:
        paintPipe(painter, rect);
        break;
    case Valve:
        paintValve(painter, rect);
        break;
    case Motor:
    case Pump:
        paintPump(painter, rect);
        break;
    case Image:
        paintImage(painter, rect);
        break;
    case Rectangle:
        paintRectangle(painter, rect);
        break;
    case Circle:
        paintCircle(painter, rect);
        break;
    case Line:
        paintLine(painter, rect);
        break;
    case Polygon:
    case Group:
        paintRectangle(painter, rect);
        break;

    // 脱硫设备
    case FGDTower:
        paintFGDTower(painter, rect);
        break;
    case CirculationPump:
        paintCirculationPump(painter, rect);
        break;
    case StorageTank:
        paintStorageTank(painter, rect);
        break;
    case DewateringSystem:
        paintDewateringSystem(painter, rect);
        break;
    case BoosterFan:
        paintBoosterFan(painter, rect);
        break;
    case OxidationTank:
        paintOxidationTank(painter, rect);
        break;
    case RecirculationPump:
        paintRecirculationPump(painter, rect);
        break;
    case MistEliminator:
        paintMistEliminator(painter, rect);
        break;
    case Agitator:
        paintAgitator(painter, rect);
        break;

    // 脱硝设备
    case SCRReactor:
        paintSCRReactor(painter, rect);
        break;
    case AmmoniaTank:
        paintAmmoniaTank(painter, rect);
        break;
    case CatalystModule:
        paintCatalystModule(painter, rect);
        break;
    case InjectionGrid:
        paintInjectionGrid(painter, rect);
        break;
    case SootBlower:
        paintSootBlower(painter, rect);
        break;
    case UreaTank:
        paintUreaTank(painter, rect);
        break;
    case SCRHeater:
        paintSCRHeater(painter, rect);
        break;
    case DosingPump:
        paintDosingPump(painter, rect);
        break;
    case SCRDosingPump:
        paintDosingPump(painter, rect); // 使用相同的绘制方法，但SVG会不同
        break;
    case MixingTank:
        paintMixingTank(painter, rect);
        break;

    // 除尘设备
    case ESPField:
        paintESPField(painter, rect);
        break;
    case BagFilter:
        paintBagFilter(painter, rect);
        break;
    case AshHopper:
        paintAshHopper(painter, rect);
        break;
    case AshConveyor:
        paintAshConveyor(painter, rect);
        break;
    case DustCollector:
        paintDustCollector(painter, rect);
        break;
    case CycloneSeparator:
        paintCycloneSeparator(painter, rect);
        break;
    case WetScrubber:
        paintWetScrubber(painter, rect);
        break;
    case FilterBag:
        paintFilterBag(painter, rect);
        break;
    case PulseValve:
        paintPulseValve(painter, rect);
        break;
    case ScrewConveyor:
        paintScrewConveyor(painter, rect);
        break;

    // 监测仪表设备
    case Flowmeter:
        paintFlowmeter(painter, rect);
        break;
    case PressureGauge:
        paintPressureGauge(painter, rect);
        break;
    case TemperatureSensor:
        paintTemperatureSensor(painter, rect);
        break;
    case LevelGauge:
        paintLevelGauge(painter, rect);
        break;
    case SO2Analyzer:
        paintSO2Analyzer(painter, rect);
        break;
    case NOxAnalyzer:
        paintNOxAnalyzer(painter, rect);
        break;
    case DustMeter:
        paintDustMeter(painter, rect);
        break;
    case PHMeter:
        paintPHMeter(painter, rect);
        break;
    case COAnalyzer:
        paintCOAnalyzer(painter, rect);
        break;
    case O2Analyzer:
        paintO2Analyzer(painter, rect);
        break;
    case OpacityMeter:
        paintOpacityMeter(painter, rect);
        break;
    case LevelTransmitter:
        paintLevelTransmitter(painter, rect);
        break;
    case DPTransmitter:
        paintDPTransmitter(painter, rect);
        break;

    // 工艺设备绘制 - 对于新的ElementType，暂时使用通用绘制，以后可以添加专门的绘制方法
    case ChemicalReactor:
    case GasLiquidSeparator:
    case Crystallizer:
    case WaterTank:
    case SteamGenerator:
    case WasteWaterTank:
    case NeutralizationTank:
        paintTank(painter, rect);
        break;
    case ProcessFilter:
    case Transformer:
    case MotorControlCenter:
    case Switchgear:
    case UPSSystem:
    case HeatExchanger:
    case RotaryDryer:
        paintRectangle(painter, rect);
        break;
    case Centrifuge:
    case Clarifier:
        paintCircle(painter, rect);
        break;
    case AirCompressor:
    case EmergencyGenerator:
        paintPump(painter, rect); // 使用泵的绘制方法代替电机
        break;
    case ChemicalDosingPump:
    case SludgePump:
        paintPump(painter, rect);
        break;
    case CoolingTower:
        paintTank(painter, rect); // 冷却塔暂时用储罐绘制
        break;

    // 控制元件 - 回退绘制
    case ControlValve:
    case CheckValve:
    case SafetyValve:
    case GateValve:
    case BallValve:
    case ButterflyValve:
    case ReliefValve:
        paintValve(painter, rect);
        break;
    case Damper:
    case DamperConnection:
        paintRectangle(painter, rect);
        break;
    case VariableFrequencyDrive:
    case SoftStarter:
    case ContactorRelay:
    case MotorStarter:
    case CircuitBreaker:
    case DisconnectSwitch:
    case FuseBox:
        paintRectangle(painter, rect);
        break;

    // 数据显示元件 - 回退绘制
    case TrendChart:
    case BarChart:
        paintChart(painter, rect);
        break;
    case AlarmList:
        paintText(painter, rect);
        break;
    case StatusIndicator:
        paintCircle(painter, rect);
        break;

    // 连接元件 - 回退绘制
    case PipeConnection:
    case Ductwork:
        paintPipe(painter, rect);
        break;
    case ValveConnection:
        paintValve(painter, rect);
        break;

    default:
        paintRectangle(painter, rect);
        break;
    }
}
