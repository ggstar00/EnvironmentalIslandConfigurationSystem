#!/usr/bin/env python3
"""
工具箱图标映射测试
验证每个工具是否有对应的专属SVG图标和正确的ElementType
"""

import sys
import os
from pathlib import Path


def test_toolbox_icon_mapping():
    """测试工具箱图标映射"""
    print("=== 工具箱图标映射分析 ===\n")

    # 项目根目录
    project_root = Path(__file__).parent.parent

    # 实际可用的SVG文件
    icons_dir = project_root / "resources" / "icons"
    svg_files = set()
    for svg_file in icons_dir.glob("*.svg"):
        if not svg_file.name.endswith('.backup'):
            svg_files.add(svg_file.name)

    print(f"发现 {len(svg_files)} 个SVG文件")

    # 从截图分析的工具箱工具（需要专属图标的）
    toolbox_tools = {
        "工艺设备": [
            ("化学反应器", "chemical_reactor.svg"),
            ("气液分离器", "gas_liquid_separator.svg"),
            ("工艺过滤器", "process_filter.svg"),
            ("结晶器", "crystallizer.svg"),
            ("离心机", "centrifuge.svg"),
            ("回转干燥器", "rotary_dryer.svg")
        ],
        "电气设备": [
            ("变压器", "transformer.svg"),
            ("电机控制中心", "mcc.svg"),
            ("开关柜", "switchgear.svg"),
            ("UPS系统", "ups.svg"),
            ("应急发电机", "generator.svg")
        ],
        "公用系统": [
            ("空气压缩机", "air_compressor.svg"),
            ("冷却塔", "cooling_tower.svg"),
            ("换热器", "heat_exchanger.svg"),
            ("水箱", "water_tank.svg"),
            ("化学加药泵", "dosing_pump.svg"),
            ("蒸汽发生器", "steam_generator.svg"),
            ("废水箱", "waste_water_tank.svg"),
            ("澄清池", "clarifier.svg"),
            ("中和罐", "neutralization_tank.svg"),
            ("污泥泵", "sludge_pump.svg")
        ]
    }

    print("\n=== 图标文件存在性检查 ===")
    missing_icons = []
    existing_icons = []

    for category, tools in toolbox_tools.items():
        print(f"\n{category}:")
        for tool_name, svg_file in tools:
            if svg_file in svg_files:
                print(f"  ✅ {tool_name} -> {svg_file}")
                existing_icons.append((tool_name, svg_file))
            else:
                print(f"  ❌ {tool_name} -> {svg_file} (文件不存在)")
                missing_icons.append((tool_name, svg_file))

    print(f"\n=== 总结 ===")
    print(f"图标文件齐全: {len(existing_icons)}")
    print(f"图标文件缺失: {len(missing_icons)}")

    if missing_icons:
        print("\n需要创建的图标文件:")
        for tool_name, svg_file in missing_icons:
            print(f"  - {svg_file} (用于 {tool_name})")

    # 建议的ElementType映射
    print("\n=== 建议的ElementType映射 ===")
    element_type_mapping = {
        "化学反应器": "ChemicalReactor",
        "气液分离器": "GasLiquidSeparator",
        "工艺过滤器": "ProcessFilter",
        "结晶器": "Crystallizer",
        "离心机": "Centrifuge",
        "回转干燥器": "RotaryDryer",
        "变压器": "Transformer",
        "电机控制中心": "MotorControlCenter",
        "开关柜": "Switchgear",
        "UPS系统": "UPSSystem",
        "应急发电机": "EmergencyGenerator",
        "空气压缩机": "AirCompressor",
        "冷却塔": "CoolingTower",
        "换热器": "HeatExchanger",
        "水箱": "WaterTank",
        "化学加药泵": "ChemicalDosingPump",
        "蒸汽发生器": "SteamGenerator",
        "废水箱": "WasteWaterTank",
        "澄清池": "Clarifier",
        "中和罐": "NeutralizationTank",
        "污泥泵": "SludgePump"
    }

    for tool_name, element_type in element_type_mapping.items():
        print(f"  {tool_name} -> ElementType::{element_type}")

    return existing_icons, missing_icons


if __name__ == "__main__":
    test_toolbox_icon_mapping()
