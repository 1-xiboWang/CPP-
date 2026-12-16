#include "ExperimentRunner.h"
#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iomanip>

namespace fs = std::filesystem;

MultiSeedReport ExperimentRunner::runMultiSeedEvaluation(
    const GridMap& map,
    const TrainConfig& baseCfg,
    const RewardConfig& rewardCfg,
    const std::vector<unsigned int>& seeds) {

    MultiSeedReport report;
    report.mapName = map.getName();
    BFSResult bfs = map.computeBFSShortestPath();
    report.bfsReachable = bfs.reachable;
    report.bfsShortestSteps = bfs.reachable ? bfs.shortestSteps : -1;
    report.baseTrainCfg = baseCfg;
    report.rewardCfg = rewardCfg;

    if (seeds.empty()) {
        return report;
    }

    double sumTrainSR = 0.0;
    double sumTrainSuccessSteps = 0.0;
    int seedsWithTrainSuccess = 0;

    int formalSuccessSeeds = 0;
    double sumFormalSteps = 0.0;

    for (unsigned int seed : seeds) {
        TrainConfig cfg = baseCfg;
        cfg.seed = seed;

        QLearningAgent agent;
        std::vector<EpisodeRecord> records = agent.train(map, cfg, rewardCfg, true);
        // 正式评估：严格关闭随机探索 (ε = 0)，推演贪心策略
        GreedyRollout eval = agent.rolloutGreedy(map, rewardCfg, cfg.maxStepsPerEpisode);
        TrainingSessionSummary summary = QLearningAgent::summarizeSession(
            map, cfg, rewardCfg, records, eval, "");

        SeedEvalEntry entry;
        entry.seed = seed;
        entry.totalTrainEpisodes = cfg.episodes;

        long long totalSuccSteps = 0;
        for (const auto& r : records) {
            if (r.reachedGoal) {
                ++entry.trainSuccessCount;
                totalSuccSteps += r.steps;
            }
        }
        entry.trainSuccessRate = summary.trainSuccessRate;
        if (entry.trainSuccessCount > 0) {
            entry.trainSuccessAvgSteps = static_cast<double>(totalSuccSteps) / entry.trainSuccessCount;
            sumTrainSuccessSteps += entry.trainSuccessAvgSteps;
            ++seedsWithTrainSuccess;
        }

        int tailWin = std::min(50, static_cast<int>(records.size()));
        int tailSuccCnt = 0;
        long long tailSuccSteps = 0;
        for (int i = static_cast<int>(records.size()) - tailWin; i < static_cast<int>(records.size()); ++i) {
            if (records[i].reachedGoal) {
                ++tailSuccCnt;
                tailSuccSteps += records[i].steps;
            }
        }
        if (tailSuccCnt > 0) {
            entry.last50SuccessAvgSteps = static_cast<double>(tailSuccSteps) / tailSuccCnt;
        }

        entry.firstSuccessEpisode = summary.firstSuccessEpisode;
        entry.convergeEpisode = summary.convergeEpisode;
        entry.formalEvalSuccess = eval.reachedGoal;
        entry.formalEvalSteps = eval.steps;
        entry.formalEvalReward = eval.totalReward;

        if (eval.reachedGoal) {
            ++formalSuccessSeeds;
            sumFormalSteps += eval.steps;
            if (bfs.reachable) {
                entry.diffFromBFS = eval.steps - bfs.shortestSteps;
                if (entry.diffFromBFS == 0) {
                    ++report.optimalSeedCount;
                }
            }
        }

        sumTrainSR += entry.trainSuccessRate;
        report.entries.push_back(entry);
    }

    report.overallTrainSuccessRate = sumTrainSR / static_cast<double>(seeds.size());
    if (seedsWithTrainSuccess > 0) {
        report.overallTrainSuccessAvgSteps = sumTrainSuccessSteps / seedsWithTrainSuccess;
    }
    report.formalEvalSuccessRate = 100.0 * static_cast<double>(formalSuccessSeeds) / static_cast<double>(seeds.size());
    if (formalSuccessSeeds > 0) {
        report.formalEvalSuccessAvgSteps = sumFormalSteps / formalSuccessSeeds;
    }

    return report;
}

