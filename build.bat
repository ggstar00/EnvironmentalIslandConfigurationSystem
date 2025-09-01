@echo off
REM 工业组态监控系统构建脚本
REM Industrial SCADA System Build Script

echo ============================================
echo 工业组态监控系统 - 构建脚本
echo Industrial SCADA System - Build Script
echo ============================================

REM 设置环境变量
set BUILD_TYPE=Release
set BUILD_DIR=build
set VCPKG_ROOT=C:\vcpkg
set Qt6_DIR=C:\Qt\6.7.0\msvc2019_64

REM 检查必要的工具
echo 检查构建环境...

where cmake >nul 2>nul
if %ERRORLEVEL% neq 0 (
    echo 错误: 未找到 CMake，请安装 CMake 3.20 或更高版本
    pause
    exit /b 1
)

where git >nul 2>nul
if %ERRORLEVEL% neq 0 (
    echo 错误: 未找到 Git
    pause
    exit /b 1
)

REM 检查Qt安装
if not exist "%Qt6_DIR%\lib\cmake\Qt6" (
    echo 错误: 未找到 Qt 6.7，请检查 Qt6_DIR 环境变量
    echo 当前设置: %Qt6_DIR%
    pause
    exit /b 1
)

REM 检查vcpkg（可选）
if exist "%VCPKG_ROOT%\scripts\buildsystems\vcpkg.cmake" (
    echo 找到 vcpkg: %VCPKG_ROOT%
    set CMAKE_TOOLCHAIN_FILE=%VCPKG_ROOT%\scripts\buildsystems\vcpkg.cmake
) else (
    echo 警告: 未找到 vcpkg，某些依赖可能需要手动安装
    set CMAKE_TOOLCHAIN_FILE=
)

REM 创建构建目录
echo 创建构建目录...
if not exist %BUILD_DIR% (
    mkdir %BUILD_DIR%
)

cd %BUILD_DIR%

REM 配置项目
echo 配置项目...
if defined CMAKE_TOOLCHAIN_FILE (
    cmake .. ^
        -DCMAKE_BUILD_TYPE=%BUILD_TYPE% ^
        -DCMAKE_TOOLCHAIN_FILE=%CMAKE_TOOLCHAIN_FILE% ^
        -DQt6_DIR=%Qt6_DIR%\lib\cmake\Qt6 ^
        -DVCPKG_TARGET_TRIPLET=x64-windows
) else (
    cmake .. ^
        -DCMAKE_BUILD_TYPE=%BUILD_TYPE% ^
        -DQt6_DIR=%Qt6_DIR%\lib\cmake\Qt6
)

if %ERRORLEVEL% neq 0 (
    echo 错误: CMake 配置失败
    cd ..
    pause
    exit /b 1
)

REM 构建项目
echo 构建项目...
cmake --build . --config %BUILD_TYPE% --parallel

if %ERRORLEVEL% neq 0 (
    echo 错误: 构建失败
    cd ..
    pause
    exit /b 1
)

REM 复制资源文件
echo 复制资源文件...
if not exist "%BUILD_TYPE%\resources" (
    mkdir "%BUILD_TYPE%\resources"
)
xcopy "..\resources\*" "%BUILD_TYPE%\resources\" /E /Y /Q

REM 复制Qt DLL文件
echo 复制Qt运行时文件...
"%Qt6_DIR%\bin\windeployqt.exe" "%BUILD_TYPE%\IndustrialSCADA.exe"

REM 完成
cd ..
echo.
echo ============================================
echo 构建完成！
echo 可执行文件位置: %BUILD_DIR%\%BUILD_TYPE%\IndustrialSCADA.exe
echo ============================================
echo.

echo 是否运行程序？(y/n)
set /p choice="请选择: "
if /i "%choice%"=="y" (
    start "" "%BUILD_DIR%\%BUILD_TYPE%\IndustrialSCADA.exe"
)

pause
