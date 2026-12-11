@echo off
echo ========================================
echo   Factorio Development Environment
echo ========================================
echo.
echo This script will set up the complete development environment:
echo - Install MSYS2 (if not present)
echo - Install MinGW-w64 (GCC compiler)
echo - Install CMake and Ninja
echo - Configure PATH environment
echo.
pause

echo.
echo [1/3] Checking MSYS2 installation...
if exist "C:\msys64\usr\bin\bash.exe" (
    echo [OK] MSYS2 is already installed
) else (
    echo Installing MSYS2...
    winget install --id MSYS2.MSYS2 --accept-package-agreements --accept-source-agreements
    if %errorLevel% neq 0 (
        echo [ERROR] MSYS2 installation failed
        echo Please install MSYS2 manually from: https://www.msys2.org/
        pause
        exit /b 1
    )
    echo [OK] MSYS2 installed successfully
)

echo.
echo [2/3] Installing development tools...
echo Installing MinGW-w64, CMake, Ninja, GDB, and GDB runtime dependencies via MSYS2...
C:\msys64\usr\bin\bash.exe -lc "pacman -Sy --noconfirm mingw-w64-x86_64-gcc mingw-w64-x86_64-gdb mingw-w64-x86_64-ninja mingw-w64-x86_64-cmake mingw-w64-x86_64-make mingw-w64-x86_64-python mingw-w64-x86_64-zstd"

if %errorLevel% neq 0 (
    echo [ERROR] Failed to install development tools
    echo Please run MSYS2 manually and execute:
    echo pacman -Sy mingw-w64-x86_64-gcc mingw-w64-x86_64-gdb mingw-w64-x86_64-ninja mingw-w64-x86_64-cmake mingw-w64-x86_64-python mingw-w64-x86_64-zstd
    pause
    exit /b 1
)

echo [OK] Development tools installed successfully

echo.
echo [3/3] Setting up environment...
echo Adding MinGW tools to PATH for this session...
set PATH=C:\msys64\mingw64\bin;%PATH%

echo.
echo Testing installation...
gcc --version >nul 2>&1
if %errorLevel% equ 0 (
    echo [OK] GCC compiler available
) else (
    echo [WARNING] GCC not found in PATH
)

ninja --version >nul 2>&1
if %errorLevel% equ 0 (
    echo [OK] Ninja build system available
) else (
    echo [WARNING] Ninja not found in PATH
)

cmake --version >nul 2>&1
if %errorLevel% equ 0 (
    echo [OK] CMake available
) else (
    echo [WARNING] CMake not found in PATH
)

gdb --version >nul 2>&1
if %errorLevel% equ 0 (
    echo [OK] GDB debugger available
) else (
    echo [WARNING] GDB debugger not found in PATH
)

echo.
echo ========================================
echo   Environment Setup Complete!
echo ========================================
echo.
echo The development environment is now ready!
echo MinGW-w64 tools are available for this session.
echo.
echo To make this permanent, add C:\msys64\mingw64\bin to your Windows PATH:
echo 1. Press Win+R, type 'sysdm.cpl', press Enter
echo 2. Go to Advanced tab, click Environment Variables
echo 3. Under System Variables, find and edit PATH
echo 4. Add: C:\msys64\mingw64\bin
echo.
echo Next steps:
echo 1. Run: scripts\init-submodules.bat
echo 2. Run: scripts\build.bat
echo.
pause
