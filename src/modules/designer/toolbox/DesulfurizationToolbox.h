#ifndef DESULFURIZATION_TOOLBOX_H
#define DESULFURIZATION_TOOLBOX_H

#include "ToolboxCategory.h"

/**
 * @brief 脱硫设备工具箱
 * 包含烟气脱硫系统所需的各种设备
 */
class DesulfurizationToolbox : public ToolboxCategory
{
public:
    DesulfurizationToolbox();
    
    void initializeTools() override;
    
private:
    void addFGDTower();
    void addCirculationPump();
    void addLimestoneTank();
    void addGypsumSystem();
    void addBoosterFan();
    void addOxidationTank();
    void addRecirculationPump();
    void addMistEliminator();
    void addSlurryAgitator();
};

#endif // DESULFURIZATION_TOOLBOX_H
