#ifndef EXPERIMENT_RUNNER_H
#define EXPERIMENT_RUNNER_H

#include "GridMap.h"
#include "QLearningAgent.h"
#include "Types.h"
#include <string>
#include <vector>

// 单个随机种子的训练与正式评估结果
struct SeedEvalEntry {
    unsigned int seed = 0;
    int totalTrainEpisodes = 0;
    int trainSuccessCount = 0;
    double trainSuccessRate = 0.0;          // 训练阶段成功率 (%)
    double trainSuccessAvgSteps = 0.0;      // 训练阶段所有成功回合的平均步数
    double last50SuccessAvgSteps = 0.0;     // 训练最后50回合中成功回合的平均步数
    int firstSuccessEpisode = -1;           // 首次成功回合
    int convergeEpisode = -1;               // 收敛回合
    bool formalEvalSuccess = false;         // 正式评估 (ε=0) 是否成功到达终点
    int formalEvalSteps = 0;                // 正式评估 (ε=0) 步数
    double formalEvalReward = 0.0;          // 正式评估 (ε=0) 累计奖励
    int diffFromBFS = -1;                   // 与 BFS 最短路的步数差 (formalEvalSteps - bfsSteps)
};

// 多种子综合验收报告
struct MultiSeedReport {
    std::string mapName;
    int bfsShortestSteps = -1;
    bool bfsReachable = false;
    TrainConfig baseTrainCfg;
    RewardConfig rewardCfg;
    std::vector<SeedEvalEntry> entries;

    double overallTrainSuccessRate = 0.0;       // 跨种子平均训练成功率 (%)
    double overallTrainSuccessAvgSteps = 0.0;   // 跨种子训练成功回合平均步数
    double formalEvalSuccessRate = 0.0;         // 正式评估(ε=0)成功率 (%)
    double formalEvalSuccessAvgSteps = 0.0;     // 正式评估(ε=0)成功种子的平均步数
    int optimalSeedCount = 0;                   // 达到 BFS 理论最短步数的种子个数
};

// 参数对比实验单组结果
struct ParamComparisonRow {
    std::string groupLabel;                 // 实验组名称
    TrainConfig trainCfg;
    RewardConfig rewardCfg;
    double avgTrainSuccessRate = 0.0;       // 3个固定种子平均训练成功率 (%)
    double avgTrainSuccessSteps = 0.0;      // 训练成功回合平均步数
    double avgConvergeEpisode = -1.0;       // 平均收敛回合 (-1表示未收敛)
    double formalEvalSuccessRate = 0.0;     // 正式评估 (ε=0) 成功率 (%)
    double formalEvalAvgSteps = 0.0;        // 正式评估成功时的平均步数
    std::string note;                       // 现象简析
};

// 地图改变后重训练实验结果
struct MapAdaptationReport {
    bool valid = false;
    std::string message;
    GridMap originalMap;
    GridMap modifiedMap;
    Position addedObstaclePos;
    int oldBfsSteps = -1;
    int newBfsSteps = -1;
    std::vector<Position> oldLearnedPath;
    int oldConvergeEp = -1;

    // 方案A：保留旧Q表直接在新地图上适应性重训练
    int transferFirstSuccessEp = -1;
    int transferConvergeEp = -1;
    bool transferEvalSuccess = false;
    int transferEvalSteps = 0;
    std::vector<Position> transferLearnedPath;

    // 方案B：清空Q表从零在新地图上重新训练
    int scratchFirstSuccessEp = -1;
    int scratchConvergeEp = -1;
    bool scratchEvalSuccess = false;
    int scratchEvalSteps = 0;
    std::vector<Position> scratchLearnedPath;
};

class ExperimentRunner {
public:
    // 验收要求核心功能：多个固定随机种子重复训练 + 关闭随机探索(ε=0)正式评估 + 与BFS最短路比较
    static MultiSeedReport runMultiSeedEvaluation(
        const GridMap& map,
        const TrainConfig& baseCfg,
        const RewardConfig& rewardCfg,
        const std::vector<unsigned int>& seeds);

    // 拓展功能1A：探索率 ε 对比实验
    static std::vector<ParamComparisonRow> compareExplorationRates(
        const GridMap& map,
        const TrainConfig& baseCfg,
        const RewardConfig& rewardCfg);

    // 拓展功能1B：学习率 α 对比实验
    static std::vector<ParamComparisonRow> compareLearningRates(
        const GridMap& map,
        const TrainConfig& baseCfg,
        const RewardConfig& rewardCfg);

    // 拓展功能1C：奖励设置对比实验（含正步长奖励导致“原地刷分”的典型失败案例）
    static std::vector<ParamComparisonRow> compareRewardSettings(
        const GridMap& map,
        const TrainConfig& baseCfg);

    // 拓展功能2：改变地图（在原学到的最优路径上新增障碍）后重新训练，观察重新学会路线所需回合数
    static MapAdaptationReport runDynamicMapRetraining(
        const GridMap& map,
        const TrainConfig& baseCfg,
        const RewardConfig& rewardCfg);

    // 导出多种子评估报告为 CSV
    static bool exportMultiSeedReportCSV(
        const MultiSeedReport& report,
        const std::string& filePath,
        std::string& errorMsg);

    // 导出参数对比表为 CSV
    static bool exportParamComparisonCSV(
        const std::vector<ParamComparisonRow>& rows,
        const std::string& filePath,
        std::string& errorMsg);
};

#endif // EXPERIMENT_RUNNER_H
