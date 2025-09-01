#ifndef DUST_REMOVAL_TOOLBOX_H
#define DUST_REMOVAL_TOOLBOX_H

#include "ToolboxCategory.h"

/**
 * @brief 除尘设备工具箱
 * 包含电除尘、布袋除尘、湿式除尘等设备
 */
class DustRemovalToolbox : public ToolboxCategory
{
public:
    DustRemovalToolbox();
    
    void initializeTools() override;
    
private:
    void addESPElectricField();
    void addBagFilter();
    void addAshHopper();
    void addAshConveyor();
    void addDustCollector();
    void addCycloneSeparator();
    void addWetScrubber();
    void addFilterBag();
    void addPulseCleaningValve();
    void addScrewConveyor();
};

#endif // DUST_REMOVAL_TOOLBOX_H
