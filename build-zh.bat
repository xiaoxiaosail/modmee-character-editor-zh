@echo off
chcp 65001 >nul
setlocal
rem ============================================================
rem  Modmee 角色编辑器 · 汉化版 一键编译脚本
rem  需要：Visual Studio 2022（C++ 生成工具）+ CMake 3.20+
rem  用法：把本文件放在仓库根目录，双击运行；或在命令行里
rem        build-zh.bat "D:\VISE\sdk\include"
rem ============================================================

set "SDK=%~1"
if "%SDK%"=="" set "SDK=%VISE_SDK%"
if "%SDK%"=="" if exist "%~dp0third_party\vise\sdk\include\vise.hpp" set "SDK=%~dp0third_party\vise\sdk\include"
if "%SDK%"=="" (
    echo.
    echo [!] 还需要 VISE SDK 的 include 目录路径。
    echo     用法: build-zh.bat "X:\路径\VISE\sdk\include"
    echo     也可以在环境变量 VISE_SDK 里设置好再运行。
    echo.
    pause
    exit /b 1
)

if not exist "%SDK%\vise.hpp" (
    echo [!] 在 "%SDK%" 里找不到 vise.hpp，请确认路径是 VISE 的 sdk\include。
    pause
    exit /b 1
)

where cmake >nul 2>nul
if errorlevel 1 (
    echo [!] 没有找到 cmake，请先安装 CMake 并加入 PATH。
    pause
    exit /b 1
)

echo.
echo === 配置 (CMake) ===
cmake -S source -B build -DVISE_SDK="%SDK%"
if errorlevel 1 goto fail

echo.
echo === 编译 Release ===
cmake --build build --config Release
if errorlevel 1 goto fail

echo.
echo ============================================================
echo  编译完成，产物在 build\Release\ 里：
echo    modmee.asi        （加载器）
echo    modmee_core.dll   （模组本体）
echo.
echo  安装：把 modmee.asi、modmee_core.dll、modmee_core 文件夹，
echo        以及 plugins 文件夹里的数据文件，一起复制到
echo        VISE 的 plugins 目录（与 vise-menu.asi 同级）。
echo ============================================================
pause
exit /b 0

:fail
echo.
echo [!] 编译失败。常见原因：
echo     1) 没有装 “使用 C++ 的桌面开发” 工作负载
echo     2) VISE SDK 路径不对
echo     3) VISE 版本与源码要求不符（源码对应 VISE 0.3.x）
pause
exit /b 1
