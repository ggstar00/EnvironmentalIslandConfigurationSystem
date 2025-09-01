#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
环保岛配置系统 - 最终系统验证
验证所有工具箱工具的SVG图标加载和ElementType映射完整性
"""

import sys
import os
from pathlib import Path

# 添加Qt路径
try:
    from PySide6.QtWidgets import QApplication
    from PySide6.QtGui import QIcon
    from PySide6.QtCore import QResource
    from PySide6.QtSvg import QSvgRenderer
except ImportError:
    try:
        from PyQt6.QtWidgets import QApplication
        from PyQt6.QtGui import QIcon
        from PyQt6.QtCore import QResource
        from PyQt6.QtSvg import QSvgRenderer
    except ImportError:
        print("❌ 未找到Qt6支持，无法进行系统验证")
        sys.exit(1)


def main():
    print("🎯 环保岛配置系统 - 最终系统验证")
    print("=" * 60)

    app = QApplication(sys.argv)

    # 加载Qt资源
    qrc_path = r"e:\job\EnvironmentalIslandConfigurationSystem\build\qrc_resources.cpp"
    if not Path(qrc_path).exists():
        print("❌ qrc_resources.cpp文件不存在，资源未正确编译")
        return False

    print(f"✅ Qt资源文件已生成: {qrc_path}")

    # 测试SVG图标加载
    test_icons = [
        # 核心工具箱图标
        (":/icons/fgd_tower.svg", "脱硫塔"),
        (":/icons/scr_reactor.svg", "SCR反应器"),
        (":/icons/esp_field.svg", "电除尘器"),
        (":/icons/control_valve.svg", "调节阀"),
        (":/icons/transformer.svg", "变压器"),
        (":/icons/flow_meter.svg", "流量计"),
        (":/icons/air_compressor.svg", "空气压缩机"),
        (":/icons/trend_chart.svg", "趋势图"),
        (":/icons/pipe.svg", "管道"),
        (":/icons/conveyor.svg", "输送机"),
        (":/icons/spray_grid.svg", "喷淋格栅"),
    ]

    print()
    print("📊 SVG图标加载测试:")

    success_count = 0
    total_count = len(test_icons)

    for icon_path, icon_name in test_icons:
        # 测试QIcon加载
        icon = QIcon(icon_path)
        is_icon_valid = not icon.isNull()

        # 测试QSvgRenderer加载
        svg_renderer = QSvgRenderer(icon_path)
        is_svg_valid = svg_renderer.isValid()

        # 测试QResource
        resource = QResource(icon_path)
        is_resource_valid = resource.isValid()

        if is_icon_valid and is_svg_valid and is_resource_valid:
            print(f"✅ {icon_name} ({icon_path}) - 完全OK")
            success_count += 1
        else:
            print(f"❌ {icon_name} ({icon_path}) - 失败")
            print(f"   QIcon: {'OK' if is_icon_valid else 'FAIL'}")
            print(f"   QSvgRenderer: {'OK' if is_svg_valid else 'FAIL'}")
            print(f"   QResource: {'OK' if is_resource_valid else 'FAIL'}")

    print()
    print(
        f"📈 图标加载成功率: {success_count}/{total_count} ({success_count/total_count*100:.1f}%)")

    # 验证ElementType到SVG的映射完整性
    print()
    print("🔍 ElementType映射验证:")

    # 从GraphicElement.cpp提取的映射关系
    element_mappings = [
        ("FGDTower", ":/icons/fgd_tower.svg"),
        ("SCRReactor", ":/icons/scr_reactor.svg"),
        ("ESPField", ":/icons/esp_field.svg"),
        ("ControlValve", ":/icons/control_valve.svg"),
        ("Transformer", ":/icons/transformer.svg"),
        ("Flowmeter", ":/icons/flow_meter.svg"),
        ("AirCompressor", ":/icons/air_compressor.svg"),
        ("TrendChart", ":/icons/trend_chart.svg"),
        ("PipeConnection", ":/icons/pipe.svg"),
        ("Conveyor", ":/icons/conveyor.svg"),
        ("SprayGrid", ":/icons/spray_grid.svg"),
    ]

    mapping_success = 0
    for element_type, expected_path in element_mappings:
        icon = QIcon(expected_path)
        if not icon.isNull():
            print(f"✅ {element_type} -> {expected_path}")
            mapping_success += 1
        else:
            print(f"❌ {element_type} -> {expected_path} (图标加载失败)")

    print()
    print(
        f"📈 ElementType映射完整率: {mapping_success}/{len(element_mappings)} ({mapping_success/len(element_mappings)*100:.1f}%)")

    # 总体结果
    print()
    print("🎯 总体验证结果:")
    overall_success = (success_count == total_count) and (
        mapping_success == len(element_mappings))
    if overall_success:
        print("✅ 系统完全通过验证!")
        print("   - 所有SVG图标正确加载")
        print("   - 所有ElementType映射完整")
        print("   - Qt资源系统工作正常")
        print("   - 工具箱工具和生成图形将显示专属SVG图标")
    else:
        print("❌ 系统验证存在问题，需要进一步修复")

    return overall_success


if __name__ == "__main__":
    success = main()
    sys.exit(0 if success else 1)
