#ifndef MENU_UI_H
#define MENU_UI_H

#include "DataManager.h"
#include "ExperimentRunner.h"
#include "GridMap.h"
#include "QLearningAgent.h"
#include "Types.h"
#include <string>
#include <vector>

class MenuUI {
public:
    MenuUI();
    void run();

private:
    GridMap currentMap_;
    TrainConfig trainCfg_;
    RewardConfig rewardCfg_;
    QLearningAgent agent_;
    std::vector<EpisodeRecord> lastEpisodeRecords_;
    std::vector<TrainingSessionSummary> sessionHistory_;
    const std::string historyDbPath_ = "data/records/session_history.db";

    // 顶部状态看板与主菜单渲染
    void printBannerAndStatus() const;

    // 网格可视化辅助函数
    void renderMapWithOptionalPath(
        const GridMap& map,
        const std::vector<Position>* path = nullptr,
        const Position* robotCurrentPos = nullptr) const;

    void renderPolicyArrowGrid(const GridMap& map, const QLearningAgent& agent) const;
    void renderMaxQGrid(const GridMap& map, const QLearningAgent& agent) const;
    void renderConvergenceChart(const std::vector<EpisodeRecord>& records, int bfsSteps) const;

    // 各级子菜单处理函数
    void handleMapMenu();
    void handleConfigMenu();
    void handleTrainingMenu();
    void handleRouteDemoAndInspectMenu();
    void handlePersistenceAndHistoryMenu();
    void handleMultiSeedAcceptanceEval();
    void handleParamSensitivityMenu();
    void handleDynamicMapAdaptationExp();
    void handleShowcaseDemoFlow();

    // 内部交互子操作
    void subLoadMapFromFile();
    void subCreateNewMapManual();
    void subEditMapCells();
    void subSaveCurrentMap();
    void subAnimateLearnedRoute(const GreedyRollout& rollout, int frameDelayMs) const;
    void subQueryEpisodeDetails() const;
};

#endif // MENU_UI_H
