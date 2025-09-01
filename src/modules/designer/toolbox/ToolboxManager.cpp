#include "ToolboxManager.h"
#include "DesulfurizationToolbox.h"
#include "DenitrificationToolbox.h"
#include "DustRemovalToolbox.h"
#include "MonitoringInstrumentsToolbox.h"
#include "../GraphicElement.h"

ToolboxManager::ToolboxManager()
{
}

ToolboxManager::~ToolboxManager()
{
}

void ToolboxManager::initializeToolboxes()
{
    // 清空现有分类
    m_categories.clear();

    // 添加基本图形
    addBasicShapesCategory();

    // 添加环保岛专业设备
    m_categories.push_back(std::make_unique<DesulfurizationToolbox>());
    m_categories.push_back(std::make_unique<DenitrificationToolbox>());
    m_categories.push_back(std::make_unique<DustRemovalToolbox>());

    // 添加公用系统
    addUtilitySystemsCategory();

    // 添加控制元件
    addControlElementsCategory();

    // 添加监测仪表
    m_categories.push_back(std::make_unique<MonitoringInstrumentsToolbox>());

    // 添加数据显示
    addDataDisplayCategory();

    // 添加连接元件
    addConnectionsCategory();

    // 添加工艺设备
    addProcessEquipmentCategory();

    // 添加电气设备
    addElectricalEquipmentCategory();
}

void ToolboxManager::populateTreeWidget(QTreeWidget *treeWidget)
{
    if (!treeWidget)
        return;

    treeWidget->clear();

    for (size_t i = 0; i < m_categories.size(); ++i)
    {
        m_categories[i]->createTreeWidgetItem(treeWidget);
    }
}

void ToolboxManager::addBasicShapesCategory()
{
    // 由于ToolboxCategory是纯虚类，我们需要创建一个简单的实现
    class BasicShapesToolbox : public ToolboxCategory
    {
    public:
        BasicShapesToolbox() : ToolboxCategory("基本图形") {}
        void initializeTools() override
        {
            addTool("Rectangle", "矩形", GraphicElement::Rectangle, ":/icons/rectangle.svg");
            addTool("Circle", "圆形", GraphicElement::Circle, ":/icons/circle.svg");
            addTool("Line", "直线", GraphicElement::Line, ":/icons/line.svg");
            addTool("Polygon", "多边形", GraphicElement::Polygon, ":/icons/polygon.svg");
        }
    };

    auto toolbox = std::make_unique<BasicShapesToolbox>();
    toolbox->initializeTools();
    m_categories.push_back(std::move(toolbox));
}

void ToolboxManager::addControlElementsCategory()
{
    class ControlElementsToolbox : public ToolboxCategory
    {
    public:
        ControlElementsToolbox() : ToolboxCategory("控制元件") {}
        void initializeTools() override
        {
            // 基本控制界面元件
            addTool("Button", "按钮", GraphicElement::Button, ":/icons/button.svg");
            addTool("Label", "标签", GraphicElement::Label, ":/icons/label.svg");
            addTool("InputField", "输入框", GraphicElement::LineEdit, ":/icons/input_field.svg");
            addTool("Slider", "滑块", GraphicElement::Slider, ":/icons/slider.svg");
            addTool("ProgressBar", "进度条", GraphicElement::ProgressBar, ":/icons/progress_bar.svg");

            // 工业控制阀门
            addTool("ControlValve", "调节阀", GraphicElement::ControlValve, ":/icons/control_valve.svg");
            addTool("CheckValve", "止回阀", GraphicElement::CheckValve, ":/icons/check_valve.svg");
            addTool("SafetyValve", "安全阀", GraphicElement::SafetyValve, ":/icons/safety_valve.svg");
            addTool("GateValve", "闸阀", GraphicElement::GateValve, ":/icons/gate_valve.svg");
            addTool("BallValve", "球阀", GraphicElement::BallValve, ":/icons/ball_valve.svg");
            addTool("ButterflyValve", "蝶阀", GraphicElement::ButterflyValve, ":/icons/butterfly_valve.svg");
            addTool("ReliefValve", "泄压阀", GraphicElement::ReliefValve, ":/icons/relief_valve.svg");
            addTool("Damper", "调节挡板", GraphicElement::Damper, ":/icons/damper.svg");

            // 电气控制设备
            addTool("VariableFrequencyDrive", "变频器", GraphicElement::VariableFrequencyDrive, ":/icons/vfd.svg");
            addTool("SoftStarter", "软启动器", GraphicElement::SoftStarter, ":/icons/soft_starter.svg");
            addTool("ContactorRelay", "接触器", GraphicElement::ContactorRelay, ":/icons/contactor.svg");
            addTool("MotorStarter", "电机启动器", GraphicElement::MotorStarter, ":/icons/motor_starter.svg");
            addTool("CircuitBreaker", "断路器", GraphicElement::CircuitBreaker, ":/icons/circuit_breaker.svg");
            addTool("DisconnectSwitch", "隔离开关", GraphicElement::DisconnectSwitch, ":/icons/disconnect_switch.svg");
            addTool("FuseBox", "保险盒", GraphicElement::FuseBox, ":/icons/fuse_box.svg");
        }
    };

    auto toolbox = std::make_unique<ControlElementsToolbox>();
    toolbox->initializeTools();
    m_categories.push_back(std::move(toolbox));
}

