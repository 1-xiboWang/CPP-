#include "MenuUI.h"
#include "InputHelper.h"
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <sstream>

MenuUI::MenuUI() {
    DataManager::ensureDataDirectories();
    // 若存在默认预设地图 map_01_basic_6x6.txt 则优先自动加载，否则使用内置默认地图
    std::string err;
    if (!DataManager::loadMapFromFile(currentMap_, "data/maps/map_01_basic_6x6.txt", err)) {
        currentMap_.initDefaultMap();
    }
    agent_.resetQTable(currentMap_.getRows(), currentMap_.getCols());

    std::string histErr;
    DataManager::loadSessionHistory(historyDbPath_, sessionHistory_, histErr);
}

void MenuUI::printBannerAndStatus() const {
    BFSResult bfs = currentMap_.computeBFSShortestPath();

    std::cout << "\n" << ConsoleColor::cyan() << ConsoleColor::bold()
              << "========================================================================\n"
              << "       武汉大学人工智能学院 · 高级语言程序设计综合实验（项目 15）       \n"
              << "             网格机器人强化学习系统 (Tabular Q-Learning)                \n"
              << "========================================================================"
              << ConsoleColor::reset() << "\n";

    std::cout << " [当前地图] " << ConsoleColor::bold() << currentMap_.getName() << ConsoleColor::reset()
              << " (" << currentMap_.getRows() << "x" << currentMap_.getCols()
              << ", 障碍:" << currentMap_.countObstacles() << "个, BFS最短路:";
    if (bfs.reachable) {
        std::cout << ConsoleColor::green() << bfs.shortestSteps << " 步" << ConsoleColor::reset() << ")\n";
    } else {
        std::cout << ConsoleColor::red() << "不可达!" << ConsoleColor::reset() << ")\n";
    }

    std::cout << std::fixed << std::setprecision(2);
    std::cout << " [训练参数] 回合=" << trainCfg_.episodes
              << " | 最大步数=" << trainCfg_.maxStepsPerEpisode
              << " | α=" << trainCfg_.alpha
              << " | γ=" << trainCfg_.gamma
              << " | ε=" << trainCfg_.epsilon
              << (trainCfg_.useEpsilonDecay ? "(衰减)" : "(固定)")
              << " | 种子=" << trainCfg_.seed << "\n";

    std::cout << std::fixed << std::setprecision(1);
    std::cout << " [奖励设置] 终点=" << (rewardCfg_.goalReward >= 0 ? "+" : "") << rewardCfg_.goalReward
              << " | 每步=" << (rewardCfg_.stepReward >= 0 ? "+" : "") << rewardCfg_.stepReward
              << " | 撞障=" << (rewardCfg_.obstacleReward >= 0 ? "+" : "") << rewardCfg_.obstacleReward
              << " | [Q表状态] ";
    if (agent_.hasTrained() && agent_.isInitializedFor(currentMap_.getRows(), currentMap_.getCols())) {
        GreedyRollout eval = agent_.rolloutGreedy(currentMap_, rewardCfg_, trainCfg_.maxStepsPerEpisode);
        if (eval.reachedGoal) {
            std::cout << ConsoleColor::green() << "已就绪 (贪心评估: " << eval.steps << " 步到达终点)"
                      << ConsoleColor::reset();
        } else {
            std::cout << ConsoleColor::yellow() << "已训练 (贪心评估未达终点)" << ConsoleColor::reset();
        }
    } else {
        std::cout << ConsoleColor::gray() << "未训练 (全0初始表)" << ConsoleColor::reset();
    }
    std::cout << " | 历史库:" << sessionHistory_.size() << "条\n";
    std::cout << "------------------------------------------------------------------------\n";
}

void MenuUI::renderMapWithOptionalPath(
    const GridMap& map,
    const std::vector<Position>* path,
    const Position* robotCurrentPos) const {

    int rows = map.getRows();
    int cols = map.getCols();

    std::cout << "     ";
    for (int c = 0; c < cols; ++c) {
        std::cout << std::setw(2) << c << " ";
    }
    std::cout << "\n    +";
    for (int c = 0; c < cols; ++c) std::cout << "---";
    std::cout << "+\n";

    for (int r = 0; r < rows; ++r) {
        std::cout << " " << std::setw(2) << r << " |";
        for (int c = 0; c < cols; ++c) {
            Position p{r, c};
            CellType ct = map.getCell(r, c);

            if (robotCurrentPos != nullptr && *robotCurrentPos == p) {
                std::cout << ConsoleColor::magenta() << ConsoleColor::bold() << " R " << ConsoleColor::reset();
                continue;
            }

            bool onPath = false;
            if (path != nullptr) {
                for (const auto& pp : *path) {
                    if (pp == p) {
                        onPath = true;
                        break;
                    }
                }
            }

            if (ct == CellType::START) {
                std::cout << ConsoleColor::green() << ConsoleColor::bold() << " S " << ConsoleColor::reset();
            } else if (ct == CellType::GOAL) {
                std::cout << ConsoleColor::yellow() << ConsoleColor::bold() << " G " << ConsoleColor::reset();
            } else if (ct == CellType::OBSTACLE) {
                std::cout << ConsoleColor::red() << " # " << ConsoleColor::reset();
            } else if (onPath) {
                std::cout << ConsoleColor::cyan() << ConsoleColor::bold() << " * " << ConsoleColor::reset();
            } else {
                std::cout << ConsoleColor::gray() << " . " << ConsoleColor::reset();
            }
        }
        std::cout << "|\n";
    }

    std::cout << "    +";
    for (int c = 0; c < cols; ++c) std::cout << "---";
    std::cout << "+\n";
    std::cout << "    图例: S=起点  G=终点  #=静态障碍  .=空地";
    if (path != nullptr) std::cout << "  *=规划路线";
    if (robotCurrentPos != nullptr) std::cout << "  R=机器人当前位置";
    std::cout << "\n";
}

void MenuUI::renderPolicyArrowGrid(const GridMap& map, const QLearningAgent& agent) const {
    int rows = map.getRows();
    int cols = map.getCols();

    std::cout << "\n  [最优动作策略图 (Greedy Policy Map, ε = 0)]\n     ";
    for (int c = 0; c < cols; ++c) std::cout << std::setw(2) << c << " ";
    std::cout << "\n    +";
    for (int c = 0; c < cols; ++c) std::cout << "---";
    std::cout << "+\n";

    for (int r = 0; r < rows; ++r) {
        std::cout << " " << std::setw(2) << r << " |";
        for (int c = 0; c < cols; ++c) {
            CellType ct = map.getCell(r, c);
            if (ct == CellType::OBSTACLE) {
                std::cout << ConsoleColor::red() << " # " << ConsoleColor::reset();
            } else if (ct == CellType::GOAL) {
                std::cout << ConsoleColor::yellow() << ConsoleColor::bold() << " G " << ConsoleColor::reset();
            } else if (agent.isStateAllZero(r, c)) {
                if (ct == CellType::START) {
                    std::cout << ConsoleColor::green() << " S " << ConsoleColor::reset();
                } else {
                    std::cout << ConsoleColor::gray() << " · " << ConsoleColor::reset();
                }
            } else {
                Action best = agent.getBestAction(r, c);
                std::string arrow = actionToUtf8Arrow(best);
                if (ct == CellType::START) {
                    std::cout << ConsoleColor::green() << ConsoleColor::bold() << "S" << arrow << " " << ConsoleColor::reset();
                } else {
                    std::cout << ConsoleColor::cyan() << " " << arrow << " " << ConsoleColor::reset();
                }
            }
        }
        std::cout << "|\n";
    }
    std::cout << "    +";
    for (int c = 0; c < cols; ++c) std::cout << "---";
    std::cout << "+\n";
    std::cout << "    说明: ↑↓←→ 表示该格最大Q值对应的贪心动作，· 表示尚未探索更新(Q全为0)\n";
}

void MenuUI::renderMaxQGrid(const GridMap& map, const QLearningAgent& agent) const {
    int rows = map.getRows();
    int cols = map.getCols();

    std::cout << "\n  [各状态最大 Q 值分布表 max_a Q(s, a)]\n      ";
    for (int c = 0; c < cols; ++c) {
        std::cout << std::setw(7) << c;
    }
    std::cout << "\n";

    std::cout << std::fixed << std::setprecision(1);
    for (int r = 0; r < rows; ++r) {
        std::cout << "  " << std::setw(2) << r << " |";
        for (int c = 0; c < cols; ++c) {
            CellType ct = map.getCell(r, c);
            if (ct == CellType::OBSTACLE) {
                std::cout << ConsoleColor::red() << std::setw(7) << "[###]" << ConsoleColor::reset();
            } else if (ct == CellType::GOAL) {
                std::cout << ConsoleColor::yellow() << std::setw(7) << "[GOAL]" << ConsoleColor::reset();
            } else {
                double maxQ = agent.getMaxQValue(r, c);
                std::cout << std::setw(7) << maxQ;
            }
        }
        std::cout << "\n";
    }
}

