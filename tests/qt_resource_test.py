#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
简单的Qt资源测试
"""

import sys
from pathlib import Path

try:
    from PySide6.QtWidgets import QApplication
    from PySide6.QtCore import QResource, QDir
    print("✅ 使用PySide6")
except ImportError:
    try:
        from PyQt6.QtWidgets import QApplication
        from PyQt6.QtCore import QResource, QDir
        print("✅ 使用PyQt6")
    except ImportError:
        print("❌ 未找到Qt6支持")
        sys.exit(1)


def main():
    print("🔍 Qt资源系统测试")
    print("=" * 40)

    app = QApplication(sys.argv)

    # 检查资源前缀
    print("📂 可用的资源前缀:")
    for prefix in QDir.searchPaths(""):
        print(f"   - {prefix}")

    # 尝试列出resources资源
    qdir = QDir(":/")
    print("\n📂 根资源目录内容:")
    for entry in qdir.entryList():
        print(f"   - {entry}")

    # 尝试列出icons目录
    icons_dir = QDir(":/icons")
    print("\n📂 icons资源目录内容:")
    for entry in icons_dir.entryList():
        print(f"   - {entry}")

    # 测试资源访问
    test_paths = [
        ":/icons/fgd_tower.svg",
        ":/icons/circle.svg",
        ":/icons/rectangle.svg"
    ]

    print("\n🔍 资源访问测试:")
    for path in test_paths:
        resource = QResource(path)
        print(f"   {path}: {'✅ OK' if resource.isValid() else '❌ FAIL'}")


if __name__ == "__main__":
    main()
