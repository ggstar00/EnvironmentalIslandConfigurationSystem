@echo off
echo =============================================
echo 网格系统功能测试脚本
echo =============================================
echo.

echo 1. 检查网格相关的代码实现...
echo.

echo 检查 DesignerGraphicsView 网格功能:
findstr /n "setShowGrid\|setGridSize\|setSnapToGrid\|snapToGrid" src\modules\designer\DesignerGraphicsView.h src\modules\designer\DesignerGraphicsView.cpp
echo.

echo 检查 HMIDesigner 网格设置:
findstr /n "onGridSettings\|Grid Settings\|setGridSize\|setSnapToGrid" src\modules\designer\HMIDesigner.h src\modules\designer\HMIDesigner.cpp
echo.

echo 2. 检查翻译文件中的网格相关条目...
echo.

echo 中文翻译文件:
findstr /n "Grid\|网格\|对齐" translations\scada_designer_zh_CN.ts
echo.

echo 英文翻译文件:
findstr /n "Grid\|Snap" translations\scada_designer_en_US.ts
echo.

echo 3. 检查编译产物...
echo.

if exist "build\SCADADesigner.exe" (
    echo SCADADesigner.exe 存在 ✓
) else (
    echo SCADADesigner.exe 不存在 ✗
)

if exist "build\scada_designer_zh_CN.qm" (
    echo 中文翻译文件存在 ✓
) else (
    echo 中文翻译文件不存在 ✗
)

if exist "build\scada_designer_en_US.qm" (
    echo 英文翻译文件存在 ✓
) else (
    echo 英文翻译文件不存在 ✗
)

echo.
echo =============================================
echo 网格系统功能实现验证完成
echo =============================================
pause
