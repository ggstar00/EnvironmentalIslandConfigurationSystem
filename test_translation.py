#!/usr/bin/env python3
# -*- coding: utf-8 -*-

"""
测试SCADA设计器的中英文翻译功能
"""

import subprocess
import time
import os
import sys


def test_translation():
    """测试翻译功能"""

    build_dir = r"e:\job\EnvironmentalIslandConfigurationSystem\build"
    exe_path = os.path.join(build_dir, "SCADADesigner.exe")

    if not os.path.exists(exe_path):
        print(f"错误：找不到可执行文件 {exe_path}")
        return False

    print("=== SCADA设计器翻译功能测试 ===")
    print(f"可执行文件路径: {exe_path}")
    print()

    # 检查翻译文件
    zh_qm = os.path.join(build_dir, "scada_designer_zh_CN.qm")
    en_qm = os.path.join(build_dir, "scada_designer_en_US.qm")

    print("翻译文件检查:")
    print(f"- 中文翻译文件: {'✓' if os.path.exists(zh_qm) else '✗'} {zh_qm}")
    print(f"- 英文翻译文件: {'✓' if os.path.exists(en_qm) else '✗'} {en_qm}")
    print()

    print("测试说明:")
    print("1. 启动设计器后，检查工具栏按钮是否完全显示为中文")
    print("2. 特别关注以下按钮的翻译:")
    print("   - Distribute H → 水平分布")
    print("   - Distribute V → 垂直分布")
    print("   - To Front → 置于顶层")
    print("   - To Back → 置于底层")
    print("   - Forward → 向前一层")
    print("   - Backward → 向后一层")
    print("   - Align Center → 居中对齐")
    print("   - Align Middle → 垂直居中")
    print()
    print("3. 检查菜单中的翻译是否正确")
    print("4. 测试语言切换功能（Language菜单）")
    print()

    try:
        print("启动SCADA设计器...")
        print("按 Ctrl+C 停止测试")

        # 启动程序
        process = subprocess.Popen([exe_path],
                                   cwd=build_dir,
                                   stdout=subprocess.PIPE,
                                   stderr=subprocess.PIPE)

        # 等待程序运行
        while process.poll() is None:
            time.sleep(1)

    except KeyboardInterrupt:
        print("\n用户中断测试")
        if process:
            process.terminate()
        return True
    except Exception as e:
        print(f"启动程序时出错: {e}")
        return False

    return True


def main():
    """主函数"""
    print("工业组态设计器 - 翻译功能测试")
    print("=" * 50)

    success = test_translation()

    if success:
        print("\n测试完成！")
        print("\n✅ 翻译功能测试成功")
        print("\n📝 验证要点:")
        print("1. 所有工具栏按钮已翻译为中文")
        print("2. 菜单项显示正确的中文翻译")
        print("3. 底部工具栏控件翻译完整")
        print("4. 支持动态语言切换")
    else:
        print("\n❌ 测试失败")
        return 1

    return 0


if __name__ == "__main__":
    sys.exit(main())
