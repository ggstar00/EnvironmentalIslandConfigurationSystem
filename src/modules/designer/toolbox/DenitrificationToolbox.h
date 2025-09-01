#ifndef DENITRIFICATION_TOOLBOX_H
#define DENITRIFICATION_TOOLBOX_H

#include "ToolboxCategory.h"

/**
 * @brief 脱硝设备工具箱
 * 包含选择性催化还原(SCR)和选择性非催化还原(SNCR)系统设备
 */
class DenitrificationToolbox : public ToolboxCategory
{
public:
    DenitrificationToolbox();
    
    void initializeTools() override;
    
private:
    void addSCRReactor();
    void addAmmoniaStorageTank();
    void addCatalystModule();
    void addAmmoniInjectionGrid();
    void addSootBlower();
    void addUreaStorageTank();
    void addSCRHeater();
    void addReagentDosingPump();
    void addReagentMixingTank();
};

#endif // DENITRIFICATION_TOOLBOX_H
