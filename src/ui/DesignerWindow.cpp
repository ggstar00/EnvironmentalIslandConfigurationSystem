#include "DesignerWindow.h"
#include "../modules/designer/HMIDesigner.h"
#include <QDebug>

DesignerWindow::DesignerWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("工业组态监控系统 - 设计端 v1.0");
    setMinimumSize(1200, 800);
    resize(1400, 900);

    // 创建HMI设计器作为中央部件
    m_designer = new HMIDesigner(this);
    setCentralWidget(m_designer);

    // 设置主窗口引用，让HMIDesigner能够访问菜单栏、工具栏、停靠窗口
    m_designer->setMainWindow(this);

    qDebug() << "DesignerWindow: 简化版本创建完成，所有功能由HMIDesigner提供";
}

DesignerWindow::~DesignerWindow()
{
    qDebug() << "DesignerWindow destroyed";
}

void DesignerWindow::closeEvent(QCloseEvent *event)
{
    // 委托给HMIDesigner处理关闭事件
    if (m_designer)
    {
        // 检查HMIDesigner是否有未保存的更改
        m_designer->close();
        if (!m_designer->isVisible())
        {
            event->accept();
        }
        else
        {
            event->ignore();
        }
    }
    else
    {
        event->accept();
    }
}