static ParamComparisonRow evaluateGroupAcrossSeeds(
    const std::string& label,
    const GridMap& map,
    const TrainConfig& cfg,
    const RewardConfig& rew,
    const std::string& note) {

    const std::vector<unsigned int> fixedSeeds = {42, 101, 2026};
    MultiSeedReport rep = ExperimentRunner::runMultiSeedEvaluation(map, cfg, rew, fixedSeeds);

    ParamComparisonRow row;
    row.groupLabel = label;
    row.trainCfg = cfg;
    row.rewardCfg = rew;
    row.avgTrainSuccessRate = rep.overallTrainSuccessRate;
    row.avgTrainSuccessSteps = rep.overallTrainSuccessAvgSteps;
    row.formalEvalSuccessRate = rep.formalEvalSuccessRate;
    row.formalEvalAvgSteps = rep.formalEvalSuccessAvgSteps;
    row.note = note;

    double convSum = 0.0;
    int convCnt = 0;
    for (const auto& e : rep.entries) {
        if (e.convergeEpisode > 0) {
            convSum += e.convergeEpisode;
            ++convCnt;
        }
    }
    row.avgConvergeEpisode = (convCnt > 0) ? (convSum / convCnt) : -1.0;
    return row;
}

std::vector<ParamComparisonRow> ExperimentRunner::compareExplorationRates(
    const GridMap& map,
    const TrainConfig& baseCfg,
    const RewardConfig& rewardCfg) {

    std::vector<ParamComparisonRow> results;
    struct CaseDef { double eps; const char* tag; const char* note; };
    const CaseDef cases[] = {
        {0.00, "ε = 0.00 (纯贪心无探索)", "仅靠初始0值平局破除，复杂地图易陷局部次优"},
        {0.05, "ε = 0.05 (低探索率)",     "利用充分，后期路径极稳，但初期发现终点稍慢"},
        {0.20, "ε = 0.20 (均衡探索率)",   "探索与利用平衡最佳，快速收敛至BFS最短路"},
        {0.50, "ε = 0.50 (高探索率)",     "训练期随机绕路多、步数偏高，但Q表覆盖广"},
        {0.90, "ε = 0.90 (极高随机游走)", "训练期近似盲目游走、成功率低，但贪心评估仍可用"}
    };

    for (const auto& c : cases) {
        TrainConfig cfg = baseCfg;
        cfg.useEpsilonDecay = false;
        cfg.epsilon = c.eps;
        results.push_back(evaluateGroupAcrossSeeds(c.tag, map, cfg, rewardCfg, c.note));
    }
    return results;
}

std::vector<ParamComparisonRow> ExperimentRunner::compareLearningRates(
    const GridMap& map,
    const TrainConfig& baseCfg,
    const RewardConfig& rewardCfg) {

    std::vector<ParamComparisonRow> results;
    struct CaseDef { double alpha; const char* tag; const char* note; };
    const CaseDef cases[] = {
        {0.02, "α = 0.02 (极小步长)", "Q值反向传播极慢，需更多回合才能传回起点"},
        {0.15, "α = 0.15 (标准步长)", "价值更新平稳迅速，收敛速度与稳定性俱佳"},
        {0.50, "α = 0.50 (较大步长)", "确定性网格中传播快，适合静态环境快速学习"},
        {0.95, "α = 0.95 (激进步长)", "单次样本几乎覆盖旧值，在随机环境易震荡"}
    };

    for (const auto& c : cases) {
        TrainConfig cfg = baseCfg;
        cfg.alpha = c.alpha;
        results.push_back(evaluateGroupAcrossSeeds(c.tag, map, cfg, rewardCfg, c.note));
    }
    return results;
}

std::vector<ParamComparisonRow> ExperimentRunner::compareRewardSettings(
    const GridMap& map,
    const TrainConfig& baseCfg) {

    std::vector<ParamComparisonRow> results;

    RewardConfig rStandard{100.0, -1.0, -10.0};
    results.push_back(evaluateGroupAcrossSeeds(
        "标准奖励 (+100 / -1 / -10)", map, baseCfg, rStandard,
        "负步长激励最短路径，撞障惩罚合理，稳定最优"));

    RewardConfig rZeroStep{100.0, 0.0, -5.0};
    results.push_back(evaluateGroupAcrossSeeds(
        "零步长代价 (+100 / 0 / -5)", map, baseCfg, rZeroStep,
        "仅靠折扣因子γ区分远近，当γ=1时无法保证最短路"));

    RewardConfig rHarshObs{100.0, -1.0, -100.0};
    results.push_back(evaluateGroupAcrossSeeds(
        "重度撞障惩罚 (+100 / -1 / -100)", map, baseCfg, rHarshObs,
        "机器人极度畏惧障碍边缘，狭窄通道探索变保守"));

    // 经典失败/异常案例：每走一步给正奖励 (+2.0)，诱导机器人原地来回刷分而不去终点！
    RewardConfig rPositiveStep{50.0, +2.0, -5.0};
    results.push_back(evaluateGroupAcrossSeeds(
        "反例:正步长奖励 (+50 / +2 / -5)", map, baseCfg, rPositiveStep,
        "[典型失败案例] 机器人学会原地往返刷正分，拒绝前往终点!"));

    return results;
}

