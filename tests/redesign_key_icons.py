#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
环保岛配置系统 - 重新设计关键同质化SVG图标
重新设计最关键的几个图标作为示例
"""

import os
import shutil
from pathlib import Path

def redesign_key_icons():
    """重新设计关键的同质化图标"""
    
    project_root = Path(r"e:\job\EnvironmentalIslandConfigurationSystem")
    icons_dir = project_root / "resources" / "icons"
    
    # 关键图标和对应的新设计
    key_icons = {
        "air_compressor": create_air_compressor_svg(),
        "cooling_tower": create_cooling_tower_svg(),
        "transformer": create_transformer_svg(),
        "water_tank": create_water_tank_svg(),
        "chemical_reactor": create_chemical_reactor_svg(),
        "generator": create_generator_svg(),
        "mcc": create_mcc_svg(),
        "pressure_gauge": create_pressure_gauge_svg(),
        "temperature_meter": create_temperature_meter_svg(),
        "heat_exchanger": create_heat_exchanger_svg()
    }
    
    print(f"🎨 重新设计 {len(key_icons)} 个关键同质化图标")
    
    for i, (icon_name, svg_content) in enumerate(key_icons.items(), 1):
        print(f"📐 ({i}/{len(key_icons)}) 重新设计 {icon_name}")
        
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
    
    print("\n✅ 关键图标重新设计完成!")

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

def create_generator_svg():
    """创建专业发电机图标"""
    return '''<?xml version="1.0" encoding="UTF-8"?>
<svg width="64" height="64" viewBox="0 0 64 64" xmlns="http://www.w3.org/2000/svg">
  <!-- 专业发电机图标 -->
  
  <!-- 主体外壳 -->
  <rect x="12" y="20" width="40" height="24" rx="3" fill="#FF6F00" stroke="#E65100" stroke-width="2"/>
  
  <!-- 发电机转子 -->
  <circle cx="32" cy="32" r="8" fill="#FFF" stroke="#333" stroke-width="2"/>
  <circle cx="32" cy="32" r="5" fill="#FFD54F"/>
  <text x="32" y="36" font-family="Arial" font-size="8" fill="#333" text-anchor="middle" font-weight="bold">G</text>
  
  <!-- 进气管 -->
  <rect x="8" y="30" width="8" height="4" fill="#FF8F00" stroke="#F57C00" stroke-width="1"/>
  
  <!-- 排气管 -->
  <rect x="48" y="30" width="8" height="4" fill="#FF8F00" stroke="#F57C00" stroke-width="1"/>
  
  <!-- 控制面板 -->
  <rect x="15" y="23" width="12" height="6" fill="#263238" stroke="#000" stroke-width="1"/>
  <circle cx="18" cy="26" r="1" fill="#4CAF50"/>
  <circle cx="21" cy="26" r="1" fill="#FF5722"/>
  <circle cx="24" cy="26" r="1" fill="#2196F3"/>
  
  <!-- 电压表 -->
  <circle cx="42" cy="26" r="3" fill="#FFF" stroke="#333" stroke-width="1"/>
  <text x="42" y="28" font-family="Arial" font-size="4" fill="#333" text-anchor="middle">V</text>
  
  <!-- 基础 -->
  <rect x="28" y="44" width="8" height="6" fill="#795548" stroke="#5D4037" stroke-width="1"/>
  
  <!-- 防震垫 -->
  <rect x="10" y="44" width="6" height="3" fill="#616161"/>
  <rect x="48" y="44" width="6" height="3" fill="#616161"/>
  
  <!-- 标识 -->
  <text x="32" y="58" font-family="Arial" font-size="6" fill="#333" text-anchor="middle">发电机</text>
</svg>'''

def create_mcc_svg():
    """创建专业电机控制中心图标"""
    return '''<?xml version="1.0" encoding="UTF-8"?>
<svg width="64" height="64" viewBox="0 0 64 64" xmlns="http://www.w3.org/2000/svg">
  <!-- 专业电机控制中心图标 -->
  
  <!-- 主柜体 -->
  <rect x="8" y="12" width="48" height="40" fill="#263238" stroke="#000" stroke-width="2"/>
  
  <!-- 分隔条 -->
  <rect x="8" y="28" width="48" height="2" fill="#37474F"/>
  
  <!-- 上排控制单元 -->
  <rect x="12" y="16" width="18" height="10" fill="#37474F" stroke="#546E7A" stroke-width="1"/>
  <rect x="34" y="16" width="18" height="10" fill="#37474F" stroke="#546E7A" stroke-width="1"/>
  
  <!-- 下排控制单元 -->
  <rect x="12" y="32" width="18" height="16" fill="#37474F" stroke="#546E7A" stroke-width="1"/>
  <rect x="34" y="32" width="18" height="16" fill="#37474F" stroke="#546E7A" stroke-width="1"/>
  
  <!-- 状态指示灯 -->
  <circle cx="21" cy="21" r="2" fill="#4CAF50"/>
  <circle cx="43" cy="21" r="2" fill="#FF5722"/>
  <circle cx="21" cy="36" r="2" fill="#2196F3"/>
  <circle cx="43" cy="36" r="2" fill="#FF9800"/>
  
  <!-- 控制按钮 -->
  <rect x="18" y="40" width="6" height="3" fill="#607D8B" stroke="#455A64" stroke-width="1"/>
  <rect x="40" y="40" width="6" height="3" fill="#607D8B" stroke="#455A64" stroke-width="1"/>
  
  <!-- 电流表 -->
  <circle cx="21" cy="44" r="2" fill="#FFF" stroke="#333" stroke-width="1"/>
  <text x="21" y="46" font-family="Arial" font-size="3" fill="#333" text-anchor="middle">A</text>
  
  <circle cx="43" cy="44" r="2" fill="#FFF" stroke="#333" stroke-width="1"/>
  <text x="43" y="46" font-family="Arial" font-size="3" fill="#333" text-anchor="middle">A</text>
  
  <!-- 铭牌 -->
  <rect x="25" y="18" width="14" height="6" fill="#FFF" stroke="#333" stroke-width="1"/>
  <text x="32" y="22" font-family="Arial" font-size="4" fill="#333" text-anchor="middle">MCC</text>
  
  <!-- 标识 -->
  <text x="32" y="58" font-family="Arial" font-size="6" fill="#333" text-anchor="middle">电机控制中心</text>
</svg>'''

def create_pressure_gauge_svg():
    """创建专业压力表图标"""
    return '''<?xml version="1.0" encoding="UTF-8"?>
<svg width="64" height="64" viewBox="0 0 64 64" xmlns="http://www.w3.org/2000/svg">
  <!-- 专业压力表图标 -->
  
  <!-- 表盘外壳 -->
  <circle cx="32" cy="32" r="20" fill="#E8EAF6" stroke="#3F51B5" stroke-width="3"/>
  
  <!-- 表盘面 -->
  <circle cx="32" cy="32" r="16" fill="#FFF" stroke="#9E9E9E" stroke-width="1"/>
  
  <!-- 刻度线 -->
  <line x1="32" y1="16" x2="32" y2="20" stroke="#333" stroke-width="2"/>
  <line x1="48" y1="32" x2="44" y2="32" stroke="#333" stroke-width="2"/>
  <line x1="32" y1="48" x2="32" y2="44" stroke="#333" stroke-width="2"/>
  <line x1="16" y1="32" x2="20" y2="32" stroke="#333" stroke-width="2"/>
  
  <!-- 次要刻度线 -->
  <line x1="44.1" y1="20.1" x2="42.2" y2="21.8" stroke="#666" stroke-width="1"/>
  <line x1="44.1" y1="43.9" x2="42.2" y2="42.2" stroke="#666" stroke-width="1"/>
  <line x1="20.1" y1="19.9" x2="21.8" y2="21.8" stroke="#666" stroke-width="1"/>
  <line x1="19.9" y1="44.1" x2="21.8" y2="42.2" stroke="#666" stroke-width="1"/>
  
  <!-- 压力指针 -->
  <line x1="32" y1="32" x2="40" y2="26" stroke="#FF5722" stroke-width="3"/>
  <circle cx="32" cy="32" r="2" fill="#FF5722"/>
  
  <!-- 数值标记 -->
  <text x="32" y="22" font-family="Arial" font-size="6" fill="#333" text-anchor="middle">10</text>
  <text x="42" y="36" font-family="Arial" font-size="6" fill="#333" text-anchor="middle">5</text>
  <text x="32" y="46" font-family="Arial" font-size="6" fill="#333" text-anchor="middle">0</text>
  <text x="22" y="36" font-family="Arial" font-size="6" fill="#333" text-anchor="middle">15</text>
  
  <!-- 单位标识 -->
  <text x="32" y="40" font-family="Arial" font-size="4" fill="#666" text-anchor="middle">MPa</text>
  
  <!-- 连接管 -->
  <rect x="30" y="52" width="4" height="8" fill="#9E9E9E" stroke="#616161" stroke-width="1"/>
  
  <!-- 标识 -->
  <text x="32" y="62" font-family="Arial" font-size="6" fill="#333" text-anchor="middle">压力表</text>
</svg>'''

def create_temperature_meter_svg():
    """创建专业温度计图标"""
    return '''<?xml version="1.0" encoding="UTF-8"?>
<svg width="64" height="64" viewBox="0 0 64 64" xmlns="http://www.w3.org/2000/svg">
  <!-- 专业温度计图标 -->
  
  <!-- 温度计主体 -->
  <rect x="28" y="15" width="8" height="35" rx="4" fill="#E8F5E8" stroke="#4CAF50" stroke-width="2"/>
  
  <!-- 温度计底部球形 -->
  <circle cx="32" cy="45" r="8" fill="#FF5722" stroke="#D84315" stroke-width="2"/>
  
  <!-- 温度液柱 -->
  <rect x="30" y="18" width="4" height="27" fill="#FF5722"/>
  
  <!-- 刻度线 -->
  <line x1="25" y1="20" x2="28" y2="20" stroke="#333" stroke-width="1"/>
  <line x1="25" y1="25" x2="28" y2="25" stroke="#333" stroke-width="1"/>
  <line x1="25" y1="30" x2="28" y2="30" stroke="#333" stroke-width="1"/>
  <line x1="25" y1="35" x2="28" y2="35" stroke="#333" stroke-width="1"/>
  <line x1="25" y1="40" x2="28" y2="40" stroke="#333" stroke-width="1"/>
  
  <!-- 温度数值 -->
  <text x="22" y="23" font-family="Arial" font-size="5" fill="#333" text-anchor="middle">100</text>
  <text x="22" y="28" font-family="Arial" font-size="5" fill="#333" text-anchor="middle">80</text>
  <text x="22" y="33" font-family="Arial" font-size="5" fill="#333" text-anchor="middle">60</text>
  <text x="22" y="38" font-family="Arial" font-size="5" fill="#333" text-anchor="middle">40</text>
  <text x="22" y="43" font-family="Arial" font-size="5" fill="#333" text-anchor="middle">20</text>
  
  <!-- 单位标识 -->
  <text x="40" y="28" font-family="Arial" font-size="6" fill="#333" text-anchor="middle">°C</text>
  
  <!-- 显示面板 -->
  <rect x="38" y="32" width="16" height="8" fill="#263238" stroke="#000" stroke-width="1"/>
  <text x="46" y="37" font-family="Arial" font-size="6" fill="#4CAF50" text-anchor="middle">85.2</text>
  
  <!-- 传感器探头 -->
  <rect x="30" y="53" width="4" height="6" fill="#9E9E9E" stroke="#616161" stroke-width="1"/>
  
  <!-- 标识 -->
  <text x="32" y="62" font-family="Arial" font-size="6" fill="#333" text-anchor="middle">温度计</text>
</svg>'''

def create_heat_exchanger_svg():
    """创建专业换热器图标"""
    return '''<?xml version="1.0" encoding="UTF-8"?>
<svg width="64" height="64" viewBox="0 0 64 64" xmlns="http://www.w3.org/2000/svg">
  <!-- 专业换热器图标 -->
  
  <!-- 主体外壳 -->
  <rect x="12" y="25" width="40" height="18" rx="2" fill="#E3F2FD" stroke="#1976D2" stroke-width="2"/>
  
  <!-- 热侧进口 -->
  <rect x="8" y="28" width="8" height="4" fill="#FF5722" stroke="#D84315" stroke-width="1"/>
  <circle cx="12" cy="30" r="1" fill="#FF8A65"/>
  <text x="4" y="31" font-family="Arial" font-size="4" fill="#FF5722">热</text>
  
  <!-- 热侧出口 -->
  <rect x="48" y="36" width="8" height="4" fill="#FF5722" stroke="#D84315" stroke-width="1"/>
  <circle cx="52" cy="38" r="1" fill="#FF8A65"/>
  
  <!-- 冷侧进口 -->
  <rect x="8" y="36" width="8" height="4" fill="#2196F3" stroke="#1565C0" stroke-width="1"/>
  <circle cx="12" cy="38" r="1" fill="#64B5F6"/>
  <text x="4" y="39" font-family="Arial" font-size="4" fill="#2196F3">冷</text>
  
  <!-- 冷侧出口 -->
  <rect x="48" y="28" width="8" height="4" fill="#2196F3" stroke="#1565C0" stroke-width="1"/>
  <circle cx="52" cy="30" r="1" fill="#64B5F6"/>
  
  <!-- 换热管束 -->
  <line x1="16" y1="28" x2="48" y2="28" stroke="#9E9E9E" stroke-width="1"/>
  <line x1="16" y1="31" x2="48" y2="31" stroke="#9E9E9E" stroke-width="1"/>
  <line x1="16" y1="34" x2="48" y2="34" stroke="#9E9E9E" stroke-width="1"/>
  <line x1="16" y1="37" x2="48" y2="37" stroke="#9E9E9E" stroke-width="1"/>
  <line x1="16" y1="40" x2="48" y2="40" stroke="#9E9E9E" stroke-width="1"/>
  
  <!-- 支撑架 -->
  <rect x="28" y="43" width="8" height="4" fill="#795548" stroke="#5D4037" stroke-width="1"/>
  <rect x="24" y="47" width="16" height="2" fill="#795548"/>
  
  <!-- 温度指示 -->
  <circle cx="20" cy="22" r="3" fill="#FF5722" opacity="0.7"/>
  <text x="20" y="24" font-family="Arial" font-size="4" fill="#FFF" text-anchor="middle">H</text>
  
  <circle cx="44" cy="22" r="3" fill="#2196F3" opacity="0.7"/>
  <text x="44" y="24" font-family="Arial" font-size="4" fill="#FFF" text-anchor="middle">C</text>
  
  <!-- 标识 -->
  <text x="32" y="58" font-family="Arial" font-size="6" fill="#333" text-anchor="middle">换热器</text>
</svg>'''

if __name__ == "__main__":
    redesign_key_icons()
