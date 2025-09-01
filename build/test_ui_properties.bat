@echo off
echo =======================================
echo 环保岛配置系统 - 工具箱和属性面板测试
echo =======================================
echo.
echo 测试项目:
echo 1. 工具箱UI优化效果
echo 2. 属性面板集成
echo 3. 设备选择与属性联动
echo 4. 设备专用参数显示
echo.
echo 启动程序...
cd /d "%~dp0"

if exist "SCADADesigner.exe" (
    echo ✓ 找到 SCADADesigner.exe
    echo.
    echo 请测试以下功能:
    echo [工具箱测试]
    echo - 切换不同工具箱页面 (脱硫、脱硝、除尘、监测仪表)
    echo - 点击各种工具按钮
    echo - 观察改进的UI布局和样式
    echo.
    echo [属性面板测试]  
    echo - 在画布上放置设备
    echo - 选择已放置的设备
    echo - 查看右侧属性面板是否显示
    echo - 切换属性面板的不同标签页
    echo - 修改设备参数并观察效果
    echo.
    echo [设备专用参数测试]
    echo - 选择脱硫塔，查看脱硫塔专用参数
    echo - 选择SCR反应器，查看脱硝参数  
    echo - 选择电除尘器，查看除尘参数
    echo - 选择监测仪表，查看仪表参数
    echo.
    start SCADADesigner.exe
    echo.
    echo 程序已启动，请按上述清单进行测试
) else (
    echo ✗ 未找到 SCADADesigner.exe
    echo 请先执行编译
)

echo.
echo 测试完成后请按任意键关闭此窗口
pause > nul
