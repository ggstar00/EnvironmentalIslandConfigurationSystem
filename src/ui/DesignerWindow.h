#ifndef DESIGNERWINDOW_H
#define DESIGNERWINDOW_H

#include <QMainWindow>
#include <QCloseEvent>

class HMIDesigner;

/**
 * @brief 主设计器窗口 - 简化为应用程序容器
 *
 * DesignerWindow现在仅作为应用程序的主窗口容器，
 * 所有实际的设计器功能都由HMIDesigner提供。
 * 这避免了功能重复和界面冲突。
 */
class DesignerWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit DesignerWindow(QWidget *parent = nullptr);
    virtual ~DesignerWindow();

protected:
    void closeEvent(QCloseEvent *event) override;

private:
    // 唯一的核心组件 - HMI设计器
    HMIDesigner *m_designer;
};

#endif // DESIGNERWINDOW_H
