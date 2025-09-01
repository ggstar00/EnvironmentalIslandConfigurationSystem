#include "DevicePropertiesPanel.h"
#include <QHBoxLayout>
#include <QLabel>
#include <QDebug>
#include <QGroupBox>
#include <QGroupBox>
#include <QSlider>
#include <QProgressBar>

DevicePropertiesPanel::DevicePropertiesPanel(QWidget *parent)
    : QWidget(parent), m_currentElement(nullptr), m_updatingProperties(false)
{
    setupUI();

    // 连接信号槽
    connect(m_nameEdit, &QLineEdit::textChanged, this, &DevicePropertiesPanel::onPropertyChanged);
    connect(m_tagEdit, &QLineEdit::textChanged, this, &DevicePropertiesPanel::onPropertyChanged);
    connect(m_xPosSpinBox, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &DevicePropertiesPanel::onPropertyChanged);
    connect(m_yPosSpinBox, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &DevicePropertiesPanel::onPropertyChanged);
    connect(m_widthSpinBox, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &DevicePropertiesPanel::onPropertyChanged);
    connect(m_heightSpinBox, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &DevicePropertiesPanel::onPropertyChanged);
}

void DevicePropertiesPanel::setupUI()
{
    m_tabWidget = new QTabWidget(this);
    createBasicPropertiesTab();
    createDeviceSpecificTab();
    createProcessParametersTab();
    createMaintenanceTab();

    // 控制按钮
    QHBoxLayout *buttonLayout = new QHBoxLayout;
    m_applyButton = new QPushButton(tr("应用"), this);
    m_resetButton = new QPushButton(tr("重置"), this);

    connect(m_applyButton, &QPushButton::clicked, this, &DevicePropertiesPanel::onApplyChanges);
    connect(m_resetButton, &QPushButton::clicked, this, &DevicePropertiesPanel::onResetChanges);

    buttonLayout->addWidget(m_applyButton);
    buttonLayout->addWidget(m_resetButton);
    buttonLayout->addStretch();

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(m_tabWidget);
    mainLayout->addLayout(buttonLayout);
    setLayout(mainLayout);
}

void DevicePropertiesPanel::createBasicPropertiesTab()
{
    m_basicScrollArea = new QScrollArea;
    m_basicWidget = new QWidget;
    m_basicLayout = new QFormLayout(m_basicWidget);

    // 基本属性控件
    m_nameEdit = new QLineEdit;
    m_tagEdit = new QLineEdit;
    m_descriptionEdit = new QTextEdit;
    m_descriptionEdit->setMaximumHeight(60);

    // 位置和尺寸
    m_xPosSpinBox = new QDoubleSpinBox;
    m_yPosSpinBox = new QDoubleSpinBox;
    m_widthSpinBox = new QDoubleSpinBox;
    m_heightSpinBox = new QDoubleSpinBox;

    m_xPosSpinBox->setRange(-10000, 10000);
    m_yPosSpinBox->setRange(-10000, 10000);
    m_widthSpinBox->setRange(1, 10000);
    m_heightSpinBox->setRange(1, 10000);

    m_basicLayout->addRow(tr("名称:"), m_nameEdit);
    m_basicLayout->addRow(tr("标签:"), m_tagEdit);
    m_basicLayout->addRow(tr("描述:"), m_descriptionEdit);

    // 位置分组
    QGroupBox *posGroup = new QGroupBox(tr("位置"));
    QFormLayout *posLayout = new QFormLayout(posGroup);
    posLayout->addRow(tr("X位置:"), m_xPosSpinBox);
    posLayout->addRow(tr("Y位置:"), m_yPosSpinBox);

    // 尺寸分组
    QGroupBox *sizeGroup = new QGroupBox(tr("尺寸"));
    QFormLayout *sizeLayout = new QFormLayout(sizeGroup);
    sizeLayout->addRow(tr("宽度:"), m_widthSpinBox);
    sizeLayout->addRow(tr("高度:"), m_heightSpinBox);

    m_basicLayout->addRow(posGroup);
    m_basicLayout->addRow(sizeGroup);

    m_basicScrollArea->setWidget(m_basicWidget);
    m_basicScrollArea->setWidgetResizable(true);
    m_tabWidget->addTab(m_basicScrollArea, tr("基本属性"));
}

