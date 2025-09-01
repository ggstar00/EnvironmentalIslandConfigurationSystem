# 工业组态监控系统 (Industrial SCADA System)

基于Qt 6.7开发的跨平台工业组态监控软件，主要服务于电力和钢铁行业的工业自动化监控需求。

## 系统特性

### 核心功能模块

1. **组态设计器 (HMI Designer)**

   - 图形化界面设计：拖拽式组件库（仪表、按钮、管道、设备图标等）
   - 动态绑定：控件属性与数据点关联
   - 动画效果：支持旋转、闪烁、颜色变化等
   - 多分辨率适配：支持不同屏幕尺寸
   - 模板库：预设电力/钢铁行业常用画面模板
2. **实时数据通讯**

   - 协议支持：Modbus TCP/RTU、OPC UA、IEC 61850、Profinet等
   - 驱动管理：可扩展的设备驱动架构
   - 数据采集：实时数据读取、写入控制
   - 通讯诊断：连接状态监控、错误日志
3. **历史数据管理**

   - 数据存储：关系数据库（PostgreSQL、MySQL、SQL Server）和时序数据库（InfluxDB、TimescaleDB）
   - 数据压缩：历史数据压缩算法
   - 数据导出：CSV、Excel格式导出
4. **报表设计器**

   - 图表组件：趋势图、柱状图、饼图、表格
   - 报表模板：班报、日报、月报模板
   - 自动生成：定时报表生成和分发
   - 打印功能：支持打印预览和批量打印
5. **报警系统**

   - 报警配置：阈值报警、状态报警、通讯报警
   - 报警管理：报警确认、抑制、记录
   - 通知方式：声音、邮件、短信通知
   - 报警统计：报警频次分析
6. **反向控制模块**

   - Python脚本MQTT反向写入
   - 直接MQTT反向写入配置
   - 灵活的数据映射配置
7. **算法调度模块**

   - 算法检索选择和替换热更新
   - 算法配置界面：输入字段、输入个数、输入数量配置
   - 支持C/C++代码运行算法
   - 支持Python代码运行算法

     ![1756687259307](image/README/1756687259307.png)

## 项目状态

✅ **构建状态**: 项目已成功编译并可运行
✅ **主程序**: IndustrialSCADA.exe 已生成
✅ **核心模块**: 所有基础模块框架已实现
✅ **Qt集成**: Qt 6.7 组件成功集成
✅ **跨平台**: 支持Windows/Linux环境

### 快速开始

1. **构建项目**:

   ```bash
   mkdir build && cd build
   cmake ..
   cmake --build . --config Release --parallel
   ```
2. **运行程序**:

   ```bash
   cd build
   ./IndustrialSCADA.exe  # Windows
   ./IndustrialSCADA      # Linux
   ```
3. **或使用VS Code任务**:

   - Ctrl+Shift+P → "Tasks: Run Task" → "Build Industrial SCADA System"

## 技术架构

### 开发环境要求

- Qt 6.7+
- CMake 3.20+
- C++17
- Python 3.8+ (用于脚本支持)

### 支持平台

- Windows 10/11
- Ubuntu 20.04+
- CentOS 8+

### 数据库支持

- **关系数据库**: PostgreSQL, MySQL, SQL Server, SQLite
- **时序数据库**: InfluxDB, TimescaleDB

### 通讯协议

- Modbus TCP/RTU
- OPC UA/DA
- IEC 61850
- Profinet
- Ethernet/IP
- MQTT
- 自定义协议扩展

## 项目结构

```
src/
├── core/                    # 核心功能
│   ├── ApplicationManager   # 应用管理器
│   ├── DatabaseManager     # 数据库管理
│   └── ConfigManager       # 配置管理
├── modules/                 # 功能模块
│   ├── designer/           # 组态设计器
│   ├── communication/      # 数据通讯
│   ├── historian/          # 历史数据
│   ├── reporting/          # 报表系统
│   ├── alarm/             # 报警系统
│   ├── control/           # 反向控制
│   └── algorithm/         # 算法调度
├── drivers/                # 通讯驱动
├── ui/                     # 用户界面
└── utils/                  # 工具类
```

## 编译构建

### 依赖安装

#### Ubuntu/Debian

```bash
sudo apt update
sudo apt install build-essential cmake git
sudo apt install qt6-base-dev qt6-charts-dev qt6-serialport-dev
sudo apt install libmosquitto-dev python3-dev
sudo apt install postgresql-dev libssl-dev
```

#### Windows (使用vcpkg)

```powershell
# 安装Qt 6.7
# 安装Python 3.8+
# 安装Visual Studio 2019/2022

# 使用vcpkg安装依赖
vcpkg install mosquitto:x64-windows
vcpkg install postgresql:x64-windows
```

### 编译步骤

```bash
git clone <repository-url>
cd EnvironmentalIslandConfigurationSystem
mkdir build
cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)
```

## 配置说明

### 数据库配置

```ini
[Database]
Type=PostgreSQL
Host=localhost
Port=5432
Database=scada_db
Username=scada_user
Password=scada_password
```

### 通讯配置

```ini
[Communication]
ScanRate=1000
MaxRetries=3
Timeout=5000

[ModbusTCP]
Enabled=true
Port=502

[OPCUA]
Enabled=true
Port=4840
```

### MQTT配置

```ini
[MQTT]
Broker=localhost
Port=1883
Username=mqtt_user
Password=mqtt_password
ClientId=SCADA_Client
```

## 使用指南

### 1. 组态设计

1. 启动应用程序，选择"设计模式"
2. 创建新项目或打开现有项目
3. 从工具箱拖拽控件到画布
4. 设置控件属性和数据绑定
5. 配置动画效果
6. 保存项目

### 2. 数据通讯配置

1. 进入"配置模式"
2. 添加设备连接
3. 配置通讯参数
4. 添加数据点
5. 测试连接

### 3. 报警配置

1. 定义报警规则
2. 设置报警阈值
3. 配置通知方式
4. 测试报警功能

### 4. 算法配置

1. 添加算法定义
2. 配置输入输出参数
3. 上传算法代码
4. 设置执行调度
5. 启用算法

## 扩展开发

### 自定义通讯驱动

```cpp
class CustomDriver : public CommunicationDriver
{
public:
    bool connect(const QVariantMap &config) override;
    bool readData(const QStringList &tags) override;
    bool writeData(const QString &tag, const QVariant &value) override;
};
```

### 自定义算法

```python
def custom_algorithm(inputs):
    # 算法逻辑
    result = process_data(inputs)
    return result
```

## 性能指标

- **实时性**: 数据刷新周期 ≤ 100ms
- **并发性**: 支持1000+数据点同时采集
- **稳定性**: 7×24小时连续运行
- **可扩展性**: 支持分布式部署

## 授权许可

本项目采用商业许可证，详情请联系开发团队。

## 技术支持

- 邮箱: 2432884026@qq.com

## 版本历史

### v1.0.0 (2025-06-14)

- 初始版本发布
- 基础组态设计功能
- 核心通讯模块
- 基本报警功能
- Python脚本支持
- 算法调度框架
"# EnvironmentalIslandConfigurationSystem" 
