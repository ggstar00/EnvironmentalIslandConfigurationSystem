@echo off
echo 鼠标缩放和拖拽功能测试
echo =========================
echo.
echo 正在启动 SCADADesigner...
echo.
echo 测试指南：
echo.
echo [缩放功能]
echo 1. Ctrl + 滚轮向上滚动 = 放大
echo 2. Ctrl + 滚轮向下滚动 = 缩小  
echo 3. 菜单 View -> Zoom In/Out/Fit/Actual
echo.
echo [拖拽平移功能] 
echo 4. 左键拖拽 = 平移视图 (默认模式)
echo 5. 鼠标中键拖拽 = 平移视图 (始终可用)
echo 6. 空格键+左键拖拽 = 平移视图 (可选模式)
echo.
echo [拖拽模式切换]
echo 7. View -> Pan Mode -> Left Button Drag (左键拖拽)
echo 8. View -> Pan Mode -> Space + Left Button (空格+左键)
echo 9. View -> Pan Mode -> Middle Button Only (仅中键)
echo.
echo 10. 观察网格是否随缩放正确显示
echo.
echo 按任意键启动程序...
pause >nul

start SCADADesigner.exe

echo.
echo 程序已启动，请测试以下功能：
echo.
echo [缩放功能]
echo - Ctrl+滚轮：进行缩放
echo - 菜单栏View菜单：Zoom In/Out/Fit/Actual  
echo.
echo [拖拽平移功能]
echo - 左键拖拽：平移视图 (默认模式)
echo - 鼠标中键拖拽：平移视图 (始终可用)
echo - 空格键+左键拖拽：平移视图 (可选模式)
echo.
echo [拖拽模式设置]
echo - View -> Pan Mode：选择不同的拖拽模式
echo   * Left Button Drag：直接左键拖拽
echo   * Space + Left Button：空格+左键拖拽
echo   * Middle Button Only：仅中键拖拽
echo.
echo [网格功能]
echo - View -> Show Grid：切换网格显示
echo - View -> Grid Settings：设置网格间距
echo - 观察网格是否随缩放和平移正确显示
echo.
echo 测试完成后请关闭程序窗口
echo.
pause