void DevicePropertiesPanel::createDeviceSpecificTab()
{
    m_deviceScrollArea = new QScrollArea;
    m_deviceWidget = new QWidget;
    m_deviceLayout = new QVBoxLayout(m_deviceWidget);

    m_deviceScrollArea->setWidget(m_deviceWidget);
    m_deviceScrollArea->setWidgetResizable(true);
    m_tabWidget->addTab(m_deviceScrollArea, tr("设备参数"));
}

void DevicePropertiesPanel::createProcessParametersTab()
{
    m_processScrollArea = new QScrollArea;
    m_processWidget = new QWidget;
    m_processLayout = new QFormLayout(m_processWidget);

    m_processScrollArea->setWidget(m_processWidget);
    m_processScrollArea->setWidgetResizable(true);
    m_tabWidget->addTab(m_processScrollArea, tr("工艺参数"));
}

void DevicePropertiesPanel::createMaintenanceTab()
{
    m_maintenanceScrollArea = new QScrollArea;
    m_maintenanceWidget = new QWidget;
    m_maintenanceLayout = new QFormLayout(m_maintenanceWidget);

    // 添加维护信息字段
    QLineEdit *lastMaintenanceEdit = new QLineEdit;
    QLineEdit *nextMaintenanceEdit = new QLineEdit;
    QSpinBox *maintenanceIntervalSpin = new QSpinBox;
    maintenanceIntervalSpin->setRange(1, 365);
    maintenanceIntervalSpin->setValue(30);
    QTextEdit *maintenanceNotesEdit = new QTextEdit;
    maintenanceNotesEdit->setMaximumHeight(80);

    m_maintenanceLayout->addRow(tr("上次维护:"), lastMaintenanceEdit);
    m_maintenanceLayout->addRow(tr("下次维护:"), nextMaintenanceEdit);
    m_maintenanceLayout->addRow(tr("维护间隔(天):"), maintenanceIntervalSpin);
    m_maintenanceLayout->addRow(tr("维护备注:"), maintenanceNotesEdit);

    m_maintenanceScrollArea->setWidget(m_maintenanceWidget);
    m_maintenanceScrollArea->setWidgetResizable(true);
    m_tabWidget->addTab(m_maintenanceScrollArea, tr("维护信息"));
}

void DevicePropertiesPanel::setCurrentElement(GraphicElement *element)
{
    m_currentElement = element;
    m_updatingProperties = true;

    if (!element)
    {
        clearProperties();
        m_updatingProperties = false;
        return;
    }

    qDebug() << "DevicePropertiesPanel: Setting element" << element->name()
             << "at position:" << element->pos()
             << "size:" << element->getSize();

    // 更新基本属性
    m_nameEdit->setText(element->name());
    m_xPosSpinBox->setValue(element->pos().x());
    m_yPosSpinBox->setValue(element->pos().y());
    m_widthSpinBox->setValue(element->getSize().width());
    m_heightSpinBox->setValue(element->getSize().height());

    qDebug() << "DevicePropertiesPanel: Updated UI - X:" << m_xPosSpinBox->value()
             << "Y:" << m_yPosSpinBox->value();

    // 根据设备类型更新专用参数
    updateDeviceSpecificProperties();

    m_updatingProperties = false;
}

void DevicePropertiesPanel::updateDeviceSpecificProperties()
{
    if (!m_currentElement)
        return;

    // 根据设备类型更新专用属性面板
    switch (m_currentElement->elementType())
    {
    case GraphicElement::FGDTower:
        updateFGDTowerProperties();
        break;
    case GraphicElement::SCRReactor:
        updateSCRReactorProperties();
        break;
    case GraphicElement::ESPField:
        updateESPFieldProperties();
        break;
    case GraphicElement::SO2Analyzer:
    case GraphicElement::NOxAnalyzer:
    case GraphicElement::DustMeter:
    case GraphicElement::TemperatureSensor:
    case GraphicElement::PHMeter:
    case GraphicElement::COAnalyzer:
    case GraphicElement::O2Analyzer:
    case GraphicElement::OpacityMeter:
    case GraphicElement::LevelTransmitter:
    case GraphicElement::DPTransmitter:
        updateMonitoringInstrumentProperties();
        break;
    case GraphicElement::CirculationPump:
    case GraphicElement::RecirculationPump:
    case GraphicElement::DosingPump:
        updatePumpProperties();
        break;
    case GraphicElement::StorageTank:
    case GraphicElement::AmmoniaTank:
    case GraphicElement::UreaTank:
    case GraphicElement::OxidationTank:
    case GraphicElement::MixingTank:
        updateTankProperties();
        break;
    default:
        // 清空设备专用面板
        QLayoutItem *child;
        while ((child = m_deviceLayout->takeAt(0)) != nullptr)
        {
            delete child->widget();
            delete child;
        }
        break;
    }
}

