#include "DesignerGraphicsView.h"
#include <QPainter>
#include <QGraphicsScene>
#include <QGraphicsItem>
#include <QWheelEvent>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QScrollBar>

DesignerGraphicsView::DesignerGraphicsView(QWidget *parent)
    : QGraphicsView(parent), m_showGrid(true), m_gridSize(20), m_snapToGrid(false), m_dragging(false), m_spacePressed(false), m_panMode(PanMode::SpaceLeftButton), m_rubberBandActive(false), m_showAlignmentGuides(true), m_isDraggingElement(false)
{
    setAcceptDrops(true);
    setDragMode(QGraphicsView::RubberBandDrag); // 启用框选模式
    setRenderHint(QPainter::Antialiasing);
    setViewportUpdateMode(QGraphicsView::FullViewportUpdate);
    setFocusPolicy(Qt::StrongFocus);                     // 确保可以接收键盘事件
    setRubberBandSelectionMode(Qt::IntersectsItemShape); // 框选模式：相交即选中
    setMouseTracking(true);                              // 启用鼠标追踪
}

DesignerGraphicsView::DesignerGraphicsView(QGraphicsScene *scene, QWidget *parent)
    : QGraphicsView(scene, parent), m_showGrid(true), m_gridSize(20), m_snapToGrid(false), m_dragging(false), m_spacePressed(false), m_panMode(PanMode::SpaceLeftButton), m_rubberBandActive(false), m_showAlignmentGuides(true), m_isDraggingElement(false)
{
    setAcceptDrops(true);
    setDragMode(QGraphicsView::RubberBandDrag); // 启用框选模式
    setRenderHint(QPainter::Antialiasing);
    setViewportUpdateMode(QGraphicsView::FullViewportUpdate);
    setFocusPolicy(Qt::StrongFocus);                     // 确保可以接收键盘事件
    setRubberBandSelectionMode(Qt::IntersectsItemShape); // 框选模式：相交即选中
    setMouseTracking(true);                              // 启用鼠标追踪
}

void DesignerGraphicsView::dragEnterEvent(QDragEnterEvent *event)
{
    if (event->mimeData()->hasFormat("application/x-elementtype"))
    {
        event->acceptProposedAction();
    }
    else
    {
        event->ignore();
    }
}

void DesignerGraphicsView::dragMoveEvent(QDragMoveEvent *event)
{
    if (event->mimeData()->hasFormat("application/x-elementtype"))
    {
        event->acceptProposedAction();
    }
    else
    {
        event->ignore();
    }
}

void DesignerGraphicsView::dropEvent(QDropEvent *event)
{
    if (event->mimeData()->hasFormat("application/x-elementtype"))
    {
        QByteArray itemData = event->mimeData()->data("application/x-elementtype");
        int elementType = itemData.toInt();

        // 将屏幕坐标转换为场景坐标
        QPointF scenePos = mapToScene(event->position().toPoint());

        // 如果启用了网格对齐，则对齐到网格
        if (m_snapToGrid)
        {
            scenePos = snapToGrid(scenePos);
        }

        emit elementDropped(elementType, scenePos);
        event->acceptProposedAction();
    }
    else
    {
        event->ignore();
    }
}

void DesignerGraphicsView::drawBackground(QPainter *painter, const QRectF &rect)
{
    QGraphicsView::drawBackground(painter, rect);

    if (!m_showGrid)
    {
        return;
    }

    // 绘制网格
    painter->save();
    painter->setPen(QPen(QColor(200, 200, 200), 1, Qt::DotLine));

    // 计算网格线的范围
    int left = static_cast<int>(rect.left() / m_gridSize) * m_gridSize;
    int right = static_cast<int>(rect.right() / m_gridSize + 1) * m_gridSize;
    int top = static_cast<int>(rect.top() / m_gridSize) * m_gridSize;
    int bottom = static_cast<int>(rect.bottom() / m_gridSize + 1) * m_gridSize;

    // 绘制垂直线
    for (int x = left; x <= right; x += m_gridSize)
    {
        painter->drawLine(x, rect.top(), x, rect.bottom());
    }

    // 绘制水平线
    for (int y = top; y <= bottom; y += m_gridSize)
    {
        painter->drawLine(rect.left(), y, rect.right(), y);
    }
    painter->restore();

    // 绘制对齐辅助线
    if (m_showAlignmentGuides && !m_alignmentGuides.isEmpty())
    {
        painter->save();
        painter->setPen(QPen(QColor(255, 0, 0), 1, Qt::DashLine)); // 红色虚线

        for (const QLineF &guide : m_alignmentGuides)
        {
            painter->drawLine(guide);
        }

        painter->restore();
    }
}

