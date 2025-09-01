#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
环保岛配置系统 - 工具箱图标重复问题分析
找出所有使用相同SVG图标的工具，识别需要创建差异化图标的工具
"""

import os
import sys
import re
from pathlib import Path
from collections import defaultdict


def extract_toolbox_tools():
    """从ToolboxManager.cpp中提取所有工具定义"""
    project_root = Path(r"e:\job\EnvironmentalIslandConfigurationSystem")
    toolbox_manager_path = project_root / "src" / "modules" / \
        "designer" / "toolbox" / "ToolboxManager.cpp"

    if not toolbox_manager_path.exists():
        print(f"❌ 文件不存在: {toolbox_manager_path}")
        return {}

    with open(toolbox_manager_path, 'r', encoding='utf-8') as f:
        content = f.read()

    # 正则表达式匹配addTool调用
    pattern = r'addTool\(\s*"([^"]+)"\s*,\s*"([^"]+)"\s*,\s*GraphicElement::(\w+)\s*,\s*"([^"]+)"\s*\)'
    matches = re.findall(pattern, content)

    tools = []
    for match in matches:
        english_name, chinese_name, element_type, svg_path = match
        tools.append({
            'english_name': english_name,
            'chinese_name': chinese_name,
            'element_type': element_type,
            'svg_path': svg_path
        })

    return tools


def extract_specialized_toolboxes():
    """从专门的工具箱类中提取工具定义"""
    project_root = Path(r"e:\job\EnvironmentalIslandConfigurationSystem")
    toolbox_files = [
        "src/modules/designer/toolbox/DesulfurizationToolbox.cpp",
        "src/modules/designer/toolbox/DenitrificationToolbox.cpp",
        "src/modules/designer/toolbox/DustRemovalToolbox.cpp",
        "src/modules/designer/toolbox/MonitoringInstrumentsToolbox.cpp"
    ]

    all_tools = []

    for toolbox_file in toolbox_files:
        toolbox_path = project_root / toolbox_file
        if toolbox_path.exists():
            with open(toolbox_path, 'r', encoding='utf-8') as f:
                content = f.read()

            # 提取addTool调用
            pattern = r'addTool\(\s*"([^"]+)"\s*,\s*GraphicElement::(\w+)\s*,\s*"([^"]+)"\s*\)'
            matches = re.findall(pattern, content)

            toolbox_name = Path(toolbox_file).stem
            for match in matches:
                chinese_name, element_type, svg_path = match
                all_tools.append({
                    'toolbox': toolbox_name,
                    'english_name': chinese_name,  # 在专门工具箱中可能只有中文名
                    'chinese_name': chinese_name,
                    'element_type': element_type,
                    'svg_path': svg_path
                })

    return all_tools


def analyze_icon_duplicates(tools):
    """分析图标重复使用情况"""
    icon_usage = defaultdict(list)
    element_type_usage = defaultdict(list)

    for tool in tools:
        svg_file = tool['svg_path'].split('/')[-1]  # 提取文件名
        icon_usage[svg_file].append(tool)
        element_type_usage[tool['element_type']].append(tool)

    return icon_usage, element_type_usage


def main():
    print("🔍 环保岛配置系统 - 工具箱图标重复问题分析")
    print("=" * 70)

    # 提取所有工具定义
    general_tools = extract_toolbox_tools()
    specialized_tools = extract_specialized_toolboxes()

    all_tools = general_tools + specialized_tools

    print(f"📊 总工具数量: {len(all_tools)}")
    print(f"   - 通用工具箱: {len(general_tools)}")
    print(f"   - 专业工具箱: {len(specialized_tools)}")

    # 分析重复情况
    icon_usage, element_type_usage = analyze_icon_duplicates(all_tools)

    # 分析SVG图标重复
    print("\n📊 SVG图标重复使用分析:")
    duplicate_icons = {k: v for k, v in icon_usage.items() if len(v) > 1}

    if duplicate_icons:
        print(f"⚠️  发现 {len(duplicate_icons)} 个重复使用的SVG图标:")
        for svg_file, tools in duplicate_icons.items():
            print(f"\n🔄 {svg_file} (被 {len(tools)} 个工具使用):")
            for tool in tools:
                print(f"   - {tool['chinese_name']} ({tool['element_type']})")
    else:
        print("✅ 没有发现重复使用的SVG图标")

    # 分析ElementType重复
    print(f"\n📊 ElementType重复使用分析:")
    duplicate_types = {k: v for k,
                       v in element_type_usage.items() if len(v) > 1}

    if duplicate_types:
        print(f"⚠️  发现 {len(duplicate_types)} 个重复使用的ElementType:")
        for element_type, tools in duplicate_types.items():
            print(f"\n🔄 {element_type} (被 {len(tools)} 个工具使用):")
            for tool in tools:
                print(f"   - {tool['chinese_name']} ({tool['svg_path']})")
    else:
        print("✅ 没有发现重复使用的ElementType")

    # 生成优化建议
    print(f"\n🎯 优化建议:")

    if duplicate_icons:
        print("\n📋 SVG图标差异化建议:")
        for svg_file, tools in duplicate_icons.items():
            base_name = svg_file.replace('.svg', '')
            print(f"\n   {svg_file} -> 需要创建 {len(tools)} 个变体:")
            for i, tool in enumerate(tools):
                if i == 0:
                    print(f"     - {svg_file} (保持原有)")
                else:
                    variant_name = f"{base_name}_{i+1}.svg"
                    print(
                        f"     - {variant_name} (用于: {tool['chinese_name']})")

    if duplicate_types:
        print(f"\n📋 ElementType差异化建议:")
        for element_type, tools in duplicate_types.items():
            print(f"\n   {element_type} -> 需要创建 {len(tools)} 个专属类型:")
            for i, tool in enumerate(tools):
                if i == 0:
                    print(f"     - {element_type} (保持原有)")
                else:
                    # 基于工具名称生成专属类型名
                    specific_type = f"{element_type}_{tool['chinese_name'].replace(' ', '')}"
                    print(
                        f"     - {specific_type} (用于: {tool['chinese_name']})")

    # 统计信息
    unique_icons = len(icon_usage)
    unique_types = len(element_type_usage)

    print(f"\n📈 整体统计:")
    print(f"   - 独特SVG图标数量: {unique_icons}")
    print(f"   - 独特ElementType数量: {unique_types}")
    print(
        f"   - 图标复用率: {(len(all_tools) - unique_icons) / len(all_tools) * 100:.1f}%")
    print(
        f"   - ElementType复用率: {(len(all_tools) - unique_types) / len(all_tools) * 100:.1f}%")

    return duplicate_icons, duplicate_types


if __name__ == "__main__":
    main()
