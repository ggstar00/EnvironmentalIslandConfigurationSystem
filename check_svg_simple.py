#!/usr/bin/env python3
"""
简化的SVG图标检查脚本
"""

import os
from pathlib import Path


def main():
    # 项目根目录
    project_root = Path(__file__).parent
    icons_dir = project_root / "resources/icons"

    print("=== 简化SVG图标检查 ===\n")

    # 列出实际SVG文件
    print("实际存在的SVG文件：")
    svg_files = []
    for file in Path(icons_dir).glob('*.svg'):
        if not file.name.endswith('.backup'):
            svg_files.append(file.name)
            print(f"  - {file.name}")

    print(f"\n总计: {len(svg_files)} 个SVG文件")

    # 检查基本图形的SVG文件
    basic_shapes = [
        'rectangle.svg', 'circle.svg', 'line.svg', 'polygon.svg',
        'button.svg', 'label.svg', 'input_field.svg', 'slider.svg',
        'progress_bar.svg', 'trend_chart.svg', 'bar_chart.svg',
        'alarm_list.svg', 'indicator.svg', 'pipe.svg', 'valve.svg'
    ]

    print(f"\n检查基本图形SVG文件存在性：")
    for svg in basic_shapes:
        if svg in svg_files:
            print(f"  ✅ {svg}")
        else:
            print(f"  ❌ {svg}")


if __name__ == "__main__":
    main()
