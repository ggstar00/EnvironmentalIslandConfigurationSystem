#include "DenitrificationToolbox.h"

DenitrificationToolbox::DenitrificationToolbox()
    : ToolboxCategory("脱硝设备")
{
    initializeTools();
}

void DenitrificationToolbox::initializeTools()
{
    addSCRReactor();
    addAmmoniaStorageTank();
    addCatalystModule();
    addAmmoniInjectionGrid();
    addSootBlower();
    addUreaStorageTank();
    addSCRHeater();
    addReagentDosingPump();
    addReagentMixingTank();
}

void DenitrificationToolbox::addSCRReactor()
{
    addTool("SCRReactor",
            "SCR反应器",
            GraphicElement::ElementType::SCRReactor,
            ":/icons/scr_reactor.svg",
            "选择性催化还原反应器，用于NOx脱除");
}

void DenitrificationToolbox::addAmmoniaStorageTank()
{
    addTool("AmmoniaStorageTank",
            "氨水储罐",
            GraphicElement::ElementType::AmmoniaTank,
            ":/icons/ammonia_tank.svg",
            "氨水溶液储存罐");
}

void DenitrificationToolbox::addCatalystModule()
{
    addTool("CatalystModule",
            "催化剂模块",
            GraphicElement::ElementType::CatalystModule,
            ":/icons/catalyst_module.svg",
            "NOx还原反应催化剂层");
}

void DenitrificationToolbox::addAmmoniInjectionGrid()
{
    addTool("AmmoniaInjectionGrid",
            "氨喷射格栅",
            GraphicElement::ElementType::InjectionGrid,
            ":/icons/injection_grid.svg",
            "均匀氨喷射格栅系统");
}

void DenitrificationToolbox::addSootBlower()
{
    addTool("SootBlower",
            "声波吹灰器",
            GraphicElement::ElementType::SootBlower,
            ":/icons/soot_blower.svg",
            "催化剂清洁用声波或蒸汽吹灰器");
}

void DenitrificationToolbox::addUreaStorageTank()
{
    addTool("UreaStorageTank",
            "尿素储罐",
            GraphicElement::ElementType::UreaTank,
            ":/icons/urea_tank.svg",
            "尿素溶液储存罐");
}

void DenitrificationToolbox::addSCRHeater()
{
    addTool("SCRHeater",
            "SCR加热器",
            GraphicElement::ElementType::SCRHeater,
            ":/icons/scr_heater.svg",
            "维持SCR最佳温度的烟气加热器");
}

void DenitrificationToolbox::addReagentDosingPump()
{
    addTool("ReagentDosingPump",
            "试剂加药泵",
            GraphicElement::ElementType::SCRDosingPump,
            ":/icons/dosing_pump_scr.svg",
            "精密试剂加药控制泵");
}

void DenitrificationToolbox::addReagentMixingTank()
{
    addTool("ReagentMixingTank",
            "试剂混合罐",
            GraphicElement::ElementType::MixingTank,
            ":/icons/mixing_tank.svg",
            "试剂制备和混合罐");
}
