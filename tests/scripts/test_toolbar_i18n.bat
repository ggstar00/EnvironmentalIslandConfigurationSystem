@echo off
echo 测试工具栏国际化和语言切换功能...
echo.

echo 1. 检查翻译文件是否存在
if exist "build\translations\scada_designer_zh_CN.qm" (
    echo ✓ 中文翻译文件存在: build\translations\scada_designer_zh_CN.qm
) else (
    echo ✗ 中文翻译文件缺失
)

if exist "build\translations\scada_designer_en_US.qm" (
    echo ✓ 英文翻译文件存在: build\translations\scada_designer_en_US.qm
) else (
    echo ✗ 英文翻译文件缺失
)

echo.
echo 2. 检查源文件中的工具栏tr()调用
echo 检查工具栏相关的tr()调用...
findstr /R "addAction.*tr(" src\modules\designer\HMIDesigner.cpp | find "New\|Open\|Save\|Undo\|Redo\|Cut\|Copy\|Paste\|Delete\|Align"
echo.

echo 3. 检查翻译文件中的工具栏条目（中文）
echo 检查中文翻译条目...
findstr /R "New\|Open\|Save\|Undo\|Redo\|Cut\|Copy\|Paste\|Delete\|Align" translations\scada_designer_zh_CN.ts | findstr "translation>"
echo.

echo 4. 启动应用程序进行测试
echo 正在启动SCADA设计器...
echo 测试步骤：
echo   1. 启动后界面应显示为中文
echo   2. 使用Language菜单切换到English
echo   3. 检查工具栏按钮是否变为英文
echo   4. 再切换回中文，检查工具栏是否变为中文
echo.
echo 按任意键启动应用程序...
pause > nul

cd build
start SCADADesigner.exe

echo.
echo 应用程序已启动，请在GUI中测试语言切换功能。
echo 预期结果：
echo - 默认显示中文界面
echo - 工具栏按钮显示为中文（新建、打开、保存等）
echo - 切换语言后工具栏按钮文本应立即更新
echo - 菜单、停靠窗口标题等都应一致切换
echo.
pause
