CXX      := g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -Iinclude
SRCS     := src/main.cpp src/GridMap.cpp src/QLearningAgent.cpp src/DataManager.cpp src/ExperimentRunner.cpp src/InputHelper.cpp src/MenuUI.cpp

ifeq ($(OS),Windows_NT)
    TARGET := grid_robot_rl.exe
    RM     := del /Q
else
    TARGET := grid_robot_rl
    RM     := rm -f
endif

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)

clean:
	$(RM) $(TARGET)

.PHONY: all clean