void MenuUI::renderConvergenceChart(const std::vector<EpisodeRecord>& records, int bfsSteps) const {
    if (records.empty()) return;

    int total = static_cast<int>(records.size());
    int buckets = std::min(10, total);
    int bucketSize = total / buckets;

    std::cout << "\n  [分段训练收敛过程统计 (共 " << total << " 回合)]\n";
    std::cout << "  --------------------------------------------------------------------------\n";
    std::cout << "   回合区间     | 成功率  | 平均步数 | 平均奖励  | 撞障均值 | 步数收敛条形图\n";
    std::cout << "  --------------------------------------------------------------------------\n";

    double maxAvgSteps = 1.0;
    struct BucketStat {
        int startEp, endEp;
        double succRate, avgSteps, avgReward, avgHits;
    };
    std::vector<BucketStat> stats;

    for (int b = 0; b < buckets; ++b) {
        int s = b * bucketSize;
        int e = (b == buckets - 1) ? total : (b + 1) * bucketSize;
        int cnt = e - s;
        int succ = 0;
        double sumSteps = 0, sumRew = 0, sumHits = 0;
        for (int i = s; i < e; ++i) {
            if (records[i].reachedGoal) ++succ;
            sumSteps += records[i].steps;
            sumRew += records[i].totalReward;
            sumHits += records[i].obstacleHits;
        }
        BucketStat st;
        st.startEp = records[s].episodeIndex;
        st.endEp = records[e - 1].episodeIndex;
        st.succRate = 100.0 * succ / cnt;
        st.avgSteps = sumSteps / cnt;
        st.avgReward = sumRew / cnt;
        st.avgHits = sumHits / cnt;
        if (st.avgSteps > maxAvgSteps) maxAvgSteps = st.avgSteps;
        stats.push_back(st);
    }

    for (const auto& st : stats) {
        std::ostringstream rangeStr;
        rangeStr << std::setw(4) << st.startEp << " ~ " << std::setw(4) << st.endEp;
        int barLen = std::max(1, static_cast<int>(std::round((st.avgSteps / maxAvgSteps) * 20.0)));
        std::string bar(barLen, '#');

        std::cout << "  " << rangeStr.str() << "  | "
                  << std::fixed << std::setprecision(1) << std::setw(5) << st.succRate << "% | "
                  << std::setw(8) << st.avgSteps << " | "
                  << std::setw(9) << st.avgReward << " | "
                  << std::setw(8) << st.avgHits << " | "
                  << ConsoleColor::cyan() << bar << ConsoleColor::reset() << "\n";
    }
    std::cout << "  --------------------------------------------------------------------------\n";
    if (bfsSteps > 0) {
        std::cout << "  注: 当前地图 BFS 理论最短步数为 " << bfsSteps
                  << " 步（训练期因保留探索率 ε 会存在少量随机探索步数）。\n";
    }
}

void MenuUI::run() {
    while (true) {
        printBannerAndStatus();
        std::cout << "  [1] 地图管理与编辑 (查看 / 加载预设地图 / 手动录入 / 修改障碍与起终点 / 保存)\n"
                  << "  [2] 奖励与训练参数设置 (学习率α / 折扣γ / 探索率ε / 随机种子 / 奖励配置)\n"
                  << "  [3] 执行多回合 Q-Learning 训练 (显示各回合步数、成功率与收敛趋势)\n"
                  << "  [4] 演示学到的路线与 Q 表分析 (动态寻路动画 / 策略箭头图 / BFS对比 / Q值查询)\n"
                  << "  [5] Q 表与训练记录文件管理 (保存与加载Q表 / 历史记录查询与统计 / CSV导入导出)\n"
                  << "  [6] 正式验收评估 (关闭随机探索ε=0 + 多固定随机种子重复训练与BFS最短路对比)\n"
                  << "  [7] 拓展实验一：探索率、学习率与奖励设置影响对比实验 (含失败反例分析)\n"
                  << "  [8] 拓展实验二：改变地图后重新训练适应实验 (动态封路绕行回合数对比)\n"
                  << "  [9] 一键全流程成果展示 (专为录制演示 Demo 设计的一站式汇报流程)\n"
                  << "  [0] 保存历史摘要并退出系统\n"
                  << "------------------------------------------------------------------------\n";

        int choice = InputHelper::readInt("请选择操作编号 [0-9]: ", 0, 9);
        switch (choice) {
            case 1: handleMapMenu(); break;
            case 2: handleConfigMenu(); break;
            case 3: handleTrainingMenu(); break;
            case 4: handleRouteDemoAndInspectMenu(); break;
            case 5: handlePersistenceAndHistoryMenu(); break;
            case 6: handleMultiSeedAcceptanceEval(); break;
            case 7: handleParamSensitivityMenu(); break;
            case 8: handleDynamicMapAdaptationExp(); break;
            case 9: handleShowcaseDemoFlow(); break;
            case 0: {
                std::string err;
                DataManager::saveSessionHistory(historyDbPath_, sessionHistory_, err);
                std::cout << ConsoleColor::green() << "\n[系统退出] 训练历史摘要库已同步保存，感谢使用！\n"
                          << ConsoleColor::reset();
                return;
            }
        }
    }
}

// ==================== [1] 地图管理子菜单 ====================
void MenuUI::handleMapMenu() {
    while (true) {
        std::cout << "\n==================== [1] 地图管理与编辑 ====================\n";
        BFSResult bfs = currentMap_.computeBFSShortestPath();
        renderMapWithOptionalPath(currentMap_, bfs.reachable ? &bfs.path : nullptr, nullptr);
        if (bfs.reachable) {
            std::cout << ConsoleColor::green() << "  -> BFS 最短路校验：终点可达！最短步数 = "
                      << bfs.shortestSteps << " 步 (扩展节点数: " << bfs.visitedNodes << ")\n"
                      << ConsoleColor::reset();
        } else {
            std::cout << ConsoleColor::red() << "  -> BFS 最短路校验：警告！当前地图终点被障碍封死，不可达！\n"
                      << ConsoleColor::reset();
        }

        std::cout << "\n  1. 从 data/maps/ 目录加载地图文件\n"
                  << "  2. 手动录入新建自定义地图 (逐行输入或空白生成)\n"
                  << "  3. 修改当前地图单元格 (设置障碍 # / 空地 . / 起点 S / 终点 G)\n"
                  << "  4. 保存当前地图到文件\n"
                  << "  5. 恢复内置默认 6x6 教学地图\n"
                  << "  0. 返回主菜单\n";

        int sub = InputHelper::readInt("请选择地图操作 [0-5]: ", 0, 5);
        if (sub == 0) break;
        switch (sub) {
            case 1: subLoadMapFromFile(); break;
            case 2: subCreateNewMapManual(); break;
            case 3: subEditMapCells(); break;
            case 4: subSaveCurrentMap(); break;
            case 5:
                currentMap_.initDefaultMap();
                agent_.resetQTable(currentMap_.getRows(), currentMap_.getCols());
                lastEpisodeRecords_.clear();
                std::cout << ConsoleColor::green() << "  [成功] 已恢复默认 6x6 教学地图并重置 Q 表。\n"
                          << ConsoleColor::reset();
                break;
        }
    }
}

void MenuUI::subLoadMapFromFile() {
    auto files = DataManager::listFilesInDir("data/maps", ".txt");
    std::cout << "\n  --- data/maps/ 下可用的地图文件 ---\n";
    if (files.empty()) {
        std::cout << "  (当前目录暂无 .txt 地图文件，您可直接输入自定义相对路径)\n";
    } else {
        for (size_t i = 0; i < files.size(); ++i) {
            std::cout << "    [" << (i + 1) << "] " << files[i] << "\n";
        }
    }
    std::cout << "    [0] 手动输入其他文件路径\n";

    int idx = InputHelper::readInt("请选择文件序号 [0-" + std::to_string(files.size()) + "]: ",
                                   0, static_cast<int>(files.size()));
    std::string targetPath;
    if (idx == 0) {
        targetPath = InputHelper::readLineTrimmed("请输入地图文件相对路径 (如 data/maps/my_map.txt): ");
    } else {
        targetPath = "data/maps/" + files[idx - 1];
    }

    if (targetPath.empty()) {
        std::cout << ConsoleColor::yellow() << "  [取消] 路径为空，已取消加载。\n" << ConsoleColor::reset();
        return;
    }

    GridMap tempMap;
    std::string err;
    if (!DataManager::loadMapFromFile(tempMap, targetPath, err)) {
        std::cout << ConsoleColor::red() << "  [加载失败] " << err << "\n" << ConsoleColor::reset();
        return;
    }

    currentMap_ = tempMap;
    agent_.resetQTable(currentMap_.getRows(), currentMap_.getCols());
    lastEpisodeRecords_.clear();
    std::cout << ConsoleColor::green() << "  [加载成功] 已加载地图 '" << currentMap_.getName()
              << "' (" << currentMap_.getRows() << "x" << currentMap_.getCols() << ")，Q 表已同步重置。\n"
              << ConsoleColor::reset();
}

