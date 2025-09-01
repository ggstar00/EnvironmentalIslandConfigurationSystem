#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
MQTT反向控制脚本示例
用于接收MQTT消息并控制SCADA系统中的设备
"""

import json
import time
import logging
from typing import Dict, Any, Optional
from dataclasses import dataclass


@dataclass
class ControlCommand:
    """控制命令数据类"""
    device_id: str
    command: str
    value: Any
    timestamp: float
    user: str = "system"
    priority: int = 1


class MqttControlProcessor:
    """MQTT控制处理器"""

    def __init__(self):
        self.setup_logging()
        self.command_history = []
        self.max_history = 100

        # 设备映射表：MQTT设备ID -> SCADA标签名
        self.device_mapping = {
            'pump_001': 'Pump_Control',
            'valve_001': 'Valve_Position',
            'heater_001': 'Heater_Setpoint',
            'motor_001': 'Motor_Speed',
            'alarm_001': 'Alarm_Reset'
        }

        # 命令验证规则
        self.validation_rules = {
            'pump_001': {
                'commands': ['start', 'stop', 'speed'],
                'value_range': {'speed': (0, 100)}
            },
            'valve_001': {
                'commands': ['open', 'close', 'position'],
                'value_range': {'position': (0, 100)}
            },
            'heater_001': {
                'commands': ['setpoint'],
                'value_range': {'setpoint': (0, 200)}
            },
            'motor_001': {
                'commands': ['start', 'stop', 'speed', 'reverse'],
                'value_range': {'speed': (0, 3000)}
            }
        }

    def setup_logging(self):
        """设置日志记录"""
        logging.basicConfig(
            level=logging.INFO,
            format='%(asctime)s - %(levelname)s - %(message)s',
            handlers=[
                logging.FileHandler('mqtt_control.log'),
                logging.StreamHandler()
            ]
        )
        self.logger = logging.getLogger(__name__)

    def process_mqtt_message(self, topic: str, payload: Dict[str, Any]) -> Dict[str, Any]:
        """
        处理MQTT消息

        Args:
            topic: MQTT主题
            payload: 消息负载

        Returns:
            处理结果和要写入SCADA的数据
        """
        try:
            self.logger.info(f"收到MQTT消息 - 主题: {topic}, 负载: {payload}")

            # 解析消息
            command = self.parse_message(payload)
            if not command:
                return self.create_error_response("消息格式无效")

            # 验证命令
            validation_result = self.validate_command(command)
            if not validation_result['valid']:
                return self.create_error_response(validation_result['error'])

            # 执行命令
            execution_result = self.execute_command(command)

            # 记录到历史
            self.add_to_history(command, execution_result)

            return execution_result

        except Exception as e:
            self.logger.error(f"处理MQTT消息时发生错误: {str(e)}")
            return self.create_error_response(f"处理错误: {str(e)}")

    def parse_message(self, payload: Dict[str, Any]) -> Optional[ControlCommand]:
        """解析MQTT消息为控制命令"""
        try:
            required_fields = ['device_id', 'command']
            for field in required_fields:
                if field not in payload:
                    self.logger.error(f"缺少必要字段: {field}")
                    return None

            command = ControlCommand(
                device_id=payload['device_id'],
                command=payload['command'],
                value=payload.get('value'),
                timestamp=payload.get('timestamp', time.time()),
                user=payload.get('user', 'mqtt_user'),
                priority=payload.get('priority', 1)
            )

            return command

        except Exception as e:
            self.logger.error(f"解析消息失败: {str(e)}")
            return None

    def validate_command(self, command: ControlCommand) -> Dict[str, Any]:
        """验证控制命令"""
        result = {'valid': True, 'error': ''}

        # 检查设备是否存在
        if command.device_id not in self.device_mapping:
            result['valid'] = False
            result['error'] = f"未知设备: {command.device_id}"
            return result

        # 检查命令是否支持
        if command.device_id in self.validation_rules:
            rules = self.validation_rules[command.device_id]

            if command.command not in rules['commands']:
                result['valid'] = False
                result['error'] = f"设备 {command.device_id} 不支持命令: {command.command}"
                return result

            # 检查值范围
            if command.command in rules.get('value_range', {}):
                value_range = rules['value_range'][command.command]
                if command.value is not None:
                    if not (value_range[0] <= command.value <= value_range[1]):
                        result['valid'] = False
                        result['error'] = f"值 {command.value} 超出范围 {value_range}"
                        return result

        # 检查时间戳有效性
        current_time = time.time()
        if abs(command.timestamp - current_time) > 300:  # 5分钟超时
            result['valid'] = False
            result['error'] = "命令时间戳过期"
            return result

        return result

    def execute_command(self, command: ControlCommand) -> Dict[str, Any]:
        """执行控制命令"""
        try:
            # 获取SCADA标签名
            scada_tag = self.device_mapping[command.device_id]

            # 根据命令类型转换值
            scada_value = self.convert_command_value(command)

            # 准备写入SCADA系统的数据
            scada_data = {
                scada_tag: scada_value
            }

            # 如果是复杂命令，可能需要写入多个标签
            additional_data = self.get_additional_data(command)
            scada_data.update(additional_data)

            result = {
                'success': True,
                'device_id': command.device_id,
                'command': command.command,
                'scada_data': scada_data,
                'message': f"成功执行命令: {command.command} 设备: {command.device_id}",
                'timestamp': time.time()
            }

            self.logger.info(f"命令执行成功: {result}")
            return result

        except Exception as e:
            self.logger.error(f"执行命令失败: {str(e)}")
            return self.create_error_response(f"执行失败: {str(e)}")

    def convert_command_value(self, command: ControlCommand) -> Any:
        """将MQTT命令值转换为SCADA值"""
        device_id = command.device_id
        cmd = command.command
        value = command.value

        # 泵控制
        if device_id == 'pump_001':
            if cmd == 'start':
                return True
            elif cmd == 'stop':
                return False
            elif cmd == 'speed':
                return value

        # 阀门控制
        elif device_id == 'valve_001':
            if cmd == 'open':
                return 100.0
            elif cmd == 'close':
                return 0.0
            elif cmd == 'position':
                return float(value)

        # 加热器控制
        elif device_id == 'heater_001':
            if cmd == 'setpoint':
                return float(value)

        # 电机控制
        elif device_id == 'motor_001':
            if cmd == 'start':
                return True
            elif cmd == 'stop':
                return False
            elif cmd == 'speed':
                return value
            elif cmd == 'reverse':
                return -abs(value) if value else 0

        # 报警复位
        elif device_id == 'alarm_001':
            return True

        return value

    def get_additional_data(self, command: ControlCommand) -> Dict[str, Any]:
        """获取命令相关的附加数据"""
        additional = {}

        # 为某些命令添加状态标签
        if command.device_id == 'pump_001' and command.command in ['start', 'stop']:
            additional['Pump_Command_Time'] = time.time()
            additional['Pump_Command_User'] = command.user

        elif command.device_id == 'valve_001':
            additional['Valve_Command_Time'] = time.time()
            additional['Valve_Command_User'] = command.user

        elif command.device_id == 'motor_001':
            additional['Motor_Command_Time'] = time.time()
            additional['Motor_Command_User'] = command.user

        return additional

    def add_to_history(self, command: ControlCommand, result: Dict[str, Any]):
        """添加到命令历史"""
        history_entry = {
            'command': command,
            'result': result,
            'timestamp': time.time()
        }

        self.command_history.append(history_entry)

        # 保持历史记录大小
        if len(self.command_history) > self.max_history:
            self.command_history = self.command_history[-self.max_history:]

    def create_error_response(self, error_message: str) -> Dict[str, Any]:
        """创建错误响应"""
        return {
            'success': False,
            'error': error_message,
            'scada_data': {},
            'timestamp': time.time()
        }

    def get_command_history(self, device_id: str = None, limit: int = 10) -> list:
        """获取命令历史"""
        history = self.command_history

        if device_id:
            history = [
                h for h in history if h['command'].device_id == device_id]

        return history[-limit:]

# SCADA系统调用的主函数


def process_mqtt_control(topic: str, message: Dict[str, Any]) -> Dict[str, Any]:
    """
    SCADA系统调用的主函数

    Args:
        topic: MQTT主题
        message: MQTT消息内容

    Returns:
        包含要写入SCADA的数据和处理结果
    """
    processor = MqttControlProcessor()
    return processor.process_mqtt_message(topic, message)


def test_mqtt_control():
    """测试MQTT控制功能"""
    # 测试消息
    test_messages = [
        {
            'topic': 'scada/control/pump',
            'message': {
                'device_id': 'pump_001',
                'command': 'start',
                'user': 'operator1',
                'timestamp': time.time()
            }
        },
        {
            'topic': 'scada/control/valve',
            'message': {
                'device_id': 'valve_001',
                'command': 'position',
                'value': 75.0,
                'user': 'operator2',
                'timestamp': time.time()
            }
        },
        {
            'topic': 'scada/control/heater',
            'message': {
                'device_id': 'heater_001',
                'command': 'setpoint',
                'value': 150.0,
                'user': 'system',
                'timestamp': time.time()
            }
        }
    ]

    processor = MqttControlProcessor()

    for test in test_messages:
        print(f"\n测试消息: {test['topic']}")
        print(
            f"输入: {json.dumps(test['message'], indent=2, ensure_ascii=False)}")

        result = processor.process_mqtt_message(test['topic'], test['message'])
        print(f"输出: {json.dumps(result, indent=2, ensure_ascii=False)}")


if __name__ == '__main__':
    test_mqtt_control()
