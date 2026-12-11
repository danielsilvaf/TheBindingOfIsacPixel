@echo off
REM Initialize submodules script for Factorio (Windows)

echo Initializing and updating git submodules...

REM Initialize and update all submodules
git submodule update --init --recursive

REM Check if raylib submodule was successfully initialized
if exist "lib\raylib\CMakeLists.txt" (
    echo Raylib submodule initialized successfully!
    echo Raylib location: lib\raylib\
) else (
    echo Failed to initialize raylib submodule.
    echo Make sure you have added the submodule first:
    echo   git submodule add https://github.com/raysan5/raylib.git lib/raylib
    pause
    exit /b 1
)

echo Submodules ready for development!
