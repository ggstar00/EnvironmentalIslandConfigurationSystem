#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
环保岛配置系统 - SVG图标视觉相似性分析
检查SVG文件内容的相似性，识别可能造成视觉混淆的图标
"""

import os
import sys
from pathlib import Path
import hashlib
from collections import defaultdict


def calculate_svg_hash(svg_path):
    """计算SVG文件的内容哈希，用于检测相似性"""
    try:
        with open(svg_path, 'r', encoding='utf-8') as f:
            content = f.read()

        # 移除空白字符和注释，获取核心内容
        import re
        # 移除XML声明和注释
        content = re.sub(r'<\?xml[^>]*\?>', '', content)
        content = re.sub(r'<!--.*?-->', '', content, flags=re.DOTALL)
        # 移除多余空白
        content = re.sub(r'\s+', ' ', content).strip()

        return hashlib.md5(content.encode()).hexdigest()
    except Exception as e:
        print(f"❌ 无法读取 {svg_path}: {e}")
        return None


def analyze_svg_content_similarity(svg_files):
    """分析SVG文件内容相似性"""
    hash_groups = defaultdict(list)

    for svg_file in svg_files:
        file_hash = calculate_svg_hash(svg_file)
        if file_hash:
            hash_groups[file_hash].append(svg_file)

    return hash_groups


def check_svg_basic_properties(svg_path):
    """检查SVG的基本属性"""
    try:
        with open(svg_path, 'r', encoding='utf-8') as f:
            content = f.read()

        import re

        # 提取颜色信息
        colors = set()
        color_patterns = [
            r'fill="([^"]+)"',
            r'stroke="([^"]+)"',
            r'fill:([^;"\s]+)',
            r'stroke:([^;"\s]+)'
        ]

        for pattern in color_patterns:
            matches = re.findall(pattern, content)
            colors.update(matches)

        # 移除none和透明色
        colors = {c for c in colors if c.lower() not in [
            'none', 'transparent', '']}

        # 计算元素数量
        elements = len(re.findall(
            r'<(rect|circle|ellipse|line|path|polygon)', content))

        # 检查文字内容
        text_content = re.findall(r'<text[^>]*>([^<]+)</text>', content)

        return {
            'file_size': svg_path.stat().st_size,
            'colors': sorted(colors),
            'element_count': elements,
            'text_content': text_content,
            'has_gradients': 'gradient' in content.lower(),
            'has_animations': 'animate' in content.lower()
        }
    except Exception as e:
        return None


def main():
    print("🔍 环保岛配置系统 - SVG图标视觉相似性分析")
    print("=" * 70)

    project_root = Path(r"e:\job\EnvironmentalIslandConfigurationSystem")
    icons_dir = project_root / "resources" / "icons"

    if not icons_dir.exists():
        print(f"❌ 图标目录不存在: {icons_dir}")
        return

    # 获取所有SVG文件
    svg_files = list(icons_dir.glob("*.svg"))
    print(f"📊 总SVG文件数量: {len(svg_files)}")

    # 分析内容相似性
    print("\n📊 内容相似性分析:")
    hash_groups = analyze_svg_content_similarity(svg_files)

    identical_files = {k: v for k, v in hash_groups.items() if len(v) > 1}
    if identical_files:
        print(f"⚠️  发现 {len(identical_files)} 组完全相同的SVG文件:")
        for file_hash, files in identical_files.items():
            print(f"\n🔄 相同内容组 (哈希: {file_hash[:8]}...):")
            for file_path in files:
                print(f"   - {file_path.name}")
    else:
        print("✅ 没有发现完全相同的SVG文件")

    # 分析基本属性相似性
    print(f"\n📊 SVG属性分析:")
    svg_properties = {}

    for svg_file in svg_files:
        props = check_svg_basic_properties(svg_file)
        if props:
            svg_properties[svg_file.name] = props

    # 按文件大小分组
    size_groups = defaultdict(list)
    for name, props in svg_properties.items():
        size_range = (props['file_size'] // 100) * 100  # 按100字节分组
        size_groups[size_range].append((name, props))

    suspicious_size_groups = {k: v for k,
                              v in size_groups.items() if len(v) > 3}
    if suspicious_size_groups:
        print(f"\n⚠️  发现 {len(suspicious_size_groups)} 个可疑的文件大小组:")
        for size_range, files in suspicious_size_groups.items():
            print(
                f"\n📏 大小范围 {size_range}-{size_range+99} 字节 ({len(files)} 个文件):")
            for name, props in files:
                print(
                    f"   - {name} ({props['file_size']} bytes, {props['element_count']} elements)")

    # 按颜色数量分组
    color_groups = defaultdict(list)
    for name, props in svg_properties.items():
        color_count = len(props['colors'])
        color_groups[color_count].append((name, props))

    print(f"\n🎨 颜色使用分析:")
    for color_count in sorted(color_groups.keys()):
        files = color_groups[color_count]
        if len(files) > 5:  # 只显示使用相同颜色数量的文件较多的组
            print(f"   {color_count} 种颜色: {len(files)} 个文件")

    # 检查单色或双色图标（可能视觉相似）
    simple_icons = []
    for name, props in svg_properties.items():
        if len(props['colors']) <= 2:
            simple_icons.append((name, props))

    if simple_icons:
        print(f"\n⚠️  发现 {len(simple_icons)} 个简单颜色图标(≤2种颜色)，可能存在视觉相似:")
        for name, props in simple_icons[:10]:  # 只显示前10个
            colors_str = ', '.join(
                props['colors']) if props['colors'] else '无颜色'
            print(f"   - {name}: {colors_str}")
        if len(simple_icons) > 10:
            print(f"   ... 还有 {len(simple_icons) - 10} 个")

    # 检查过小的文件（可能是模板或空文件）
    small_files = [(name, props) for name,
                   props in svg_properties.items() if props['file_size'] < 300]
    if small_files:
        print(f"\n⚠️  发现 {len(small_files)} 个过小的SVG文件(<300字节)，可能内容不完整:")
        for name, props in small_files:
            print(
                f"   - {name}: {props['file_size']} bytes, {props['element_count']} elements")

    # 生成视觉差异化建议
    print(f"\n🎯 视觉差异化建议:")

    if simple_icons:
        print(f"\n📋 简单图标差异化建议:")
        print("   - 为单色图标添加颜色变化或渐变")
        print("   - 为相似形状添加不同的装饰元素")
        print("   - 使用不同的线条粗细和样式")
        print("   - 添加设备特有的标识或文字")

    if small_files:
        print(f"\n📋 小文件优化建议:")
        print("   - 检查是否为空文件或模板文件")
        print("   - 为过于简单的图标添加更多细节")
        print("   - 确保每个图标都有独特的视觉特征")

    print(f"\n📈 总体建议:")
    print("   - 建立图标设计规范，确保一致性")
    print("   - 为同类设备使用相似色彩系统但不同形状")
    print("   - 为不同工艺系统使用不同的颜色主题")
    print("   - 定期审查图标库，避免视觉重复")


if __name__ == "__main__":
    main()
