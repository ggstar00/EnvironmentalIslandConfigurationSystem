#!/usr/bin/env python3
"""
撤销/重做功能测试脚本

用于验证SCADA设计器的撤销/重做功能是否正常工作
"""

import sys
import subprocess
import time
import signal
import os


def test_undo_redo():
    """测试撤销/重做功能的脚本指南"""

    print("=" * 60)
    print("SCADA设计器 撤销/重做功能测试指南")
    print("=" * 60)
    print()

    print("测试步骤：")
    print("1. 启动SCADADesigner.exe")
    print("2. 从工具箱拖拽一个元素到画布（如按钮）")
    print("3. 观察控制台输出，应该看到'Command executed'信息")
    print("4. 点击Edit菜单 -> Undo （或按Ctrl+Z）")
    print("5. 元素应该被删除，控制台显示'Undo executed'")
    print("6. 点击Edit菜单 -> Redo （或按Ctrl+Y）")
    print("7. 元素应该重新出现，控制台显示'Redo executed'")
    print()

    print("期望的控制台输出：")
    print("- 创建元素时：'Element creation command executed for type: X at position: (x,y)'")
    print("- 执行命令时：'Command executed: Create Button'")
    print("- 撤销操作时：'Undo executed: Create Button'")
    print("- 重做操作时：'Redo executed: Create Button'")
    print()

    # 启动程序
    exe_path = "build/SCADADesigner.exe"
    if os.path.exists(exe_path):
        print(f"正在启动 {exe_path}...")
        print("请按照上述步骤进行测试，观察控制台输出。")
        print("测试完成后请关闭程序。")
        print()

        try:
            # 启动程序并等待
            process = subprocess.Popen([exe_path],
                                       stdout=subprocess.PIPE,
                                       stderr=subprocess.PIPE,
                                       universal_newlines=True)

            print("程序已启动，PID:", process.pid)
            print("请在图形界面中进行测试...")
            print("按Ctrl+C停止观察")

            # 持续读取输出
            while True:
                output = process.stdout.readline()
                if output:
                    print("STDOUT:", output.strip())

                error = process.stderr.readline()
                if error:
                    print("STDERR:", error.strip())

                # 检查程序是否结束
                if process.poll() is not None:
                    break

                time.sleep(0.1)

        except KeyboardInterrupt:
            print("\n测试观察结束")
            if process.poll() is None:
                process.terminate()

        except Exception as e:
            print(f"启动程序时出错：{e}")
    else:
        print(f"错误：找不到程序文件 {exe_path}")
        print("请确保已编译成功")


if __name__ == "__main__":
    test_undo_redo()