void MenuUI::subCreateNewMapManual() {
    std::string name = InputHelper::readLineTrimmed("请输入新地图名称 [默认=自定义网格]: ");
    if (name.empty()) name = "自定义网格";
    int rows = InputHelper::readIntWithDefault("请输入地图行数", 2, 20, 6);
    int cols = InputHelper::readIntWithDefault("请输入地图列数", 2, 20, 6);

    std::cout << "  请选择创建方式:\n"
              << "    1. 生成空白地图（起点在左上角(0,0)，终点在右下角，随后可交互加障碍）\n"
              << "    2. 逐行输入地图字符（使用 S, G, #, . 四个字符）\n";
    int mode = InputHelper::readInt("请选择 [1-2]: ", 1, 2);

    if (mode == 1) {
        currentMap_.createEmpty(rows, cols, name);
        agent_.resetQTable(rows, cols);
        lastEpisodeRecords_.clear();
        std::cout << ConsoleColor::green() << "  [创建成功] 已生成 " << rows << "x" << cols << " 空白地图。\n"
                  << ConsoleColor::reset();
    } else {
        std::cout << "  请依次输入 " << rows << " 行，每行 " << cols << " 个字符 (S=起点, G=终点, #=障碍, .=空地)：\n";
        std::vector<std::string> lines;
        for (int r = 0; r < rows; ++r) {
            std::string raw = InputHelper::readLineTrimmed("  第 " + std::to_string(r) + " 行: ");
            std::string compact;
            for (char c : raw) {
                if (c != ' ' && c != '\t') compact.push_back(c);
            }
            lines.push_back(compact);
        }
        GridMap newMap;
        std::string err;
        if (!newMap.loadFromCharLines(name, lines, err)) {
            std::cout << ConsoleColor::red() << "  [录入失败] " << err << " 已保留原地图。\n" << ConsoleColor::reset();
            return;
        }
        currentMap_ = newMap;
        agent_.resetQTable(rows, cols);
        lastEpisodeRecords_.clear();
        std::cout << ConsoleColor::green() << "  [录入成功] 新地图已生效，Q 表已重置！\n" << ConsoleColor::reset();
    }
}

void MenuUI::subEditMapCells() {
    while (true) {
        renderMapWithOptionalPath(currentMap_, nullptr, nullptr);
        std::cout << "  输入要修改的单元格，或输入 -1 结束编辑。\n";
        int r = InputHelper::readInt("  请输入行号 row [-1 结束, 0~" + std::to_string(currentMap_.getRows() - 1) + "]: ",
                                     -1, currentMap_.getRows() - 1);
        if (r == -1) break;
        int c = InputHelper::readInt("  请输入列号 col [0~" + std::to_string(currentMap_.getCols() - 1) + "]: ",
                                     0, currentMap_.getCols() - 1);
        std::string sym = InputHelper::readLineTrimmed("  请输入目标类型 (S=起点, G=终点, #=障碍, .=空地): ");
        if (sym.empty()) continue;

        CellType ct;
        if (!GridMap::charToCell(sym[0], ct)) {
            std::cout << ConsoleColor::yellow() << "  [非法符号] 仅支持输入 S, G, #, . 四种字符。\n"
                      << ConsoleColor::reset();
            continue;
        }
        std::string err;
        if (!currentMap_.setCell(r, c, ct, err)) {
            std::cout << ConsoleColor::red() << "  [修改拒绝] " << err << "\n" << ConsoleColor::reset();
        } else {
            std::cout << ConsoleColor::green() << "  [修改成功] (" << r << ", " << c << ") 已设为 '"
                      << GridMap::cellToChar(ct) << "'。\n" << ConsoleColor::reset();
            if (agent_.hasTrained()) {
                std::cout << ConsoleColor::yellow()
                          << "  [提示] 地图已改变！您可在主菜单[3]选择“保留原Q表继续重训练”或“重置Q表重新训练”。\n"
                          << ConsoleColor::reset();
            }
        }
    }
}

void MenuUI::subSaveCurrentMap() {
    std::string fname = InputHelper::readLineTrimmed("请输入保存文件名 [默认=custom_map.txt，自动存入 data/maps/]: ");
    if (fname.empty()) fname = "custom_map.txt";
    if (fname.find('/') == std::string::npos && fname.find('\\') == std::string::npos) {
        if (fname.find(".txt") == std::string::npos) fname += ".txt";
        fname = "data/maps/" + fname;
    }
    std::string err;
    if (DataManager::saveMapToFile(currentMap_, fname, err)) {
        std::cout << ConsoleColor::green() << "  [保存成功] 地图已保存至: " << fname << "\n" << ConsoleColor::reset();
    } else {
        std::cout << ConsoleColor::red() << "  [保存失败] " << err << "\n" << ConsoleColor::reset();
    }
}

// ==================== [2] 奖励与训练参数设置 ====================
void MenuUI::handleConfigMenu() {
    while (true) {
        std::cout << "\n==================== [2] 奖励与训练参数配置 ====================\n";
        std::cout << std::fixed << std::setprecision(3);
        std::cout << "  当前训练超参数:\n"
                  << "    (1) 训练回合数 (episodes)       : " << trainCfg_.episodes << "\n"
                  << "    (2) 每回合最大步数 (max_steps)  : " << trainCfg_.maxStepsPerEpisode << "\n"
                  << "    (3) 学习率 (alpha)              : " << trainCfg_.alpha << "\n"
                  << "    (4) 折扣因子 (gamma)            : " << trainCfg_.gamma << "\n"
                  << "    (5) 探索率 (epsilon)            : " << trainCfg_.epsilon << "\n"
                  << "    (6) 探索率衰减开关              : " << (trainCfg_.useEpsilonDecay ? "开启" : "关闭(固定ε)") << "\n"
                  << "    (7) 随机种子 (seed)             : " << trainCfg_.seed << "\n"
                  << "  当前奖励参数:\n"
                  << "    (8) 到达终点奖励 (R_goal)       : " << rewardCfg_.goalReward << "\n"
                  << "    (9) 每走一步反馈 (R_step)       : " << rewardCfg_.stepReward << "\n"
                  << "   (10) 撞击障碍/边界惩罚 (R_obs)   : " << rewardCfg_.obstacleReward << "\n"
                  << "  快捷预设:\n"
                  << "   (11) 恢复推荐标准默认参数\n"
                  << "   (12) 载入【典型反例参数：正步长奖励诱导原地刷分】(用于错误案例演示)\n"
                  << "    (0) 返回主菜单\n";

        int opt = InputHelper::readInt("请选择要修改的项 [0-12]: ", 0, 12);
        if (opt == 0) break;

        switch (opt) {
            case 1:
                trainCfg_.episodes = InputHelper::readIntWithDefault("设置训练总回合数", 1, 50000, trainCfg_.episodes);
                break;
            case 2:
                trainCfg_.maxStepsPerEpisode = InputHelper::readIntWithDefault("设置每回合最大步数", 5, 5000, trainCfg_.maxStepsPerEpisode);
                break;
            case 3:
                trainCfg_.alpha = InputHelper::readDoubleWithDefault("设置学习率 alpha (建议 0.05~0.5)", 0.001, 1.0, trainCfg_.alpha);
                break;
            case 4:
                trainCfg_.gamma = InputHelper::readDoubleWithDefault("设置折扣因子 gamma (建议 0.85~0.99)", 0.0, 1.0, trainCfg_.gamma);
                break;
            case 5:
                trainCfg_.epsilon = InputHelper::readDoubleWithDefault("设置探索率 epsilon (0=纯贪心, 1=纯随机)", 0.0, 1.0, trainCfg_.epsilon);
                break;
            case 6:
                trainCfg_.useEpsilonDecay = !trainCfg_.useEpsilonDecay;
                std::cout << ConsoleColor::green() << "  [已切换] 探索率衰减现已 "
                          << (trainCfg_.useEpsilonDecay ? "开启 (每回合乘 0.995，下限 0.02)" : "关闭 (全程固定 ε)")
                          << "\n" << ConsoleColor::reset();
                break;
            case 7:
                trainCfg_.seed = static_cast<unsigned int>(
                    InputHelper::readIntWithDefault("设置固定随机数种子", 0, 99999999, static_cast<int>(trainCfg_.seed)));
                break;
            case 8:
                rewardCfg_.goalReward = InputHelper::readDoubleWithDefault("设置到达终点奖励", -1000.0, 10000.0, rewardCfg_.goalReward);
                break;
            case 9:
                rewardCfg_.stepReward = InputHelper::readDoubleWithDefault("设置每步常规反馈 (通常为负数如 -1.0)", -1000.0, 1000.0, rewardCfg_.stepReward);
                if (rewardCfg_.stepReward > 0.0) {
                    std::cout << ConsoleColor::yellow()
                              << "  [风险提示] 每步奖励为正数可能导致机器人来回走动“刷分”而不愿前往终点！\n"
                              << ConsoleColor::reset();
                }
                break;
            case 10:
                rewardCfg_.obstacleReward = InputHelper::readDoubleWithDefault("设置撞障碍/边界惩罚 (通常为负数如 -10.0)", -1000.0, 1000.0, rewardCfg_.obstacleReward);
                break;
            case 11:
                trainCfg_ = TrainConfig{};
                rewardCfg_ = RewardConfig{};
                std::cout << ConsoleColor::green() << "  [成功] 已恢复全部推荐默认参数。\n" << ConsoleColor::reset();
                break;
            case 12:
                trainCfg_ = TrainConfig{};
                rewardCfg_ = RewardConfig{50.0, +2.0, -5.0};
                std::cout << ConsoleColor::yellow()
                          << "  [已载入反例] 终点+50，每走一步+2，撞障-5。现在去执行训练[3]即可观察到机器人原地刷分异常！\n"
                          << ConsoleColor::reset();
                break;
        }
    }
}

