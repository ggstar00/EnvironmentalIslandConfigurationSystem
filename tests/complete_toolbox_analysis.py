#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
环保岛配置系统 - 完整工具箱重复分析
分析所有工具箱中的图标和ElementType重复情况，包括专业工具箱
"""

import os
import sys
import re
from pathlib import Path
from collections import defaultdict


def parse_cpp_toolbox(file_path, toolbox_name):
    """解析C++工具箱文件，提取工具定义"""
    tools = []

    if not file_path.exists():
        return tools

    with open(file_path, 'r', encoding='utf-8') as f:
        content = f.read()

    # 匹配addTool调用的多种格式
    patterns = [
        # 5参数格式: addTool("id", "name", ElementType, "svg", "desc")
        r'addTool\(\s*"([^"]+)"\s*,\s*"([^"]+)"\s*,\s*GraphicElement::(?:ElementType::)?(\w+)\s*,\s*"([^"]+)"\s*,\s*"([^"]+)"\s*\)',
        # 4参数格式: addTool("name", ElementType, "svg", "desc")
        r'addTool\(\s*"([^"]+)"\s*,\s*GraphicElement::(?:ElementType::)?(\w+)\s*,\s*"([^"]+)"\s*,\s*"([^"]+)"\s*\)',
        # 4参数格式: addTool("id", "name", ElementType, "svg")
        r'addTool\(\s*"([^"]+)"\s*,\s*"([^"]+)"\s*,\s*GraphicElement::(?:ElementType::)?(\w+)\s*,\s*"([^"]+)"\s*\)'
    ]

    for pattern in patterns:
        matches = re.findall(pattern, content)
        for match in matches:
            if len(match) == 5:  # 5参数格式
                tool_id, chinese_name, element_type, svg_path, description = match
                tools.append({
                    'toolbox': toolbox_name,
                    'tool_id': tool_id,
                    'chinese_name': chinese_name,
                    'element_type': element_type,
                    'svg_path': svg_path,
                    'description': description
                })
            elif len(match) == 4:
                if pattern.count('"([^"]+)"') == 4:  # 4参数格式1
                    chinese_name, element_type, svg_path, description = match
                    tools.append({
                        'toolbox': toolbox_name,
                        'tool_id': chinese_name,
                        'chinese_name': chinese_name,
                        'element_type': element_type,
                        'svg_path': svg_path,
                        'description': description
                    })
                else:  # 4参数格式2
                    tool_id, chinese_name, element_type, svg_path = match
                    tools.append({
                        'toolbox': toolbox_name,
                        'tool_id': tool_id,
                        'chinese_name': chinese_name,
                        'element_type': element_type,
                        'svg_path': svg_path,
                        'description': ''
                    })

    return tools


def main():
    print("🔍 环保岛配置系统 - 完整工具箱重复分析")
    print("=" * 70)

    project_root = Path(r"e:\job\EnvironmentalIslandConfigurationSystem")

    # 所有工具箱文件
    toolbox_files = [
        ("src/modules/designer/toolbox/ToolboxManager.cpp", "通用工具箱"),
        ("src/modules/designer/toolbox/DesulfurizationToolbox.cpp", "脱硫设备"),
        ("src/modules/designer/toolbox/DenitrificationToolbox.cpp", "脱硝设备"),
        ("src/modules/designer/toolbox/DustRemovalToolbox.cpp", "除尘设备"),
        ("src/modules/designer/toolbox/MonitoringInstrumentsToolbox.cpp", "监测仪表")
    ]

    all_tools = []

    # 解析所有工具箱
    for file_path, toolbox_name in toolbox_files:
        full_path = project_root / file_path
        print(f"📂 解析 {toolbox_name}: {full_path.name}")

        if toolbox_name == "通用工具箱":
            # ToolboxManager.cpp需要特殊处理
            tools = parse_toolbox_manager(full_path)
        else:
            tools = parse_cpp_toolbox(full_path, toolbox_name)

        print(f"   找到 {len(tools)} 个工具")
        all_tools.extend(tools)

    print(f"\n📊 总工具数量: {len(all_tools)}")

    # 分析重复情况
    svg_usage = defaultdict(list)
    element_type_usage = defaultdict(list)

    for tool in all_tools:
        svg_file = tool['svg_path'].split(
            '/')[-1] if '/' in tool['svg_path'] else tool['svg_path']
        svg_usage[svg_file].append(tool)
        element_type_usage[tool['element_type']].append(tool)

    # SVG图标重复分析
    print("\n📊 SVG图标重复使用分析:")
    duplicate_svgs = {k: v for k, v in svg_usage.items() if len(v) > 1}

    if duplicate_svgs:
        print(f"⚠️  发现 {len(duplicate_svgs)} 个重复使用的SVG图标:")
        for svg_file, tools in duplicate_svgs.items():
            print(f"\n🔄 {svg_file} (被 {len(tools)} 个工具使用):")
            for tool in tools:
                print(
                    f"   - [{tool['toolbox']}] {tool['chinese_name']} ({tool['element_type']})")
    else:
        print("✅ 没有发现重复使用的SVG图标")

    # ElementType重复分析
    print(f"\n📊 ElementType重复使用分析:")
    duplicate_types = {k: v for k,
                       v in element_type_usage.items() if len(v) > 1}

    if duplicate_types:
        print(f"⚠️  发现 {len(duplicate_types)} 个重复使用的ElementType:")
        for element_type, tools in duplicate_types.items():
            print(f"\n🔄 {element_type} (被 {len(tools)} 个工具使用):")
            for tool in tools:
                print(
                    f"   - [{tool['toolbox']}] {tool['chinese_name']} ({tool['svg_path']})")
    else:
        print("✅ 没有发现重复使用的ElementType")

    # 生成差异化方案
    if duplicate_svgs or duplicate_types:
        print(f"\n🎯 差异化解决方案:")

        if duplicate_svgs:
            print(f"\n📋 SVG图标差异化方案:")
            create_svg_variants(duplicate_svgs)

        if duplicate_types:
            print(f"\n📋 ElementType差异化方案:")
            create_element_type_variants(duplicate_types)

    return all_tools, duplicate_svgs, duplicate_types


def parse_toolbox_manager(file_path):
    """特殊处理ToolboxManager.cpp"""
    tools = []

    if not file_path.exists():
        return tools

    with open(file_path, 'r', encoding='utf-8') as f:
        content = f.read()

    # 提取addTool调用
    pattern = r'addTool\(\s*"([^"]+)"\s*,\s*"([^"]+)"\s*,\s*GraphicElement::(\w+)\s*,\s*"([^"]+)"\s*\)'
    matches = re.findall(pattern, content)

    for match in matches:
        english_name, chinese_name, element_type, svg_path = match
        tools.append({
            'toolbox': '通用工具箱',
            'tool_id': english_name,
            'chinese_name': chinese_name,
            'element_type': element_type,
            'svg_path': svg_path,
            'description': ''
        })

    return tools


def create_svg_variants(duplicate_svgs):
    """为重复的SVG创建变体方案"""
    for svg_file, tools in duplicate_svgs.items():
        base_name = svg_file.replace('.svg', '')
        print(f"\n   📁 {svg_file} -> 创建 {len(tools)} 个变体:")

        for i, tool in enumerate(tools):
            if i == 0:
                print(
                    f"     ✅ {svg_file} (保持原有) -> [{tool['toolbox']}] {tool['chinese_name']}")
            else:
                # 基于工具箱和工具名称创建变体名
                toolbox_prefix = tool['toolbox'][:2]  # 取工具箱名前两个字
                variant_name = f"{base_name}_{toolbox_prefix}.svg"
                print(
                    f"     🆕 {variant_name} (新建) -> [{tool['toolbox']}] {tool['chinese_name']}")


def create_element_type_variants(duplicate_types):
    """为重复的ElementType创建变体方案"""
    for element_type, tools in duplicate_types.items():
        print(f"\n   📁 {element_type} -> 创建 {len(tools)} 个专属类型:")

        for i, tool in enumerate(tools):
            if i == 0:
                print(
                    f"     ✅ {element_type} (保持原有) -> [{tool['toolbox']}] {tool['chinese_name']}")
            else:
                # 基于工具特性创建专属类型名
                toolbox_prefix = tool['toolbox'][:
                                                 2] if tool['toolbox'] != '通用工具箱' else 'Gen'
                specific_type = f"{element_type}_{toolbox_prefix}"
                print(
                    f"     🆕 {specific_type} (新建) -> [{tool['toolbox']}] {tool['chinese_name']}")


if __name__ == "__main__":
    main()
