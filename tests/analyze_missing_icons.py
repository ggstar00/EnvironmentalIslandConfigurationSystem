#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
分析工具箱中缺失的SVG图标和ElementType映射
"""

import os
from pathlib import Path


def analyze_missing_icons():
    """分析缺失的图标"""

    # 从ToolboxManager.cpp中定义的所有工具及其SVG路径
    tools_and_icons = {
        # 基本图形
        "Button": "button.svg",
        "Label": "label.svg",
        "Rectangle": "rectangle.svg",
        "Circle": "circle.svg",

        # 脱硫设备 (已有)
        "FGDTower": "fgd_tower.svg",
        "AbsorptionTower": "absorption_tower.svg",
        "CirculationPump": "circulation_pump.svg",
        "StorageTank": "limestone_tank.svg",

        # 脱硝设备 (已有)
        "SCRReactor": "scr_reactor.svg",
        "AmmoniaTank": "ammonia_tank.svg",
        "CatalystModule": "catalyst_module.svg",

        # 除尘设备 (已有)
        "ESP": "esp.svg",
        "BagFilter": "bag_filter.svg",
        "AshHopper": "ash_hopper.svg",
        "AshConveyor": "ash_conveyor.svg",

        # 监测仪表 (已有)
        "SO2Analyzer": "so2_analyzer.svg",
        "NOxAnalyzer": "nox_analyzer.svg",
        "DustAnalyzer": "dust_analyzer.svg",
        "FlowMeter": "flow_meter.svg",
        "PressureGauge": "pressure_gauge.svg",
        "TemperatureSensor": "temperature_sensor.svg",

        # 控制元件 (需要补充)
        "ControlValve": "control_valve.svg",
        "CheckValve": "check_valve.svg",
        "SafetyValve": "safety_valve.svg",
        "GateValve": "gate_valve.svg",
        "BallValve": "ball_valve.svg",
        "ButterflyValve": "butterfly_valve.svg",
        "ReliefValve": "relief_valve.svg",
        "Damper": "damper.svg",
        "Variable_frequency_drive": "vfd.svg",
        "SoftStarter": "soft_starter.svg",
        "ContactorRelay": "contactor.svg",
        "MotorStarter": "motor_starter.svg",
        "CircuitBreaker": "circuit_breaker.svg",
        "DisconnectSwitch": "disconnect_switch.svg",
        "FuseBox": "fuse_box.svg",

        # 数据显示 (需要补充)
        "TrendChart": "trend_chart.svg",
        "BarChart": "bar_chart.svg",
        "AlarmList": "alarm_list.svg",
        "StatusIndicator": "indicator.svg",

        # 连接元件 (需要补充)
        "Pipe": "pipe.svg",
        "Valve": "valve.svg",
        "Dampers": "dampers.svg",
        "Ductwork": "ductwork.svg",

        # 公用系统 (已有)
        "AirCompressor": "air_compressor.svg",
        "CoolingTower": "cooling_tower.svg",
        "HeatExchanger": "heat_exchanger.svg",
        "WaterTank": "water_tank.svg",
        "ChemicalDosingPump": "dosing_pump.svg",
        "SteamGenerator": "steam_generator.svg",
        "WasteWaterTank": "waste_water_tank.svg",
        "Clarifier": "clarifier.svg",
        "NeutralizationTank": "neutralization_tank.svg",
        "SludgePump": "sludge_pump.svg",

        # 工艺设备 (已有)
        "ChemicalReactor": "chemical_reactor.svg",
        "GasLiquidSeparator": "gas_liquid_separator.svg",
        "ProcessFilter": "process_filter.svg",
        "Crystallizer": "crystallizer.svg",
        "Centrifuge": "centrifuge.svg",
        "RotaryDryer": "rotary_dryer.svg",

        # 电气设备 (已有)
        "Transformer": "transformer.svg",
        "MotorControlCenter": "mcc.svg",
        "Switchgear": "switchgear.svg",
        "UPSSystem": "ups.svg",
        "EmergencyGenerator": "generator.svg"
    }

    # 检查resources/icons目录中现有的SVG文件
    icons_dir = Path("resources/icons")
    existing_svgs = set()

    if icons_dir.exists():
        existing_svgs = set(f.name for f in icons_dir.glob("*.svg"))

    print("=== SVG图标缺失分析 ===")
    print(f"工具总数: {len(tools_and_icons)}")
    print(f"现有SVG文件数: {len(existing_svgs)}")

    missing_icons = []
    existing_icons = []

    for tool, icon_file in tools_and_icons.items():
        if icon_file in existing_svgs:
            existing_icons.append((tool, icon_file))
        else:
            missing_icons.append((tool, icon_file))

    print(f"\n✅ 已有图标: {len(existing_icons)}")
    for tool, icon in existing_icons:
        print(f"  {tool} -> {icon}")

    print(f"\n❌ 缺失图标: {len(missing_icons)}")
    for tool, icon in missing_icons:
        print(f"  {tool} -> {icon}")

    return missing_icons, existing_icons


if __name__ == "__main__":
    os.chdir("e:/job/EnvironmentalIslandConfigurationSystem")
    analyze_missing_icons()