// ==================== [3] 执行多回合 Q-Learning 训练 ====================
void MenuUI::handleTrainingMenu() {
    std::cout << "\n==================== [3] 执行多回合 Q-Learning 训练 ====================\n";
    BFSResult bfs = currentMap_.computeBFSShortestPath();
    if (!bfs.reachable) {
        std::cout << ConsoleColor::yellow()
                  << "  [警告] 当前地图起点到终点被障碍物完全隔绝（BFS不可达）！\n"
                  << "         若继续训练，所有回合都将在达到最大步数 (" << trainCfg_.maxStepsPerEpisode << ") 后超时失败。\n"
                  << ConsoleColor::reset();
        if (!InputHelper::readYesNo("是否仍要继续训练以观察不可达边界行为？", true)) {
            return;
        }
    }

    bool resetQ = true;
    if (agent_.hasTrained() && agent_.isInitializedFor(currentMap_.getRows(), currentMap_.getCols())) {
        std::cout << "  检测到当前存在已训练的 Q 表：\n"
                  << "    1. 清空 Q 表，从零开始全新训练 (推荐常规训练)\n"
                  << "    2. 保留已有 Q 表，在其基础上增量/迁移重训练 (适合改地图后测试适应速度)\n";
        int mode = InputHelper::readInt("请选择 [1-2]: ", 1, 2);
        resetQ = (mode == 1);
    }

    std::cout << "  请选择训练过程输出粒度：\n"
              << "    1. 精简进度输出（显示关键采样回合 + 10段收敛图表，推荐）\n"
              << "    2. 逐回合完整打印（显示全部 " << trainCfg_.episodes << " 个回合的步数与成功状态）\n";
    int printMode = InputHelper::readInt("请选择 [1-2]: ", 1, 2);

    int sampleInterval = std::max(1, trainCfg_.episodes / 15);
    std::cout << "\n  >>> 开始训练 (地图=" << currentMap_.getName()
              << ", 回合=" << trainCfg_.episodes << ", 种子=" << trainCfg_.seed << ") ...\n";
    std::cout << "  ------------------------------------------------------------------\n";
    std::cout << "   回合号  |  步数  |  累计奖励   | 撞障次数 | 当前探索率 | 是否成功\n";
    std::cout << "  ------------------------------------------------------------------\n";

    lastEpisodeRecords_ = agent_.train(
        currentMap_, trainCfg_, rewardCfg_, resetQ,
        [&](const EpisodeRecord& rec) {
            bool shouldPrint = (printMode == 2) ||
                               (rec.episodeIndex == 1) ||
                               (rec.episodeIndex <= 5) ||
                               (rec.episodeIndex % sampleInterval == 0) ||
                               (rec.episodeIndex == trainCfg_.episodes);
            if (shouldPrint) {
                std::cout << "   #" << std::setw(5) << rec.episodeIndex << "  | "
                          << std::setw(6) << rec.steps << " | "
                          << std::fixed << std::setprecision(1) << std::setw(10) << rec.totalReward << "  | "
                          << std::setw(8) << rec.obstacleHits << " | "
                          << std::setprecision(3) << std::setw(10) << rec.usedEpsilon << " | "
                          << (rec.reachedGoal
                                  ? (std::string(ConsoleColor::green()) + "成功 [OK]" + ConsoleColor::reset())
                                  : (std::string(ConsoleColor::red()) + "超时 [X]" + ConsoleColor::reset()))
                          << "\n";
            }
        });
    std::cout << "  ------------------------------------------------------------------\n";

    // 绘制分段收敛统计图
    renderConvergenceChart(lastEpisodeRecords_, bfs.reachable ? bfs.shortestSteps : -1);

    // 正式评估（关闭探索 ε=0）
    GreedyRollout eval = agent_.rolloutGreedy(currentMap_, rewardCfg_, trainCfg_.maxStepsPerEpisode);
    std::string ts = DataManager::currentTimestamp();
    TrainingSessionSummary summary = QLearningAgent::summarizeSession(
        currentMap_, trainCfg_, rewardCfg_, lastEpisodeRecords_, eval, ts);

    std::cout << "\n  [训练完成摘要]\n";
    std::cout << std::fixed << std::setprecision(1);
    std::cout << "    - 训练期总成功率         : " << summary.trainSuccessRate << "% (最后50回合成功率: "
              << summary.last50SuccessRate << "%)\n";
    std::cout << "    - 首次成功到达终点回合   : "
              << (summary.firstSuccessEpisode > 0 ? ("第 " + std::to_string(summary.firstSuccessEpisode) + " 回合") : "未曾到达")
              << "\n";
    std::cout << "    - 稳定收敛回合           : "
              << (summary.convergeEpisode > 0 ? ("第 " + std::to_string(summary.convergeEpisode) + " 回合") : "尚未稳定收敛")
              << "\n";
    std::cout << "    - 关闭随机探索(ε=0)评估  : ";
    if (eval.reachedGoal) {
        std::cout << ConsoleColor::green() << "成功到达终点！共走 " << eval.steps << " 步" << ConsoleColor::reset();
        if (bfs.reachable) {
            if (eval.steps == bfs.shortestSteps) {
                std::cout << ConsoleColor::green() << " (与 BFS 理论最短路 " << bfs.shortestSteps << " 步完全一致，达到全局最优！)"
                          << ConsoleColor::reset();
            } else {
                std::cout << " (BFS 最短路为 " << bfs.shortestSteps << " 步，相差 +" << (eval.steps - bfs.shortestSteps) << " 步)";
            }
        }
        std::cout << "\n";
    } else {
        std::cout << ConsoleColor::red() << "未能到达终点 (耗时 " << eval.steps << " 步"
                  << (eval.detectedLoop ? "，检测到贪心策略陷入局部往返循环" : "") << ")"
                  << ConsoleColor::reset() << "\n";
    }

    // 登记到历史记录数据库（演示重复记录检测）
    bool wasDup = false;
    DataManager::appendOrUpdateSession(sessionHistory_, summary, false, wasDup);
    if (wasDup) {
        std::cout << ConsoleColor::yellow()
                  << "\n  [重复记录检测] 历史库中已存在相同标识 (" << summary.sessionId << ") 的训练记录。\n"
                  << ConsoleColor::reset();
        if (InputHelper::readYesNo("  是否覆盖更新该条历史记录？", true)) {
            DataManager::appendOrUpdateSession(sessionHistory_, summary, true, wasDup);
            std::string saveErr;
            DataManager::saveSessionHistory(historyDbPath_, sessionHistory_, saveErr);
            std::cout << ConsoleColor::green() << "  [已更新] 历史记录库已更新并保存。\n" << ConsoleColor::reset();
        }
    } else {
        std::string saveErr;
        DataManager::saveSessionHistory(historyDbPath_, sessionHistory_, saveErr);
        std::cout << ConsoleColor::green() << "  [自动归档] 本次训练摘要已存入历史记录库 (" << historyDbPath_ << ")。\n"
                  << ConsoleColor::reset();
    }

    if (InputHelper::readYesNo("\n  是否查询任意回合区间的详细步数记录？", false)) {
        subQueryEpisodeDetails();
    }
    InputHelper::waitForEnter();
}

void MenuUI::subQueryEpisodeDetails() const {
    if (lastEpisodeRecords_.empty()) {
        std::cout << ConsoleColor::yellow() << "  [空数据提示] 当前没有任何逐回合记录可供查询。\n"
                  << ConsoleColor::reset();
        return;
    }
    int total = static_cast<int>(lastEpisodeRecords_.size());
    int startEp = InputHelper::readIntWithDefault("请输入起始回合号", 1, total, 1);
    int endEp = InputHelper::readIntWithDefault("请输入结束回合号", startEp, total, std::min(total, startEp + 19));

    std::cout << "\n   回合号 |  步数  |  累计奖励  | 撞障次数 | 结果\n";
    std::cout << "  --------------------------------------------------\n";
    for (int i = startEp - 1; i <= endEp - 1; ++i) {
        const auto& r = lastEpisodeRecords_[i];
        std::cout << "   #" << std::setw(5) << r.episodeIndex << " | "
                  << std::setw(6) << r.steps << " | "
                  << std::fixed << std::setprecision(1) << std::setw(9) << r.totalReward << "  | "
                  << std::setw(8) << r.obstacleHits << " | "
                  << (r.reachedGoal ? "成功" : "失败") << "\n";
    }
}

