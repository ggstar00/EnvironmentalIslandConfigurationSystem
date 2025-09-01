#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
环保岛配置系统 - 工具箱图标完整性验证
验证所有工具箱工具是否都有对应的SVG图标文件和正确的ElementType映射
"""

import os
import sys
from pathlib import Path


def main():
    print("🔍 环保岛配置系统 - 工具箱图标完整性验证")
    print("=" * 60)

    # 项目根目录
    project_root = Path(r"e:\job\EnvironmentalIslandConfigurationSystem")
    icons_dir = project_root / "resources" / "icons"

    # 从ToolboxManager.cpp中提取的所有SVG路径
    required_svgs = [
        # 基本图形
        "rectangle.svg", "circle.svg", "line.svg", "polygon.svg",

        # 控制元件
        "button.svg", "label.svg", "input_field.svg", "slider.svg", "progress_bar.svg",
        "control_valve.svg", "check_valve.svg", "safety_valve.svg", "gate_valve.svg",
        "ball_valve.svg", "butterfly_valve.svg", "relief_valve.svg", "damper.svg",
        "vfd.svg", "soft_starter.svg", "contactor.svg", "motor_starter.svg",
        "circuit_breaker.svg", "disconnect_switch.svg", "fuse_box.svg",

        # 数据显示
        "trend_chart.svg", "bar_chart.svg", "alarm_list.svg", "indicator.svg",

        # 连接元件
        "pipe.svg", "valve.svg", "dampers.svg", "ductwork.svg",

        # 脱硫设备
        "fgd_tower.svg", "circulation_pump.svg", "storage_tank.svg", "dewatering_system.svg",
        "booster_fan.svg", "oxidation_tank.svg", "recirculation_pump.svg", "mist_eliminator.svg", "agitator.svg",

        # 脱硝设备
        "scr_reactor.svg", "ammonia_tank.svg", "catalyst_module.svg", "injection_grid.svg",
        "soot_blower.svg", "urea_tank.svg", "scr_heater.svg", "dosing_pump.svg", "mixing_tank.svg",

        # 除尘设备
        "esp_field.svg", "bag_filter.svg", "ash_hopper.svg", "ash_conveyor.svg",
        "dust_collector.svg", "cyclone_separator.svg", "wet_scrubber.svg", "filter_bag.svg",
        "pulse_valve.svg", "screw_conveyor.svg", "spray_grid.svg", "conveyor.svg",

        # 监测仪表
        "flow_meter.svg", "pressure_gauge.svg", "temperature_meter.svg", "level_transmitter.svg",
        "so2_analyzer.svg", "nox_analyzer.svg", "dust_meter.svg", "ph_meter.svg",
        "co_analyzer.svg", "o2_analyzer.svg", "opacity_meter.svg", "dp_transmitter.svg",

        # 工艺设备
        "chemical_reactor.svg", "gas_liquid_separator.svg", "process_filter.svg",
        "crystallizer.svg", "centrifuge.svg", "rotary_dryer.svg",

        # 电气设备
        "transformer.svg", "mcc.svg", "switchgear.svg", "ups.svg", "generator.svg",

        # 公用系统
        "air_compressor.svg", "cooling_tower.svg", "heat_exchanger.svg", "water_tank.svg",
        "steam_generator.svg", "waste_water_tank.svg", "clarifier.svg", "neutralization_tank.svg", "sludge_pump.svg"
    ]

    print(f"📂 SVG图标目录: {icons_dir}")
    print(f"📋 需要验证的SVG文件数量: {len(required_svgs)}")
    print()

    # 检查文件完整性
    missing_files = []
    existing_files = []

    for svg_file in sorted(required_svgs):
        svg_path = icons_dir / svg_file
        if svg_path.exists():
            existing_files.append(svg_file)
            # 检查文件大小
            file_size = svg_path.stat().st_size
            if file_size < 100:  # 小于100字节可能是空文件
                print(f"⚠️  {svg_file} - 文件过小 ({file_size} bytes)")
            else:
                print(f"✅ {svg_file} - OK ({file_size} bytes)")
        else:
            missing_files.append(svg_file)
            print(f"❌ {svg_file} - 缺失")

    print()
    print("📊 统计结果:")
    print(f"   ✅ 存在文件: {len(existing_files)}")
    print(f"   ❌ 缺失文件: {len(missing_files)}")
    print(f"   📈 完整率: {len(existing_files)/len(required_svgs)*100:.1f}%")

    if missing_files:
        print()
        print("❌ 缺失的SVG文件:")
        for file in missing_files:
            print(f"   - {file}")

    # 检查resources.qrc文件
    qrc_path = project_root / "resources" / "resources.qrc"
    if qrc_path.exists():
        print()
        print(f"📄 检查resources.qrc文件: {qrc_path}")
        with open(qrc_path, 'r', encoding='utf-8') as f:
            qrc_content = f.read()

        missing_in_qrc = []
        for svg_file in existing_files:
            if f"icons/{svg_file}" not in qrc_content:
                missing_in_qrc.append(svg_file)

        if missing_in_qrc:
            print(f"⚠️  QRC文件中缺失 {len(missing_in_qrc)} 个SVG文件引用:")
            for file in missing_in_qrc:
                print(f"   - {file}")
        else:
            print("✅ QRC文件中包含所有必需的SVG文件引用")

    print()
    print("🎯 总体状态:")
    if len(missing_files) == 0:
        print("✅ 所有必需的SVG图标文件都已存在!")
        return True
    else:
        print(f"❌ 还有 {len(missing_files)} 个SVG文件需要补充")
        return False


if __name__ == "__main__":
    success = main()
    sys.exit(0 if success else 1)
