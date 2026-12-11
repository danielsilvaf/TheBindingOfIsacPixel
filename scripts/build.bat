@echo off
setlocal

echo Building Factorio...

REM Optional clean build
if "%1"=="--clean" (
    echo [INFO] Performing clean build...
    if exist build (
        rmdir /s /q build
    )
)

REM Auto-setup environment if tools not found
echo.
echo Setting up development environment...

REM Add MSYS2/MinGW-w64 to PATH if it exists
if exist "C:\msys64\mingw64\bin" (
    echo [INFO] Adding MSYS2/MinGW-w64 to PATH...
    set "PATH=C:\msys64\mingw64\bin;C:\msys64\usr\bin;%PATH%"
)

REM Create build directory if it doesn't exist
if not exist build mkdir build
cd build

echo.
echo Detecting build tools...

REM Check for GCC
gcc --version >nul 2>&1
if %errorLevel% equ 0 (
    echo [OK] GCC compiler found
) else (
    echo [ERROR] GCC compiler not found!
    echo.
    echo Please run the setup first:
    echo   scripts\setup-env.bat
    echo.
    pause
    exit /b 1
)

REM Check for Ninja
ninja --version >nul 2>&1
if %errorLevel% equ 0 (
    echo [OK] Ninja build system found
    set USE_NINJA=1
) else (
    echo [--] Ninja not found, using MinGW Makefiles
    set USE_NINJA=0
)

echo.
echo Configuring CMake (only if needed)...
if not exist CMakeCache.txt (
    if %USE_NINJA% equ 1 (
        cmake -G "Ninja" -DCMAKE_BUILD_TYPE=Debug -DCMAKE_C_COMPILER=gcc -DCMAKE_CXX_COMPILER=g++ ..
    ) else (
        cmake -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Debug -DCMAKE_C_COMPILER=gcc -DCMAKE_CXX_COMPILER=g++ ..
    )

    if %errorLevel% neq 0 (
        echo CMake configuration failed!
        pause
        exit /b %ERRORLEVEL%
    )
) else (
    echo [INFO] Existing CMake configuration detected, skipping reconfigure.
)

echo.
echo Building applications...
if %USE_NINJA% equ 1 (
    ninja
) else (
    mingw32-make
)

if %errorLevel% neq 0 (
    echo Build failed!
    pause
    exit /b %ERRORLEVEL%
)

echo.
echo Build completed successfully!
echo.
echo Generated executables:
echo   - Factorio.exe
echo.

endlocal