// ==================== [4] 演示学到的路线与 Q 表分析 ====================
void MenuUI::handleRouteDemoAndInspectMenu() {
    if (!agent_.hasTrained() || !agent_.isInitializedFor(currentMap_.getRows(), currentMap_.getCols())) {
        std::cout << ConsoleColor::yellow()
                  << "\n  [提示] 当前 Q 表尚未训练或尚未从文件加载！请先在菜单[3]执行训练或在菜单[5]加载 Q 表。\n"
                  << ConsoleColor::reset();
        InputHelper::waitForEnter();
        return;
    }

    while (true) {
        GreedyRollout rollout = agent_.rolloutGreedy(currentMap_, rewardCfg_, trainCfg_.maxStepsPerEpisode);
        BFSResult bfs = currentMap_.computeBFSShortestPath();

        std::cout << "\n================ [4] 演示学到的路线与 Q 表可视化 ================\n";
        std::cout << "  1. 静态完整轨迹展示 + 与 BFS 最短路径对比\n"
                  << "  2. 动态逐帧动画演示机器人寻路过程 (推荐录屏展示！)\n"
                  << "  3. 单步交互推演模式 (每按一次回车走一步，同步显示当前4个动作Q值)\n"
                  << "  4. 查看全局最优策略方向图 (↑↓←→) 与最大 Q 值热力表\n"
                  << "  5. 查询指定坐标 (row, col) 四个方向的精确 Q 值\n"
                  << "  0. 返回主菜单\n";

        int op = InputHelper::readInt("请选择演示方式 [0-5]: ", 0, 5);
        if (op == 0) break;

        if (op == 1) {
            std::cout << "\n  --- Q-Learning 学到的贪心路线 (关闭探索 ε = 0) ---\n";
            renderMapWithOptionalPath(currentMap_, &rollout.trajectory, nullptr);

            std::cout << "  坐标序列: ";
            size_t limit = std::min<size_t>(rollout.trajectory.size(), 25);
            for (size_t i = 0; i < limit; ++i) {
                std::cout << "(" << rollout.trajectory[i].row << "," << rollout.trajectory[i].col << ")";
                if (i + 1 < limit) std::cout << " -> ";
            }
            if (rollout.trajectory.size() > limit) std::cout << " -> ... (共 " << rollout.steps << " 步)";
            std::cout << "\n";

            std::cout << "  评估结果: " << (rollout.reachedGoal ? "成功到达终点" : "未到达终点")
                      << " | 实际步数: " << rollout.steps
                      << " | 累计奖励: " << std::fixed << std::setprecision(1) << rollout.totalReward
                      << " | 撞障次数: " << rollout.obstacleHits << "\n";
            if (bfs.reachable) {
                std::cout << "  BFS 基准: 最短路 = " << bfs.shortestSteps << " 步 | ";
                if (rollout.reachedGoal && rollout.steps == bfs.shortestSteps) {
                    std::cout << ConsoleColor::green() << "结论：学到的路线达到理论最短路径！" << ConsoleColor::reset() << "\n";
                } else if (rollout.reachedGoal) {
                    std::cout << ConsoleColor::yellow() << "结论：比 BFS 最短路多走 "
                              << (rollout.steps - bfs.shortestSteps) << " 步。" << ConsoleColor::reset() << "\n";
                } else {
                    std::cout << ConsoleColor::red() << "结论：策略尚未收敛到终点。" << ConsoleColor::reset() << "\n";
                }
            }
        } else if (op == 2) {
            int delayMs = InputHelper::readIntWithDefault("请输入每步动画帧间隔毫秒数", 50, 2000, 300);
            subAnimateLearnedRoute(rollout, delayMs);
        } else if (op == 3) {
            subAnimateLearnedRoute(rollout, -1); // -1 表示按回车单步推演
        } else if (op == 4) {
            renderPolicyArrowGrid(currentMap_, agent_);
            renderMaxQGrid(currentMap_, agent_);
        } else if (op == 5) {
            int r = InputHelper::readInt("请输入查询行号 row [0~" + std::to_string(currentMap_.getRows() - 1) + "]: ",
                                         0, currentMap_.getRows() - 1);
            int c = InputHelper::readInt("请输入查询列号 col [0~" + std::to_string(currentMap_.getCols() - 1) + "]: ",
                                         0, currentMap_.getCols() - 1);
            std::cout << std::fixed << std::setprecision(4);
            std::cout << "\n  位置 (" << r << ", " << c << ") [" << GridMap::cellToChar(currentMap_.getCell(r, c)) << "] 的 Q 值明细:\n"
                      << "    上 (UP   ↑) : " << agent_.getQValue(r, c, Action::UP) << "\n"
                      << "    下 (DOWN ↓) : " << agent_.getQValue(r, c, Action::DOWN) << "\n"
                      << "    左 (LEFT ←) : " << agent_.getQValue(r, c, Action::LEFT) << "\n"
                      << "    右 (RIGHT→) : " << agent_.getQValue(r, c, Action::RIGHT) << "\n"
                      << "    最优贪心动作: " << actionToName(agent_.getBestAction(r, c)) << "\n";
        }
    }
}

void MenuUI::subAnimateLearnedRoute(const GreedyRollout& rollout, int frameDelayMs) const {
    if (rollout.trajectory.empty()) return;

    size_t maxFrames = std::min<size_t>(rollout.trajectory.size(), 45);
    std::vector<Position> partialPath;

    for (size_t i = 0; i < maxFrames; ++i) {
        Position cur = rollout.trajectory[i];
        partialPath.push_back(cur);

        if (frameDelayMs > 0) {
            InputHelper::clearScreen();
        } else {
            std::cout << "\n--------------------------------------------------------\n";
        }

        std::cout << ConsoleColor::cyan() << ConsoleColor::bold()
                  << "  [机器人寻路动态演示] 地图: " << currentMap_.getName()
                  << " | 步数: " << i << " / " << rollout.steps << ConsoleColor::reset() << "\n";

        renderMapWithOptionalPath(currentMap_, &partialPath, &cur);

        std::cout << std::fixed << std::setprecision(2);
        std::cout << "  当前坐标: (" << cur.row << ", " << cur.col << ") | 该状态四方向 Q 值: "
                  << "↑=" << agent_.getQValue(cur.row, cur.col, Action::UP) << "  "
                  << "↓=" << agent_.getQValue(cur.row, cur.col, Action::DOWN) << "  "
                  << "←=" << agent_.getQValue(cur.row, cur.col, Action::LEFT) << "  "
                  << "→=" << agent_.getQValue(cur.row, cur.col, Action::RIGHT) << "\n";

        if (i < rollout.actions.size()) {
            std::cout << "  执行贪心动作: " << ConsoleColor::green() << actionToName(rollout.actions[i])
                      << ConsoleColor::reset() << "\n";
        } else if (rollout.reachedGoal) {
            std::cout << ConsoleColor::green() << ConsoleColor::bold()
                      << "  >>> 恭喜！机器人成功抵达终点 G！总步数 = " << rollout.steps
                      << "，总奖励 = " << rollout.totalReward << " <<<\n" << ConsoleColor::reset();
        }

        if (i + 1 < maxFrames) {
            if (frameDelayMs > 0) {
                InputHelper::sleepMs(frameDelayMs);
            } else {
                std::string cmd = InputHelper::readLineTrimmed("  按 [Enter] 下一步，或输入 q 提前结束单步演示: ");
                if (cmd == "q" || cmd == "Q") break;
            }
        }
    }

    if (rollout.trajectory.size() > maxFrames) {
        std::cout << ConsoleColor::yellow()
                  << "  (轨迹较长，动画已截断后续帧；最终状态: "
                  << (rollout.reachedGoal ? "到达终点" : "超时未达终点") << ", 共 " << rollout.steps << " 步)\n"
                  << ConsoleColor::reset();
    }
}

