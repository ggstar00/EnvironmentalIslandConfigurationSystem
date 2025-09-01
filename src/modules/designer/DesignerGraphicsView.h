#ifndef DESIGNERGRAPHICSVIEW_H
#define DESIGNERGRAPHICSVIEW_H

#include <QGraphicsView>
#include <QDragEnterEvent>
#include <QDragMoveEvent>
#include <QDropEvent>
#include <QMimeData>

class DesignerGraphicsView : public QGraphicsView
{
    Q_OBJECT

public:
    enum class PanMode
    {
        MiddleButton,    // 仅中键拖拽
        SpaceLeftButton, // 空格+左键拖拽
        LeftButton       // 直接左键拖拽
    };

public:
    explicit DesignerGraphicsView(QWidget *parent = nullptr);
    explicit DesignerGraphicsView(QGraphicsScene *scene, QWidget *parent = nullptr);

protected:
    void dragEnterEvent(QDragEnterEvent *event) override;
    void dragMoveEvent(QDragMoveEvent *event) override;
    void dropEvent(QDropEvent *event) override;
    void drawBackground(QPainter *painter, const QRectF &rect) override;
    void wheelEvent(QWheelEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;

private:
    bool m_showGrid;
    int m_gridSize;
    bool m_snapToGrid;
    bool m_dragging;
    QPoint m_lastPanPoint;
    bool m_spacePressed;
    PanMode m_panMode;
    bool m_rubberBandActive; // 框选状态标志    // 对齐辅助线相关
    bool m_showAlignmentGuides;
    QList<QLineF> m_alignmentGuides;
    QPointF m_dragStartPos;
    bool m_isDraggingElement; // 拖拽移动跟踪
    QList<quintptr> m_draggedItemIds;
    QMap<quintptr, QPointF> m_dragStartPositions;

signals:
    void elementDropped(int elementType, const QPointF &position);
    void sceneClicked(const QPointF &position);  // 场景点击信号
    void deleteKeyPressed();                                                                                                                               // Delete键按下信号
    void selectionChanged();                                                                                                                               // 选择改变信号
    void selectAllRequested();                                                                                                                             // 全选请求信号
    void mousePositionChanged(const QPointF &position);                                                                                                    // 鼠标位置改变信号
    void elementsDragStarted(const QList<quintptr> &itemIds, const QMap<quintptr, QPointF> &startPositions);                                               // 拖拽开始信号
    void elementsDragFinished(const QList<quintptr> &itemIds, const QMap<quintptr, QPointF> &startPositions, const QMap<quintptr, QPointF> &endPositions); // 拖拽结束信号
    void keyboardMoveRequested(const QList<quintptr> &itemIds, const QPointF &offset);                                                                     // 键盘移动请求信号

public:
    void setShowGrid(bool show);
    void setGridSize(int size);
    void setSnapToGrid(bool snap);
    bool isSnapToGrid() const;
    QPointF snapToGrid(const QPointF &point) const;
    void zoomIn();
    void zoomOut();
    void zoomFit();
    void zoomActual();
    void setPanMode(PanMode mode);
    PanMode getPanMode() const;
    void enableMultiSelection(bool enable); // 启用/禁用多选模式

    // 对齐辅助线功能
    void setShowAlignmentGuides(bool show);
    bool isShowAlignmentGuides() const;

private:
    void generateAlignmentGuides(const QPointF &dragPosition);
};

#endif // DESIGNERGRAPHICSVIEW_H
