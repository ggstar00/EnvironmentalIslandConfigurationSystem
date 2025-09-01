#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
环保岛配置系统 - Qt资源编译验证 
验证qrc_resources.cpp是否包含所有必要的SVG资源
"""

import os
import sys
from pathlib import Path


def main():
    print("🔍 环保岛配置系统 - Qt资源编译验证")
    print("=" * 60)

    # 项目路径
    project_root = Path(r"e:\job\EnvironmentalIslandConfigurationSystem")
    qrc_cpp_path = project_root / "build" / "qrc_resources.cpp"

    if not qrc_cpp_path.exists():
        print(f"❌ qrc_resources.cpp文件不存在: {qrc_cpp_path}")
        return False

    print(f"📄 检查Qt资源文件: {qrc_cpp_path}")
    file_size = qrc_cpp_path.stat().st_size
    print(f"📊 文件大小: {file_size:,} bytes")

    # 读取文件内容
    with open(qrc_cpp_path, 'r', encoding='utf-8', errors='ignore') as f:
        content = f.read()

    # 验证关键SVG文件是否被编译
    required_svgs = [
        "fgd_tower.svg", "scr_reactor.svg", "esp_field.svg",
        "control_valve.svg", "transformer.svg", "flow_meter.svg",
        "air_compressor.svg", "trend_chart.svg", "pipe.svg",
        "conveyor.svg", "spray_grid.svg", "circle.svg", "rectangle.svg"
    ]

    print()
    print("📊 SVG资源编译验证:")

    found_count = 0
    for svg_file in required_svgs:
        # 检查文件路径是否在资源中
        if f"icons/{svg_file}" in content:
            print(f"✅ {svg_file} - 已编译到资源中")
            found_count += 1
        else:
            print(f"❌ {svg_file} - 未找到在资源中")

    print()
    print(
        f"📈 资源编译完整率: {found_count}/{len(required_svgs)} ({found_count/len(required_svgs)*100:.1f}%)")

    # 检查资源初始化函数
    if "qInitResources_resources" in content:
        print("✅ 资源初始化函数存在")
    else:
        print("❌ 资源初始化函数缺失")

    # 检查资源表
    resource_table_count = content.count("qt_resource_name")
    print(f"📊 资源表条目数量: {resource_table_count}")

    # 检查数据大小
    data_size = len([line for line in content.split('\n')
                    if line.strip().startswith('0x')])
    print(f"📊 资源数据行数: {data_size}")

    print()
    print("🎯 验证结果:")
    if found_count == len(required_svgs) and "qInitResources_resources" in content:
        print("✅ Qt资源系统配置完全正确!")
        print("   - 所有SVG文件已编译到qrc_resources.cpp")
        print("   - 资源初始化函数存在")
        print("   - SCADADesigner.exe应该能正确加载SVG图标")
        return True
    else:
        print("❌ Qt资源系统存在问题，需要检查:")
        if found_count < len(required_svgs):
            print("   - 部分SVG文件未编译到资源中")
        if "qInitResources_resources" not in content:
            print("   - 资源初始化函数缺失")
        return False


if __name__ == "__main__":
    success = main()
    sys.exit(0 if success else 1)