void DevicePropertiesPanel::clearProperties()
{
    // 防止在清除属性时触发位置更新
    m_updatingProperties = true;
    m_currentElement = nullptr;

    m_nameEdit->clear();
    m_tagEdit->clear();
    m_descriptionEdit->clear();
    m_xPosSpinBox->setValue(0);
    m_yPosSpinBox->setValue(0);
    m_widthSpinBox->setValue(0);
    m_heightSpinBox->setValue(0);

    m_updatingProperties = false;
}

void DevicePropertiesPanel::updateFGDTowerProperties()
{
    // 清空设备专用面板
    QLayoutItem *child;
    while ((child = m_deviceLayout->takeAt(0)) != nullptr)
    {
        delete child->widget();
        delete child;
    }

    // 创建FGD吸收塔专用参数
    QGroupBox *fgdGroup = new QGroupBox(tr("FGD吸收塔参数"));
    QFormLayout *fgdLayout = new QFormLayout(fgdGroup);

    QDoubleSpinBox *heightSpinBox = new QDoubleSpinBox();
    heightSpinBox->setRange(10, 200);
    heightSpinBox->setSuffix(" m");
    heightSpinBox->setValue(45);
    fgdLayout->addRow(tr("塔高"), heightSpinBox);

    QDoubleSpinBox *diameterSpinBox = new QDoubleSpinBox();
    diameterSpinBox->setRange(5, 50);
    diameterSpinBox->setSuffix(" m");
    diameterSpinBox->setValue(12);
    fgdLayout->addRow(tr("塔径"), diameterSpinBox);

    QComboBox *towerTypeCombo = new QComboBox();
    towerTypeCombo->addItems({tr("湿法脱硫塔"), tr("干法脱硫塔"), tr("半干法脱硫塔")});
    fgdLayout->addRow(tr("塔型"), towerTypeCombo);

    QDoubleSpinBox *efficiencySpinBox = new QDoubleSpinBox();
    efficiencySpinBox->setRange(85, 99.9);
    efficiencySpinBox->setSuffix(" %");
    efficiencySpinBox->setValue(95);
    fgdLayout->addRow(tr("脱硫效率"), efficiencySpinBox);

    m_deviceLayout->addWidget(fgdGroup);

    // 工艺参数
    updateFGDProcessParameters();
}

void DevicePropertiesPanel::updateFGDProcessParameters()
{
    QDoubleSpinBox *flowRateSpin = new QDoubleSpinBox;
    flowRateSpin->setRange(1000, 50000);
    flowRateSpin->setValue(15000);
    flowRateSpin->setSuffix(" Nm³/h");

    QDoubleSpinBox *tempSpin = new QDoubleSpinBox;
    tempSpin->setRange(20, 200);
    tempSpin->setValue(60);
    tempSpin->setSuffix(" °C");

    QDoubleSpinBox *pressureSpin = new QDoubleSpinBox;
    pressureSpin->setRange(-5000, 5000);
    pressureSpin->setValue(-1200);
    pressureSpin->setSuffix(" Pa");

    QDoubleSpinBox *so2InSpin = new QDoubleSpinBox;
    so2InSpin->setRange(0, 10000);
    so2InSpin->setValue(2000);
    so2InSpin->setSuffix(" mg/Nm³");

    QDoubleSpinBox *so2OutSpin = new QDoubleSpinBox;
    so2OutSpin->setRange(0, 1000);
    so2OutSpin->setValue(100);
    so2OutSpin->setSuffix(" mg/Nm³");

    m_processLayout->addRow(tr("烟气流量:"), flowRateSpin);
    m_processLayout->addRow(tr("烟气温度:"), tempSpin);
    m_processLayout->addRow(tr("系统压力:"), pressureSpin);
    m_processLayout->addRow(tr("入口SO₂:"), so2InSpin);
    m_processLayout->addRow(tr("出口SO₂:"), so2OutSpin);
}

