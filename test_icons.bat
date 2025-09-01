@echo off
echo Testing icon loading...
cd /d "e:\job\EnvironmentalIslandConfigurationSystem\build"

echo.
echo === Running SCADADesigner for 5 seconds ===
timeout /t 5 /nobreak > nul & taskkill /f /im SCADADesigner.exe > nul 2>&1 & start /b SCADADesigner.exe

echo.
echo === Test completed ===
pause
