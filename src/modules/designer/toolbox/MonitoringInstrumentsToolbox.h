#ifndef MONITORING_INSTRUMENTS_TOOLBOX_H
#define MONITORING_INSTRUMENTS_TOOLBOX_H

#include "ToolboxCategory.h"

/**
 * @brief 监测仪表工具箱
 * 包含环保岛系统所需的各种监测分析仪表
 */
class MonitoringInstrumentsToolbox : public ToolboxCategory
{
public:
    MonitoringInstrumentsToolbox();
    
    void initializeTools() override;
    
private:
    void addSO2Analyzer();
    void addNOxAnalyzer();
    void addDustMeter();
    void addFlowMeter();
    void addPressureGauge();
    void addTemperatureMeter();
    void addPHMeter();
    void addCOAnalyzer();
    void addO2Analyzer();
    void addOpacityMeter();
    void addLevelTransmitter();
    void addDifferentialPressureTransmitter();
};

#endif // MONITORING_INSTRUMENTS_TOOLBOX_H
