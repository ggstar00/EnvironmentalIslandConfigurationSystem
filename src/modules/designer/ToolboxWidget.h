#ifndef TOOLBOXWIDGET_H
#define TOOLBOXWIDGET_H

#include <QWidget>
#include <QTreeWidget>
#include <QTreeWidgetItem>
#include <QMouseEvent>
#include <QDrag>
#include <QMimeData>
#include <QPainter>
#include <QApplication>

class ToolboxWidget : public QTreeWidget
{
    Q_OBJECT

public:
    explicit ToolboxWidget(QWidget *parent = nullptr);

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;

private:
    QPoint m_startPos;
    QTreeWidgetItem* m_dragItem;

signals:
    void itemDragStarted(int elementType, const QPoint &position);
};

#endif // TOOLBOXWIDGET_H
