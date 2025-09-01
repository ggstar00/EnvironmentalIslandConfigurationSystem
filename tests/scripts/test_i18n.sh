#!/bin/bash
# 测试脚本：验证SCADA设计器的国际化功能

echo "=== SCADA设计器国际化功能测试 ==="
echo

echo "1. 检查翻译文件是否存在..."
if [ -f "build/scada_designer_zh_CN.qm" ]; then
    echo "✓ 中文翻译文件存在: build/scada_designer_zh_CN.qm"
else
    echo "✗ 中文翻译文件不存在"
fi

if [ -f "build/scada_designer_en_US.qm" ]; then
    echo "✓ 英文翻译文件存在: build/scada_designer_en_US.qm"
else
    echo "✗ 英文翻译文件不存在"
fi

echo
echo "2. 检查源代码中的翻译标记..."
echo "HMIDesigner.cpp中的tr()调用数量:"
grep -o "tr(" src/modules/designer/HMIDesigner.cpp | wc -l

echo
echo "3. 翻译文件统计信息:"
echo "中文翻译条目数量:"
grep -c "<translation>" translations/scada_designer_zh_CN.ts

echo "英文翻译条目数量:"
grep -c "<translation>" translations/scada_designer_en_US.ts

echo
echo "4. 构建后的翻译文件大小:"
if [ -f "build/scada_designer_zh_CN.qm" ]; then
    ls -lh build/scada_designer_zh_CN.qm
fi
if [ -f "build/scada_designer_en_US.qm" ]; then
    ls -lh build/scada_designer_en_US.qm
fi

echo
echo "=== 测试完成 ==="
echo "现在可以启动 build/SCADADesigner.exe 测试界面语言切换功能"
echo "语言切换菜单位置: 菜单栏 -> 语言 -> 中文/English"
