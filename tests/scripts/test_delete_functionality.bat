@echo off
echo ========================================
echo 图形元素删除功能测试
echo ========================================
echo.

cd /d "E:\job\EnvironmentalIslandConfigurationSystem\build"

echo 启动 SCADA 设计器...
echo.
echo 删除功能测试步骤：
echo.
echo [右键菜单删除]
echo 1. 从工具箱拖拽一些元素到画布
echo 2. 右键点击任意一个元素
echo 3. 从上下文菜单中选择"Delete"
echo 4. 验证元素被正确删除
echo.
echo [Delete键删除]
echo 5. 从工具箱拖拽更多元素到画布
echo 6. 点击选中一个或多个元素（可以用框选）
echo 7. 按Delete键或Backspace键
echo 8. 验证所有选中的元素被删除
echo.
echo [多选删除测试]
echo 9. 创建多个元素
echo 10. 用鼠标框选多个元素
echo 11. 右键点击选中区域，选择删除
echo 12. 或者按Delete键
echo 13. 验证所有选中元素都被删除
echo.
echo ========================================
echo 预期行为：
echo - 右键菜单应显示"Delete"、"Properties"、"Copy"、"Cut"选项
echo - 点击"Delete"应立即删除元素
echo - Delete键和Backspace键应删除所有选中的元素
echo - 删除操作应支持单选和多选
echo - 删除后元素应从画布完全移除
echo ========================================

.\SCADADesigner.exe

pause
