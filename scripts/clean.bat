@echo off
REM Clean build script for Factorio (Windows)

echo Cleaning build directory...

REM Remove build directory if it exists
if exist "build" (
    rmdir /s /q "build"
    echo Build directory removed.
) else (
    echo Build directory doesn't exist.
)

REM Remove any CMake cache files in the root directory
if exist "CMakeCache.txt" (
    del "CMakeCache.txt"
    echo CMakeCache.txt removed.
)

if exist "CMakeFiles" (
    rmdir /s /q "CMakeFiles"
    echo CMakeFiles directory removed.
)

echo Clean completed successfully!