void DesignerGraphicsView::setShowGrid(bool show)
{
    m_showGrid = show;
    viewport()->update();
}

void DesignerGraphicsView::setGridSize(int size)
{
    m_gridSize = size;
    if (m_showGrid)
    {
        viewport()->update();
    }
}

void DesignerGraphicsView::setSnapToGrid(bool snap)
{
    m_snapToGrid = snap;
}

bool DesignerGraphicsView::isSnapToGrid() const
{
    return m_snapToGrid;
}

QPointF DesignerGraphicsView::snapToGrid(const QPointF &point) const
{
    if (!m_snapToGrid || m_gridSize <= 0)
    {
        return point;
    }

    // 计算最接近的网格点
    int gridX = qRound(point.x() / m_gridSize) * m_gridSize;
    int gridY = qRound(point.y() / m_gridSize) * m_gridSize;

    return QPointF(gridX, gridY);
}

void DesignerGraphicsView::wheelEvent(QWheelEvent *event)
{
    // 使用Ctrl+滚轮进行缩放，避免与普通滚动冲突
    if (event->modifiers() & Qt::ControlModifier)
    {
        // 缩放功能
        const double scaleFactor = 1.15;
        if (event->angleDelta().y() > 0)
        {
            // 放大
            scale(scaleFactor, scaleFactor);
        }
        else
        {
            // 缩小
            scale(1.0 / scaleFactor, 1.0 / scaleFactor);
        }
        event->accept();
    }
    else
    {
        // 普通滚动
        QGraphicsView::wheelEvent(event);
    }
}

void DesignerGraphicsView::mousePressEvent(QMouseEvent *event)
{
    bool shouldPan = false;

    switch (m_panMode)
    {
    case PanMode::MiddleButton:
        shouldPan = (event->button() == Qt::MiddleButton);
        break;
    case PanMode::SpaceLeftButton:
        shouldPan = (event->button() == Qt::MiddleButton) || (event->button() == Qt::LeftButton && m_spacePressed);
        break;
    case PanMode::LeftButton:
        shouldPan = (event->button() == Qt::LeftButton) || (event->button() == Qt::MiddleButton);
        break;
    }

    if (shouldPan)
    {
        m_dragging = true;
        m_lastPanPoint = event->pos();
        setCursor(Qt::ClosedHandCursor);
        event->accept();
    }
    else if (event->button() == Qt::LeftButton)
    {
        // 处理选择操作
        QGraphicsItem *item = itemAt(event->pos());

        if (event->modifiers() & Qt::ControlModifier)
        {
            // Ctrl+点击：切换选择状态
            if (item)
            {
                item->setSelected(!item->isSelected());
                emit selectionChanged();
            }
            event->accept();
        }
        else
        {
            // 普通点击：处理框选或单选
            if (!item)
            {
                // 点击空白区域
                QPointF scenePos = mapToScene(event->pos());
                qDebug() << "DesignerGraphicsView: Click at viewport pos:" << event->pos() << "Scene pos:" << scenePos;

                // 检查是否处于工具选择模式
                if (cursor().shape() == Qt::CrossCursor)
                {
                    // 工具选择模式：发射场景点击信号，不启动框选
                    qDebug() << "DesignerGraphicsView: Tool mode - emitting sceneClicked with pos:" << scenePos;
                    emit sceneClicked(scenePos);
                    // 仍然需要调用基类处理，但不设置框选模式
                    event->accept();
                    return; // 不调用基类的 mousePressEvent，避免其他处理
                }
                else
                {
                    // 正常模式：启动框选
                    setDragMode(QGraphicsView::RubberBandDrag);
                    m_rubberBandActive = true;
                    // 也发射信号，以防其他地方需要监听
                    emit sceneClicked(scenePos);
                }
            }
            else
            {
                // 点击元素，如果不是多选模式则清除其他选择
                if (!(event->modifiers() & Qt::ControlModifier))
                {
                    scene()->clearSelection();
                }
                // 记录拖拽开始位置，为可能的拖拽操作做准备
                QList<QGraphicsItem *> selectedItems = scene()->selectedItems();
                if (!selectedItems.isEmpty())
                {
                    m_draggedItemIds.clear();
                    m_dragStartPositions.clear();

                    QMap<quintptr, QPointF> startPosMap;
                    for (QGraphicsItem *selectedItem : selectedItems)
                    {
                        quintptr itemId = reinterpret_cast<quintptr>(selectedItem);
                        m_draggedItemIds.append(itemId);
                        m_dragStartPositions[itemId] = selectedItem->pos();
                        startPosMap[itemId] = selectedItem->pos();
                    }
                    emit elementsDragStarted(m_draggedItemIds, startPosMap);
                }
            }
            QGraphicsView::mousePressEvent(event);
        }
    }
    else
    {
        QGraphicsView::mousePressEvent(event);
    }
}

