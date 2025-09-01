@echo off
echo 工具箱元素大小修复测试
echo ========================
echo.
echo 修复说明：
echo 现在不同类型的元素有不同的默认大小和形状
echo.
echo 预期效果：
echo [基本图形]
echo - 矩形: 120x80 (较宽的长方形)
echo - 圆形: 80x80 (正方形，显示为圆)
echo - 直线: 100x2 (很细的线条)
echo.
echo [控件组]
echo - 按钮: 80x30 (扁平按钮)
echo - 标签: 80x25 (文本标签)
echo - 输入框: 80x25 (文本输入)
echo - 滑块: 80x60 (默认矩形)
echo - 进度条: 80x60 (默认矩形)
echo.
echo [仪表组]
echo - 仪表盘: 100x100 (圆形仪表)
echo - 图表: 200x150 (大尺寸图表)
echo - 趋势图: 80x60 (默认矩形)
echo - 指示灯: 80x60 (默认矩形)
echo.
echo [工业设备]
echo - 储罐: 60x100 (竖直长方形)
echo - 管道: 100x16 (横向长条)
echo - 阀门: 30x30 (小方形)
echo - 电机: 50x50 (中等方形)
echo - 泵: 50x50 (中等方形)
echo.
echo [多媒体]
echo - 图片: 100x80 (略宽矩形)
echo.
echo 启动程序进行测试...
echo.
pause

start SCADADesigner.exe

echo.
echo 程序已启动，请测试各种元素：
echo.
echo [测试步骤]
echo 1. 从工具箱的"基本图形"分类拖拽矩形和圆形
echo    - 矩形应该是宽长方形，不是正方形
echo    - 圆形应该是正方形区域（显示为圆）
echo.
echo 2. 从工具箱的"控件组"拖拽按钮、标签等
echo    - 按钮应该是扁平的长方形
echo    - 标签应该是扁平的文本框
echo.
echo 3. 从工具箱的"仪表组"拖拽仪表、图表
echo    - 仪表应该是圆形区域
echo    - 图表应该是较大的矩形
echo.
echo 4. 从工具箱的"工业设备"拖拽储罐、管道、阀门
echo    - 储罐应该是竖直的长方形
echo    - 管道应该是横向的长条
echo    - 阀门应该是小方形
echo    - 泵和电机应该是中等大小的方形
echo.
echo 5. 从工具箱的"多媒体"拖拽图片
echo    - 图片应该是略宽的矩形
echo.
echo [验证要点]
echo - 每种元素的大小和形状应该符合其功能特点
echo - 不再是清一色的正方形
echo - 工业设备元素应该有合适的比例
echo - 界面控件应该有合适的扁平比例
echo.
echo 如果元素大小合理，说明修复成功！
echo.
pause