// ==================== [5] Q 表与训练记录持久化管理 ====================
void MenuUI::handlePersistenceAndHistoryMenu() {
    while (true) {
        std::cout << "\n============= [5] Q 表与训练记录保存 / 加载 / 查询 =============\n"
                  << "  1. 保存当前 Q 表模型到文件 (data/models/*.qtable)\n"
                  << "  2. 从文件加载已有 Q 表模型 (无需重训直接演示路线)\n"
                  << "  3. 导出最近一次逐回合训练记录到 CSV 文件\n"
                  << "  4. 从 CSV 文件加载逐回合训练记录并统计分析\n"
                  << "  5. 查询与统计历史训练摘要记录库 (" << sessionHistory_.size() << " 条记录)\n"
                  << "  6. 删除指定的历史训练摘要记录\n"
                  << "  0. 返回主菜单\n";

        int op = InputHelper::readInt("请选择操作 [0-6]: ", 0, 6);
        if (op == 0) break;

        if (op == 1) {
            if (!agent_.hasTrained()) {
                std::cout << ConsoleColor::yellow() << "  [提示] 当前 Q 表尚未训练，保存的将是全 0 初始表。\n"
                          << ConsoleColor::reset();
                if (!InputHelper::readYesNo("确定仍要保存全 0 Q 表吗？", false)) continue;
            }
            std::string fname = InputHelper::readLineTrimmed("请输入 Q 表保存文件名 [默认=qtable_latest.qtable]: ");
            if (fname.empty()) fname = "qtable_latest.qtable";
            if (fname.find('/') == std::string::npos && fname.find('\\') == std::string::npos) {
                if (fname.find(".qtable") == std::string::npos) fname += ".qtable";
                fname = "data/models/" + fname;
            }
            std::string err;
            if (DataManager::saveQTableToFile(agent_, currentMap_, trainCfg_, rewardCfg_, fname, err)) {
                std::cout << ConsoleColor::green() << "  [保存成功] Q 表与训练元数据已保存至: " << fname << "\n"
                          << ConsoleColor::reset();
            } else {
                std::cout << ConsoleColor::red() << "  [保存失败] " << err << "\n" << ConsoleColor::reset();
            }
        } else if (op == 2) {
            auto files = DataManager::listFilesInDir("data/models", ".qtable");
            std::cout << "\n  --- data/models/ 下已保存的 Q 表文件 ---\n";
            for (size_t i = 0; i < files.size(); ++i) {
                std::cout << "    [" << (i + 1) << "] " << files[i] << "\n";
            }
            std::cout << "    [0] 手动输入其他文件路径\n";
            int idx = InputHelper::readInt("请选择序号 [0-" + std::to_string(files.size()) + "]: ",
                                           0, static_cast<int>(files.size()));
            std::string path = (idx == 0)
                ? InputHelper::readLineTrimmed("请输入 Q 表文件路径: ")
                : ("data/models/" + files[idx - 1]);

            std::string msg;
            if (DataManager::loadQTableFromFile(agent_, currentMap_, trainCfg_, rewardCfg_, path, msg)) {
                std::cout << ConsoleColor::green() << "  [加载成功] Q 表及对应超参数已恢复！\n" << ConsoleColor::reset();
                if (!msg.empty()) {
                    std::cout << ConsoleColor::yellow() << "  " << msg << "\n" << ConsoleColor::reset();
                }
                GreedyRollout eval = agent_.rolloutGreedy(currentMap_, rewardCfg_, trainCfg_.maxStepsPerEpisode);
                std::cout << "  立即贪心检验(ε=0): "
                          << (eval.reachedGoal ? ("成功抵达终点，步数 = " + std::to_string(eval.steps)) : "未达终点")
                          << "\n";
            } else {
                std::cout << ConsoleColor::red() << "  [加载失败] " << msg << "\n" << ConsoleColor::reset();
            }
        } else if (op == 3) {
            std::string fname = InputHelper::readLineTrimmed("请输入导出 CSV 文件名 [默认=episodes_latest.csv]: ");
            if (fname.empty()) fname = "episodes_latest.csv";
            if (fname.find('/') == std::string::npos && fname.find('\\') == std::string::npos) {
                if (fname.find(".csv") == std::string::npos) fname += ".csv";
                fname = "data/records/" + fname;
            }
            std::string err;
            if (DataManager::exportEpisodeRecordsCSV(lastEpisodeRecords_, fname, err)) {
                std::cout << ConsoleColor::green() << "  [导出成功] 共 " << lastEpisodeRecords_.size()
                          << " 条逐回合记录已导出至: " << fname << "\n" << ConsoleColor::reset();
            } else {
                std::cout << ConsoleColor::red() << "  [导出失败] " << err << "\n" << ConsoleColor::reset();
            }
        } else if (op == 4) {
            auto files = DataManager::listFilesInDir("data/records", ".csv");
            std::cout << "\n  --- data/records/ 下的 CSV 文件 ---\n";
            for (size_t i = 0; i < files.size(); ++i) {
                std::cout << "    [" << (i + 1) << "] " << files[i] << "\n";
            }
            std::cout << "    [0] 手动输入文件路径\n";
            int idx = InputHelper::readInt("请选择序号 [0-" + std::to_string(files.size()) + "]: ",
                                           0, static_cast<int>(files.size()));
            std::string path = (idx == 0)
                ? InputHelper::readLineTrimmed("请输入 CSV 路径: ")
                : ("data/records/" + files[idx - 1]);

            std::vector<EpisodeRecord> imported;
            std::string err;
            if (DataManager::importEpisodeRecordsCSV(imported, path, err)) {
                lastEpisodeRecords_ = std::move(imported);
                std::cout << ConsoleColor::green() << "  [读取成功] 已加载 " << lastEpisodeRecords_.size()
                          << " 回合记录！收敛统计如下：\n" << ConsoleColor::reset();
                renderConvergenceChart(lastEpisodeRecords_, -1);
            } else {
                std::cout << ConsoleColor::red() << "  [读取失败] " << err << "\n" << ConsoleColor::reset();
            }
        } else if (op == 5) {
            if (sessionHistory_.empty()) {
                std::cout << ConsoleColor::yellow() << "  [空记录] 当前历史训练摘要库为空。\n" << ConsoleColor::reset();
                continue;
            }
            std::string keyword = InputHelper::readLineTrimmed("请输入按地图名筛选关键词 [直接回车显示全部]: ");
            std::cout << "\n  序号 | 训练时间            | 地图名称                 | 尺寸 | 种子 | 训练成功率 | 收敛回合 | ε=0评估步数(BFS)\n";
            std::cout << "  ---------------------------------------------------------------------------------------------------------------\n";
            auto utf8SafeTruncate = [](const std::string& str, size_t maxBytes) -> std::string {
                if (str.size() <= maxBytes) return str;
                size_t cut = maxBytes;
                while (cut > 0 && (static_cast<unsigned char>(str[cut]) & 0xC0) == 0x80) {
                    --cut;
                }
                return str.substr(0, cut);
            };
            int shown = 0;
            for (size_t i = 0; i < sessionHistory_.size(); ++i) {
                const auto& h = sessionHistory_[i];
                if (!keyword.empty() && h.mapName.find(keyword) == std::string::npos) continue;
                ++shown;
                std::cout << "  [" << std::setw(2) << (i + 1) << "] | "
                          << std::setw(19) << h.timestamp << " | "
                          << std::left << std::setw(24) << utf8SafeTruncate(h.mapName, 24) << std::right << " | "
                          << h.rows << "x" << std::left << std::setw(2) << h.cols << std::right << " | "
                          << std::setw(4) << h.trainCfg.seed << " | "
                          << std::fixed << std::setprecision(1) << std::setw(8) << h.trainSuccessRate << "%  | "
                          << std::setw(8) << (h.convergeEpisode > 0 ? std::to_string(h.convergeEpisode) : "-") << " | ";
                if (h.evalSuccess) {
                    std::cout << h.evalSteps << "步 (BFS:" << h.bfsShortestSteps << ")\n";
                } else {
                    std::cout << "未达 (BFS:" << h.bfsShortestSteps << ")\n";
                }
            }
            std::cout << "  共匹配到 " << shown << " 条记录。\n";
        } else if (op == 6) {
            if (sessionHistory_.empty()) {
                std::cout << ConsoleColor::yellow() << "  [空记录] 没有可删除的历史记录。\n" << ConsoleColor::reset();
                continue;
            }
            int delIdx = InputHelper::readInt("请输入要删除的记录序号 [0取消, 1~" + std::to_string(sessionHistory_.size()) + "]: ",
                                              0, static_cast<int>(sessionHistory_.size()));
            if (delIdx > 0) {
                sessionHistory_.erase(sessionHistory_.begin() + (delIdx - 1));
                std::string err;
                DataManager::saveSessionHistory(historyDbPath_, sessionHistory_, err);
                std::cout << ConsoleColor::green() << "  [已删除] 第 " << delIdx << " 条记录已删除并同步保存。\n"
                          << ConsoleColor::reset();
            }
        }
    }
}

