@echo off
echo Running Factorio...

REM Check if executable exists
if exist "build\bin\Factorio.exe" (
    echo Starting game...
    build\bin\Factorio.exe
) else if exist "build\bin\Debug\Factorio.exe" (
    echo Starting game...
    build\bin\Debug\Factorio.exe
) else (
    echo Game executable not found!
    echo Please build first using: scripts\build.bat
    pause
    exit /b 1
)