void DevicePropertiesPanel::updateSCRReactorProperties()
{
    // 清空设备专用面板
    QLayoutItem *child;
    while ((child = m_deviceLayout->takeAt(0)) != nullptr)
    {
        delete child->widget();
        delete child;
    }

    // 创建SCR反应器专用参数
    QGroupBox *scrGroup = new QGroupBox(tr("SCR反应器参数"));
    QFormLayout *scrLayout = new QFormLayout(scrGroup);

    QSpinBox *layerCountSpinBox = new QSpinBox();
    layerCountSpinBox->setRange(1, 4);
    layerCountSpinBox->setValue(2);
    scrLayout->addRow(tr("催化剂层数"), layerCountSpinBox);

    QDoubleSpinBox *tempSpinBox = new QDoubleSpinBox();
    tempSpinBox->setRange(250, 450);
    tempSpinBox->setSuffix(" °C");
    tempSpinBox->setValue(350);
    scrLayout->addRow(tr("反应温度"), tempSpinBox);

    QDoubleSpinBox *noxEfficiencySpinBox = new QDoubleSpinBox();
    noxEfficiencySpinBox->setRange(70, 95);
    noxEfficiencySpinBox->setSuffix(" %");
    noxEfficiencySpinBox->setValue(85);
    scrLayout->addRow(tr("脱硝效率"), noxEfficiencySpinBox);

    m_deviceLayout->addWidget(scrGroup);
}

void DevicePropertiesPanel::updateESPFieldProperties()
{
    // 清空设备专用面板
    QLayoutItem *child;
    while ((child = m_deviceLayout->takeAt(0)) != nullptr)
    {
        delete child->widget();
        delete child;
    }

    // 创建ESP电场专用参数
    QGroupBox *espGroup = new QGroupBox(tr("电除尘器参数"));
    QFormLayout *espLayout = new QFormLayout(espGroup);

    QSpinBox *fieldCountSpinBox = new QSpinBox();
    fieldCountSpinBox->setRange(1, 6);
    fieldCountSpinBox->setValue(3);
    espLayout->addRow(tr("电场数"), fieldCountSpinBox);

    QDoubleSpinBox *voltageSpinBox = new QDoubleSpinBox();
    voltageSpinBox->setRange(20, 80);
    voltageSpinBox->setSuffix(" kV");
    voltageSpinBox->setValue(50);
    espLayout->addRow(tr("工作电压"), voltageSpinBox);

    QDoubleSpinBox *dustEfficiencySpinBox = new QDoubleSpinBox();
    dustEfficiencySpinBox->setRange(95, 99.9);
    dustEfficiencySpinBox->setSuffix(" %");
    dustEfficiencySpinBox->setValue(99.5);
    espLayout->addRow(tr("除尘效率"), dustEfficiencySpinBox);

    m_deviceLayout->addWidget(espGroup);
}

void DevicePropertiesPanel::updateMonitoringInstrumentProperties()
{
    // 清空设备专用面板
    QLayoutItem *child;
    while ((child = m_deviceLayout->takeAt(0)) != nullptr)
    {
        delete child->widget();
        delete child;
    }

    // 创建监测仪表专用参数
    QGroupBox *monitorGroup = new QGroupBox(tr("监测仪表参数"));
    QFormLayout *monitorLayout = new QFormLayout(monitorGroup);

    QLineEdit *measureRangeEdit = new QLineEdit();
    measureRangeEdit->setText("0-500 mg/m³");
    monitorLayout->addRow(tr("测量范围"), measureRangeEdit);

    QDoubleSpinBox *accuracySpinBox = new QDoubleSpinBox();
    accuracySpinBox->setRange(0.1, 5.0);
    accuracySpinBox->setSuffix(" %");
    accuracySpinBox->setValue(2.0);
    monitorLayout->addRow(tr("测量精度"), accuracySpinBox);

    QComboBox *signalTypeCombo = new QComboBox();
    signalTypeCombo->addItems({tr("4-20mA"), tr("0-10V"), tr("数字信号")});
    monitorLayout->addRow(tr("信号类型"), signalTypeCombo);

    m_deviceLayout->addWidget(monitorGroup);
}

