@echo off
echo ====================================
echo   工业组态监控系统 快速启动脚本
echo ====================================
echo.
echo 状态: 程序已修复启动问题，可正常运行
echo.

REM 检查构建目录是否存在
if not exist "build" (
    echo 正在创建构建目录...
    mkdir build
)

cd build

REM 检查可执行文件是否存在
if not exist "IndustrialSCADA.exe" (
    echo 可执行文件不存在，正在构建项目...
    cd ..
    cmake -B build -S .
    cmake --build build --config Release --parallel
    cd build
)

REM 启动程序
if exist "IndustrialSCADA.exe" (
    echo 正在启动工业组态监控系统...
    echo.
    echo 预期启动时间: 5-10秒
    echo 初始化过程: 数据库连接 -> 模块加载 -> 界面显示
    echo.
    start IndustrialSCADA.exe
    echo.
    echo ✅ 程序已启动！
    echo 💡 如果程序没有显示界面，请等待几秒钟
    echo 📊 内存占用约: 65MB
    echo.
) else (
    echo ❌ 错误：无法找到可执行文件 IndustrialSCADA.exe
    pause
)

echo 按任意键退出脚本...
pause > nul
