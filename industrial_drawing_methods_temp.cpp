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
    
    // 内部结构线
    for (int i = 1; i <= 3; i++) {
        qreal y = tower.top() + tower.height() * i / 4;
        painter->drawLine(tower.left() + 10, y, tower.right() - 10, y);
    }
    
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
    
    // 标签
    if (!m_name.isEmpty()) {
        painter->setPen(Qt::black);
        painter->drawText(housing.adjusted(5, 5, -5, -5), Qt::AlignCenter, m_name);
    }
    
    painter->restore();
}
