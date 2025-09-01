#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
更新新增环保岛设备的中文翻译
"""

import re

# 翻译映射表
translation_map = {
    # 脱硫设备
    "Oxidation Tank": "氧化槽",
    "Recirculation Pump": "再循环泵",
    "Mist Eliminator": "除雾器",
    "Slurry Agitator": "浆液搅拌器",

    # 脱硝设备
    "Urea Storage Tank": "尿素储存罐",
    "SCR Heater": "SCR加热器",
    "Reagent Dosing Pump": "试剂加药泵",
    "Reagent Mixing Tank": "试剂混合罐",

    # 除尘设备
    "Cyclone Separator": "旋风分离器",
    "Wet Scrubber": "湿式洗涤器",
    "Filter Bag": "滤袋",
    "Pulse Cleaning Valve": "脉冲清洗阀",
    "Screw Conveyor": "螺旋输送机",

    # 公用系统
    "Steam Generator": "蒸汽发生器",
    "Waste Water Tank": "废水储存罐",
    "Clarifier": "澄清器",
    "Neutralization Tank": "中和罐",
    "Sludge Pump": "污泥泵",

    # 监测仪表
    "CO Analyzer": "CO分析仪",
    "O2 Analyzer": "O2分析仪",
    "Opacity Meter": "不透明度计",
    "Level Transmitter": "液位变送器",
    "Differential Pressure Transmitter": "差压变送器",

    # 工艺设备
    "Process Equipment": "工艺设备",
    "Chemical Reactor": "化学反应器",
    "Gas-Liquid Separator": "气液分离器",
    "Process Filter": "工艺过滤器",
    "Crystallizer": "结晶器",
    "Centrifuge": "离心机",
    "Rotary Dryer": "回转干燥机",

    # 电气设备
    "Electrical Equipment": "电气设备",
    "Transformer": "变压器",
    "Motor Control Center": "电机控制中心",
    "Switchgear": "开关柜",
    "UPS System": "UPS系统",
    "Emergency Generator": "应急发电机"
}


def update_translations():
    """更新翻译文件"""
    ts_file = "translations/scada_designer_zh_CN.ts"

    try:
        with open(ts_file, 'r', encoding='utf-8') as f:
            content = f.read()

        # 更新翻译
        for english, chinese in translation_map.items():
            # 查找并替换翻译
            pattern = f'<source>{re.escape(english)}</source>\\s*<translation type="unfinished"></translation>'
            replacement = f'<source>{english}</source>\n        <translation>{chinese}</translation>'
            content = re.sub(pattern, replacement, content)

        # 保存更新后的文件
        with open(ts_file, 'w', encoding='utf-8') as f:
            f.write(content)

        print("翻译更新完成！")
        print(f"更新了 {len(translation_map)} 个设备的中文翻译")

        # 打印更新的翻译
        print("\n更新的翻译:")
        for english, chinese in translation_map.items():
            print(f"  {english} -> {chinese}")

    except Exception as e:
        print(f"更新翻译时出错: {e}")


if __name__ == "__main__":
    update_translations()
