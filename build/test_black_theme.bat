@echo off
echo =========================================
echo 环保岛配置系统 - 黑色主题工具箱测试
echo =========================================
echo.
echo 已应用黑色主题样式:
echo - 背景色: 深灰黑色 (#2b2b2b)
echo - 文字颜色: 白色 (#ffffff)
echo - 悬停效果: 深灰色 (#404040)
echo - 选中效果: 蓝色 (#0078d4)
echo - 分组标题: 更深的黑色 (#1e1e1e)
echo.
echo 启动程序测试黑色主题...

cd /d "%~dp0"

if exist "SCADADesigner.exe" (
    echo ✓ 找到 SCADADesigner.exe
    echo.
    echo 请测试以下功能:
    echo [工具箱UI测试]
    echo - 检查工具箱是否为统一的黑色主题
    echo - 测试鼠标悬停和选中效果
    echo - 切换不同工具箱页面
    echo - 观察分组展开/折叠效果
    echo.
    echo [设备操作测试]
    echo - 点击各种工具按钮
    echo - 在画布上放置设备
    echo - 查看设备图形是否正确显示
    echo.
    start SCADADesigner.exe
    echo.
    echo 程序已启动，请检查黑色主题效果
) else (
    echo ✗ 未找到 SCADADesigner.exe
    echo 请先执行编译
)

echo.
pause