MapAdaptationReport ExperimentRunner::runDynamicMapRetraining(
    const GridMap& map,
    const TrainConfig& baseCfg,
    const RewardConfig& rewardCfg) {

    MapAdaptationReport rep;
    rep.originalMap = map;

    BFSResult oldBfs = map.computeBFSShortestPath();
    if (!oldBfs.reachable || oldBfs.shortestSteps < 3) {
        rep.valid = false;
        rep.message = "当前地图终点不可达或路径过短，无法进行中途封路重训练实验。";
        return rep;
    }
    rep.oldBfsSteps = oldBfs.shortestSteps;

    // 1. 在原地图上完成初始训练
    QLearningAgent baseAgent;
    std::vector<EpisodeRecord> initRecs = baseAgent.train(map, baseCfg, rewardCfg, true);
    GreedyRollout initEval = baseAgent.rolloutGreedy(map, rewardCfg, baseCfg.maxStepsPerEpisode);
    TrainingSessionSummary initSum = QLearningAgent::summarizeSession(
        map, baseCfg, rewardCfg, initRecs, initEval, "");

    if (!initEval.reachedGoal || initEval.trajectory.size() < 4) {
        rep.valid = false;
        rep.message = "初始地图在当前参数下尚未学会有效路线，请先使用合理参数（如默认参数）再运行此实验。";
        return rep;
    }
    rep.oldLearnedPath = initEval.trajectory;
    rep.oldConvergeEp = initSum.convergeEpisode;

    // 2. 在原学到的路线上寻找一个关键中间位置设为静态障碍 '#'，且保证封堵后终点仍然有其他绕行路径可达
    bool foundBlockPos = false;
    // 优先从路径中段挑选，效果最直观
    size_t mid = initEval.trajectory.size() / 2;
    std::vector<size_t> candidateIndices;
    for (size_t offset = 0; offset < initEval.trajectory.size(); ++offset) {
        if (mid + offset < initEval.trajectory.size() - 1 && mid + offset >= 1) {
            candidateIndices.push_back(mid + offset);
        }
        if (offset > 0 && mid >= offset + 1) {
            candidateIndices.push_back(mid - offset);
        }
    }

    for (size_t idx : candidateIndices) {
        Position cand = initEval.trajectory[idx];
        if (cand == map.getStartPos() || cand == map.getGoalPos()) continue;

        GridMap testMap = map;
        std::string err;
        if (testMap.setCell(cand.row, cand.col, CellType::OBSTACLE, err)) {
            BFSResult newBfs = testMap.computeBFSShortestPath();
            if (newBfs.reachable) {
                rep.modifiedMap = testMap;
                rep.modifiedMap.setName(map.getName() + "[动态新增障碍]");
                rep.addedObstaclePos = cand;
                rep.newBfsSteps = newBfs.shortestSteps;
                foundBlockPos = true;
                break;
            }
        }
    }

    if (!foundBlockPos) {
        rep.valid = false;
        rep.message = "原路线上的所有节点均为唯一必经咽喉点（封锁任一节点都会使终点完全不可达），建议换用 map_01 或 map_03 测试绕行重训练。";
        return rep;
    }

    // 3. 方案A：保留旧 Q 表（知识迁移），在修改后的新地图上继续训练，观察多少回合重新稳定学会绕行路线
    QLearningAgent transferAgent = baseAgent; // 拷贝已有 Q 表
    std::vector<EpisodeRecord> transRecs = transferAgent.train(rep.modifiedMap, baseCfg, rewardCfg, false);
    GreedyRollout transEval = transferAgent.rolloutGreedy(rep.modifiedMap, rewardCfg, baseCfg.maxStepsPerEpisode);
    TrainingSessionSummary transSum = QLearningAgent::summarizeSession(
        rep.modifiedMap, baseCfg, rewardCfg, transRecs, transEval, "");

    rep.transferFirstSuccessEp = transSum.firstSuccessEpisode;
    rep.transferConvergeEp = transSum.convergeEpisode;
    rep.transferEvalSuccess = transEval.reachedGoal;
    rep.transferEvalSteps = transEval.steps;
    rep.transferLearnedPath = transEval.trajectory;

    // 4. 方案B：清空 Q 表从零重新训练（对照基准）
    QLearningAgent scratchAgent;
    std::vector<EpisodeRecord> scratchRecs = scratchAgent.train(rep.modifiedMap, baseCfg, rewardCfg, true);
    GreedyRollout scratchEval = scratchAgent.rolloutGreedy(rep.modifiedMap, rewardCfg, baseCfg.maxStepsPerEpisode);
    TrainingSessionSummary scratchSum = QLearningAgent::summarizeSession(
        rep.modifiedMap, baseCfg, rewardCfg, scratchRecs, scratchEval, "");

    rep.scratchFirstSuccessEp = scratchSum.firstSuccessEpisode;
    rep.scratchConvergeEp = scratchSum.convergeEpisode;
    rep.scratchEvalSuccess = scratchEval.reachedGoal;
    rep.scratchEvalSteps = scratchEval.steps;
    rep.scratchLearnedPath = scratchEval.trajectory;

    rep.valid = true;
    rep.message = "动态封路与重训练对比实验完成。";
    return rep;
}

