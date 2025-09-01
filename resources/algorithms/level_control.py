#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
液位控制算法示例
用于演示SCADA系统中的Python算法集成
"""

import json
import time
import math
from typing import Dict, Any, Union


class LevelControlAlgorithm:
    """液位控制算法类"""

    def __init__(self):
        self.setpoint = 5.0  # 目标液位 (m)
        self.kp = 1.2        # 比例增益
        self.ki = 0.1        # 积分增益
        self.kd = 0.05       # 微分增益

        self.integral = 0.0
        self.last_error = 0.0
        self.last_time = time.time()

    def pid_control(self, current_level: float, setpoint: float = None) -> Dict[str, Any]:
        """
        PID控制算法

        Args:
            current_level: 当前液位
            setpoint: 目标液位（可选）

        Returns:
            控制输出和状态信息
        """
        if setpoint is not None:
            self.setpoint = setpoint

        current_time = time.time()
        dt = current_time - self.last_time

        if dt <= 0:
            dt = 0.01  # 避免除零错误

        # 计算误差
        error = self.setpoint - current_level

        # 比例项
        proportional = self.kp * error

        # 积分项
        self.integral += error * dt
        integral = self.ki * self.integral

        # 微分项
        derivative = self.kd * (error - self.last_error) / dt

        # PID输出
        output = proportional + integral + derivative

        # 输出限制 (0-100%)
        output = max(0, min(100, output))

        # 更新历史值
        self.last_error = error
        self.last_time = current_time

        return {
            'pump_speed': output,
            'error': error,
            'proportional': proportional,
            'integral': integral,
            'derivative': derivative,
            'setpoint': self.setpoint,
            'timestamp': current_time
        }

    def safety_check(self, current_level: float, pump_status: bool) -> Dict[str, Any]:
        """
        安全检查算法

        Args:
            current_level: 当前液位
            pump_status: 泵状态

        Returns:
            安全状态和建议操作
        """
        result = {
            'safe': True,
            'warnings': [],
            'actions': [],
            'emergency_stop': False
        }

        # 高液位检查
        if current_level > 9.0:
            result['safe'] = False
            result['warnings'].append('液位过高，存在溢出风险')
            result['actions'].append('stop_pump')
            if current_level > 9.5:
                result['emergency_stop'] = True
                result['actions'].append('emergency_stop')

        # 低液位检查
        elif current_level < 0.5:
            result['warnings'].append('液位过低，泵可能空转')
            if pump_status:
                result['actions'].append('stop_pump')

        # 泵状态检查
        if pump_status and current_level > 8.5:
            result['warnings'].append('液位较高时泵仍在运行')
            result['actions'].append('reduce_pump_speed')

        return result


def main(inputs: Dict[str, Any]) -> Dict[str, Any]:
    """
    主算法入口函数
    SCADA系统会调用此函数，传入输入数据并期望返回输出数据

    Args:
        inputs: 输入数据字典，包含来自SCADA系统的实时数据

    Returns:
        输出数据字典，包含算法计算结果
    """
    try:
        # 创建算法实例
        controller = LevelControlAlgorithm()

        # 从输入中提取数据
        current_level = inputs.get('Tank_Level', 0.0)
        pump_status = inputs.get('Pump_Status', False)
        setpoint = inputs.get('Level_Setpoint', 5.0)
        temperature = inputs.get('Temperature', 25.0)

        # 执行PID控制
        control_result = controller.pid_control(current_level, setpoint)

        # 执行安全检查
        safety_result = controller.safety_check(current_level, pump_status)

        # 温度补偿 (可选的高级功能)
        temp_factor = 1.0 + (temperature - 25.0) * 0.001  # 温度系数
        compensated_speed = control_result['pump_speed'] * temp_factor
        compensated_speed = max(0, min(100, compensated_speed))

        # 准备输出数据
        outputs = {
            # 控制输出
            'Pump_Speed_Command': compensated_speed,
            'Level_Error': control_result['error'],
            'Control_Mode': 'AUTO' if safety_result['safe'] else 'MANUAL',

            # 状态信息
            'Algorithm_Status': 'OK' if safety_result['safe'] else 'WARNING',
            'Safety_Status': safety_result['safe'],
            'Warnings': '; '.join(safety_result['warnings']),
            'Recommended_Actions': '; '.join(safety_result['actions']),

            # 调试信息
            'PID_P': control_result['proportional'],
            'PID_I': control_result['integral'],
            'PID_D': control_result['derivative'],
            'Temperature_Factor': temp_factor,

            # 时间戳
            'Calculation_Time': time.time(),
            'Algorithm_Version': '1.0.0'
        }

        return outputs

    except Exception as e:
        # 错误处理
        return {
            'Algorithm_Status': 'ERROR',
            'Error_Message': str(e),
            'Pump_Speed_Command': 0.0,  # 安全停止
            'Control_Mode': 'MANUAL',
            'Calculation_Time': time.time()
        }


def test_algorithm():
    """测试算法函数"""
    # 模拟输入数据
    test_inputs = {
        'Tank_Level': 3.5,
        'Pump_Status': True,
        'Level_Setpoint': 5.0,
        'Temperature': 28.5
    }

    print("测试输入数据:")
    print(json.dumps(test_inputs, indent=2, ensure_ascii=False))

    # 执行算法
    result = main(test_inputs)

    print("\n算法输出结果:")
    print(json.dumps(result, indent=2, ensure_ascii=False))


if __name__ == '__main__':
    # 如果直接运行此脚本，执行测试
    test_algorithm()
