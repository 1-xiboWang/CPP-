#include "DataManager.h"
#include "InputHelper.h"
#include <algorithm>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <sstream>

namespace fs = std::filesystem;

bool DataManager::ensureDataDirectories() {
    try {
        fs::create_directories("data/maps");
        fs::create_directories("data/models");
        fs::create_directories("data/records");
        return true;
    } catch (...) {
        return false;
    }
}

std::string DataManager::currentTimestamp() {
    std::time_t now = std::time(nullptr);
    std::tm localTm{};
#ifdef _WIN32
    localtime_s(&localTm, &now);
#else
    localtime_r(&now, &localTm);
#endif
    std::ostringstream oss;
    oss << std::put_time(&localTm, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

std::vector<std::string> DataManager::listFilesInDir(const std::string& dirPath, const std::string& extFilter) {
    std::vector<std::string> files;
    try {
        if (!fs::exists(dirPath) || !fs::is_directory(dirPath)) {
            return files;
        }
        for (const auto& entry : fs::directory_iterator(dirPath)) {
            if (entry.is_regular_file()) {
                std::string fname = entry.path().filename().string();
                if (extFilter.empty() || entry.path().extension().string() == extFilter) {
                    files.push_back(fname);
                }
            }
        }
        std::sort(files.begin(), files.end());
    } catch (...) {
        // 忽略目录访问异常，返回已收集列表
    }
    return files;
}

// ==================== 地图文件读写 ====================
// 格式约定：
// # GridRobotRL Map File v1.0
// NAME=经典6x6障碍网格
// ROWS=6
// COLS=6
// GRID:
// S..#..
// ...
bool DataManager::saveMapToFile(const GridMap& map, const std::string& filePath, std::string& errorMsg) {
    if (filePath.empty()) {
        errorMsg = "文件路径不能为空。";
        return false;
    }
    if (!map.isValid(errorMsg)) {
        return false;
    }

    try {
        fs::path p(filePath);
        if (p.has_parent_path()) {
            fs::create_directories(p.parent_path());
        }
    } catch (...) {}

    std::ofstream ofs(filePath);
    if (!ofs.is_open()) {
        errorMsg = "无法打开文件进行写入：" + filePath;
        return false;
    }

    ofs << "# GridRobotRL Map File v1.0\n";
    ofs << "# 符号说明: S=起点, G=终点, #=静态障碍, .=可通行空地\n";
    ofs << "NAME=" << map.getName() << "\n";
    ofs << "ROWS=" << map.getRows() << "\n";
    ofs << "COLS=" << map.getCols() << "\n";
    ofs << "GRID:\n";
    for (const auto& line : map.toCharLines()) {
        ofs << line << "\n";
    }
    ofs.close();
    return true;
}

bool DataManager::loadMapFromFile(GridMap& map, const std::string& filePath, std::string& errorMsg) {
    std::ifstream ifs(filePath);
    if (!ifs.is_open()) {
        errorMsg = "地图文件不存在或无法打开：" + filePath;
        return false;
    }

    std::string mapName;
    int expectedRows = -1;
    int expectedCols = -1;
    bool inGridSection = false;
    std::vector<std::string> gridLines;

    std::string rawLine;
    while (std::getline(ifs, rawLine)) {
        std::string line = InputHelper::trim(rawLine);
        if (line.empty() || line[0] == ';') continue;
        // 注意 '#' 可能是注释行（在头部），也可能是纯地图行（如 ######）
        if (!inGridSection && line[0] == '#') {
            // 判断是否是没有头部直接写地图行的纯文本地图（仅含 S G # . 空格）
            bool looksLikeComment = false;
            for (char c : line) {
                if (c != '#' && c != '.' && c != 'S' && c != 'G' && c != 's' && c != 'g' && c != ' ') {
                    looksLikeComment = true;
                    break;
                }
            }
            if (looksLikeComment) continue;
        }

        if (!inGridSection) {
            if (line.rfind("NAME=", 0) == 0) {
                mapName = InputHelper::trim(line.substr(5));
                continue;
            }
            if (line.rfind("ROWS=", 0) == 0) {
                try { expectedRows = std::stoi(line.substr(5)); } catch (...) {
                    errorMsg = "地图文件 ROWS 字段格式错误。";
                    return false;
                }
                continue;
            }
            if (line.rfind("COLS=", 0) == 0) {
                try { expectedCols = std::stoi(line.substr(5)); } catch (...) {
                    errorMsg = "地图文件 COLS 字段格式错误。";
                    return false;
                }
                continue;
            }
            if (line == "GRID:") {
                inGridSection = true;
                continue;
            }
            // 兼容纯网格矩阵格式（无头部直接写 S..#..）
            inGridSection = true;
        }

        if (inGridSection) {
            // 去除网格行中间可选的空格分隔符，方便手工编写带空格的地图
            std::string compact;
            for (char c : line) {
                if (c != ' ' && c != '\t') {
                    compact.push_back(c);
                }
            }
            if (!compact.empty()) {
                gridLines.push_back(compact);
            }
        }
    }

    if (gridLines.empty()) {
        errorMsg = "文件内容为空或未找到有效网格数据。";
        return false;
    }

    if (expectedRows != -1 && static_cast<int>(gridLines.size()) != expectedRows) {
        std::ostringstream oss;
        oss << "地图实际行数(" << gridLines.size() << ")与声明的 ROWS(" << expectedRows << ")不一致。";
        errorMsg = oss.str();
        return false;
    }
    if (expectedCols != -1 && static_cast<int>(gridLines[0].size()) != expectedCols) {
        std::ostringstream oss;
        oss << "地图实际列数(" << gridLines[0].size() << ")与声明的 COLS(" << expectedCols << ")不一致。";
        errorMsg = oss.str();
        return false;
    }

    if (mapName.empty()) {
        try {
            mapName = fs::path(filePath).stem().string();
        } catch (...) {
            mapName = "导入地图";
        }
    }

    return map.loadFromCharLines(mapName, gridLines, errorMsg);
}

// ==================== Q表文件读写 ====================
bool DataManager::saveQTableToFile(
    const QLearningAgent& agent,
    const GridMap& map,
    const TrainConfig& trainCfg,
    const RewardConfig& rewardCfg,
    const std::string& filePath,
    std::string& errorMsg) {

    if (!agent.isInitializedFor(map.getRows(), map.getCols())) {
        errorMsg = "当前 Q 表尚未初始化或与当前地图尺寸不匹配，请先执行训练。";
        return false;
    }

    try {
        fs::path p(filePath);
        if (p.has_parent_path()) {
            fs::create_directories(p.parent_path());
        }
    } catch (...) {}

    std::ofstream ofs(filePath);
    if (!ofs.is_open()) {
        errorMsg = "无法创建或写入 Q 表文件：" + filePath;
        return false;
    }

    ofs << "# GridRobotRL Q-Table Model File v1.0\n";
    ofs << "SAVED_AT=" << currentTimestamp() << "\n";
    ofs << "MAP_NAME=" << map.getName() << "\n";
    ofs << "ROWS=" << map.getRows() << "\n";
    ofs << "COLS=" << map.getCols() << "\n";
    ofs << "MAP_SIGNATURE=" << map.getSignature() << "\n";
    ofs << std::fixed << std::setprecision(6);
    ofs << "EPISODES=" << trainCfg.episodes << "\n";
    ofs << "MAX_STEPS=" << trainCfg.maxStepsPerEpisode << "\n";
    ofs << "ALPHA=" << trainCfg.alpha << "\n";
    ofs << "GAMMA=" << trainCfg.gamma << "\n";
    ofs << "EPSILON=" << trainCfg.epsilon << "\n";
    ofs << "SEED=" << trainCfg.seed << "\n";
    ofs << "REWARD_GOAL=" << rewardCfg.goalReward << "\n";
    ofs << "REWARD_STEP=" << rewardCfg.stepReward << "\n";
    ofs << "REWARD_OBSTACLE=" << rewardCfg.obstacleReward << "\n";
    ofs << "# Q_DATA format: state row col Q_UP Q_DOWN Q_LEFT Q_RIGHT\n";
    ofs << "Q_DATA:\n";

    const auto& raw = agent.getRawTable();
    for (int s = 0; s < map.getStateCount(); ++s) {
        Position pos = map.stateToPos(s);
        ofs << s << " " << pos.row << " " << pos.col << " "
            << raw[s][0] << " " << raw[s][1] << " " << raw[s][2] << " " << raw[s][3] << "\n";
    }
    ofs.close();
    return true;
}

bool DataManager::loadQTableFromFile(
    QLearningAgent& agent,
    const GridMap& currentMap,
    TrainConfig& outTrainCfg,
    RewardConfig& outRewardCfg,
    const std::string& filePath,
    std::string& warningOrErrorMsg) {

    std::ifstream ifs(filePath);
    if (!ifs.is_open()) {
        warningOrErrorMsg = "Q 表文件不存在或无法打开：" + filePath;
        return false;
    }

    int rows = -1, cols = -1;
    std::string savedSignature;
    std::string savedMapName;
    bool inQData = false;
    TrainConfig tmpTrain = outTrainCfg;
    RewardConfig tmpReward = outRewardCfg;

    std::vector<std::array<double, 4>> loadedTable;
    int readStates = 0;

    std::string rawLine;
    while (std::getline(ifs, rawLine)) {
        std::string line = InputHelper::trim(rawLine);
        if (line.empty() || line[0] == '#') continue;

        if (!inQData) {
            if (line == "Q_DATA:") {
                if (rows <= 0 || cols <= 0) {
                    warningOrErrorMsg = "Q 表文件缺少有效的 ROWS / COLS 头部信息。";
                    return false;
                }
                if (rows != currentMap.getRows() || cols != currentMap.getCols()) {
                    std::ostringstream oss;
                    oss << "Q 表尺寸 (" << rows << "x" << cols << ", 对应地图 '" << savedMapName
                        << "') 与当前加载地图尺寸 (" << currentMap.getRows() << "x" << currentMap.getCols()
                        << ") 不一致！请先切换到对应尺寸的地图。";
                    warningOrErrorMsg = oss.str();
                    return false;
                }
                loadedTable.assign(rows * cols, {0.0, 0.0, 0.0, 0.0});
                inQData = true;
                continue;
            }

            auto eqPos = line.find('=');
            if (eqPos != std::string::npos) {
                std::string key = InputHelper::trim(line.substr(0, eqPos));
                std::string val = InputHelper::trim(line.substr(eqPos + 1));
                try {
                    if (key == "MAP_NAME") savedMapName = val;
                    else if (key == "ROWS") rows = std::stoi(val);
                    else if (key == "COLS") cols = std::stoi(val);
                    else if (key == "MAP_SIGNATURE") savedSignature = val;
                    else if (key == "EPISODES") tmpTrain.episodes = std::stoi(val);
                    else if (key == "MAX_STEPS") tmpTrain.maxStepsPerEpisode = std::stoi(val);
                    else if (key == "ALPHA") tmpTrain.alpha = std::stod(val);
                    else if (key == "GAMMA") tmpTrain.gamma = std::stod(val);
                    else if (key == "EPSILON") tmpTrain.epsilon = std::stod(val);
                    else if (key == "SEED") tmpTrain.seed = static_cast<unsigned int>(std::stoul(val));
                    else if (key == "REWARD_GOAL") tmpReward.goalReward = std::stod(val);
                    else if (key == "REWARD_STEP") tmpReward.stepReward = std::stod(val);
                    else if (key == "REWARD_OBSTACLE") tmpReward.obstacleReward = std::stod(val);
                } catch (...) {
                    warningOrErrorMsg = "Q 表文件头参数解析错误（字段 " + key + "）。";
                    return false;
                }
            }
        } else {
            std::istringstream iss(line);
            int s, r, c;
            double q0, q1, q2, q3;
            if (!(iss >> s >> r >> c >> q0 >> q1 >> q2 >> q3)) {
                warningOrErrorMsg = "Q 表数值行格式损坏：" + line;
                return false;
            }
            if (s < 0 || s >= rows * cols) {
                warningOrErrorMsg = "Q 表状态索引越界。";
                return false;
            }
            loadedTable[s] = {q0, q1, q2, q3};
            ++readStates;
        }
    }

    if (!inQData || readStates != rows * cols) {
        warningOrErrorMsg = "Q 表数据不完整（读取到的状态行数与网格大小不一致）。";
        return false;
    }

    agent.resetQTable(rows, cols);
    for (int s = 0; s < rows * cols; ++s) {
        for (int a = 0; a < 4; ++a) {
            agent.setQValueByState(s, a, loadedTable[s][a]);
        }
    }
    agent.setTrained(true);
    outTrainCfg = tmpTrain;
    outRewardCfg = tmpReward;

    warningOrErrorMsg.clear();
    if (!savedSignature.empty() && savedSignature != currentMap.getSignature()) {
        warningOrErrorMsg = "提示：已加载相同尺寸 Q 表，但当前地图障碍/起终点布局与保存该 Q 表时不同（可用于迁移重训练测试）。";
    }
    return true;
}

// ==================== 训练历史摘要库读写 ====================
static std::string sanitizePipe(const std::string& s) {
    std::string out = s;
    for (char& c : out) {
        if (c == '|' || c == '\n' || c == '\r') c = '_';
    }
    return out;
}

bool DataManager::saveSessionHistory(
    const std::string& filePath,
    const std::vector<TrainingSessionSummary>& history,
    std::string& errorMsg) {

    try {
        fs::path p(filePath);
        if (p.has_parent_path()) {
            fs::create_directories(p.parent_path());
        }
    } catch (...) {}

    std::ofstream ofs(filePath);
    if (!ofs.is_open()) {
        errorMsg = "无法写入训练历史记录文件：" + filePath;
        return false;
    }

    ofs << "# GridRobotRL Training Session History Database v1.0\n";
    ofs << "# 字段分隔符: |\n";
    ofs << std::fixed << std::setprecision(4);
    for (const auto& h : history) {
        ofs << sanitizePipe(h.sessionId) << "|"
            << sanitizePipe(h.timestamp) << "|"
            << sanitizePipe(h.mapName) << "|"
            << h.rows << "|" << h.cols << "|" << h.bfsShortestSteps << "|"
            << h.trainCfg.episodes << "|" << h.trainCfg.maxStepsPerEpisode << "|"
            << h.trainCfg.alpha << "|" << h.trainCfg.gamma << "|"
            << h.trainCfg.epsilon << "|" << h.trainCfg.seed << "|"
            << h.rewardCfg.goalReward << "|" << h.rewardCfg.stepReward << "|" << h.rewardCfg.obstacleReward << "|"
            << h.trainSuccessRate << "|" << h.last50SuccessRate << "|"
            << h.firstSuccessEpisode << "|" << h.convergeEpisode << "|"
            << (h.evalSuccess ? 1 : 0) << "|" << h.evalSteps << "|" << h.evalReward << "\n";
    }
    ofs.close();
    return true;
}

bool DataManager::loadSessionHistory(
    const std::string& filePath,
    std::vector<TrainingSessionSummary>& outHistory,
    std::string& errorMsg) {

    outHistory.clear();
    if (!fs::exists(filePath)) {
        // 首次启动尚无历史文件，视为空记录集而非致命错误
        return true;
    }

    std::ifstream ifs(filePath);
    if (!ifs.is_open()) {
        errorMsg = "无法读取训练历史记录文件：" + filePath;
        return false;
    }

    std::string rawLine;
    int lineNo = 0;
    while (std::getline(ifs, rawLine)) {
        ++lineNo;
        std::string line = InputHelper::trim(rawLine);
        if (line.empty() || line[0] == '#') continue;

        std::vector<std::string> tokens;
        std::stringstream ss(line);
        std::string item;
        while (std::getline(ss, item, '|')) {
            tokens.push_back(item);
        }

        if (tokens.size() < 22) {
            std::ostringstream oss;
            oss << "训练历史文件第 " << lineNo << " 行字段数量不足，已跳过或文件损坏。";
            errorMsg = oss.str();
            return false;
        }

        try {
            TrainingSessionSummary h;
            h.sessionId = tokens[0];
            h.timestamp = tokens[1];
            h.mapName = tokens[2];
            h.rows = std::stoi(tokens[3]);
            h.cols = std::stoi(tokens[4]);
            h.bfsShortestSteps = std::stoi(tokens[5]);
            h.trainCfg.episodes = std::stoi(tokens[6]);
            h.trainCfg.maxStepsPerEpisode = std::stoi(tokens[7]);
            h.trainCfg.alpha = std::stod(tokens[8]);
            h.trainCfg.gamma = std::stod(tokens[9]);
            h.trainCfg.epsilon = std::stod(tokens[10]);
            h.trainCfg.seed = static_cast<unsigned int>(std::stoul(tokens[11]));
            h.rewardCfg.goalReward = std::stod(tokens[12]);
            h.rewardCfg.stepReward = std::stod(tokens[13]);
            h.rewardCfg.obstacleReward = std::stod(tokens[14]);
            h.trainSuccessRate = std::stod(tokens[15]);
            h.last50SuccessRate = std::stod(tokens[16]);
            h.firstSuccessEpisode = std::stoi(tokens[17]);
            h.convergeEpisode = std::stoi(tokens[18]);
            h.evalSuccess = (std::stoi(tokens[19]) != 0);
            h.evalSteps = std::stoi(tokens[20]);
            h.evalReward = std::stod(tokens[21]);
            outHistory.push_back(h);
        } catch (...) {
            std::ostringstream oss;
            oss << "训练历史文件第 " << lineNo << " 行数值格式错误。";
            errorMsg = oss.str();
            return false;
        }
    }
    return true;
}

bool DataManager::appendOrUpdateSession(
    std::vector<TrainingSessionSummary>& history,
    const TrainingSessionSummary& newSummary,
    bool overwriteIfDuplicate,
    bool& wasDuplicate) {

    wasDuplicate = false;
    for (auto& item : history) {
        if (item.sessionId == newSummary.sessionId) {
            wasDuplicate = true;
            if (overwriteIfDuplicate) {
                item = newSummary;
                return true;
            }
            return false;
        }
    }
    history.push_back(newSummary);
    return true;
}

// ==================== 逐回合详细训练日志 CSV 读写 ====================
bool DataManager::exportEpisodeRecordsCSV(
    const std::vector<EpisodeRecord>& records,
    const std::string& filePath,
    std::string& errorMsg) {

    if (records.empty()) {
        errorMsg = "当前没有可保存的逐回合训练记录（空数据）。";
        return false;
    }

    try {
        fs::path p(filePath);
        if (p.has_parent_path()) {
            fs::create_directories(p.parent_path());
        }
    } catch (...) {}

    std::ofstream ofs(filePath);
    if (!ofs.is_open()) {
        errorMsg = "无法创建 CSV 文件：" + filePath;
        return false;
    }

    ofs << "episode,steps,total_reward,obstacle_hits,reached_goal,epsilon\n";
    ofs << std::fixed << std::setprecision(4);
    for (const auto& r : records) {
        ofs << r.episodeIndex << ","
            << r.steps << ","
            << r.totalReward << ","
            << r.obstacleHits << ","
            << (r.reachedGoal ? 1 : 0) << ","
            << r.usedEpsilon << "\n";
    }
    ofs.close();
    return true;
}

bool DataManager::importEpisodeRecordsCSV(
    std::vector<EpisodeRecord>& outRecords,
    const std::string& filePath,
    std::string& errorMsg) {

    std::ifstream ifs(filePath);
    if (!ifs.is_open()) {
        errorMsg = "逐回合记录 CSV 文件不存在或无法打开：" + filePath;
        return false;
    }

    outRecords.clear();
    std::string rawLine;
    int lineNo = 0;
    while (std::getline(ifs, rawLine)) {
        ++lineNo;
        std::string line = InputHelper::trim(rawLine);
        if (line.empty() || line[0] == '#') continue;
        if (lineNo == 1 && line.find("episode") != std::string::npos) continue;

        std::vector<std::string> cols;
        std::stringstream ss(line);
        std::string cell;
        while (std::getline(ss, cell, ',')) {
            cols.push_back(InputHelper::trim(cell));
        }
        if (cols.size() < 5) {
            errorMsg = "CSV 文件第 " + std::to_string(lineNo) + " 行列数不足。";
            return false;
        }
        try {
            EpisodeRecord r;
            r.episodeIndex = std::stoi(cols[0]);
            r.steps = std::stoi(cols[1]);
            r.totalReward = std::stod(cols[2]);
            r.obstacleHits = std::stoi(cols[3]);
            r.reachedGoal = (std::stoi(cols[4]) != 0);
            r.usedEpsilon = (cols.size() >= 6) ? std::stod(cols[5]) : 0.0;
            outRecords.push_back(r);
        } catch (...) {
            errorMsg = "CSV 文件第 " + std::to_string(lineNo) + " 行包含非法数字。";
            return false;
        }
    }

    if (outRecords.empty()) {
        errorMsg = "CSV 文件中没有任何有效回合记录（空数据）。";
        return false;
    }
    return true;
}
