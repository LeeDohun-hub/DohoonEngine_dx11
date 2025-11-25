@echo off
echo Installing Assimp using vcpkg...
echo.

REM Try to find vcpkg
set VCPKG_PATH=

if exist "C:\vcpkg\vcpkg.exe" (
    set VCPKG_PATH=C:\vcpkg
) else if exist "C:\tools\vcpkg\vcpkg.exe" (
    set VCPKG_PATH=C:\tools\vcpkg
) else if exist "%USERPROFILE%\vcpkg\vcpkg.exe" (
    set VCPKG_PATH=%USERPROFILE%\vcpkg
) else if defined VCPKG_ROOT (
    set VCPKG_PATH=%VCPKG_ROOT%
)

if "%VCPKG_PATH%"=="" (
    echo ERROR: vcpkg not found!
    echo.
    echo Please install vcpkg first:
    echo   1. Download from https://github.com/Microsoft/vcpkg
    echo   2. Run: bootstrap-vcpkg.bat
    echo   3. Set VCPKG_ROOT environment variable or place vcpkg in C:\vcpkg
    echo.
    pause
    exit /b 1
)

echo Found vcpkg at: %VCPKG_PATH%
echo.
echo Installing assimp:x64-windows...
"%VCPKG_PATH%\vcpkg.exe" install assimp:x64-windows

if %ERRORLEVEL% EQU 0 (
    echo.
    echo Assimp installed successfully!
    echo.
    echo To use it, rebuild the project with CMake:
    echo   cmake .. -DCMAKE_TOOLCHAIN_FILE=%VCPKG_PATH%\scripts\buildsystems\vcpkg.cmake
    echo.
) else (
    echo.
    echo Failed to install Assimp. Please check the error messages above.
    echo.
)

pause

