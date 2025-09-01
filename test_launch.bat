@echo off
echo 环保岛配置系统启动测试
echo ========================

cd /d "%~dp0build"

echo 检查可执行文件...
if exist "SCADADesigner.exe" (
    echo ✓ SCADADesigner.exe 存在
) else (
    echo ✗ SCADADesigner.exe 不存在
    pause
    exit /b 1
)

echo.
echo 检查资源文件...
if exist "scada_designer_zh_CN.qm" (
    echo ✓ 中文翻译文件存在
) else (
    echo ✗ 翻译文件缺失
)

echo.
echo 启动 SCADA Designer...
echo 请测试以下功能：
echo 1. 工具箱页面切换
echo 2. 点击工具按钮
echo 3. 在画布上放置设备
echo 4. 检查设备图形显示
echo.

start SCADADesigner.exe

echo.
echo 程序已启动，请在GUI中测试功能
echo 测试完成后关闭此窗口
pause
