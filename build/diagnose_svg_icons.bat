@echo off
echo "=== 环保岛系统SVG图标加载诊断 ==="
echo "启动SCADA设计器并查看图标加载调试信息..."
echo.

cd /d "e:\job\EnvironmentalIslandConfigurationSystem\build"
echo "当前工作目录: %CD%"
echo.

echo "检查可执行文件..."
if exist "SCADADesigner.exe" (
    echo "✓ SCADADesigner.exe 存在"
) else (
    echo "✗ SCADADesigner.exe 不存在"
    goto :error
)

echo.
echo "检查资源文件..."
echo "编译后的Qt资源文件:"
dir /B "*autogen*\*qrc*" 2>nul
echo.

echo "启动SCADA设计器（查看控制台输出）..."
echo "按 Ctrl+C 退出"
echo "============================================"
.\SCADADesigner.exe

:error
echo.
echo "测试完成。请查看上面的调试输出信息。"
pause
