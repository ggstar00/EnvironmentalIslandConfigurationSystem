#!/usr/bin/env python3
"""
SVG图标映射诊断脚本
检查ToolboxManager中定义的工具与实际SVG文件和GraphicElement映射的匹配性
"""

import os
import re
from pathlib import Path


def extract_toolbox_tools(file_path):
    """从ToolboxManager.cpp中提取工具定义"""
    tools = []

    try:
        with open(file_path, 'r', encoding='utf-8') as f:
            content = f.read()

        # 匹配 addTool 调用
        pattern = r'addTool\(\s*"([^"]+)"\s*,\s*"([^"]+)"\s*,\s*GraphicElement::(\w+)\s*,\s*"([^"]+)"\s*\)'
        matches = re.findall(pattern, content)

        for match in matches:
            tool_id, tool_name, element_type, icon_path = match
            tools.append({
                'tool_id': tool_id,
                'tool_name': tool_name,
                'element_type': element_type,
                'icon_path': icon_path
            })

    except Exception as e:
        print(f"解析ToolboxManager.cpp时出错: {e}")

    return tools


def extract_svg_mapping(file_path):
    """从GraphicElement.cpp中提取SVG映射"""
    mappings = {}

    try:
        with open(file_path, 'r', encoding='utf-8') as f:
            content = f.read()

        # 提取getDefaultIconPath函数内容
        pattern = r'case\s+(\w+):\s*return\s*"([^"]+)";'
        matches = re.findall(pattern, content)

        for match in matches:
            element_type, svg_path = match
            mappings[element_type] = svg_path

    except Exception as e:
        print(f"解析GraphicElement.cpp时出错: {e}")

    return mappings


def list_svg_files(icons_dir):
    """列出实际存在的SVG文件"""
    svg_files = []

    try:
        for file in Path(icons_dir).glob('*.svg'):
            if not file.name.endswith('.backup'):
                svg_files.append(file.name)
    except Exception as e:
        print(f"扫描SVG文件时出错: {e}")

    return sorted(svg_files)


def main():
    # 项目根目录
    project_root = Path(__file__).parent

    # 文件路径
    toolbox_manager_path = project_root / \
        "src/modules/designer/toolbox/ToolboxManager.cpp"
    graphic_element_path = project_root / "src/modules/designer/GraphicElement.cpp"
    icons_dir = project_root / "resources/icons"

    print("=== SVG图标映射诊断报告 ===\n")

    # 1. 提取工具定义
    print("1. 提取ToolboxManager中的工具定义...")
    tools = extract_toolbox_tools(toolbox_manager_path)
    print(f"   找到 {len(tools)} 个工具定义\n")

    # 2. 提取SVG映射
    print("2. 提取GraphicElement中的SVG映射...")
    mappings = extract_svg_mapping(graphic_element_path)
    print(f"   找到 {len(mappings)} 个SVG映射\n")

    # 3. 列出实际SVG文件
    print("3. 扫描实际的SVG文件...")
    svg_files = list_svg_files(icons_dir)
    print(f"   找到 {len(svg_files)} 个SVG文件\n")

    # 4. 分析问题
    print("=== 问题分析 ===\n")

    # 4.1 检查工具图标路径是否存在对应的SVG文件
    print("4.1 检查工具图标路径与实际SVG文件的匹配性：")
    missing_svgs = []

    for tool in tools:
        icon_path = tool['icon_path']
        if icon_path.startswith(':/icons/'):
            svg_file = icon_path[9:]  # 去掉':/icons/'前缀
            if svg_file not in svg_files:
                missing_svgs.append({
                    'tool': tool,
                    'svg_file': svg_file
                })
                print(f"   ❌ 缺失: {tool['tool_name']} -> {svg_file}")
            else:
                print(f"   ✅ 存在: {tool['tool_name']} -> {svg_file}")

    if missing_svgs:
        print(f"\n   发现 {len(missing_svgs)} 个缺失的SVG文件")
    else:
        print("\n   所有工具都有对应的SVG文件")

    # 4.2 检查元素类型与SVG映射的匹配性
    print("\n4.2 检查元素类型与SVG映射的匹配性：")
    missing_mappings = []

    for tool in tools:
        element_type = tool['element_type']
        if element_type not in mappings:
            missing_mappings.append(tool)
            print(
                f"   ❌ 缺失映射: {tool['tool_name']} -> ElementType::{element_type}")
        else:
            expected_path = mappings[element_type]
            actual_path = tool['icon_path']
            if expected_path != actual_path:
                print(f"   ⚠️  路径不匹配: {tool['tool_name']}")
                print(f"       工具箱路径: {actual_path}")
                print(f"       映射路径:   {expected_path}")
            else:
                print(f"   ✅ 匹配: {tool['tool_name']} -> {expected_path}")

    if missing_mappings:
        print(f"\n   发现 {len(missing_mappings)} 个缺失的SVG映射")
    else:
        print("\n   所有元素类型都有SVG映射")

    # 5. 生成修复建议
    print("\n=== 修复建议 ===\n")

    if missing_svgs:
        print("5.1 需要创建的SVG文件：")
        for item in missing_svgs:
            print(f"   - {item['svg_file']} (用于 {item['tool']['tool_name']})")

    if missing_mappings:
        print("\n5.2 需要添加到GraphicElement::getDefaultIconPath()的映射：")
        for tool in missing_mappings:
            print(
                f"   case {tool['element_type']}: return \"{tool['icon_path']}\";")

    # 6. 未使用的SVG文件
    print("\n5.3 检查未使用的SVG文件：")
    used_svgs = set()
    for tool in tools:
        icon_path = tool['icon_path']
        if icon_path.startswith(':/icons/'):
            used_svgs.add(icon_path[9:])

    for svg_path in mappings.values():
        if svg_path.startswith(':/icons/'):
            used_svgs.add(svg_path[9:])

    unused_svgs = set(svg_files) - used_svgs
    if unused_svgs:
        print("   发现未使用的SVG文件：")
        for svg in sorted(unused_svgs):
            print(f"   - {svg}")
    else:
        print("   所有SVG文件都被使用")

    print(f"\n=== 诊断完成 ===")
    print(f"总工具数: {len(tools)}")
    print(f"总SVG映射数: {len(mappings)}")
    print(f"总SVG文件数: {len(svg_files)}")
    print(f"缺失SVG文件: {len(missing_svgs)}")
    print(f"缺失映射: {len(missing_mappings)}")


if __name__ == "__main__":
    main()
