#include "DustRemovalToolbox.h"

DustRemovalToolbox::DustRemovalToolbox()
    : ToolboxCategory("除尘设备")
{
    initializeTools();
}

void DustRemovalToolbox::initializeTools()
{
    addESPElectricField();
    addBagFilter();
    addAshHopper();
    addAshConveyor();
    addDustCollector();
    addCycloneSeparator();
    addWetScrubber();
    addFilterBag();
    addPulseCleaningValve();
    addScrewConveyor();
}

void DustRemovalToolbox::addESPElectricField()
{
    addTool("ESPElectricField",
            "电除尘电场",
            GraphicElement::ElementType::ESPField,
            ":/icons/esp_field.svg",
            "静电除尘器电场，用于粉尘收集");
}

void DustRemovalToolbox::addBagFilter()
{
    addTool("BagFilter",
            "布袋除尘器",
            GraphicElement::ElementType::BagFilter,
            ":/icons/bag_filter.svg",
            "纤维滤袋除尘器，用于细颗粒物脱除");
}

void DustRemovalToolbox::addAshHopper()
{
    addTool("AshHopper",
            "灰斗",
            GraphicElement::ElementType::AshHopper,
            ":/icons/ash_hopper.svg",
            "收集灰分储存和排放的料斗");
}

void DustRemovalToolbox::addAshConveyor()
{
    addTool("AshConveyor",
            "灰分输送机",
            GraphicElement::ElementType::AshConveyor,
            ":/icons/ash_conveyor.svg",
            "灰分输送系统");
}

void DustRemovalToolbox::addDustCollector()
{
    addTool("DustCollector",
            "除尘器",
            GraphicElement::ElementType::DustCollector,
            ":/icons/dust_collector.svg",
            "通用除尘设备");
}

void DustRemovalToolbox::addCycloneSeparator()
{
    addTool("CycloneSeparator",
            "旋风分离器",
            GraphicElement::ElementType::CycloneSeparator,
            ":/icons/cyclone_separator.svg",
            "粗颗粒分离用旋风分离器");
}

void DustRemovalToolbox::addWetScrubber()
{
    addTool("WetScrubber",
            "湿式洗涤器",
            GraphicElement::ElementType::WetScrubber,
            ":/icons/wet_scrubber.svg",
            "湿法除尘和烟气净化系统");
}

void DustRemovalToolbox::addFilterBag()
{
    addTool("FilterBag",
            "滤袋",
            GraphicElement::ElementType::FilterBag,
            ":/icons/filter_bag.svg",
            "布袋除尘器单个滤袋");
}

void DustRemovalToolbox::addPulseCleaningValve()
{
    addTool("PulseCleaningValve",
            "脉冲清灰阀",
            GraphicElement::ElementType::PulseValve,
            ":/icons/pulse_valve.svg",
            "脉冲喷吹清灰电磁阀");
}

void DustRemovalToolbox::addScrewConveyor()
{
    addTool("ScrewConveyor",
            "螺旋输送机",
            GraphicElement::ElementType::ScrewConveyor,
            ":/icons/screw_conveyor.svg",
            "灰分处理用螺旋输送机");
}
