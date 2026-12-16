# 项目 15：网格机器人强化学习系统 (Tabular Q-Learning)

> **《高级语言程序设计》综合实验项目**  
> **核心算法**：表格型 Q 学习（Tabular Q-Learning） + 广度优先搜索（BFS 最短路基准对比）

---

## 一、项目简介与主要功能

本系统使用标准 **C++17** 实现了面向二维静态障碍网格的机器人强化学习导航系统。程序采用“控制台菜单交互、数据持久化管理与核心算法分离”的模块化设计，主要功能包括：

1. **网格地图管理与 BFS 最短路计算**：
   - 支持从 `data/maps/` 加载预设地图、手动新建/逐行录入地图、交互式修改任意单元格（起点 `S`、终点 `G`、静态障碍 `#`、空地 `.`）及保存地图到文件。
   - 内置 **BFS 广度优先搜索**，实时校验终点可达性并给出理论最短路径步数与参考路线。
2. **奖励函数与训练超参数配置**：
   - 支持配置到达终点奖励 $R_{\text{goal}}$、每步常规代价 $R_{\text{step}}$、撞障惩罚 $R_{\text{obs}}$；
   - 支持配置训练回合数、每回合最大步数、学习率 $\alpha$、折扣因子 $\gamma$、探索率 $\epsilon$（支持固定 $\epsilon$ 与衰减 $\epsilon$ 切换）及固定随机种子。
3. **表格型 Q-Learning 核心训练与收敛统计**：
   - 自行实现二维状态-动作 Q 表、`ε-greedy` 动作选择（含并列最大值随机破平局）、边界/撞障原地惩罚机制与终点终止状态价值更新；
   - 输出采样/逐回合步数与成功状态、10 段式字符画收敛柱状图，并支持任意回合区间明细查询。
4. **路线动态演示与 Q 表可视化**：
   - 支持终端彩色逐帧寻路动画演示、按回车单步推演（实时观测四方向 Q 值）、全局最优策略箭头图 (`↑ ↓ ← →`)、最大 Q 值分布表以及单点四方向 Q 值精确查询。
5. **数据持久化与异常输入容错**：
   - 支持 Q 表模型（`.qtable`，含地图尺寸与结构签名校验）、历史训练摘要库（`.db`，含重复记录检测）、逐回合日志（`.csv`）的保存与跨进程重新加载；
   - 对空输入、非法字符、数值越界、文件不存在、损坏地图格式、终点不可达等边界情况进行拦截处理。
6. **多随机种子评估与对比实验**：
   - **菜单 `[6]` 多随机种子正式评估**：关闭随机探索（$\epsilon = 0$），使用多组固定随机种子独立重复训练与评估，统计成功率、平均步数并与 BFS 最短路逐项比对；
   - **菜单 `[7]` 超参数与奖励对比实验**：控制变量对比不同探索率 $\epsilon$、学习率 $\alpha$ 与奖励函数设置（含正步长奖励导致机器人“原地刷分”反例）；
   - **菜单 `[8]` 动态改变地图重训练实验**：在原最优路线必经点新增障碍 `#`，对比“保留原 Q 表继续重训练”与“清空 Q 表从零重训练”重新学会绕行路线所需的回合数；
   - **菜单 `[9]` 一键全流程演示**：自动串联地图基准、多回合训练、动态寻路动画、Q 表保存重载及多种子评估。

---

## 二、开发环境与编译器说明

- **操作系统**：Windows 10 / Windows 11（兼容 Linux / macOS 终端）
- **编译器版本**：TDM-GCC / MinGW-w64 `g++ 10.3.0`（支持 **C++17** 标准的 `g++ >= 8.0`、`clang++ >= 9.0` 或 MSVC `VS 2019/2022` 均可编译）
- **外部依赖**：无第三方库依赖，全程使用相对路径访问 `data/` 目录。

---

## 三、工程目录结构

```text
Project15_GridRobotRL/
├── include/                              # 头文件目录
│   ├── Types.h                           # 核心枚举、结构体与配置类型定义
│   ├── GridMap.h                         # 网格地图管理、环境步进动力学与 BFS 最短路
│   ├── QLearningAgent.h                  # 表格型 Q-Learning 智能体核心算法类
│   ├── DataManager.h                     # 地图、Q表、训练记录与 CSV 持久化管理类
│   ├── ExperimentRunner.h                # 多种子评估与参数对比实验类
│   ├── InputHelper.h                     # 安全输入校验与 UTF-8/ANSI 终端工具
│   └── MenuUI.h                          # 控制台分级交互菜单与动态可视化类
├── src/                                  # 源文件实现目录
│   ├── main.cpp                          # 程序入口
│   ├── GridMap.cpp
│   ├── QLearningAgent.cpp
│   ├── DataManager.cpp
│   ├── ExperimentRunner.cpp
│   ├── InputHelper.cpp
│   └── MenuUI.cpp
├── data/                                 # 数据文件目录（详见 data/DATA_FORMAT.md）
│   ├── maps/                             # 6组预设测试地图（正常/迷宫/双通道/不可达/损坏格式）
│   ├── models/                           # Q表模型保存目录 (.qtable)
│   ├── records/                          # 训练记录库与评估报表导出目录 (.db / .csv)
│   └── DATA_FORMAT.md                    # 数据文件字段含义及格式规范说明
├── docs/                                 # 实验报告目录
│   └── 实验报告_项目15_网格机器人强化学习系统.md
├── tests/
│   └── run_verification.ps1              # 自动化功能回归与异地目录独立编译测试脚本
├── build.bat                             # Windows 一键编译脚本
├── run.bat                               # Windows 一键编译并启动脚本
├── Makefile                              # GNU Make / mingw32-make 构建文件
├── CMakeLists.txt                        # CMake 跨平台工程配置文件
└── README.md                             # 编译与运行说明文档
```

---

## 四、编译与运行说明

### 方式 1：Windows 批处理脚本一键编译运行
双击 `run.bat`，或在终端（PowerShell / CMD）中执行：
```powershell
.\build.bat
.\grid_robot_rl.exe
```

### 方式 2：命令行手动使用 `g++` 编译
```powershell
g++ -std=c++17 -O2 -Wall -Wextra -Iinclude src/main.cpp src/GridMap.cpp src/QLearningAgent.cpp src/DataManager.cpp src/ExperimentRunner.cpp src/InputHelper.cpp src/MenuUI.cpp -o grid_robot_rl.exe
.\grid_robot_rl.exe
```

### 方式 3：使用 `mingw32-make` 或 `CMake` 构建
```powershell
# 使用 Make:
mingw32-make

# 或使用 CMake:
mkdir build && cd build
cmake ..
cmake --build .
```

### 方式 4：运行自动化回归测试脚本
```powershell
powershell -ExecutionPolicy Bypass -File .\tests\run_verification.ps1
```
