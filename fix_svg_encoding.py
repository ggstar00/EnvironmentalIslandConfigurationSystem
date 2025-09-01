#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
SVG文件HTML实体编码修复脚本
修复被错误编码的SVG文件，将&lt; &gt;转换回< >
"""

import os
import glob
import re
import shutil
from pathlib import Path


def fix_svg_file(filepath):
    """修复单个SVG文件的HTML实体编码问题"""
    try:
        print(f"正在处理: {filepath}")

        # 读取文件内容
        with open(str(filepath), 'r', encoding='utf-8') as f:
            content = f.read()

        # 检查是否包含HTML实体编码
        if '&lt;' not in content and '&gt;' not in content:
            print(f"  文件正常，无需修复")
            return True

        # 备份原文件
        backup_path = str(filepath) + '.backup'
        shutil.copy2(str(filepath), backup_path)
        print(f"  已创建备份: {backup_path}")

        # 修复HTML实体编码
        fixed_content = content.replace('&lt;', '<').replace('&gt;', '>')

        # 写回文件
        with open(str(filepath), 'w', encoding='utf-8') as f:
            f.write(fixed_content)

        print(f"  ✅ 修复完成")
        return True

    except Exception as e:
        print(f"  ❌ 修复失败: {e}")
        return False


def main():
    """主函数"""
    # SVG文件目录
    icons_dir = Path("resources/icons")

    if not icons_dir.exists():
        print(f"❌ 目录不存在: {icons_dir}")
        return

    # 查找所有SVG文件
    svg_files = list(icons_dir.glob("*.svg"))

    if not svg_files:
        print(f"❌ 在 {icons_dir} 中未找到SVG文件")
        return

    print(f"🔍 找到 {len(svg_files)} 个SVG文件")
    print("-" * 50)

    success_count = 0
    failed_count = 0

    # 修复每个SVG文件
    for svg_file in svg_files:
        if fix_svg_file(svg_file):
            success_count += 1
        else:
            failed_count += 1

    print("-" * 50)
    print(f"📊 修复统计:")
    print(f"  ✅ 成功: {success_count}")
    print(f"  ❌ 失败: {failed_count}")
    print(f"  📁 总计: {len(svg_files)}")

    if failed_count == 0:
        print(f"\n🎉 所有SVG文件修复完成！")
    else:
        print(f"\n⚠️  有 {failed_count} 个文件修复失败，请检查错误信息")


if __name__ == "__main__":
    main()
