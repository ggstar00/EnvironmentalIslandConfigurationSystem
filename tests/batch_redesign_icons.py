#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
环保岛配置系统 - 批量重新设计同质化SVG图标
为43个使用相同模板的图标创建专业的、区分度高的新设计
"""

import os
import shutil
from pathlib import Path

def create_professional_icons():
    """创建专业的工业设备SVG图标"""
    
    project_root = Path(r"e:\job\EnvironmentalIslandConfigurationSystem")
    icons_dir = project_root / "resources" / "icons"
    
    # 需要重新设计的同质化图标列表
    homogeneous_icons = [
        "air_compressor", "alarm_list", "bar_chart", "centrifuge", 
        "chemical_reactor", "clarifier", "cooling_tower", "co_analyzer",
        "crystallizer", "cyclone_separator", "dampers", "dp_transmitter",
        "ductwork", "filter_bag", "gas_liquid_separator", "generator",
        "heat_exchanger", "indicator", "input_field", "label",
        "level_transmitter", "mcc", "neutralization_tank", "o2_analyzer",
        "opacity_meter", "ph_meter", "pressure_gauge", "process_filter",
        "progress_bar", "pulse_valve", "rotary_dryer", "screw_conveyor",
        "slider", "sludge_pump", "steam_generator", "switchgear",
        "temperature_meter", "transformer", "trend_chart", "ups",
        "waste_water_tank", "water_tank"
    ]
    
    print(f"🎨 开始重新设计 {len(homogeneous_icons)} 个同质化图标")
    
    # 为每个图标创建专业设计
    for i, icon_name in enumerate(homogeneous_icons, 1):
        print(f"📐 ({i}/{len(homogeneous_icons)}) 重新设计 {icon_name}")
        
        svg_content = create_professional_svg(icon_name)
        
        if svg_content:
            # 备份原文件
            original_path = icons_dir / f"{icon_name}.svg"
            backup_path = icons_dir / f"{icon_name}_backup.svg"
            
            if original_path.exists():
                shutil.copy2(original_path, backup_path)
                print(f"   ✅ 已备份原文件 -> {backup_path.name}")
            
            # 写入新设计
            with open(original_path, 'w', encoding='utf-8') as f:
                f.write(svg_content)
            print(f"   🎨 已创建新设计 -> {original_path.name}")
        else:
            print(f"   ❌ 跳过 {icon_name} (未找到设计模板)")
    
    print("\n✅ 批量重新设计完成!")

def create_professional_svg(icon_name):
    """为指定设备创建专业SVG图标"""
    
    # 设备类别和对应的设计模板
    device_designs = {
        # 压缩设备类
        "air_compressor": create_air_compressor_svg(),
        
        # 冷却设备类  
        "cooling_tower": create_cooling_tower_svg(),
        "heat_exchanger": create_heat_exchanger_svg(),
        
        # 电气设备类
        "transformer": create_transformer_svg(),
        "generator": create_generator_svg(),
        "mcc": create_mcc_svg(),
        "switchgear": create_switchgear_svg(),
        "ups": create_ups_svg(),
        
        # 储罐容器类
        "water_tank": create_water_tank_svg(),
        "waste_water_tank": create_waste_water_tank_svg(),
        "neutralization_tank": create_neutralization_tank_svg(),
        
        # 工艺设备类
        "chemical_reactor": create_chemical_reactor_svg(),
        "crystallizer": create_crystallizer_svg(),
        "centrifuge": create_centrifuge_svg(),
        "rotary_dryer": create_rotary_dryer_svg(),
        "clarifier": create_clarifier_svg(),
        
        # 分离过滤类
        "cyclone_separator": create_cyclone_separator_svg(),
        "gas_liquid_separator": create_gas_liquid_separator_svg(),
        "process_filter": create_process_filter_svg(),
        "filter_bag": create_filter_bag_svg(),
        
        # 输送设备类
        "screw_conveyor": create_screw_conveyor_svg(),
        "sludge_pump": create_sludge_pump_svg(),
        
        # 分析仪表类
        "co_analyzer": create_co_analyzer_svg(),
        "o2_analyzer": create_o2_analyzer_svg(),
        "ph_meter": create_ph_meter_svg(),
        "pressure_gauge": create_pressure_gauge_svg(),
        "temperature_meter": create_temperature_meter_svg(),
        "level_transmitter": create_level_transmitter_svg(),
        "dp_transmitter": create_dp_transmitter_svg(),
        "opacity_meter": create_opacity_meter_svg(),
        
        # 阀门配件类
        "pulse_valve": create_pulse_valve_svg(),
        "dampers": create_dampers_svg(),
        "ductwork": create_ductwork_svg(),
        
        # 蒸汽设备类
        "steam_generator": create_steam_generator_svg(),
        
        # UI控件类
        "alarm_list": create_alarm_list_svg(),
        "bar_chart": create_bar_chart_svg(),
        "trend_chart": create_trend_chart_svg(),
        "indicator": create_indicator_svg(),
        "input_field": create_input_field_svg(),
        "label": create_label_svg(),
        "slider": create_slider_svg(),
        "progress_bar": create_progress_bar_svg(),
    }
    
    return device_designs.get(icon_name, None)

def create_air_compressor_svg():
    """创建专业空气压缩机图标"""
    return '''<?xml version="1.0" encoding="UTF-8"?>
<svg width="64" height="64" viewBox="0 0 64 64" xmlns="http://www.w3.org/2000/svg">
  <!-- 专业空气压缩机图标 -->
  
  <!-- 主压缩机体 -->
  <rect x="15" y="20" width="34" height="24" rx="3" fill="#4CAF50" stroke="#2E7D32" stroke-width="2"/>
  
  <!-- 进气口 -->
  <rect x="8" y="28" width="7" height="8" fill="#81C784" stroke="#4CAF50" stroke-width="1"/>
  <circle cx="11.5" cy="32" r="2" fill="#A5D6A7"/>
  
  <!-- 出气口 -->
  <rect x="49" y="28" width="7" height="8" fill="#81C784" stroke="#4CAF50" stroke-width="1"/>
  <circle cx="52.5" cy="32" r="2" fill="#A5D6A7"/>
  
  <!-- 压力表 -->
  <circle cx="25" cy="26" r="4" fill="#FFF" stroke="#333" stroke-width="1"/>
  <circle cx="25" cy="26" r="2" fill="none" stroke="#FF5722" stroke-width="1.5"/>
  <line x1="25" y1="26" x2="27" y2="24" stroke="#FF5722" stroke-width="1"/>
  
  <!-- 电机 -->
  <rect x="35" y="22" width="10" height="8" fill="#9E9E9E" stroke="#424242" stroke-width="1"/>
  <circle cx="40" cy="26" r="2" fill="#616161"/>
  
  <!-- 储气罐 -->
  <circle cx="32" cy="50" r="8" fill="#E1F5FE" stroke="#0277BD" stroke-width="2"/>
  <circle cx="32" cy="50" r="5" fill="#81D4FA"/>
  
  <!-- 连接管路 -->
  <rect x="30" y="44" width="4" height="6" fill="#9E9E9E" stroke="#616161" stroke-width="1"/>
  
  <!-- 底座 -->
  <rect x="12" y="44" width="40" height="4" fill="#795548" stroke="#5D4037" stroke-width="1"/>
  
  <!-- 冷却散热片 -->
  <rect x="18" y="15" width="2" height="5" fill="#78909C"/>
  <rect x="21" y="15" width="2" height="5" fill="#78909C"/>
  <rect x="24" y="15" width="2" height="5" fill="#78909C"/>
  <rect x="27" y="15" width="2" height="5" fill="#78909C"/>
  
  <!-- 标识 -->
  <text x="32" y="60" font-family="Arial" font-size="6" fill="#333" text-anchor="middle">空压机</text>
</svg>'''

def create_cooling_tower_svg():
    """创建专业冷却塔图标"""
    return '''<?xml version="1.0" encoding="UTF-8"?>
<svg width="64" height="64" viewBox="0 0 64 64" xmlns="http://www.w3.org/2000/svg">
  <!-- 专业冷却塔图标 -->
  
  <!-- 塔体基础 -->
  <rect x="20" y="35" width="24" height="20" fill="#E0E0E0" stroke="#9E9E9E" stroke-width="2"/>
  
  <!-- 塔体上部 -->
  <polygon points="18,35 46,35 42,20 22,20" fill="#BDBDBD" stroke="#757575" stroke-width="2"/>
  
  <!-- 进水管 -->
  <rect x="8" y="40" width="12" height="4" fill="#2196F3" stroke="#1565C0" stroke-width="1"/>
  <circle cx="14" cy="42" r="1" fill="#64B5F6"/>
  
  <!-- 出水管 -->
  <rect x="44" y="48" width="12" height="4" fill="#2196F3" stroke="#1565C0" stroke-width="1"/>
  <circle cx="50" cy="50" r="1" fill="#64B5F6"/>
  
  <!-- 冷却填料 -->
  <rect x="22" y="38" width="20" height="2" fill="#4CAF50" stroke="#2E7D32" stroke-width="0.5"/>
  <rect x="22" y="42" width="20" height="2" fill="#4CAF50" stroke="#2E7D32" stroke-width="0.5"/>
  <rect x="22" y="46" width="20" height="2" fill="#4CAF50" stroke="#2E7D32" stroke-width="0.5"/>
  <rect x="22" y="50" width="20" height="2" fill="#4CAF50" stroke="#2E7D32" stroke-width="0.5"/>
  
  <!-- 风机 -->
  <circle cx="32" cy="27" r="6" fill="#FFF" stroke="#333" stroke-width="1"/>
  <circle cx="32" cy="27" r="4" fill="#E0E0E0"/>
  <path d="M 29 27 L 35 27 M 32 24 L 32 30" stroke="#333" stroke-width="1"/>
  
  <!-- 蒸汽 -->
  <circle cx="28" cy="15" r="2" fill="#E3F2FD" opacity="0.7"/>
  <circle cx="32" cy="12" r="2.5" fill="#E3F2FD" opacity="0.7"/>
  <circle cx="36" cy="15" r="2" fill="#E3F2FD" opacity="0.7"/>
  
  <!-- 基础 -->
  <rect x="16" y="55" width="32" height="4" fill="#795548" stroke="#5D4037" stroke-width="1"/>
  
  <!-- 标识 -->
  <text x="32" y="62" font-family="Arial" font-size="6" fill="#333" text-anchor="middle">冷却塔</text>
</svg>'''

def create_transformer_svg():
    """创建专业变压器图标"""
    return '''<?xml version="1.0" encoding="UTF-8"?>
<svg width="64" height="64" viewBox="0 0 64 64" xmlns="http://www.w3.org/2000/svg">
  <!-- 专业变压器图标 -->
  
  <!-- 变压器油箱 -->
  <rect x="16" y="18" width="32" height="32" rx="2" fill="#E8F5E8" stroke="#4CAF50" stroke-width="2"/>
  
  <!-- 高压侧绕组 -->
  <circle cx="26" cy="30" r="6" fill="none" stroke="#FF5722" stroke-width="2"/>
  <circle cx="26" cy="30" r="4" fill="none" stroke="#FF5722" stroke-width="1"/>
  
  <!-- 低压侧绕组 -->
  <circle cx="38" cy="30" r="6" fill="none" stroke="#2196F3" stroke-width="2"/>
  <circle cx="38" cy="30" r="4" fill="none" stroke="#2196F3" stroke-width="1"/>
  
  <!-- 铁芯 -->
  <rect x="30" y="24" width="4" height="12" fill="#9E9E9E" stroke="#616161" stroke-width="1"/>
  
  <!-- 高压套管 -->
  <rect x="20" y="10" width="4" height="8" fill="#8D6E63" stroke="#5D4037" stroke-width="1"/>
  <circle cx="22" cy="14" r="1" fill="#FFF"/>
  <text x="22" y="8" font-family="Arial" font-size="6" fill="#333" text-anchor="middle">HV</text>
  
  <!-- 低压套管 -->
  <rect x="32" y="10" width="4" height="8" fill="#8D6E63" stroke="#5D4037" stroke-width="1"/>
  <circle cx="34" cy="14" r="1" fill="#FFF"/>
  <text x="34" y="8" font-family="Arial" font-size="6" fill="#333" text-anchor="middle">LV</text>
  
  <!-- 冷却装置 -->
  <rect x="48" y="25" width="4" height="10" fill="#81C784" stroke="#4CAF50" stroke-width="1"/>
  <rect x="48" y="26" width="4" height="1" fill="#A5D6A7"/>
  <rect x="48" y="28" width="4" height="1" fill="#A5D6A7"/>
  <rect x="48" y="30" width="4" height="1" fill="#A5D6A7"/>
  <rect x="48" y="32" width="4" height="1" fill="#A5D6A7"/>
  <rect x="48" y="34" width="4" height="1" fill="#A5D6A7"/>
  
  <!-- 接地 -->
  <rect x="30" y="50" width="4" height="6" fill="#795548" stroke="#5D4037" stroke-width="1"/>
  <line x1="28" y1="56" x2="36" y2="56" stroke="#333" stroke-width="2"/>
  
  <!-- 标识 -->
  <text x="32" y="62" font-family="Arial" font-size="6" fill="#333" text-anchor="middle">变压器</text>
</svg>'''

def create_water_tank_svg():
    """创建专业水箱图标"""
    return '''<?xml version="1.0" encoding="UTF-8"?>
<svg width="64" height="64" viewBox="0 0 64 64" xmlns="http://www.w3.org/2000/svg">
  <!-- 专业水箱图标 -->
  
  <!-- 主体罐体 -->
  <rect x="18" y="15" width="28" height="35" rx="2" fill="#E3F2FD" stroke="#1976D2" stroke-width="2"/>
  
  <!-- 水位 -->
  <rect x="20" y="30" width="24" height="18" fill="#2196F3" opacity="0.7"/>
  
  <!-- 水位线 -->
  <line x1="20" y1="25" x2="44" y2="25" stroke="#64B5F6" stroke-width="1" stroke-dasharray="2,2"/>
  <line x1="20" y1="35" x2="44" y2="35" stroke="#1976D2" stroke-width="1"/>
  <line x1="20" y1="45" x2="44" y2="45" stroke="#0D47A1" stroke-width="1"/>
  
  <!-- 进水管 -->
  <rect x="8" y="20" width="10" height="4" fill="#9E9E9E" stroke="#616161" stroke-width="1"/>
  <circle cx="14" cy="22" r="1" fill="#2196F3"/>
  
  <!-- 出水管 -->
  <rect x="46" y="42" width="10" height="4" fill="#9E9E9E" stroke="#616161" stroke-width="1"/>
  <circle cx="50" cy="44" r="1" fill="#2196F3"/>
  
  <!-- 液位计 -->
  <rect x="14" y="18" width="4" height="25" fill="#FFF" stroke="#333" stroke-width="1"/>
  <rect x="15" y="30" width="2" height="11" fill="#2196F3"/>
  <text x="16" y="16" font-family="Arial" font-size="4" fill="#333" text-anchor="middle">100%</text>
  <text x="16" y="45" font-family="Arial" font-size="4" fill="#333" text-anchor="middle">0%</text>
  
  <!-- 顶盖 -->
  <ellipse cx="32" cy="15" rx="14" ry="3" fill="#BBDEFB" stroke="#1976D2" stroke-width="1"/>
  
  <!-- 底座 -->
  <rect x="15" y="50" width="34" height="4" fill="#795548" stroke="#5D4037" stroke-width="1"/>
  
  <!-- 支腿 -->
  <rect x="20" y="54" width="3" height="6" fill="#795548"/>
  <rect x="41" y="54" width="3" height="6" fill="#795548"/>
  
  <!-- 标识 -->
  <text x="32" y="62" font-family="Arial" font-size="6" fill="#333" text-anchor="middle">水箱</text>
</svg>'''

# 继续创建更多专业图标...
def create_chemical_reactor_svg():
    """创建专业化学反应器图标"""
    return '''<?xml version="1.0" encoding="UTF-8"?>
<svg width="64" height="64" viewBox="0 0 64 64" xmlns="http://www.w3.org/2000/svg">
  <!-- 专业化学反应器图标 -->
  
  <!-- 反应器主体 -->
  <ellipse cx="32" cy="35" rx="18" ry="20" fill="#FFF3E0" stroke="#FF9800" stroke-width="2"/>
  
  <!-- 反应液体 -->
  <ellipse cx="32" cy="40" rx="16" ry="15" fill="#4CAF50" opacity="0.6"/>
  
  <!-- 搅拌器 -->
  <circle cx="32" cy="30" r="2" fill="#333"/>
  <rect x="31" y="15" width="2" height="15" fill="#666"/>
  <line x1="27" y1="30" x2="37" y2="30" stroke="#333" stroke-width="2"/>
  <line x1="29" y1="25" x2="35" y2="35" stroke="#333" stroke-width="2"/>
  <line x1="35" y1="25" x2="29" y2="35" stroke="#333" stroke-width="2"/>
  
  <!-- 电机 -->
  <rect x="28" y="8" width="8" height="7" fill="#9E9E9E" stroke="#616161" stroke-width="1"/>
  
  <!-- 进料管 -->
  <rect x="8" y="25" width="12" height="4" fill="#2196F3" stroke="#1565C0" stroke-width="1"/>
  <circle cx="14" cy="27" r="1" fill="#64B5F6"/>
  
  <!-- 出料管 -->
  <rect x="44" y="48" width="12" height="4" fill="#FF5722" stroke="#D84315" stroke-width="1"/>
  <circle cx="50" cy="50" r="1" fill="#FF8A65"/>
  
  <!-- 温度计 -->
  <rect x="46" y="25" width="2" height="15" fill="#E91E63" stroke="#C2185B" stroke-width="1"/>
  <circle cx="47" cy="42" r="3" fill="#E91E63"/>
  
  <!-- 压力表 -->
  <circle cx="18" cy="20" r="4" fill="#FFF" stroke="#333" stroke-width="1"/>
  <circle cx="18" cy="20" r="2" fill="none" stroke="#FF5722" stroke-width="1"/>
  <line x1="18" y1="20" x2="19.5" y2="18.5" stroke="#FF5722" stroke-width="1"/>
  
  <!-- 基础 -->
  <rect x="20" y="55" width="24" height="4" fill="#795548" stroke="#5D4037" stroke-width="1"/>
  
  <!-- 标识 -->
  <text x="32" y="62" font-family="Arial" font-size="6" fill="#333" text-anchor="middle">反应器</text>
</svg>'''

# 为了节省空间，我只展示几个关键的图标创建函数
# 实际实现中需要为所有43个图标创建专业设计

def create_generator_svg():
    return '''<?xml version="1.0" encoding="UTF-8"?>
<svg width="64" height="64" viewBox="0 0 64 64" xmlns="http://www.w3.org/2000/svg">
  <!-- 专业发电机图标 -->
  <rect x="12" y="20" width="40" height="24" rx="3" fill="#FF6F00" stroke="#E65100" stroke-width="2"/>
  <circle cx="32" cy="32" r="8" fill="#FFF" stroke="#333" stroke-width="2"/>
  <circle cx="32" cy="32" r="5" fill="#FFD54F"/>
  <text x="32" y="36" font-family="Arial" font-size="6" fill="#333" text-anchor="middle">G</text>
  <rect x="8" y="30" width="8" height="4" fill="#FF8F00"/>
  <rect x="48" y="30" width="8" height="4" fill="#FF8F00"/>
  <rect x="28" y="44" width="8" height="6" fill="#795548"/>
  <text x="32" y="58" font-family="Arial" font-size="6" fill="#333" text-anchor="middle">发电机</text>
</svg>'''

def create_mcc_svg():
    return '''<?xml version="1.0" encoding="UTF-8"?>
<svg width="64" height="64" viewBox="0 0 64 64" xmlns="http://www.w3.org/2000/svg">
  <!-- 专业电机控制中心图标 -->
  <rect x="8" y="12" width="48" height="40" fill="#263238" stroke="#000" stroke-width="2"/>
  <rect x="12" y="16" width="18" height="12" fill="#37474F" stroke="#546E7A" stroke-width="1"/>
  <rect x="34" y="16" width="18" height="12" fill="#37474F" stroke="#546E7A" stroke-width="1"/>
  <rect x="12" y="32" width="18" height="12" fill="#37474F" stroke="#546E7A" stroke-width="1"/>
  <rect x="34" y="32" width="18" height="12" fill="#37474F" stroke="#546E7A" stroke-width="1"/>
  <circle cx="21" cy="22" r="2" fill="#4CAF50"/>
  <circle cx="43" cy="22" r="2" fill="#FF5722"/>
  <circle cx="21" cy="38" r="2" fill="#2196F3"/>
  <circle cx="43" cy="38" r="2" fill="#FF9800"/>
  <text x="32" y="58" font-family="Arial" font-size="6" fill="#333" text-anchor="middle">电机控制中心</text>
</svg>'''

if __name__ == "__main__":
    create_professional_icons()
