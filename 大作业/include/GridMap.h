#ifndef GRID_MAP_H
#define GRID_MAP_H

#include "Types.h"
#include <string>
#include <vector>

class GridMap {
public:
    GridMap();
    GridMap(int rows, int cols, const std::string& name = "自定义地图");

    // 创建默认教学地图（6x6经典网格）
    void initDefaultMap();

    // 重置为空白地图并指定起终点在左上与右下
    bool createEmpty(int rows, int cols, const std::string& name = "新建地图");

    // 从字符行数组构建地图（带完整合法性校验）
    bool loadFromCharLines(const std::string& name, const std::vector<std::string>& lines, std::string& errorMsg);

    // 导出为字符行数组
    std::vector<std::string> toCharLines() const;

    // 修改单元格（保证起点和终点的唯一性）
    bool setCell(int row, int col, CellType type, std::string& errorMsg);
    CellType getCell(int row, int col) const;

    // 地图合法性验证（尺寸、唯一S、唯一G）
    bool isValid(std::string& errorMsg) const;

    // 环境交互动力学：在 pos 处采取动作 action，返回新位置、即时奖励、是否终止、是否撞障
    // 规定撞障碍/撞边界处理方式：机器人停留在原地不动，给予 obstacleReward 惩罚，回合未终止
    StepOutcome step(const Position& pos, Action action, const RewardConfig& rewardCfg) const;

    // 使用广度优先搜索（BFS）计算起点到终点的理论最短路径（用于验收核对）
    BFSResult computeBFSShortestPath() const;

    // 坐标与一维状态索引互转
    int posToState(const Position& pos) const { return pos.row * cols_ + pos.col; }
    Position stateToPos(int state) const { return Position{state / cols_, state % cols_}; }

    // 基本属性访问器
    int getRows() const { return rows_; }
    int getCols() const { return cols_; }
    int getStateCount() const { return rows_ * cols_; }
    Position getStartPos() const { return startPos_; }
    Position getGoalPos() const { return goalPos_; }
    const std::string& getName() const { return name_; }
    void setName(const std::string& name) { name_ = name; }

    int countObstacles() const;
    bool inBounds(int row, int col) const;

    // 生成地图特征指纹（用于在加载Q表时核对地图结构是否一致）
    std::string getSignature() const;

    // 字符与枚举转换
    static char cellToChar(CellType type);
    static bool charToCell(char c, CellType& outType);

private:
    std::string name_;
    int rows_;
    int cols_;
    std::vector<std::vector<CellType>> grid_;
    Position startPos_;
    Position goalPos_;
};

#endif // GRID_MAP_H
