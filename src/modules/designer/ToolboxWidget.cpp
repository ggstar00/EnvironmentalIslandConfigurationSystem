#include "ToolboxWidget.h"
#include <QPixmap>
#include <QBitmap>

ToolboxWidget::ToolboxWidget(QWidget *parent)
    : QTreeWidget(parent), m_dragItem(nullptr)
{
    setHeaderHidden(true);
    setDragEnabled(true);
    setDragDropMode(QAbstractItemView::DragOnly);
    setDefaultDropAction(Qt::CopyAction);

    // 优化布局和视觉效果
    setIndentation(15);             // 缩进
    setRootIsDecorated(true);       // 显示展开/折叠图标
    setAlternatingRowColors(false); // 禁用交替行颜色
    setSelectionMode(QAbstractItemView::SingleSelection);

    // 设置图标大小
    setIconSize(QSize(24, 24));

    // 设置黑色主题样式表
    setStyleSheet(
        "QTreeWidget {"
        "    background-color: #2b2b2b;"
        "    border: 1px solid #555555;"
        "    font-size: 12px;"
        "    font-family: 'Microsoft YaHei', sans-serif;"
        "    color: #ffffff;"
        "}"
        "QTreeWidget::item {"
        "    height: 36px;"
        "    padding: 4px 8px;"
        "    border: none;"
        "    background-color: #2b2b2b;"
        "    color: #ffffff;"
        "}"
        "QTreeWidget::item:hover {"
        "    background-color: #404040;"
        "    border-left: 3px solid #0078d4;"
        "    color: #ffffff;"
        "}"
        "QTreeWidget::item:selected {"
        "    background-color: #0078d4;"
        "    border-left: 3px solid #ffffff;"
        "    color: #ffffff;"
        "    font-weight: bold;"
        "}"
        "QTreeWidget::branch:has-children:!has-siblings:closed,"
        "QTreeWidget::branch:closed:has-children:has-siblings {"
        "    border-image: none;"
        "    image: url(:/icons/arrow_right.svg);"
        "    width: 12px;"
        "    height: 12px;"
        "}"
        "QTreeWidget::branch:open:has-children:!has-siblings,"
        "QTreeWidget::branch:open:has-children:has-siblings {"
        "    border-image: none;"
        "    image: url(:/icons/arrow_down.svg);"
        "    width: 12px;"
        "    height: 12px;"
        "}"
        "QTreeWidget::item[level=\"0\"] {"
        "    background-color: #1e1e1e;"
        "    font-weight: bold;"
        "    font-size: 13px;"
        "    color: #ffffff;"
        "    border-bottom: 1px solid #0078d4;"
        "    padding: 8px;"
        "}"
        "QTreeWidget::item[level=\"0\"]:hover {"
        "    background-color: #333333;"
        "}");
}

void ToolboxWidget::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton)
    {
        m_startPos = event->pos();
        m_dragItem = itemAt(event->pos());
    }
    QTreeWidget::mousePressEvent(event);
}

void ToolboxWidget::mouseMoveEvent(QMouseEvent *event)
{
    if (!(event->buttons() & Qt::LeftButton))
    {
        return;
    }

    if ((event->pos() - m_startPos).manhattanLength() < QApplication::startDragDistance())
    {
        return;
    }

    if (!m_dragItem || !m_dragItem->parent())
    {
        return; // 只允许拖拽子项，不允许拖拽分组
    }

    // 开始拖拽操作
    QDrag *drag = new QDrag(this);
    QMimeData *mimeData = new QMimeData;

    // 设置拖拽数据
    int elementType = m_dragItem->data(0, Qt::UserRole).toInt();
    mimeData->setText(QString::number(elementType));
    mimeData->setData("application/x-elementtype", QByteArray::number(elementType));

    drag->setMimeData(mimeData);

    // 创建拖拽图标 - 使用实际设备图标
    QIcon itemIcon = m_dragItem->icon(0);
    QPixmap pixmap(48, 48); // 增大拖拽图标
    pixmap.fill(Qt::transparent);

    if (!itemIcon.isNull())
    {
        // 使用实际图标
        QPainter painter(&pixmap);
        painter.setRenderHint(QPainter::Antialiasing);

        // 绘制背景圆圈
        painter.setBrush(QBrush(QColor(255, 255, 255, 200)));
        painter.setPen(QPen(QColor(100, 100, 100), 2));
        painter.drawEllipse(4, 4, 40, 40);

        // 绘制图标
        QPixmap iconPixmap = itemIcon.pixmap(32, 32);
        painter.drawPixmap(8, 8, 32, 32, iconPixmap);

        // 添加拖拽提示
        painter.setBrush(QBrush(QColor(0, 150, 255, 180)));
        painter.setPen(Qt::NoPen);
        painter.drawEllipse(36, 4, 8, 8);
    }
    else
    {
        // 回退到简单图标
        QPainter painter(&pixmap);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.fillRect(8, 8, 32, 32, QColor(100, 100, 100, 150));
        painter.setPen(Qt::white);
        painter.drawText(12, 28, m_dragItem->text(0).left(4));
    }

    drag->setPixmap(pixmap);
    drag->setHotSpot(QPoint(24, 24)); // 调整热点位置

    // 执行拖拽
    Qt::DropAction dropAction = drag->exec(Qt::CopyAction);
    Q_UNUSED(dropAction)
}
