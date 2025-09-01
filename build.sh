#!/bin/bash

# 工业组态监控系统构建脚本 (Linux)
# Industrial SCADA System Build Script (Linux)

echo "============================================"
echo "工业组态监控系统 - 构建脚本"
echo "Industrial SCADA System - Build Script"
echo "============================================"

# 设置构建参数
BUILD_TYPE=Release
BUILD_DIR=build
NPROC=$(nproc)

# 颜色定义
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

# 检查必要的工具
echo "检查构建环境..."

# 检查CMake
if ! command -v cmake &> /dev/null; then
    echo -e "${RED}错误: 未找到 CMake，请安装 CMake 3.20 或更高版本${NC}"
    echo "Ubuntu/Debian: sudo apt install cmake"
    echo "CentOS/RHEL: sudo yum install cmake"
    exit 1
fi

# 检查Git
if ! command -v git &> /dev/null; then
    echo -e "${RED}错误: 未找到 Git${NC}"
    echo "Ubuntu/Debian: sudo apt install git"
    echo "CentOS/RHEL: sudo yum install git"
    exit 1
fi

# 检查编译器
if ! command -v g++ &> /dev/null && ! command -v clang++ &> /dev/null; then
    echo -e "${RED}错误: 未找到 C++ 编译器${NC}"
    echo "Ubuntu/Debian: sudo apt install build-essential"
    echo "CentOS/RHEL: sudo yum groupinstall 'Development Tools'"
    exit 1
fi

# 检查Qt6
if ! pkg-config --exists Qt6Core; then
    echo -e "${RED}错误: 未找到 Qt6${NC}"
    echo "Ubuntu/Debian: sudo apt install qt6-base-dev qt6-charts-dev qt6-serialport-dev"
    echo "请确保安装了必要的Qt6开发包"
    exit 1
fi

# 检查Python开发包
if ! pkg-config --exists python3; then
    echo -e "${YELLOW}警告: 未找到 Python3 开发包，Python脚本功能可能不可用${NC}"
    echo "Ubuntu/Debian: sudo apt install python3-dev"
fi

# 检查其他依赖
echo "检查其他依赖..."

# 检查mosquitto (MQTT)
if ! pkg-config --exists libmosquitto; then
    echo -e "${YELLOW}警告: 未找到 libmosquitto，MQTT功能可能不可用${NC}"
    echo "Ubuntu/Debian: sudo apt install libmosquitto-dev"
fi

# 检查PostgreSQL客户端库
if ! pkg-config --exists libpq; then
    echo -e "${YELLOW}警告: 未找到 PostgreSQL 客户端库${NC}"
    echo "Ubuntu/Debian: sudo apt install libpq-dev"
fi

# 创建构建目录
echo "创建构建目录..."
if [ ! -d "$BUILD_DIR" ]; then
    mkdir "$BUILD_DIR"
fi

cd "$BUILD_DIR"

# 配置项目
echo "配置项目..."
cmake .. \
    -DCMAKE_BUILD_TYPE=$BUILD_TYPE \
    -DCMAKE_INSTALL_PREFIX=/usr/local

if [ $? -ne 0 ]; then
    echo -e "${RED}错误: CMake 配置失败${NC}"
    cd ..
    exit 1
fi

# 构建项目
echo "构建项目..."
make -j$NPROC

if [ $? -ne 0 ]; then
    echo -e "${RED}错误: 构建失败${NC}"
    cd ..
    exit 1
fi

# 复制资源文件
echo "复制资源文件..."
if [ ! -d "resources" ]; then
    mkdir -p resources
fi
cp -r ../resources/* resources/

# 设置可执行权限
chmod +x IndustrialSCADA

# 完成
cd ..
echo ""
echo "============================================"
echo -e "${GREEN}构建完成！${NC}"
echo "可执行文件位置: $BUILD_DIR/IndustrialSCADA"
echo "============================================"
echo ""

# 询问是否安装
read -p "是否安装到系统？(y/n): " choice
case "$choice" in 
    y|Y ) 
        echo "安装到系统..."
        cd "$BUILD_DIR"
        sudo make install
        echo -e "${GREEN}安装完成！${NC}"
        ;;
    * ) 
        echo "跳过安装"
        ;;
esac

# 询问是否运行
read -p "是否运行程序？(y/n): " choice
case "$choice" in 
    y|Y ) 
        echo "启动程序..."
        cd "$BUILD_DIR"
        ./IndustrialSCADA &
        ;;
    * ) 
        echo "程序已构建完成，可以手动运行"
        echo "运行命令: cd $BUILD_DIR && ./IndustrialSCADA"
        ;;
esac
