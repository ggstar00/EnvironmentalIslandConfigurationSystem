#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
验证SVG图标修复效果的脚本
"""

import os
import subprocess
import sys
from pathlib import Path


def check_svg_files():
    """检查SVG文件是否正确修复"""
    print("🔍 检查SVG文件修复状态...")

    icons_dir = Path("resources/icons")
    if not icons_dir.exists():
        print("❌ 图标目录不存在")
        return False

    svg_files = list(icons_dir.glob("*.svg"))
    print(f"📁 找到 {len(svg_files)} 个SVG文件")

    corrupted_files = []
    fixed_files = []

    for svg_file in svg_files:
        try:
            with open(svg_file, 'r', encoding='utf-8') as f:
                content = f.read()

            if '&lt;' in content or '&gt;' in content:
                corrupted_files.append(svg_file.name)
            else:
                fixed_files.append(svg_file.name)
        except Exception as e:
            print(f"❌ 读取文件 {svg_file.name} 失败: {e}")

    print(f"✅ 正常文件: {len(fixed_files)}")
    print(f"❌ 损坏文件: {len(corrupted_files)}")

    if corrupted_files:
        print("🔧 仍需修复的文件:")
        for file in corrupted_files[:5]:  # 只显示前5个
            print(f"   - {file}")

    return len(corrupted_files) == 0


def check_build_status():
    """检查构建状态"""
    print("\n🔨 检查构建状态...")

    exe_path = Path("build/SCADADesigner.exe")
    if exe_path.exists():
        size = exe_path.stat().st_size
        mtime = exe_path.stat().st_mtime
        print(f"✅ SCADADesigner.exe 存在")
        print(f"📊 文件大小: {size:,} bytes")
        print(f"⏰ 修改时间: {mtime}")
        return True
    else:
        print("❌ SCADADesigner.exe 不存在")
        return False


def check_code_changes():
    """检查关键代码文件的修改"""
    print("\n📝 检查代码修改状态...")

    key_files = [
        "src/modules/designer/GraphicElement.h",
        "src/modules/designer/GraphicElement.cpp",
        "src/modules/designer/toolbox/ToolboxCategory.cpp"
    ]

    changes_found = False

    for file_path in key_files:
        path = Path(file_path)
        if path.exists():
            with open(path, 'r', encoding='utf-8') as f:
                content = f.read()

            # 检查关键修改
            has_svg_support = False
            if "QSvgRenderer" in content:
                has_svg_support = True
                changes_found = True
            elif "paintWithSVGFallback" in content:
                has_svg_support = True
                changes_found = True
            elif "availableSizes" in content and "16, 16" in content:
                has_svg_support = True
                changes_found = True

            status = "✅" if has_svg_support else "❌"
            print(f"{status} {path.name}: SVG支持 = {has_svg_support}")
        else:
            print(f"❌ {file_path}: 文件不存在")

    return changes_found


def main():
    """主函数"""
    print("🎯 环保岛配置系统SVG图标修复验证")
    print("=" * 50)

    # 切换到项目目录
    os.chdir("e:/job/EnvironmentalIslandConfigurationSystem")

    svg_ok = check_svg_files()
    build_ok = check_build_status()
    code_ok = check_code_changes()

    print("\n📊 验证结果汇总:")
    print("=" * 30)
    print(f"SVG文件修复: {'✅ 成功' if svg_ok else '❌ 失败'}")
    print(f"程序构建: {'✅ 成功' if build_ok else '❌ 失败'}")
    print(f"代码修改: {'✅ 完成' if code_ok else '❌ 未完成'}")

    if svg_ok and build_ok and code_ok:
        print("\n🎉 所有修复工作已完成！")
        print("💡 建议:")
        print("   1. 启动SCADADesigner.exe测试工具箱图标显示")
        print("   2. 点击各工具验证SVG图形生成效果")
        print("   3. 检查图标在不同尺寸下的显示质量")
    else:
        print("\n⚠️  仍有问题需要解决:")
        if not svg_ok:
            print("   - SVG文件需要进一步修复")
        if not build_ok:
            print("   - 需要重新构建项目")
        if not code_ok:
            print("   - 代码修改不完整")


if __name__ == "__main__":
    main()
