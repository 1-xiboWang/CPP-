#ifndef DATA_MANAGER_H
#define DATA_MANAGER_H

#include "GridMap.h"
#include "QLearningAgent.h"
#include "Types.h"
#include <string>
#include <vector>

class DataManager {
public:
    // 确保 data/maps, data/models, data/records 等相对目录存在
    static bool ensureDataDirectories();

    // 获取当前时间字符串 "YYYY-MM-DD HH:MM:SS"
    static std::string currentTimestamp();

    // 列出指定目录下的文件（仅文件名）
    static std::vector<std::string> listFilesInDir(const std::string& dirPath, const std::string& extFilter = "");

    // ==================== 地图文件读写 ====================
    static bool saveMapToFile(const GridMap& map, const std::string& filePath, std::string& errorMsg);
    static bool loadMapFromFile(GridMap& map, const std::string& filePath, std::string& errorMsg);

    // ==================== Q表文件读写 ====================
    // 包含地图尺寸与地图签名校验；若地图尺寸不匹配将拒绝加载，若障碍布局变化会给出提示
    static bool saveQTableToFile(
        const QLearningAgent& agent,
        const GridMap& map,
        const TrainConfig& trainCfg,
        const RewardConfig& rewardCfg,
        const std::string& filePath,
        std::string& errorMsg);

    static bool loadQTableFromFile(
        QLearningAgent& agent,
        const GridMap& currentMap,
        TrainConfig& outTrainCfg,
        RewardConfig& outRewardCfg,
        const std::string& filePath,
        std::string& warningOrErrorMsg);

    // ==================== 训练历史摘要库读写（含重复记录检测） ====================
    static bool loadSessionHistory(
        const std::string& filePath,
        std::vector<TrainingSessionSummary>& outHistory,
        std::string& errorMsg);

    static bool saveSessionHistory(
        const std::string& filePath,
        const std::vector<TrainingSessionSummary>& history,
        std::string& errorMsg);

    // 添加一条训练摘要记录（检测 sessionId 重复：若完全相同的地图+种子+参数已存在，支持覆盖更新或提示重复）
    static bool appendOrUpdateSession(
        std::vector<TrainingSessionSummary>& history,
        const TrainingSessionSummary& newSummary,
        bool overwriteIfDuplicate,
        bool& wasDuplicate);

    // ==================== 逐回合详细训练日志导出与读取 (CSV) ====================
    static bool exportEpisodeRecordsCSV(
        const std::vector<EpisodeRecord>& records,
        const std::string& filePath,
        std::string& errorMsg);

    static bool importEpisodeRecordsCSV(
        std::vector<EpisodeRecord>& outRecords,
        const std::string& filePath,
        std::string& errorMsg);
};

#endif // DATA_MANAGER_H
