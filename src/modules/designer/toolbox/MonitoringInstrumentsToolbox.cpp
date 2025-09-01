#include "MonitoringInstrumentsToolbox.h"

MonitoringInstrumentsToolbox::MonitoringInstrumentsToolbox()
    : ToolboxCategory("监测仪表")
{
    initializeTools();
}

void MonitoringInstrumentsToolbox::initializeTools()
{
    addSO2Analyzer();
    addNOxAnalyzer();
    addDustMeter();
    addFlowMeter();
    addPressureGauge();
    addTemperatureMeter();
    addPHMeter();
    addCOAnalyzer();
    addO2Analyzer();
    addOpacityMeter();
    addLevelTransmitter();
    addDifferentialPressureTransmitter();
}

void MonitoringInstrumentsToolbox::addSO2Analyzer()
{
    addTool("SO2Analyzer",
            "SO2分析仪",
            GraphicElement::ElementType::SO2Analyzer,
            ":/icons/so2_analyzer.svg",
            "连续SO2排放监测分析仪");
}

void MonitoringInstrumentsToolbox::addNOxAnalyzer()
{
    addTool("NOxAnalyzer",
            "NOx分析仪",
            GraphicElement::ElementType::NOxAnalyzer,
            ":/icons/nox_analyzer.svg",
            "连续NOx排放监测分析仪");
}

void MonitoringInstrumentsToolbox::addDustMeter()
{
    addTool("DustMeter",
            "粉尘计",
            GraphicElement::ElementType::DustMeter,
            ":/icons/dust_meter.svg",
            "颗粒物浓度分析仪");
}

void MonitoringInstrumentsToolbox::addFlowMeter()
{
    addTool("FlowMeter",
            "流量计",
            GraphicElement::ElementType::Flowmeter,
            ":/icons/flow_meter.svg",
            "气体或液体流量测量装置");
}

void MonitoringInstrumentsToolbox::addPressureGauge()
{
    addTool("PressureGauge",
            "压力表",
            GraphicElement::ElementType::PressureGauge,
            ":/icons/pressure_gauge.svg",
            "压力测量仪表");
}

void MonitoringInstrumentsToolbox::addTemperatureMeter()
{
    addTool("TemperatureMeter",
            "温度计",
            GraphicElement::ElementType::TemperatureSensor,
            ":/icons/temperature_meter.svg",
            "温度测量传感器");
}

void MonitoringInstrumentsToolbox::addPHMeter()
{
    addTool("PHMeter",
            "pH计",
            GraphicElement::ElementType::PHMeter,
            ":/icons/ph_meter.svg",
            "pH值测量仪表");
}

void MonitoringInstrumentsToolbox::addCOAnalyzer()
{
    addTool("COAnalyzer",
            "CO分析仪",
            GraphicElement::ElementType::COAnalyzer,
            ":/icons/co_analyzer.svg",
            "一氧化碳浓度分析仪");
}

void MonitoringInstrumentsToolbox::addO2Analyzer()
{
    addTool("O2Analyzer",
            "O2分析仪",
            GraphicElement::ElementType::O2Analyzer,
            ":/icons/o2_analyzer.svg",
            "氧气浓度分析仪");
}

void MonitoringInstrumentsToolbox::addOpacityMeter()
{
    addTool("OpacityMeter",
            "烟气浊度计",
            GraphicElement::ElementType::OpacityMeter,
            ":/icons/opacity_meter.svg",
            "烟气不透明度测量装置");
}

void MonitoringInstrumentsToolbox::addLevelTransmitter()
{
    addTool("LevelTransmitter",
            "液位变送器",
            GraphicElement::ElementType::LevelTransmitter,
            ":/icons/level_transmitter.svg",
            "液位测量变送器");
}

void MonitoringInstrumentsToolbox::addDifferentialPressureTransmitter()
{
    addTool("DifferentialPressureTransmitter",
            "差压变送器",
            GraphicElement::ElementType::DPTransmitter,
            ":/icons/dp_transmitter.svg",
            "差压测量变送器");
}
