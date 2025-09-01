# 批量创建缺失的 SVG 图标文件

$iconDirectory = "resources\icons"
$missingIcons = @(
    "cyclone_separator", "filter_bag", "pulse_valve", "screw_conveyor",
    "pressure_gauge", "temperature_meter", "ph_meter", "co_analyzer", 
    "o2_analyzer", "opacity_meter", "level_transmitter", "dp_transmitter",
    "label", "input_field", "slider", "progress_bar",
    "dampers", "ductwork",
    "trend_chart", "bar_chart", "alarm_list", "indicator",
    "air_compressor", "cooling_tower", "heat_exchanger", "water_tank",
    "steam_generator", "waste_water_tank", "clarifier", "neutralization_tank", "sludge_pump",
    "chemical_reactor", "gas_liquid_separator", "process_filter", "crystallizer",
    "centrifuge", "rotary_dryer",
    "transformer", "mcc", "switchgear", "ups", "generator"
)

$baseTemplate = @"
<?xml version="1.0" encoding="UTF-8"?>
<svg xmlns="http://www.w3.org/2000/svg" width="48" height="48" viewBox="0 0 48 48">
    <!-- {0} 图标 -->
    <rect x="8" y="8" width="32" height="32" rx="4" fill="#E3F2FD" stroke="#1976D2" stroke-width="2"/>
    <circle cx="24" cy="24" r="8" fill="#2196F3"/>
    <text x="24" y="28" font-family="Arial" font-size="6" text-anchor="middle" fill="white">{1}</text>
</svg>
"@

foreach ($icon in $missingIcons) {
    $filename = "$iconDirectory\$icon.svg"
    $displayName = $icon.replace('_', ' ').ToUpper()
    $content = $baseTemplate -f $icon, $displayName.Substring(0, [Math]::Min(4, $displayName.Length))
    Set-Content -Path $filename -Value $content -Encoding UTF8
    Write-Host "Created: $filename"
}

Write-Host "All missing icons created successfully!"
