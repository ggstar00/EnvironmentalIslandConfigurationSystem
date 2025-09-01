#!/usr/bin/env python3
"""
简单测试Qt资源访问
"""

import sys
import os
from pathlib import Path
from PyQt6.QtWidgets import QApplication, QMainWindow, QVBoxLayout, QWidget, QLabel
from PyQt6.QtCore import Qt, QDir, QResource
from PyQt6.QtGui import QIcon


class ResourceTestWindow(QMainWindow):
    def __init__(self):
        super().__init__()
        self.setWindowTitle("Qt资源测试")
        self.setGeometry(100, 100, 400, 300)

        # 创建中央widget
        central_widget = QWidget()
        self.setCentralWidget(central_widget)

        # 创建布局
        layout = QVBoxLayout(central_widget)

        # 测试资源访问
        self.test_resources(layout)

    def test_resources(self, layout):
        """测试资源访问"""

        # 检查Qt资源系统
        layout.addWidget(QLabel("=== Qt资源系统测试 ==="))

        # 检查根目录
        root_dir = QDir(":/")
        if root_dir.exists():
            layout.addWidget(QLabel(f"✅ 根资源目录存在"))
            entries = root_dir.entryList()
            layout.addWidget(QLabel(f"根目录内容: {', '.join(entries)}"))
        else:
            layout.addWidget(QLabel(f"❌ 根资源目录不存在"))

        # 检查icons目录
        icons_dir = QDir(":/icons")
        if icons_dir.exists():
            layout.addWidget(QLabel(f"✅ icons目录存在"))
            icons = icons_dir.entryList()
            layout.addWidget(QLabel(f"图标文件数量: {len(icons)}"))
            layout.addWidget(QLabel(f"前5个图标: {', '.join(icons[:5])}"))
        else:
            layout.addWidget(QLabel(f"❌ icons目录不存在"))

        # 测试具体文件
        test_files = [
            ":/icons/rectangle.svg",
            ":/icons/circle.svg",
            ":/icons/button.svg"
        ]

        layout.addWidget(QLabel("\n测试具体文件:"))
        for file_path in test_files:
            resource = QResource(file_path)
            if resource.isValid():
                layout.addWidget(
                    QLabel(f"✅ {file_path} (大小: {resource.size()})"))
            else:
                layout.addWidget(QLabel(f"❌ {file_path} 无效"))


def main():
    app = QApplication(sys.argv)

    # 切换到项目目录
    os.chdir("e:/job/EnvironmentalIslandConfigurationSystem")

    window = ResourceTestWindow()
    window.show()

    sys.exit(app.exec())


if __name__ == "__main__":
    main()
