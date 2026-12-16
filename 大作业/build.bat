@echo off
echo ============================================================
echo   Building Project 15: Grid Robot Reinforcement Learning
echo ============================================================

g++ -std=c++17 -O2 -Wall -Wextra -Iinclude src/main.cpp src/GridMap.cpp src/QLearningAgent.cpp src/DataManager.cpp src/ExperimentRunner.cpp src/InputHelper.cpp src/MenuUI.cpp -o grid_robot_rl.exe

if errorlevel 1 (
    echo [BUILD FAILED] Please check that g++ is installed and in PATH.
    exit /b 1
)

echo [BUILD SUCCESS] Generated executable: grid_robot_rl.exe