void DesignerGraphicsView::mouseMoveEvent(QMouseEvent *event)
{
    // 发射鼠标位置改变信号
    QPointF scenePos = mapToScene(event->pos());
    emit mousePositionChanged(scenePos);

    // 检查是否正在拖拽图形元素
    QGraphicsItem *itemUnderMouse = itemAt(event->pos());
    if (itemUnderMouse && scene()->selectedItems().contains(itemUnderMouse) && (event->buttons() & Qt::LeftButton))
    {
        m_isDraggingElement = true;
        generateAlignmentGuides(mapToScene(event->pos()));
    }
    else if (!m_isDraggingElement)
    {
        // 清除对齐辅助线
        m_alignmentGuides.clear();
        viewport()->update();
    }

    if (m_dragging)
    {
        bool shouldPan = false;

        switch (m_panMode)
        {
        case PanMode::MiddleButton:
            shouldPan = (event->buttons() & Qt::MiddleButton);
            break;
        case PanMode::SpaceLeftButton:
            shouldPan = (event->buttons() & Qt::MiddleButton) || (event->buttons() & Qt::LeftButton && m_spacePressed);
            break;
        case PanMode::LeftButton:
            shouldPan = (event->buttons() & Qt::LeftButton) || (event->buttons() & Qt::MiddleButton);
            break;
        }

        if (shouldPan)
        {
            QPoint delta = event->pos() - m_lastPanPoint;
            m_lastPanPoint = event->pos();

            // 平移视图
            horizontalScrollBar()->setValue(horizontalScrollBar()->value() - delta.x());
            verticalScrollBar()->setValue(verticalScrollBar()->value() - delta.y());

            event->accept();
            return;
        }
    }

    QGraphicsView::mouseMoveEvent(event);
}