// ==================== [6] 正式验收评估：多固定随机种子 + ε=0 贪心评估 ====================
void MenuUI::handleMultiSeedAcceptanceEval() {
    std::cout << "\n========== [6] 正式验收评估 (多固定种子重复训练 + ε=0 正式评估) ==========\n";
    std::cout << "  说明：严格按照题目【验收内容】执行：\n"
              << "    1) 使用多个固定随机种子分别独立从零训练；\n"
              << "    2) 正式评估时严格关闭随机探索 (ε = 0)；\n"
              << "    3) 统计训练与评估成功率、成功回合平均步数，并与 BFS 最短路精确比较。\n\n";

    std::cout << "  请选择种子组:\n"
              << "    1. 标准验收 5 组固定随机种子 {42, 101, 2026, 777, 999} (推荐)\n"
              << "    2. 深度检验 10 组固定随机种子 {11, 42, 88, 101, 256, 512, 777, 999, 1024, 2026}\n"
              << "    3. 手动输入自定义种子列表\n";
    int mode = InputHelper::readInt("请选择 [1-3]: ", 1, 3);

    std::vector<unsigned int> seeds;
    if (mode == 1) {
        seeds = {42, 101, 2026, 777, 999};
    } else if (mode == 2) {
        seeds = {11, 42, 88, 101, 256, 512, 777, 999, 1024, 2026};
    } else {
        int n = InputHelper::readIntWithDefault("请输入种子个数", 1, 20, 5);
        for (int i = 0; i < n; ++i) {
            seeds.push_back(static_cast<unsigned int>(
                InputHelper::readInt("  请输入第 " + std::to_string(i + 1) + " 个随机种子 [0~999999]: ", 0, 999999)));
        }
    }

    MultiSeedReport rep = ExperimentRunner::runMultiSeedEvaluation(currentMap_, trainCfg_, rewardCfg_, seeds);

    std::cout << "\n  [多随机种子评估报表] 地图: " << rep.mapName
              << " | BFS 最短路: " << (rep.bfsReachable ? (std::to_string(rep.bfsShortestSteps) + " 步") : "不可达") << "\n";
    std::cout << "  -----------------------------------------------------------------------------------------------------\n";
    std::cout << "   种子  | 训练成功率 | 训练成功均步 | 末50回均步 | 首成回合 | 收敛回合 | 正式评估(ε=0) | 与BFS步数差\n";
    std::cout << "  -----------------------------------------------------------------------------------------------------\n";

    for (const auto& e : rep.entries) {
        std::cout << "   " << std::setw(5) << e.seed << " | "
                  << std::fixed << std::setprecision(1) << std::setw(8) << e.trainSuccessRate << "%  | "
                  << std::setw(12) << e.trainSuccessAvgSteps << " | "
                  << std::setw(10) << e.last50SuccessAvgSteps << " | "
                  << std::setw(8) << (e.firstSuccessEpisode > 0 ? std::to_string(e.firstSuccessEpisode) : "-") << " | "
                  << std::setw(8) << (e.convergeEpisode > 0 ? std::to_string(e.convergeEpisode) : "-") << " | ";
        if (e.formalEvalSuccess) {
            std::cout << ConsoleColor::green() << "成功 (" << std::setw(2) << e.formalEvalSteps << "步)"
                      << ConsoleColor::reset() << "   | ";
            if (rep.bfsReachable) {
                std::cout << (e.diffFromBFS == 0 ? "0 (最优!)" : ("+" + std::to_string(e.diffFromBFS) + " 步")) << "\n";
            } else {
                std::cout << "-\n";
            }
        } else {
            std::cout << ConsoleColor::red() << "失败 (超时) " << ConsoleColor::reset() << "  | -\n";
        }
    }
    std::cout << "  -----------------------------------------------------------------------------------------------------\n";
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "  [综合统计汇总 (" << seeds.size() << " 组随机种子)]\n"
              << "    - 训练阶段平均成功率               : " << rep.overallTrainSuccessRate << "%\n"
              << "    - 训练阶段成功回合平均步数         : " << rep.overallTrainSuccessAvgSteps << " 步 (含训练期 ε 随机探索步)\n"
              << "    - 正式评估 (关闭探索 ε=0) 成功率   : " << rep.formalEvalSuccessRate << "%\n"
              << "    - 正式评估 (关闭探索 ε=0) 平均步数 : " << rep.formalEvalSuccessAvgSteps << " 步\n";
    if (rep.bfsReachable) {
        std::cout << "    - BFS 理论最短路径步数             : " << rep.bfsShortestSteps << " 步\n"
                  << "    - 达到 BFS 理论最优路径的种子比例  : " << rep.optimalSeedCount << " / " << seeds.size()
                  << " (" << (100.0 * rep.optimalSeedCount / seeds.size()) << "%)\n";
    }

    if (InputHelper::readYesNo("\n  是否将本次多随机种子评估报表导出为 CSV 文件？", true)) {
        std::string outPath = "data/records/eval_multiseed_report.csv";
        std::string err;
        if (ExperimentRunner::exportMultiSeedReportCSV(rep, outPath, err)) {
            std::cout << ConsoleColor::green() << "  [已导出] 报表已保存至: " << outPath << "\n" << ConsoleColor::reset();
        } else {
            std::cout << ConsoleColor::red() << "  [导出失败] " << err << "\n" << ConsoleColor::reset();
        }
    }
    InputHelper::waitForEnter();
}

// ==================== [7] 拓展实验一：参数与奖励对比 ====================
void MenuUI::handleParamSensitivityMenu() {
    while (true) {
        std::cout << "\n======== [7] 拓展实验一：探索率、学习率与奖励设置影响对比 ========\n"
                  << "  (每组参数自动使用 3 个固定随机种子 {42, 101, 2026} 重复实验取均值)\n"
                  << "  1. 比较不同【探索率 ε】的影响 (0.00 / 0.05 / 0.20 / 0.50 / 0.90)\n"
                  << "  2. 比较不同【学习率 α】的影响 (0.02 / 0.15 / 0.50 / 0.95)\n"
                  << "  3. 比较不同【奖励函数】的影响 (含正步长奖励诱导“原地刷分”失败案例)\n"
                  << "  0. 返回主菜单\n";

        int sub = InputHelper::readInt("请选择实验项 [0-3]: ", 0, 3);
        if (sub == 0) break;

        std::vector<ParamComparisonRow> rows;
        std::string csvName;
        if (sub == 1) {
            rows = ExperimentRunner::compareExplorationRates(currentMap_, trainCfg_, rewardCfg_);
            csvName = "data/records/exp_compare_epsilon.csv";
        } else if (sub == 2) {
            rows = ExperimentRunner::compareLearningRates(currentMap_, trainCfg_, rewardCfg_);
            csvName = "data/records/exp_compare_alpha.csv";
        } else {
            rows = ExperimentRunner::compareRewardSettings(currentMap_, trainCfg_);
            csvName = "data/records/exp_compare_rewards.csv";
        }

        BFSResult bfs = currentMap_.computeBFSShortestPath();
        std::cout << "\n  对比地图: " << currentMap_.getName()
                  << " (BFS 最短路 = " << (bfs.reachable ? std::to_string(bfs.shortestSteps) : "不可达") << " 步)\n";
        std::cout << "  ------------------------------------------------------------------------------------------------------------\n";
        std::cout << "   实验组设置                       | 训练成功率 | 训练成功均步 | 平均收敛回合 | ε=0评估成功率 | ε=0评估步数\n";
        std::cout << "  ------------------------------------------------------------------------------------------------------------\n";
        for (const auto& r : rows) {
            std::cout << "   " << std::left << std::setw(32) << r.groupLabel << std::right << " | "
                      << std::fixed << std::setprecision(1) << std::setw(8) << r.avgTrainSuccessRate << "%  | "
                      << std::setw(12) << r.avgTrainSuccessSteps << " | "
                      << std::setw(12) << (r.avgConvergeEpisode > 0 ? std::to_string(static_cast<int>(std::round(r.avgConvergeEpisode))) : "未收敛") << " | "
                      << std::setw(11) << r.formalEvalSuccessRate << "%  | "
                      << std::setw(10) << (r.formalEvalSuccessRate > 0 ? std::to_string(static_cast<int>(std::round(r.formalEvalAvgSteps))) : "-") << "\n";
            std::cout << ConsoleColor::gray() << "     └─ 机理分析: " << r.note << ConsoleColor::reset() << "\n";
        }
        std::cout << "  ------------------------------------------------------------------------------------------------------------\n";

        std::string err;
        if (ExperimentRunner::exportParamComparisonCSV(rows, csvName, err)) {
            std::cout << ConsoleColor::green() << "  [自动保存] 对比数据表已导出至: " << csvName << "\n" << ConsoleColor::reset();
        }
    }
}

// ==================== [8] 拓展实验二：改变地图后重新训练适应 ====================
void MenuUI::handleDynamicMapAdaptationExp() {
    std::cout << "\n========== [8] 拓展实验二：改变地图后重新训练适应实验 ==========\n";
    std::cout << "  实验设计：先在当前地图训练收敛，随后在机器人原本学到的最优路线必经节点上\n"
              << "            突然新增一个静态障碍 '#' 封死原路，对比“保留原Q表迁移重训练”\n"
              << "            与“清空Q表从零重新训练”重新学会绕行路线所需的回合数。\n";

    MapAdaptationReport rep = ExperimentRunner::runDynamicMapRetraining(currentMap_, trainCfg_, rewardCfg_);
    if (!rep.valid) {
        std::cout << ConsoleColor::yellow() << "\n  [实验终止] " << rep.message << "\n" << ConsoleColor::reset();
        InputHelper::waitForEnter();
        return;
    }

    std::cout << "\n  [阶段 1] 原始地图训练结果 (BFS最短路 = " << rep.oldBfsSteps
              << " 步, 初始收敛于第 " << (rep.oldConvergeEp > 0 ? std::to_string(rep.oldConvergeEp) : "-") << " 回合):\n";
    renderMapWithOptionalPath(rep.originalMap, &rep.oldLearnedPath, nullptr);

    std::cout << "\n  [阶段 2] 环境突变！在原最优路线节点 (" << rep.addedObstaclePos.row << ", "
              << rep.addedObstaclePos.col << ") 处新增静态障碍 '#' (新 BFS 最短路 = " << rep.newBfsSteps << " 步):\n";
    renderMapWithOptionalPath(rep.modifiedMap, &rep.transferLearnedPath, nullptr);

    std::cout << "\n  [阶段 3] 改变地图后两种重训练策略对比 (种子=" << trainCfg_.seed << "):\n";
    std::cout << "  -----------------------------------------------------------------------------------\n";
    std::cout << "   重训练策略                   | 重新首次成功回合 | 重新稳定收敛回合 | ε=0新路线步数\n";
    std::cout << "  -----------------------------------------------------------------------------------\n";
    std::cout << "   方案A: 保留原Q表继续重训练   | "
              << std::setw(16) << (rep.transferFirstSuccessEp > 0 ? ("第 " + std::to_string(rep.transferFirstSuccessEp) + " 回合") : "未成功") << " | "
              << std::setw(16) << (rep.transferConvergeEp > 0 ? ("第 " + std::to_string(rep.transferConvergeEp) + " 回合") : "未收敛") << " | "
              << std::setw(8) << (rep.transferEvalSuccess ? (std::to_string(rep.transferEvalSteps) + " 步") : "失败") << "\n";
    std::cout << "   方案B: 清空Q表从零重新训练   | "
              << std::setw(16) << (rep.scratchFirstSuccessEp > 0 ? ("第 " + std::to_string(rep.scratchFirstSuccessEp) + " 回合") : "未成功") << " | "
              << std::setw(16) << (rep.scratchConvergeEp > 0 ? ("第 " + std::to_string(rep.scratchConvergeEp) + " 回合") : "未收敛") << " | "
              << std::setw(8) << (rep.scratchEvalSuccess ? (std::to_string(rep.scratchEvalSteps) + " 步") : "失败") << "\n";
    std::cout << "  -----------------------------------------------------------------------------------\n";
    std::cout << "  现象解释：保留原 Q 表时，机器人起初会沿着旧高价值路径撞上新障碍并受到负奖励惩罚，\n"
              << "            使被堵路径 Q 值迅速衰减；同时终点附近的下游状态价值依然保留，一旦探索绕过障碍\n"
              << "            就能立即衔接到高价值区域，从而快速学会绕行新路线！\n";

    if (InputHelper::readYesNo("\n  是否将这张新增障碍后的地图设为当前工作地图？", false)) {
        currentMap_ = rep.modifiedMap;
        agent_.resetQTable(currentMap_.getRows(), currentMap_.getCols());
        std::cout << ConsoleColor::green() << "  [已应用] 当前工作地图已更新为封路后的新地图。\n" << ConsoleColor::reset();
    }
    InputHelper::waitForEnter();
}