void DevicePropertiesPanel::updatePumpProperties()
{
    // 泵类设备通用参数
    QLayoutItem *child;
    while ((child = m_deviceLayout->takeAt(0)) != nullptr)
    {
        delete child->widget();
        delete child;
    }

    QGroupBox *pumpGroup = new QGroupBox(tr("泵参数"));
    QFormLayout *pumpLayout = new QFormLayout(pumpGroup);

    QDoubleSpinBox *flowRateSpinBox = new QDoubleSpinBox();
    flowRateSpinBox->setRange(10, 10000);
    flowRateSpinBox->setSuffix(" m³/h");
    flowRateSpinBox->setValue(500);
    pumpLayout->addRow(tr("流量"), flowRateSpinBox);

    QDoubleSpinBox *headSpinBox = new QDoubleSpinBox();
    headSpinBox->setRange(5, 200);
    headSpinBox->setSuffix(" m");
    headSpinBox->setValue(25);
    pumpLayout->addRow(tr("扬程"), headSpinBox);

    QDoubleSpinBox *powerSpinBox = new QDoubleSpinBox();
    powerSpinBox->setRange(1, 1000);
    powerSpinBox->setSuffix(" kW");
    powerSpinBox->setValue(45);
    pumpLayout->addRow(tr("功率"), powerSpinBox);

    m_deviceLayout->addWidget(pumpGroup);
}

void DevicePropertiesPanel::updateTankProperties()
{
    // 储罐类设备通用参数
    QLayoutItem *child;
    while ((child = m_deviceLayout->takeAt(0)) != nullptr)
    {
        delete child->widget();
        delete child;
    }

    QGroupBox *tankGroup = new QGroupBox(tr("储罐参数"));
    QFormLayout *tankLayout = new QFormLayout(tankGroup);

    QDoubleSpinBox *volumeSpinBox = new QDoubleSpinBox();
    volumeSpinBox->setRange(1, 10000);
    volumeSpinBox->setSuffix(" m³");
    volumeSpinBox->setValue(100);
    tankLayout->addRow(tr("容积"), volumeSpinBox);

    QComboBox *materialCombo = new QComboBox();
    materialCombo->addItems({tr("碳钢"), tr("不锈钢"), tr("玻璃钢"), tr("混凝土")});
    tankLayout->addRow(tr("材质"), materialCombo);

    QLineEdit *mediumEdit = new QLineEdit();
    mediumEdit->setText("石灰石浆液");
    tankLayout->addRow(tr("介质"), mediumEdit);

    m_deviceLayout->addWidget(tankGroup);
}

void DevicePropertiesPanel::onPropertyChanged()
{
    if (m_updatingProperties || !m_currentElement)
    {
        qDebug() << "DevicePropertiesPanel: Property change ignored - updating:" << m_updatingProperties
                 << "element exists:" << (m_currentElement != nullptr);
        return;
    }

    qDebug() << "DevicePropertiesPanel: Property changed - X:" << m_xPosSpinBox->value()
             << "Y:" << m_yPosSpinBox->value()
             << "Current element pos:" << m_currentElement->pos();

    // 更新当前元素的属性
    m_currentElement->setName(m_nameEdit->text());
    m_currentElement->setPos(m_xPosSpinBox->value(), m_yPosSpinBox->value());
    m_currentElement->setSize(QSizeF(m_widthSpinBox->value(), m_heightSpinBox->value()));

    qDebug() << "DevicePropertiesPanel: Element position updated to:" << m_currentElement->pos();

    emit elementPropertyChanged(m_currentElement);
}

void DevicePropertiesPanel::onApplyChanges()
{
    onPropertyChanged();
}

void DevicePropertiesPanel::onResetChanges()
{
    if (m_currentElement)
    {
        setCurrentElement(m_currentElement);
    }
}

void DevicePropertiesPanel::updateBasicProperties()
{
    // 基本属性更新逻辑已在setCurrentElement中实现
}