void DesignerGraphicsView::mouseReleaseEvent(QMouseEvent *event)
{
    bool shouldEndPan = false;

    switch (m_panMode)
    {
    case PanMode::MiddleButton:
        shouldEndPan = (event->button() == Qt::MiddleButton);
        break;
    case PanMode::SpaceLeftButton:
        shouldEndPan = (event->button() == Qt::MiddleButton) || (event->button() == Qt::LeftButton && m_spacePressed);
        break;
    case PanMode::LeftButton:
        shouldEndPan = (event->button() == Qt::LeftButton) || (event->button() == Qt::MiddleButton);
        break;
    }
    if (shouldEndPan && m_dragging)
    {
        m_dragging = false;
        setCursor(m_spacePressed ? Qt::OpenHandCursor : Qt::ArrowCursor);
        event->accept();
    }
    else
    { // 结束元素拖拽时清除对齐辅助线
        if (m_isDraggingElement && event->button() == Qt::LeftButton)
        {
            m_isDraggingElement = false;
            m_alignmentGuides.clear();
            viewport()->update();
            // 检查是否完成了拖拽移动操作
            if (!m_draggedItemIds.isEmpty() && !m_dragStartPositions.isEmpty())
            {
                QMap<quintptr, QPointF> endPositions;
                bool hasMoved = false;

                for (quintptr itemId : m_draggedItemIds)
                {
                    QGraphicsItem *item = reinterpret_cast<QGraphicsItem *>(itemId);
                    if (item && scene() && scene()->items().contains(item))
                    {
                        QPointF endPos = item->pos();
                        endPositions[itemId] = endPos;

                        // 检查是否真的有移动
                        if (m_dragStartPositions.contains(itemId) &&
                            m_dragStartPositions[itemId] != endPos)
                        {
                            hasMoved = true;
                        }
                    }
                }

                // 如果确实有移动，发射拖拽完成信号
                if (hasMoved)
                {
                    emit elementsDragFinished(m_draggedItemIds, m_dragStartPositions, endPositions);
                }

                // 清理拖拽状态
                m_draggedItemIds.clear();
                m_dragStartPositions.clear();
            }
        }

        QGraphicsView::mouseReleaseEvent(event);
    }
}

void DesignerGraphicsView::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Space && !event->isAutoRepeat())
    {
        m_spacePressed = true;
        setCursor(Qt::OpenHandCursor);
        event->accept();
    }
    else if (event->key() == Qt::Key_Delete || event->key() == Qt::Key_Backspace)
    {
        // 发射删除键按下信号
        emit deleteKeyPressed();
        event->accept();
    }
    else if (event->key() == Qt::Key_A && event->modifiers() == Qt::ControlModifier)
    {
        // Ctrl+A 全选
        emit selectAllRequested();
        event->accept();
    }
    else if ((event->key() == Qt::Key_Left || event->key() == Qt::Key_Right ||
              event->key() == Qt::Key_Up || event->key() == Qt::Key_Down) &&
             scene() && !scene()->selectedItems().isEmpty())
    {
        // 方向键微调选中的元素
        qreal moveStep = (event->modifiers() & Qt::ShiftModifier) ? 10.0 : 1.0;
        QPointF offset;

        switch (event->key())
        {
        case Qt::Key_Left:
            offset = QPointF(-moveStep, 0);
            break;
        case Qt::Key_Right:
            offset = QPointF(moveStep, 0);
            break;
        case Qt::Key_Up:
            offset = QPointF(0, -moveStep);
            break;
        case Qt::Key_Down:
            offset = QPointF(0, moveStep);
            break;
        } // 发射键盘移动请求信号，让HMIDesigner处理
        QList<QGraphicsItem *> selectedItems = scene()->selectedItems();
        QList<quintptr> itemIds;
        for (QGraphicsItem *item : selectedItems)
        {
            itemIds.append(reinterpret_cast<quintptr>(item));
        }
        emit keyboardMoveRequested(itemIds, offset);

        event->accept();
    }
    else
    {
        QGraphicsView::keyPressEvent(event);
    }
}

void DesignerGraphicsView::keyReleaseEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Space && !event->isAutoRepeat())
    {
        m_spacePressed = false;
        if (!m_dragging)
        {
            setCursor(Qt::ArrowCursor);
        }
        event->accept();
    }
    else
    {
        QGraphicsView::keyReleaseEvent(event);
    }
}

void DesignerGraphicsView::zoomIn()
{
    scale(1.25, 1.25);
}

void DesignerGraphicsView::zoomOut()
{
    scale(0.8, 0.8);
}

void DesignerGraphicsView::zoomFit()
{
    if (scene())
    {
        fitInView(scene()->itemsBoundingRect(), Qt::KeepAspectRatio);
    }
}

void DesignerGraphicsView::zoomActual()
{
    resetTransform();
}

