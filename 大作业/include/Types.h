#ifndef TYPES_H
#define TYPES_H

#include <string>
#include <vector>

// 网格单元格类型
enum class CellType {
    EMPTY = 0,      // 空地 '.'
    OBSTACLE = 1,   // 静态障碍 '#'
    START = 2,      // 起点 'S'
    GOAL = 3        // 终点 'G'
};

// 机器人动作枚举（仅允许上下左右四个方向）
enum class Action {
    UP = 0,
    DOWN = 1,
    LEFT = 2,
    RIGHT = 3
};

// 二维网格坐标
struct Position {
    int row = 0;
    int col = 0;

    bool operator==(const Position& other) const {
        return row == other.row && col == other.col;
    }
    bool operator!=(const Position& other) const {
        return !(*this == other);
    }
};

// 奖励函数配置参数
struct RewardConfig {
    double goalReward = 100.0;      // 到达终点奖励
    double stepReward = -1.0;       // 每走一步的常规反馈（通常为负，鼓励最短路）
    double obstacleReward = -10.0;  // 撞击障碍或边界的惩罚
};

// Q-Learning 训练超参数配置
struct TrainConfig {
    int episodes = 500;             // 训练总回合数
    int maxStepsPerEpisode = 200;   // 每回合最大步数上限
    double alpha = 0.15;            // 学习率 (0, 1]
    double gamma = 0.95;            // 折扣因子 [0, 1]
    double epsilon = 0.20;          // 探索率 [0, 1]
    bool useEpsilonDecay = false;   // 是否启用探索率线性/指数衰减（可选开关）
    double epsilonDecay = 0.995;    // 每回合探索率衰减系数
    double minEpsilon = 0.02;       // 最小探索率下限
    unsigned int seed = 42;         // 随机数种子
};

// 单回合训练结果记录
struct EpisodeRecord {
    int episodeIndex = 0;           // 回合编号（从1开始）
    int steps = 0;                  // 本回合实际执行步数
    double totalReward = 0.0;       // 本回合累计总奖励
    int obstacleHits = 0;           // 本回合撞击障碍/边界次数
    bool reachedGoal = false;       // 是否成功到达终点
    double usedEpsilon = 0.0;       // 本回合使用的探索率
};

// 一次完整训练任务的摘要记录（用于历史记录管理、查询、查重与保存）
struct TrainingSessionSummary {
    std::string sessionId;          // 记录唯一标识（如地图名+种子+参数摘要）
    std::string timestamp;          // 训练完成时间
    std::string mapName;            // 地图名称
    int rows = 0;
    int cols = 0;
    int bfsShortestSteps = -1;      // BFS理论最短步数
    TrainConfig trainCfg;           // 训练超参数
    RewardConfig rewardCfg;         // 奖励参数
    double trainSuccessRate = 0.0;  // 训练期总体成功率 (%)
    double last50SuccessRate = 0.0; // 最后50回合成功率 (%)
    int firstSuccessEpisode = -1;   // 首次成功到达终点的回合号（未成功为-1）
    int convergeEpisode = -1;       // 连续10回合成功且步数接近最优的收敛回合号
    bool evalSuccess = false;       // 正式评估（关闭探索 ε=0）是否到达终点
    int evalSteps = 0;              // 正式评估（ε=0）所走步数
    double evalReward = 0.0;        // 正式评估（ε=0）累计奖励
};

// BFS 最短路搜索结果
struct BFSResult {
    bool reachable = false;         // 终点是否可达
    int shortestSteps = -1;         // 最短路步数（不可达为-1）
    int visitedNodes = 0;           // 搜索扩展节点数
    std::vector<Position> path;     // 从起点到终点的完整坐标序列（含起点与终点）
};

// 单步环境交互返回结果
struct StepOutcome {
    Position nextPos;               // 动作执行后的位置
    double reward = 0.0;            // 获得的即时奖励
    bool done = false;              // 是否到达终点（终止状态）
    bool hitObstacle = false;       // 是否撞到静态障碍或地图边界
};

// 动作辅助函数声明
inline std::string actionToArrow(Action a) {
    switch (a) {
        case Action::UP:    return "^";
        case Action::DOWN:  return "v";
        case Action::LEFT:  return "<";
        case Action::RIGHT: return ">";
    }
    return "?";
}

inline std::string actionToUtf8Arrow(Action a) {
    switch (a) {
        case Action::UP:    return "↑";
        case Action::DOWN:  return "↓";
        case Action::LEFT:  return "←";
        case Action::RIGHT: return "→";
    }
    return "?";
}

inline std::string actionToName(Action a) {
    switch (a) {
        case Action::UP:    return "上(UP)";
        case Action::DOWN:  return "下(DOWN)";
        case Action::LEFT:  return "左(LEFT)";
        case Action::RIGHT: return "右(RIGHT)";
    }
    return "未知";
}

#endif // TYPES_H
