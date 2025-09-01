#!/usr/bin/env python3
"""
测试Qt工具箱图标加载
"""

import sys
import os
from pathlib import Path
from PyQt6.QtWidgets import QApplication, QMainWindow, QVBoxLayout, QWidget, QTreeWidget, QTreeWidgetItem
from PyQt6.QtCore import Qt
from PyQt6.QtGui import QIcon


class ToolboxTestWindow(QMainWindow):
    def __init__(self):
        super().__init__()
        self.setWindowTitle("工具箱图标测试")
        self.setGeometry(100, 100, 400, 600)

        # 创建中央widget
        central_widget = QWidget()
        self.setCentralWidget(central_widget)

        # 创建布局
        layout = QVBoxLayout(central_widget)

        # 创建树形控件
        self.tree_widget = QTreeWidget()
        self.tree_widget.setHeaderLabel("工具箱测试")
        layout.addWidget(self.tree_widget)

        # 模拟工具箱工具列表
        self.create_test_tools()

    def create_test_tools(self):
        """创建测试工具列表"""

        # 基本图形分类
        basic_shapes = QTreeWidgetItem(self.tree_widget)
        basic_shapes.setText(0, "基本图形")
        basic_shapes.setExpanded(True)

        basic_tools = [
            ("矩形", ":/icons/rectangle.svg"),
            ("圆形", ":/icons/circle.svg"),
            ("直线", ":/icons/line.svg"),
            ("按钮", ":/icons/button.svg")
        ]

        for name, icon_path in basic_tools:
            item = QTreeWidgetItem(basic_shapes)
            item.setText(0, name)

            # 加载图标
            icon = QIcon(icon_path)
            print(f"加载图标: {name} -> {icon_path}")
            print(f"  isNull: {icon.isNull()}")
            print(f"  availableSizes: {icon.availableSizes()}")

            # 为SVG图标添加明确的尺寸支持
            if not icon.isNull() and icon.availableSizes():
                icon.addPixmap(icon.pixmap(16, 16))
                icon.addPixmap(icon.pixmap(24, 24))
                icon.addPixmap(icon.pixmap(32, 32))

            item.setIcon(0, icon)

        # 工艺设备分类
        process_equipment = QTreeWidgetItem(self.tree_widget)
        process_equipment.setText(0, "工艺设备")
        process_equipment.setExpanded(True)

        process_tools = [
            ("化学反应器", ":/icons/chemical_reactor.svg"),
            ("气液分离器", ":/icons/gas_liquid_separator.svg"),
            ("结晶器", ":/icons/crystallizer.svg"),
            ("离心机", ":/icons/centrifuge.svg")
        ]

        for name, icon_path in process_tools:
            item = QTreeWidgetItem(process_equipment)
            item.setText(0, name)

            # 加载图标
            icon = QIcon(icon_path)
            print(f"加载图标: {name} -> {icon_path}")
            print(f"  isNull: {icon.isNull()}")
            print(f"  availableSizes: {icon.availableSizes()}")

            # 为SVG图标添加明确的尺寸支持
            if not icon.isNull():
                if icon.availableSizes():
                    print(f"  已有尺寸，直接使用")
                else:
                    print(f"  SVG图标，添加标准尺寸")
                    icon.addPixmap(icon.pixmap(16, 16))
                    icon.addPixmap(icon.pixmap(24, 24))
                    icon.addPixmap(icon.pixmap(32, 32))
            else:
                print(f"  ❌ 图标加载失败")

            item.setIcon(0, icon)


def main():
    app = QApplication(sys.argv)

    # 切换到项目目录
    os.chdir("e:/job/EnvironmentalIslandConfigurationSystem")

    window = ToolboxTestWindow()
    window.show()

    sys.exit(app.exec())


if __name__ == "__main__":
    main()
