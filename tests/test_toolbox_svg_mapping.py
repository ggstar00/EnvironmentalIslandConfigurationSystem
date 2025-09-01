#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
SVG图标与工具箱映射验证测试
放置在tests目录下的规范测试文件
"""

import sys
import os
from pathlib import Path


def test_svg_icon_mapping():
    """测试SVG图标与工具箱映射的一致性"""

    project_root = Path(__file__).parent.parent
    icons_dir = project_root / "resources" / "icons"

    print("=== SVG图标与工具箱映射验证 ===\n")

    # 从ToolboxManager.cpp中提取的工具列表（基于截图中的工具）
    expected_tools = {
        # 工艺设备
        "化学反应器": "chemical_reactor.svg",
        "气液分离器": "gas_liquid_separator.svg",
        "工艺过滤器": "process_filter.svg",
        "结晶器": "crystallizer.svg",
        "离心机": "centrifuge.svg",
        "回转干燥器": "rotary_dryer.svg",

        # 电气设备
        "变压器": "transformer.svg",
        "电机控制中心": "mcc.svg",
        "开关柜": "switchgear.svg",
        "UPS系统": "ups.svg",
        "应急发电机": "generator.svg",
    }

    print("1. 检查工具对应的SVG文件是否存在：")
    missing_files = []

    for tool_name, svg_file in expected_tools.items():
        svg_path = icons_dir / svg_file
        if svg_path.exists():
            print(f"  ✅ {tool_name} -> {svg_file}")
        else:
            print(f"  ❌ {tool_name} -> {svg_file} (文件不存在)")
            missing_files.append(svg_file)

    if missing_files:
        print(f"\n发现 {len(missing_files)} 个缺失的SVG文件:")
        for file in missing_files:
            print(f"  - {file}")
    else:
        print("\n✅ 所有工具都有对应的SVG文件")

    # 检查是否有多余的SVG文件
    print("\n2. 检查未使用的SVG文件：")
    all_svg_files = set()
    for svg_file in icons_dir.glob("*.svg"):
        if not svg_file.name.endswith('.backup'):
            all_svg_files.add(svg_file.name)

    used_svg_files = set(expected_tools.values())
    unused_files = all_svg_files - used_svg_files

    if unused_files:
        print(f"  发现 {len(unused_files)} 个未使用的SVG文件（可能用于其他工具）:")
        for file in sorted(unused_files)[:10]:  # 只显示前10个
            print(f"    - {file}")
        if len(unused_files) > 10:
            print(f"    ... 还有 {len(unused_files) - 10} 个文件")
    else:
        print("  所有SVG文件都被使用")

    print(f"\n=== 验证完成 ===")
    print(f"总工具数: {len(expected_tools)}")
    print(f"缺失SVG文件: {len(missing_files)}")
    print(f"总SVG文件数: {len(all_svg_files)}")
    print(f"未使用文件数: {len(unused_files)}")

    return len(missing_files) == 0


if __name__ == "__main__":
    # 切换到项目根目录
    project_root = Path(__file__).parent.parent
    os.chdir(project_root)

    success = test_svg_icon_mapping()
    sys.exit(0 if success else 1)
