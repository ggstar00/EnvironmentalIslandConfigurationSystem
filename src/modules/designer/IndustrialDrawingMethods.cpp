#include "GraphicElement.h"
#include <QPainter>
#include <QStyleOptionGraphicsItem>
#include <qmath.h>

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
    for (int i = 1; i <= 3; i++) {
        qreal y = tower.top() + tower.height() * i / 4;
        painter->drawLine(tower.left() + 10, y, tower.right() - 10, y);
    }
    
    // 进气管道
    QRectF inlet = QRectF(tower.left() - 20, tower.center().y() - 8, 20, 16);
    painter->setBrush(QBrush(QColor(100, 100, 100)));
    painter->drawRect(inlet);
    
    // 出气管道
    QRectF outlet = QRectF(tower.right(), tower.top() + 20, 20, 16);
    painter->drawRect(outlet);
    
    // 排浆管道
    QRectF drain = QRectF(tower.center().x() - 8, tower.bottom(), 16, 20);
    painter->drawRect(drain);
    
    // 标签
    if (!m_name.isEmpty()) {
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
    
    // 方向箭头
    QPen arrowPen(Qt::blue, 2);
    painter->setPen(arrowPen);
    QPointF center = body.center();
    qreal radius = body.width() * 0.4;
    painter->drawArc(body.adjusted(10, 10, -10, -10), 30 * 16, 300 * 16);
    
    // 标签
    if (!m_name.isEmpty()) {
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
    for (int i = 1; i <= 2; i++) {
        qreal y = reactor.top() + reactor.height() * i / 3;
        QRectF layer = QRectF(reactor.left() + 10, y - 5, reactor.width() - 20, 10);
        painter->setBrush(QBrush(QColor(150, 120, 80)));
        painter->drawRect(layer);
    }
    
    // 氨气喷射格栅
    QRectF grid = QRectF(reactor.left() - 5, reactor.top() - 25, 
                        reactor.width() + 10, 20);
    painter->setBrush(QBrush(QColor(100, 100, 100)));
    painter->drawRect(grid);
    
    // 喷射孔
    for (int i = 0; i < 5; i++) {
        qreal x = grid.left() + grid.width() * (i + 1) / 6;
        painter->setBrush(QBrush(Qt::black));
        painter->drawEllipse(x - 2, grid.center().y() - 2, 4, 4);
    }
    
    // 进气管道
    QRectF inlet = QRectF(reactor.center().x() - 10, rect.top(), 20, 
                         reactor.top() - rect.top());
    painter->setBrush(QBrush(QColor(120, 120, 120)));
    painter->drawRect(inlet);
    
    // 出气管道
    QRectF outlet = QRectF(reactor.center().x() - 10, reactor.bottom(),
                          20, rect.bottom() - reactor.bottom());
    painter->drawRect(outlet);
    
    // 标签
    if (!m_name.isEmpty()) {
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
    for (int i = 1; i <= 3; i++) {
        qreal x = housing.left() + housing.width() * i / 4;
        painter->setPen(QPen(Qt::blue, 3));
        painter->drawLine(x, housing.top() + 10, x, housing.bottom() - 10);
    }
    
    // 集尘板
    for (int i = 1; i <= 2; i++) {
        qreal x = housing.left() + housing.width() * (i * 2 - 1) / 4;
        painter->setPen(QPen(Qt::red, 2));
        painter->drawLine(x, housing.top() + 15, x, housing.bottom() - 15);
    }
    
    // 进气口
    QRectF inlet = QRectF(rect.left(), housing.center().y() - 12, 
                         housing.left() - rect.left(), 24);
    painter->setBrush(QBrush(QColor(120, 120, 120)));
    painter->drawRect(inlet);
    
    // 出气口
    QRectF outlet = QRectF(housing.right(), housing.center().y() - 12,
                          rect.right() - housing.right(), 24);
    painter->drawRect(outlet);
    
    // 灰斗
    QPolygonF hopper;
    hopper << QPointF(housing.left() + 10, housing.bottom())
           << QPointF(housing.right() - 10, housing.bottom())
           << QPointF(housing.center().x() + 10, rect.bottom())
           << QPointF(housing.center().x() - 10, rect.bottom());
    painter->setBrush(QBrush(QColor(100, 100, 100)));
    painter->drawPolygon(hopper);
    
    // 标签
    if (!m_name.isEmpty()) {
        painter->setPen(Qt::black);
        painter->drawText(housing.adjusted(5, 5, -5, -5), Qt::AlignCenter, m_name);
    }
    
    painter->restore();
}
