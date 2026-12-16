#ifndef QLEARNING_AGENT_H
#define QLEARNING_AGENT_H

#include "GridMap.h"
#include "Types.h"
#include <array>
#include <functional>
#include <random>
#include <string>
#include <vector>

// 贪心策略推演轨迹结果（关闭探索 ε=0）
struct GreedyRollout {
    bool reachedGoal = false;           // 是否成功到达终点
    int steps = 0;                      // 实际步数
    int obstacleHits = 0;               // 撞障次数
    double totalReward = 0.0;           // 累计奖励
    bool detectedLoop = false;          // 是否检测到死循环（策略未收敛时常见）
    std::vector<Position> trajectory;   // 经过的位置序列（含起点）
    std::vector<Action> actions;        // 每一步采取的动作
};

class QLearningAgent {
public:
    static constexpr int NUM_ACTIONS = 4;

    QLearningAgent();

    // 根据地图尺寸初始化/清空 Q 表（全部置 0.0）
    void resetQTable(int rows, int cols);

    // 设置随机数种子
    void setSeed(unsigned int seed);

    // 动作选择：ε-greedy 策略（当 greedy 或多个动作并列最大Q值时，随机打破平局）
    Action selectAction(int state, double epsilon);

    // 纯贪心确定性评估动作选择（关闭随机探索 ε=0；若并列最大则按固定次序或首个最大，保证评估100%可复现）
    Action selectGreedyActionDeterministic(int state) const;

    // 核心 Q-Learning 单步更新公式
    // 若 reachedGoal == true（到达终点），严格不计算后续状态价值：
    //   target = reward
    // 否则：
    //   target = reward + gamma * max_{a'} Q(nextState, a')
    // Q(state, action) <- Q(state, action) + alpha * (target - Q(state, action))
    void updateQ(int state, Action action, double reward, int nextState, bool reachedGoal,
                 double alpha, double gamma);

    // 执行完整多回合训练，返回每一回合的记录
    // 可选传入回调函数以便界面按进度显示
    std::vector<EpisodeRecord> train(
        const GridMap& map,
        const TrainConfig& trainCfg,
        const RewardConfig& rewardCfg,
        bool resetBeforeTrain = true,
        std::function<void(const EpisodeRecord&)> onEpisodeEnd = nullptr);

    // 正式评估：关闭随机探索（ε=0），从起点推演学到的最优路线
    GreedyRollout rolloutGreedy(
        const GridMap& map,
        const RewardConfig& rewardCfg,
        int maxSteps = 200) const;

    // Q 表查询与修改接口（支持保存与加载）
    bool isInitializedFor(int rows, int cols) const;
    int getRows() const { return rows_; }
    int getCols() const { return cols_; }
    bool hasTrained() const { return trained_; }
    void setTrained(bool val) { trained_ = val; }

    double getQValue(int row, int col, Action action) const;
    double getQValueByState(int state, int actionIdx) const;
    void setQValueByState(int state, int actionIdx, double value);

    double getMaxQValue(int row, int col) const;
    Action getBestAction(int row, int col) const;
    bool isStateAllZero(int row, int col) const;

    const std::vector<std::array<double, NUM_ACTIONS>>& getRawTable() const { return qTable_; }

    // 生成训练统计摘要
    static TrainingSessionSummary summarizeSession(
        const GridMap& map,
        const TrainConfig& trainCfg,
        const RewardConfig& rewardCfg,
        const std::vector<EpisodeRecord>& records,
        const GreedyRollout& evalRollout,
        const std::string& timestamp);

private:
    int rows_;
    int cols_;
    bool trained_;
    // 二维表格结构：qTable_[state][action]，其中 state = row * cols + col, action in 0..3
    std::vector<std::array<double, NUM_ACTIONS>> qTable_;
    std::mt19937 rng_;
};

#endif // QLEARNING_AGENT_H
