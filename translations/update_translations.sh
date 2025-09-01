#!/bin/bash

# 批量更新翻译文件中的未完成条目

echo "开始批量更新翻译条目..."

# 工具栏相关翻译
sed -i 's|<source>Align Horizontal Center</source>.*<translation type="unfinished"></translation>|<source>Align Horizontal Center</source>\n        <translation>水平居中对齐</translation>|g' translations/scada_designer_zh_CN.ts

sed -i 's|<source>Align Vertical Center</source>.*<translation type="unfinished"></translation>|<source>Align Vertical Center</source>\n        <translation>垂直居中对齐</translation>|g' translations/scada_designer_zh_CN.ts

sed -i 's|<source>Bring Forward</source>.*<translation type="unfinished"></translation>|<source>Bring Forward</source>\n        <translation>向前一层</translation>|g' translations/scada_designer_zh_CN.ts

sed -i 's|<source>Send Backward</source>.*<translation type="unfinished"></translation>|<source>Send Backward</source>\n        <translation>向后一层</translation>|g' translations/scada_designer_zh_CN.ts

sed -i 's|<source>Fit</source>.*<translation type="unfinished"></translation>|<source>Fit</source>\n        <translation>适应窗口</translation>|g' translations/scada_designer_zh_CN.ts

# 对话框相关翻译
sed -i 's|<source>Open Project</source>.*<translation type="unfinished"></translation>|<source>Open Project</source>\n        <translation>打开项目</translation>|g' translations/scada_designer_zh_CN.ts

sed -i 's|<source>Save Project</source>.*<translation type="unfinished"></translation>|<source>Save Project</source>\n        <translation>保存项目</translation>|g' translations/scada_designer_zh_CN.ts

sed -i 's|<source>SCADA Projects (*.json)</source>.*<translation type="unfinished"></translation>|<source>SCADA Projects (*.json)</source>\n        <translation>SCADA项目文件 (*.json)</translation>|g' translations/scada_designer_zh_CN.ts

sed -i 's|<source>Save Changes</source>.*<translation type="unfinished"></translation>|<source>Save Changes</source>\n        <translation>保存更改</translation>|g' translations/scada_designer_zh_CN.ts

sed -i 's|<source>The project has been modified. Do you want to save changes?</source>.*<translation type="unfinished"></translation>|<source>The project has been modified. Do you want to save changes?</source>\n        <translation>项目已被修改。您要保存更改吗？</translation>|g' translations/scada_designer_zh_CN.ts

# 页面相关翻译
sed -i 's|<source>Main Page</source>.*<translation type="unfinished"></translation>|<source>Main Page</source>\n        <translation>主页面</translation>|g' translations/scada_designer_zh_CN.ts

sed -i 's|<source>Process Overview</source>.*<translation type="unfinished"></translation>|<source>Process Overview</source>\n        <translation>工艺总览</translation>|g' translations/scada_designer_zh_CN.ts

sed -i 's|<source>Alarm Page</source>.*<translation type="unfinished"></translation>|<source>Alarm Page</source>\n        <translation>报警页面</translation>|g' translations/scada_designer_zh_CN.ts

sed -i 's|<source>Trend Page</source>.*<translation type="unfinished"></translation>|<source>Trend Page</source>\n        <translation>趋势页面</translation>|g' translations/scada_designer_zh_CN.ts

# 语言切换相关翻译
sed -i 's|<source>Language changed to %1</source>.*<translation type="unfinished"></translation>|<source>Language changed to %1</source>\n        <translation>语言已切换为 %1</translation>|g' translations/scada_designer_zh_CN.ts

echo "翻译更新完成！"