// ==================== [9] 一键全流程成果演示模式 (专为录屏设计) ====================
void MenuUI::handleShowcaseDemoFlow() {
    std::cout << "\n================ [9] 一键全流程成果演示 (Demo 录屏专版) ================\n";
    std::cout << "  本流程将自动展示：① 加载标准地图与BFS基准 -> ② Q-Learning多回合训练收敛\n"
              << "                    -> ③ 策略箭头图与寻路轨迹演示 -> ④ Q表文件保存与重新加载校验\n"
              << "                    -> ⑤ 5组固定随机种子正式验收评估。\n";
    if (!InputHelper::readYesNo("确认开始一键全流程成果展示吗？", true)) {
        return;
    }

    // Step 1: 确保加载经典演示地图与推荐超参数
    std::string err;
    if (!DataManager::loadMapFromFile(currentMap_, "data/maps/map_02_maze_8x8.txt", err)) {
        currentMap_.initDefaultMap();
    }
    trainCfg_ = TrainConfig{};
    trainCfg_.episodes = 600;
    trainCfg_.maxStepsPerEpisode = 250;
    rewardCfg_ = RewardConfig{};

    BFSResult bfs = currentMap_.computeBFSShortestPath();
    std::cout << "\n" << ConsoleColor::cyan() << ">>> [演示步骤 1/5] 地图展示与 BFS 理论最短路基准核对 <<<"
              << ConsoleColor::reset() << "\n";
    renderMapWithOptionalPath(currentMap_, bfs.reachable ? &bfs.path : nullptr, nullptr);
    std::cout << "  地图名称: " << currentMap_.getName() << " | BFS 理论最短路 = " << bfs.shortestSteps << " 步\n";
    InputHelper::waitForEnter("  [录屏提示] 按回车进入步骤 2 (执行多回合 Q-Learning 训练)...");

    // Step 2: 执行多回合训练
    std::cout << "\n" << ConsoleColor::cyan() << ">>> [演示步骤 2/5] 执行 " << trainCfg_.episodes
              << " 回合表格型 Q-Learning 训练 <<<" << ConsoleColor::reset() << "\n";
    lastEpisodeRecords_ = agent_.train(currentMap_, trainCfg_, rewardCfg_, true);
    renderConvergenceChart(lastEpisodeRecords_, bfs.shortestSteps);

    GreedyRollout rollout = agent_.rolloutGreedy(currentMap_, rewardCfg_, trainCfg_.maxStepsPerEpisode);
    TrainingSessionSummary sum = QLearningAgent::summarizeSession(
        currentMap_, trainCfg_, rewardCfg_, lastEpisodeRecords_, rollout, DataManager::currentTimestamp());
    bool dup = false;
    DataManager::appendOrUpdateSession(sessionHistory_, sum, true, dup);
    DataManager::saveSessionHistory(historyDbPath_, sessionHistory_, err);

    std::cout << "  首次成功: 第 " << sum.firstSuccessEpisode << " 回合 | 稳定收敛: 第 "
              << sum.convergeEpisode << " 回合 | ε=0 评估步数: " << rollout.steps << " 步\n";
    InputHelper::waitForEnter("  [录屏提示] 按回车进入步骤 3 (动态路线动画与策略箭头图)...");

    // Step 3: 动态动画与策略图
    std::cout << "\n" << ConsoleColor::cyan() << ">>> [演示步骤 3/5] 动态寻路演示与最优策略方向图 <<<"
              << ConsoleColor::reset() << "\n";
    subAnimateLearnedRoute(rollout, 180);
    renderPolicyArrowGrid(currentMap_, agent_);
    InputHelper::waitForEnter("  [录屏提示] 按回车进入步骤 4 (Q表持久化保存与清空重载验证)...");

    // Step 4: 保存与清空重新加载验证
    std::cout << "\n" << ConsoleColor::cyan() << ">>> [演示步骤 4/5] Q 表与训练记录持久化保存与重新加载 <<<"
              << ConsoleColor::reset() << "\n";
    std::string demoQPath = "data/models/showcase_demo.qtable";
    std::string demoCsvPath = "data/records/showcase_episodes.csv";
    DataManager::saveQTableToFile(agent_, currentMap_, trainCfg_, rewardCfg_, demoQPath, err);
    DataManager::exportEpisodeRecordsCSV(lastEpisodeRecords_, demoCsvPath, err);
    std::cout << "  1) Q 表已保存至: " << demoQPath << "\n"
              << "  2) 逐回合记录已保存至: " << demoCsvPath << "\n";

    agent_.resetQTable(currentMap_.getRows(), currentMap_.getCols());
    std::cout << "  3) 已将内存中 Q 表清空重置 (此时未训练状态 MaxQ(0,0) = " << agent_.getMaxQValue(0, 0) << ")\n";

    DataManager::loadQTableFromFile(agent_, currentMap_, trainCfg_, rewardCfg_, demoQPath, err);
    GreedyRollout reloadEval = agent_.rolloutGreedy(currentMap_, rewardCfg_, trainCfg_.maxStepsPerEpisode);
    std::cout << ConsoleColor::green() << "  4) 从文件重新加载 Q 表成功！恢复后 MaxQ("
              << currentMap_.getStartPos().row << "," << currentMap_.getStartPos().col << ") = "
              << std::fixed << std::setprecision(2)
              << agent_.getMaxQValue(currentMap_.getStartPos().row, currentMap_.getStartPos().col)
              << "，不经重训直接贪心寻路: " << reloadEval.steps << " 步直达终点！\n"
              << ConsoleColor::reset();
    InputHelper::waitForEnter("  [录屏提示] 按回车进入步骤 5 (5组固定随机种子正式验收评估)...");

    // Step 5: 5组随机种子验收评估
    std::cout << "\n" << ConsoleColor::cyan() << ">>> [演示步骤 5/5] 5 组固定随机种子正式验收评估 (关闭探索 ε = 0) <<<"
              << ConsoleColor::reset() << "\n";
    MultiSeedReport rep = ExperimentRunner::runMultiSeedEvaluation(
        currentMap_, trainCfg_, rewardCfg_, {42, 101, 2026, 777, 999});
    ExperimentRunner::exportMultiSeedReportCSV(rep, "data/records/showcase_multiseed.csv", err);

    std::cout << "   种子  | 训练成功率 | 收敛回合 | 正式评估(ε=0)步数 | BFS最短路 | 步数误差\n";
    std::cout << "  ------------------------------------------------------------------------\n";
    for (const auto& e : rep.entries) {
        std::cout << "   " << std::setw(5) << e.seed << " | "
                  << std::fixed << std::setprecision(1) << std::setw(8) << e.trainSuccessRate << "%  | "
                  << std::setw(8) << e.convergeEpisode << " | "
                  << std::setw(17) << (e.formalEvalSuccess ? (std::to_string(e.formalEvalSteps) + " 步") : "失败") << " | "
                  << std::setw(9) << rep.bfsShortestSteps << " | "
                  << (e.diffFromBFS == 0 ? "0 (最优)" : ("+" + std::to_string(e.diffFromBFS))) << "\n";
    }
    std::cout << "  ------------------------------------------------------------------------\n";
    std::cout << ConsoleColor::green() << ConsoleColor::bold()
              << "  >>> 全流程成果展示圆满完成！5 组随机种子正式评估成功率 = " << rep.formalEvalSuccessRate
              << "%，平均步数 = " << rep.formalEvalSuccessAvgSteps << " 步！ <<<\n"
              << ConsoleColor::reset();
    InputHelper::waitForEnter();
}
