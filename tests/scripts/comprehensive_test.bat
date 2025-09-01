@echo off
echo =============================================
echo 综合功能修复验证测试
echo =============================================
echo.
echo 本次修复的功能：
echo 1. 鼠标缩放和拖拽功能
echo 2. 默认测试元素移除
echo 3. 工具箱元素大小修复
echo.

echo 正在验证构建状态...
echo.

if exist "build\SCADADesigner.exe" (
    echo ✓ SCADADesigner.exe 存在
) else (
    echo ✗ SCADADesigner.exe 不存在
    echo 请先运行 cmake --build . --config Release
    pause
    exit /b 1
)

echo.
echo 启动程序进行功能测试...
echo.

cd build
start SCADADesigner.exe

echo.
echo 程序已启动，请按以下顺序测试各项修复功能：
echo.

echo =============================================
echo 【测试1：界面清洁度验证】
echo =============================================
echo ✓ 检查项：启动后画布应该是干净的
echo   - 不应该有黄色测试矩形
echo   - 只有白色背景和网格（如果开启）
echo.

echo =============================================
echo 【测试2：鼠标交互功能验证】
echo =============================================
echo ✓ 缩放功能：
echo   - Ctrl + 滚轮向上/向下：放大/缩小
echo   - View → Zoom In/Out/Fit/Actual：菜单缩放
echo.
echo ✓ 拖拽功能：
echo   - 空格 + 左键拖拽：平移视图（默认模式）
echo   - 中键拖拽：平移视图
echo   - 纯左键拖拽：选择操作（不再意外平移）
echo.
echo ✓ 拖拽模式切换：
echo   - View → Pan Mode：可选择不同拖拽模式
echo.

echo =============================================
echo 【测试3：工具箱元素大小验证】
echo =============================================
echo ✓ 基本图形：
echo   - 拖拽"矩形"：应该是120×80的长方形
echo   - 拖拽"圆形"：应该是80×80的正方形
echo.
echo ✓ 控件组：
echo   - 拖拽"按钮"：应该是80×30的扁平矩形
echo   - 拖拽"标签"：应该是80×25的文本框
echo.
echo ✓ 工业设备：
echo   - 拖拽"储罐"：应该是60×100的竖直长方形
echo   - 拖拽"管道"：应该是100×16的横向长条
echo   - 拖拽"阀门"：应该是30×30的小方形
echo   - 拖拽"泵"：应该是50×50的中等方形
echo.
echo ✓ 仪表组：
echo   - 拖拽"仪表盘"：应该是100×100的圆形区域
echo   - 拖拽"图表"：应该是200×150的大矩形
echo.

echo =============================================
echo 【测试4：网格系统验证】
echo =============================================
echo ✓ 网格显示：
echo   - View → Show Grid：切换网格显示
echo   - 网格应该随缩放正确显示
echo.
echo ✓ 网格设置：
echo   - View → Grid Settings：打开网格设置对话框
echo   - 可以调整网格间距
echo.
echo ✓ 网格对齐：
echo   - View → Snap to Grid：开启/关闭网格对齐
echo   - 拖拽元素应该能对齐到网格
echo.

echo =============================================
echo 【完整测试流程建议】
echo =============================================
echo.
echo 1. 验证界面干净（无黄色测试块）
echo 2. 测试空格+左键拖拽平移
echo 3. 测试Ctrl+滚轮缩放
echo 4. 从工具箱拖拽不同类型元素
echo 5. 观察元素大小是否合理
echo 6. 测试网格显示和对齐功能
echo 7. 测试菜单中的各项功能
echo.

echo 如果所有功能都正常，说明修复成功！
echo.
echo 按任意键结束测试...
pause >nul