void ToolboxManager::addDataDisplayCategory()
{
    class DataDisplayToolbox : public ToolboxCategory
    {
    public:
        DataDisplayToolbox() : ToolboxCategory("数据显示") {}
        void initializeTools() override
        {
            addTool("TrendChart", "趋势图", GraphicElement::TrendChart, ":/icons/trend_chart.svg");
            addTool("BarChart", "柱状图", GraphicElement::BarChart, ":/icons/bar_chart.svg");
            addTool("AlarmList", "报警列表", GraphicElement::AlarmList, ":/icons/alarm_list.svg");
            addTool("StatusIndicator", "状态指示器", GraphicElement::StatusIndicator, ":/icons/indicator.svg");
        }
    };

    auto toolbox = std::make_unique<DataDisplayToolbox>();
    toolbox->initializeTools();
    m_categories.push_back(std::move(toolbox));
}

void ToolboxManager::addConnectionsCategory()
{
    class ConnectionsToolbox : public ToolboxCategory
    {
    public:
        ConnectionsToolbox() : ToolboxCategory("连接元件") {}
        void initializeTools() override
        {
            addTool("Pipe", "管道", GraphicElement::PipeConnection, ":/icons/pipe.svg");
            addTool("Valve", "阀门", GraphicElement::ValveConnection, ":/icons/valve.svg");
            addTool("Dampers", "挡板", GraphicElement::DamperConnection, ":/icons/dampers.svg");
            addTool("Ductwork", "风管", GraphicElement::Ductwork, ":/icons/ductwork.svg");
        }
    };

    auto toolbox = std::make_unique<ConnectionsToolbox>();
    toolbox->initializeTools();
    m_categories.push_back(std::move(toolbox));
}

void ToolboxManager::addUtilitySystemsCategory()
{
    class UtilitySystemsToolbox : public ToolboxCategory
    {
    public:
        UtilitySystemsToolbox() : ToolboxCategory("公用系统") {}
        void initializeTools() override
        {
            addTool("AirCompressor", "空气压缩机", GraphicElement::AirCompressor, ":/icons/air_compressor.svg");
            addTool("CoolingTower", "冷却塔", GraphicElement::CoolingTower, ":/icons/cooling_tower.svg");
            addTool("HeatExchanger", "换热器", GraphicElement::HeatExchanger, ":/icons/heat_exchanger.svg");
            addTool("WaterTank", "水箱", GraphicElement::WaterTank, ":/icons/water_tank.svg");
            addTool("ChemicalDosingPump", "化学加药泵", GraphicElement::ChemicalDosingPump, ":/icons/dosing_pump.svg");
            addTool("SteamGenerator", "蒸汽发生器", GraphicElement::SteamGenerator, ":/icons/steam_generator.svg");
            addTool("WasteWaterTank", "废水箱", GraphicElement::WasteWaterTank, ":/icons/waste_water_tank.svg");
            addTool("Clarifier", "澄清池", GraphicElement::Clarifier, ":/icons/clarifier.svg");
            addTool("NeutralizationTank", "中和罐", GraphicElement::NeutralizationTank, ":/icons/neutralization_tank.svg");
            addTool("SludgePump", "污泥泵", GraphicElement::SludgePump, ":/icons/sludge_pump.svg");
        }
    };

    auto toolbox = std::make_unique<UtilitySystemsToolbox>();
    toolbox->initializeTools();
    m_categories.push_back(std::move(toolbox));
}

void ToolboxManager::addProcessEquipmentCategory()
{
    class ProcessEquipmentToolbox : public ToolboxCategory
    {
    public:
        ProcessEquipmentToolbox() : ToolboxCategory("工艺设备") {}
        void initializeTools() override
        {
            addTool("ChemicalReactor", "化学反应器", GraphicElement::ChemicalReactor, ":/icons/chemical_reactor.svg");
            addTool("GasLiquidSeparator", "气液分离器", GraphicElement::GasLiquidSeparator, ":/icons/gas_liquid_separator.svg");
            addTool("ProcessFilter", "工艺过滤器", GraphicElement::ProcessFilter, ":/icons/process_filter.svg");
            addTool("Crystallizer", "结晶器", GraphicElement::Crystallizer, ":/icons/crystallizer.svg");
            addTool("Centrifuge", "离心机", GraphicElement::Centrifuge, ":/icons/centrifuge.svg");
            addTool("RotaryDryer", "回转干燥器", GraphicElement::RotaryDryer, ":/icons/rotary_dryer.svg");
        }
    };

    auto toolbox = std::make_unique<ProcessEquipmentToolbox>();
    toolbox->initializeTools();
    m_categories.push_back(std::move(toolbox));
}

void ToolboxManager::addElectricalEquipmentCategory()
{
    class ElectricalEquipmentToolbox : public ToolboxCategory
    {
    public:
        ElectricalEquipmentToolbox() : ToolboxCategory("电气设备") {}
        void initializeTools() override
        {
            addTool("Transformer", "变压器", GraphicElement::Transformer, ":/icons/transformer.svg");
            addTool("MotorControlCenter", "电机控制中心", GraphicElement::MotorControlCenter, ":/icons/mcc.svg");
            addTool("Switchgear", "开关柜", GraphicElement::Switchgear, ":/icons/switchgear.svg");
            addTool("UPSSystem", "UPS系统", GraphicElement::UPSSystem, ":/icons/ups.svg");
            addTool("EmergencyGenerator", "应急发电机", GraphicElement::EmergencyGenerator, ":/icons/generator.svg");
        }
    };

    auto toolbox = std::make_unique<ElectricalEquipmentToolbox>();
    toolbox->initializeTools();
    m_categories.push_back(std::move(toolbox));
}
