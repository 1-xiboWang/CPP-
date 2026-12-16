cmake_minimum_required(VERSION 3.14)
project(Project15_GridRobotRL LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

add_executable(grid_robot_rl
    src/main.cpp
    src/GridMap.cpp
    src/QLearningAgent.cpp
    src/DataManager.cpp
    src/ExperimentRunner.cpp
    src/InputHelper.cpp
    src/MenuUI.cpp
)

if(MSVC)
    target_compile_options(grid_robot_rl PRIVATE /utf-8 /W4)
else()
    target_compile_options(grid_robot_rl PRIVATE -Wall -Wextra -O2)
endif()