bool ExperimentRunner::exportMultiSeedReportCSV(
    const MultiSeedReport& report,
    const std::string& filePath,
    std::string& errorMsg) {

    try {
        fs::path p(filePath);
        if (p.has_parent_path()) fs::create_directories(p.parent_path());
    } catch (...) {}

    std::ofstream ofs(filePath);
    if (!ofs.is_open()) {
        errorMsg = "无法写入多种子评估 CSV 文件：" + filePath;
        return false;
    }

    ofs << "map_name,seed,bfs_shortest_steps,train_episodes,train_success_rate_pct,train_success_avg_steps,"
        << "first_success_ep,converge_ep,formal_eval_success,formal_eval_steps,diff_from_bfs,formal_eval_reward\n";
    ofs << std::fixed << std::setprecision(2);
    for (const auto& e : report.entries) {
        ofs << "\"" << report.mapName << "\","
            << e.seed << ","
            << report.bfsShortestSteps << ","
            << e.totalTrainEpisodes << ","
            << e.trainSuccessRate << ","
            << e.trainSuccessAvgSteps << ","
            << e.firstSuccessEpisode << ","
            << e.convergeEpisode << ","
            << (e.formalEvalSuccess ? 1 : 0) << ","
            << e.formalEvalSteps << ","
            << e.diffFromBFS << ","
            << e.formalEvalReward << "\n";
    }
    ofs.close();
    return true;
}

bool ExperimentRunner::exportParamComparisonCSV(
    const std::vector<ParamComparisonRow>& rows,
    const std::string& filePath,
    std::string& errorMsg) {

    try {
        fs::path p(filePath);
        if (p.has_parent_path()) fs::create_directories(p.parent_path());
    } catch (...) {}

    std::ofstream ofs(filePath);
    if (!ofs.is_open()) {
        errorMsg = "无法写入参数对比实验 CSV 文件：" + filePath;
        return false;
    }

    ofs << "group,alpha,gamma,epsilon,reward_goal,reward_step,reward_obstacle,"
        << "avg_train_success_rate_pct,avg_train_success_steps,avg_converge_ep,"
        << "formal_eval_success_rate_pct,formal_eval_avg_steps,note\n";
    ofs << std::fixed << std::setprecision(2);
    for (const auto& r : rows) {
        ofs << "\"" << r.groupLabel << "\","
            << r.trainCfg.alpha << ","
            << r.trainCfg.gamma << ","
            << r.trainCfg.epsilon << ","
            << r.rewardCfg.goalReward << ","
            << r.rewardCfg.stepReward << ","
            << r.rewardCfg.obstacleReward << ","
            << r.avgTrainSuccessRate << ","
            << r.avgTrainSuccessSteps << ","
            << r.avgConvergeEpisode << ","
            << r.formalEvalSuccessRate << ","
            << r.formalEvalAvgSteps << ","
            << "\"" << r.note << "\"\n";
    }
    ofs.close();
    return true;
}
