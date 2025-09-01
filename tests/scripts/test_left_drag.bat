@echo off
echo 鼠标拖拽行为修复测试
echo ====================
echo.
echo 修复说明：
echo 现在左键拖拽行为已修复为更合理的模式
echo.
echo 默认拖拽方式：
echo 1. 空格+左键拖拽 = 平移视图 (默认模式，专业CAD标准)
echo 2. 中键拖拽 = 平移视图 (始终可用)  
echo 3. 纯左键拖拽 = 选择元素 (不再意外平移页面)
echo.
echo 其他可选模式：
echo - 可在 View -> Pan Mode 菜单中切换
echo - 如需要可改为左键直接拖拽模式
echo.
echo 启动程序进行测试...
echo.
pause

start SCADADesigner.exe

echo.
echo 程序已启动，请测试修复后的行为：
echo.
echo [基本行为测试]
echo 1. 单纯左键拖拽 -> 应该用于选择，不再平移页面
echo 2. 空格键+左键拖拽 -> 应该可以平移视图
echo 3. 中键按住拖拽 -> 应该可以平移视图
echo 4. 观察光标变化 (空格键按下时变为手形)
echo.
echo [验证选择功能]
echo 1. 左键点击红色测试矩形 -> 应该选中元素
echo 2. 左键拖拽空白区域 -> 应该进行矩形选择，而不是平移
echo 3. 确认左键不会意外移动视图
echo.
echo [验证平移功能]
echo 1. 按住空格键，光标变为手形
echo 2. 空格+左键拖拽 -> 平移视图
echo 3. 释放空格键，光标恢复
echo 4. 中键拖拽 -> 随时可以平移视图
echo.
echo [拖拽模式切换测试 (可选)]
echo 1. View -> Pan Mode -> Left Button Drag
echo    切换到左键直接拖拽模式 (如果需要)
echo 2. View -> Pan Mode -> Space + Left Button
echo    切换回专业CAD模式 (推荐)
echo 3. View -> Pan Mode -> Middle Button Only  
echo    切换到仅中键拖拽模式
echo.
echo 如果左键不再意外平移页面，说明问题已解决！
echo.
pause