void DesignerGraphicsView::setPanMode(PanMode mode)
{
    m_panMode = mode;

    // 根据模式设置拖拽模式
    switch (mode)
    {
    case PanMode::MiddleButton:
    case PanMode::SpaceLeftButton:
        setDragMode(QGraphicsView::RubberBandDrag);
        break;
    case PanMode::LeftButton:
        setDragMode(QGraphicsView::NoDrag);
        break;
    }
}

DesignerGraphicsView::PanMode DesignerGraphicsView::getPanMode() const
{
    return m_panMode;
}

void DesignerGraphicsView::enableMultiSelection(bool enable)
{
    if (enable)
    {
        setDragMode(QGraphicsView::RubberBandDrag);
        setRubberBandSelectionMode(Qt::IntersectsItemShape);
    }
    else
    {
        setDragMode(QGraphicsView::NoDrag);
    }
}

// 对齐辅助线功能实现
void DesignerGraphicsView::setShowAlignmentGuides(bool show)
{
    m_showAlignmentGuides = show;
    viewport()->update();
}

bool DesignerGraphicsView::isShowAlignmentGuides() const
{
    return m_showAlignmentGuides;
}

// 生成对齐辅助线
void DesignerGraphicsView::generateAlignmentGuides(const QPointF &dragPosition)
{
    if (!m_showAlignmentGuides || !scene())
        return;

    m_alignmentGuides.clear();

    // 获取场景中的所有图形元素（除了正在拖拽的元素）
    QList<QGraphicsItem *> allItems = scene()->items();
    QList<QGraphicsItem *> selectedItems = scene()->selectedItems();

    // 定义对齐阈值（像素）
    const qreal ALIGN_THRESHOLD = 5.0;

    for (QGraphicsItem *item : allItems)
    {
        if (selectedItems.contains(item))
            continue; // 跳过正在拖拽的元素

        QRectF itemRect = item->boundingRect();
        QPointF itemPos = item->pos();

        // 计算元素的关键对齐点
        qreal itemLeft = itemPos.x();
        qreal itemRight = itemPos.x() + itemRect.width();
        qreal itemTop = itemPos.y();
        qreal itemBottom = itemPos.y() + itemRect.height();
        qreal itemHCenter = itemPos.x() + itemRect.width() / 2;
        qreal itemVCenter = itemPos.y() + itemRect.height() / 2;

        // 检查水平对齐
        if (qAbs(dragPosition.x() - itemLeft) < ALIGN_THRESHOLD)
        {
            // 左对齐
            QLineF guideLine(itemLeft, -1000, itemLeft, 1000);
            m_alignmentGuides.append(guideLine);
        }
        else if (qAbs(dragPosition.x() - itemRight) < ALIGN_THRESHOLD)
        {
            // 右对齐
            QLineF guideLine(itemRight, -1000, itemRight, 1000);
            m_alignmentGuides.append(guideLine);
        }
        else if (qAbs(dragPosition.x() - itemHCenter) < ALIGN_THRESHOLD)
        {
            // 水平居中对齐
            QLineF guideLine(itemHCenter, -1000, itemHCenter, 1000);
            m_alignmentGuides.append(guideLine);
        }

        // 检查垂直对齐
        if (qAbs(dragPosition.y() - itemTop) < ALIGN_THRESHOLD)
        {
            // 顶部对齐
            QLineF guideLine(-1000, itemTop, 1000, itemTop);
            m_alignmentGuides.append(guideLine);
        }
        else if (qAbs(dragPosition.y() - itemBottom) < ALIGN_THRESHOLD)
        {
            // 底部对齐
            QLineF guideLine(-1000, itemBottom, 1000, itemBottom);
            m_alignmentGuides.append(guideLine);
        }
        else if (qAbs(dragPosition.y() - itemVCenter) < ALIGN_THRESHOLD)
        {
            // 垂直居中对齐
            QLineF guideLine(-1000, itemVCenter, 1000, itemVCenter);
            m_alignmentGuides.append(guideLine);
        }
    }

    // 更新视图以显示辅助线
    viewport()->update();
}
