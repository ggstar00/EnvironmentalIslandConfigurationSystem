#include "DesulfurizationToolbox.h"

DesulfurizationToolbox::DesulfurizationToolbox()
    : ToolboxCategory("脱硫设备")
{
    initializeTools();
}

void DesulfurizationToolbox::initializeTools()
{
    addFGDTower();
    addCirculationPump();
    addLimestoneTank();
    addGypsumSystem();
    addBoosterFan();
    addOxidationTank();
    addRecirculationPump();
    addMistEliminator();
    addSlurryAgitator();
}

void DesulfurizationToolbox::addFGDTower()
{
    addTool("FGDTower",
            "FGD吸收塔",
            GraphicElement::ElementType::FGDTower,
            ":/icons/fgd_tower.svg",
            "烟气脱硫吸收塔，用于SO2脱除");
}

void DesulfurizationToolbox::addCirculationPump()
{
    addTool("FGDPump",
            "FGD循环泵",
            GraphicElement::ElementType::CirculationPump,
            ":/icons/circulation_pump.svg",
            "大流量石灰石浆液循环泵");
}

void DesulfurizationToolbox::addLimestoneTank()
{
    addTool("LimestoneTank",
            "石灰石储罐",
            GraphicElement::ElementType::StorageTank,
            ":/icons/storage_tank.svg",
            "石灰石粉或浆液储存罐");
}

void DesulfurizationToolbox::addGypsumSystem()
{
    addTool("GypsumSystem",
            "石膏脱水系统",
            GraphicElement::ElementType::DewateringSystem,
            ":/icons/dewatering_system.svg",
            "石膏脱水和处理系统");
}

void DesulfurizationToolbox::addBoosterFan()
{
    addTool("FGDFan",
            "FGD增压风机",
            GraphicElement::ElementType::BoosterFan,
            ":/icons/booster_fan.svg",
            "克服脱硫系统阻力的高压风机");
}

void DesulfurizationToolbox::addOxidationTank()
{
    addTool("OxidationTank",
            "氧化池",
            GraphicElement::ElementType::OxidationTank,
            ":/icons/oxidation_tank.svg",
            "强制氧化亚硫酸盐为硫酸盐的反应池");
}

void DesulfurizationToolbox::addRecirculationPump()
{
    addTool("RecirculationPump",
            "再循环泵",
            GraphicElement::ElementType::RecirculationPump,
            ":/icons/recirculation_pump.svg",
            "浆液内部循环泵");
}

void DesulfurizationToolbox::addMistEliminator()
{
    addTool("MistEliminator",
            "除雾器",
            GraphicElement::ElementType::MistEliminator,
            ":/icons/mist_eliminator.svg",
            "去除净烟气中水滴的装置");
}

void DesulfurizationToolbox::addSlurryAgitator()
{
    addTool("SlurryAgitator",
            "浆液搅拌器",
            GraphicElement::ElementType::Agitator,
            ":/icons/agitator.svg",
            "石灰石浆液机械搅拌器");
}
