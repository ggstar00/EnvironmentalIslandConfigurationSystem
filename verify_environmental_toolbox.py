#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
验证环保岛工具箱设备更新
"""

import subprocess
import sys
import os


def test_translation_coverage():
    """测试翻译覆盖率"""
    print("=== 翻译覆盖率测试 ===")

    # 检查新增设备的翻译
    new_devices = [
        "Oxidation Tank",
        "Recirculation Pump",
        "Mist Eliminator",
        "Slurry Agitator",
        "Urea Storage Tank",
        "SCR Heater",
        "Reagent Dosing Pump",
        "Reagent Mixing Tank",
        "Cyclone Separator",
        "Wet Scrubber",
        "Filter Bag",
        "Pulse Cleaning Valve",
        "Screw Conveyor",
        "Steam Generator",
        "Waste Water Tank",
        "Clarifier",
        "Neutralization Tank",
        "Sludge Pump",
        "CO Analyzer",
        "O2 Analyzer",
        "Opacity Meter",
        "Level Transmitter",
        "Differential Pressure Transmitter"
    ]

    ts_file = "translations/scada_designer_zh_CN.ts"
    if not os.path.exists(ts_file):
        print(f"错误: 翻译文件 {ts_file} 不存在")
        return False

    with open(ts_file, 'r', encoding='utf-8') as f:
        content = f.read()

    translated_count = 0
    for device in new_devices:
        if f'<source>{device}</source>' in content:
            if 'type="unfinished"' not in content[content.find(f'<source>{device}</source>'):content.find(f'<source>{device}</source>') + 200]:
                translated_count += 1
                print(f"✓ {device} - 已翻译")
            else:
                print(f"✗ {device} - 未翻译")
        else:
            print(f"? {device} - 未找到")

    coverage = (translated_count / len(new_devices)) * 100
    print(f"\n翻译覆盖率: {coverage:.1f}% ({translated_count}/{len(new_devices)})")
    return coverage > 90


def test_compilation():
    """测试编译"""
    print("\n=== 编译测试 ===")

    # 检查是否存在编译后的文件
    exe_file = "build/SCADADesigner.exe"
    if os.path.exists(exe_file):
        print("✓ SCADADesigner.exe 存在")

        # 检查文件修改时间
        import time
        mod_time = os.path.getmtime(exe_file)
        current_time = time.time()
        if (current_time - mod_time) < 3600:  # 1小时内
            print("✓ 可执行文件是最新的")
            return True
        else:
            print("⚠ 可执行文件可能过期")
            return False
    else:
        print("✗ SCADADesigner.exe 不存在")
        return False


def test_qm_file():
    """测试翻译文件生成"""
    print("\n=== 翻译文件测试 ===")

    qm_file = "translations/scada_designer_zh_CN.qm"
    if os.path.exists(qm_file):
        print("✓ 中文翻译文件存在")

        # 检查文件是否为空
        size = os.path.getsize(qm_file)
        if size > 0:
            print(f"✓ 翻译文件大小: {size} 字节")
            return True
        else:
            print("✗ 翻译文件为空")
            return False
    else:
        print("✗ 中文翻译文件不存在")
        return False


def count_toolbox_devices():
    """统计工具箱设备数量"""
    print("\n=== 工具箱设备统计 ===")

    cpp_file = "src/modules/designer/HMIDesigner.cpp"
    if not os.path.exists(cpp_file):
        print(f"错误: 源文件 {cpp_file} 不存在")
        return

    with open(cpp_file, 'r', encoding='utf-8') as f:
        content = f.read()

    # 查找setupToolbox函数
    start_pos = content.find("void HMIDesigner::setupToolbox()")
    if start_pos == -1:
        print("错误: 未找到setupToolbox函数")
        return

    end_pos = content.find("}", start_pos)
    if end_pos == -1:
        print("错误: 未找到setupToolbox函数结束")
        return

    toolbox_content = content[start_pos:end_pos]

    # 统计设备类型
    groups = {
        "Basic Shapes": 0,
        "Desulfurization Equipment": 0,
        "Denitrification Equipment": 0,
        "Dust Removal Equipment": 0,
        "Utility Systems": 0,
        "Control Elements": 0,
        "Monitoring Instruments": 0,
        "Data Display": 0,
        "Connections": 0
    }

    for group in groups:
        # 查找每个组的设备数量
        group_pos = toolbox_content.find(f'tr("{group}")')
        if group_pos != -1:
            # 查找这个组的设备数量
            group_section = toolbox_content[group_pos:group_pos+2000]
            device_count = group_section.count(
                "new QTreeWidgetItem(") - 1  # 减去组本身
            groups[group] = device_count

    total_devices = sum(groups.values())
    print(f"工具箱设备统计:")
    for group, count in groups.items():
        print(f"  {group}: {count} 个设备")
    print(f"\n总计: {total_devices} 个设备")


def main():
    """主函数"""
    print("环保岛工具箱验证脚本")
    print("=" * 50)

    results = []

    # 执行各项测试
    results.append(("翻译覆盖率", test_translation_coverage()))
    results.append(("编译状态", test_compilation()))
    results.append(("翻译文件", test_qm_file()))

    # 统计设备数量
    count_toolbox_devices()

    # 汇总结果
    print("\n" + "=" * 50)
    print("测试结果汇总:")

    passed = 0
    for test_name, result in results:
        status = "✓ 通过" if result else "✗ 失败"
        print(f"  {test_name}: {status}")
        if result:
            passed += 1

    print(f"\n总体状态: {passed}/{len(results)} 项测试通过")

    if passed == len(results):
        print("🎉 所有测试通过！环保岛工具箱更新成功！")
        return 0
    else:
        print("❌ 部分测试失败，请检查相关问题")
        return 1


if __name__ == "__main__":
    sys.exit(main())
