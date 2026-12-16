@echo off
if not exist grid_robot_rl.exe (
    call build.bat
    if errorlevel 1 (
        pause
        exit /b 1
    )
)
.\grid_robot_rl.exe
pause
