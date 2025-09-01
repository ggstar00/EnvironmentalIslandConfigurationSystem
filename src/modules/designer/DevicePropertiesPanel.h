#ifndef DEVICEPROPERTIESPANEL_H
#define DEVICEPROPERTIESPANEL_H

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QLabel>
#include <QLineEdit>
#include <QDoubleSpinBox>
#include <QSpinBox>
#include <QComboBox>
#include <QCheckBox>
#include <QPushButton>
#include <QGroupBox>
#include <QTabWidget>
#include <QTextEdit>
#include <QScrollArea>
#include "GraphicElement.h"

class DevicePropertiesPanel : public QWidget
{
    Q_OBJECT

public:
    explicit DevicePropertiesPanel(QWidget *parent = nullptr);

    void setCurrentElement(GraphicElement *element);
    void clearProperties();

public Q_SLOTS:
    void onPropertyChanged();
    void onApplyChanges();
    void onResetChanges();

private:
    void setupUI();
    void createBasicPropertiesTab();
    void createDeviceSpecificTab();
    void createProcessParametersTab();
    void createMaintenanceTab();

    void updateBasicProperties();
    void updateDeviceSpecificProperties();
    void updateFGDTowerProperties();
    void updateFGDProcessParameters();
    void updateSCRReactorProperties();
    void updateESPFieldProperties();
    void updateMonitoringInstrumentProperties();
    void updatePumpProperties();
    void updateTankProperties();
    void showStatusMessage(const QString &message);

    GraphicElement *m_currentElement;
    QTabWidget *m_tabWidget;

    // 基本属性
    QScrollArea *m_basicScrollArea;
    QWidget *m_basicWidget;
    QFormLayout *m_basicLayout;
    QLineEdit *m_nameEdit;
    QLineEdit *m_tagEdit;
    QTextEdit *m_descriptionEdit;
    QDoubleSpinBox *m_xPosSpinBox;
    QDoubleSpinBox *m_yPosSpinBox;
    QDoubleSpinBox *m_widthSpinBox;
    QDoubleSpinBox *m_heightSpinBox;

    // 设备专用属性
    QScrollArea *m_deviceScrollArea;
    QWidget *m_deviceWidget;
    QVBoxLayout *m_deviceLayout;

    // 工艺参数
    QScrollArea *m_processScrollArea;
    QWidget *m_processWidget;
    QFormLayout *m_processLayout;

    // 维护信息
    QScrollArea *m_maintenanceScrollArea;
    QWidget *m_maintenanceWidget;
    QFormLayout *m_maintenanceLayout;

    // 控制按钮
    QPushButton *m_applyButton;
    QPushButton *m_resetButton;

    bool m_updatingProperties;

signals:
    void elementPropertyChanged(GraphicElement *element);
};

#endif // DEVICEPROPERTIESPANEL_H
