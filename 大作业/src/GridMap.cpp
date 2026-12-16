#include "GridMap.h"
#include <queue>
#include <sstream>

GridMap::GridMap() : name_("默认6x6教学地图"), rows_(0), cols_(0) {
    initDefaultMap();
}

GridMap::GridMap(int rows, int cols, const std::string& name)
    : name_(name), rows_(0), cols_(0) {
    if (!createEmpty(rows, cols, name)) {
        initDefaultMap();
    }
}

void GridMap::initDefaultMap() {
    std::vector<std::string> lines = {
        "S . . # . .",
        ". # . # . .",
        ". # . . . #",
        ". . # # . .",
        "# . . # . #",
        ". . . . . G"
    };
    // 紧凑化后加载
    std::vector<std::string> compact = {
        "S..#..",
        ".#.#..",
        ".#...#",
        "..##..",
        "#..#.#",
        ".....G"
    };
    std::string err;
    loadFromCharLines("经典6x6障碍网格(map_01)", compact, err);
}

bool GridMap::createEmpty(int rows, int cols, const std::string& name) {
    if (rows < 2 || rows > 25 || cols < 2 || cols > 25) {
        return false;
    }
    name_ = name.empty() ? "新建地图" : name;
    rows_ = rows;
    cols_ = cols;
    grid_.assign(rows_, std::vector<CellType>(cols_, CellType::EMPTY));
    startPos_ = Position{0, 0};
    goalPos_ = Position{rows_ - 1, cols_ - 1};
    grid_[startPos_.row][startPos_.col] = CellType::START;
    grid_[goalPos_.row][goalPos_.col] = CellType::GOAL;
    return true;
}

bool GridMap::loadFromCharLines(const std::string& name, const std::vector<std::string>& lines, std::string& errorMsg) {
    if (lines.empty()) {
        errorMsg = "地图内容为空（没有任何行）。";
        return false;
    }
    int r = static_cast<int>(lines.size());
    int c = static_cast<int>(lines[0].size());
    if (r < 2 || r > 25 || c < 2 || c > 25) {
        errorMsg = "地图尺寸超出合理范围（要求行列均在 2 ~ 25 之间）。";
        return false;
    }

    std::vector<std::vector<CellType>> tempGrid(r, std::vector<CellType>(c, CellType::EMPTY));
    int startCount = 0;
    int goalCount = 0;
    Position tempStart{0, 0};
    Position tempGoal{0, 0};

    for (int i = 0; i < r; ++i) {
        if (static_cast<int>(lines[i].size()) != c) {
            std::ostringstream oss;
            oss << "第 " << (i + 1) << " 行列数(" << lines[i].size() << ")与首行列数(" << c << ")不一致。";
            errorMsg = oss.str();
            return false;
        }
        for (int j = 0; j < c; ++j) {
            CellType ct;
            if (!charToCell(lines[i][j], ct)) {
                std::ostringstream oss;
                oss << "第 " << (i + 1) << " 行第 " << (j + 1) << " 列包含非法字符 '" << lines[i][j]
                    << "'（仅允许 S, G, #, .）。";
                errorMsg = oss.str();
                return false;
            }
            tempGrid[i][j] = ct;
            if (ct == CellType::START) {
                ++startCount;
                tempStart = Position{i, j};
            } else if (ct == CellType::GOAL) {
                ++goalCount;
                tempGoal = Position{i, j};
            }
        }
    }

    if (startCount != 1) {
        errorMsg = (startCount == 0) ? "地图缺少起点 'S'。" : "地图存在多个起点 'S'（必须唯一）。";
        return false;
    }
    if (goalCount != 1) {
        errorMsg = (goalCount == 0) ? "地图缺少终点 'G'。" : "地图存在多个终点 'G'（必须唯一）。";
        return false;
    }

    name_ = name.empty() ? "未命名地图" : name;
    rows_ = r;
    cols_ = c;
    grid_ = std::move(tempGrid);
    startPos_ = tempStart;
    goalPos_ = tempGoal;
    return true;
}

std::vector<std::string> GridMap::toCharLines() const {
    std::vector<std::string> lines;
    lines.reserve(rows_);
    for (int i = 0; i < rows_; ++i) {
        std::string line;
        line.reserve(cols_);
        for (int j = 0; j < cols_; ++j) {
            line.push_back(cellToChar(grid_[i][j]));
        }
        lines.push_back(line);
    }
    return lines;
}

bool GridMap::inBounds(int row, int col) const {
    return row >= 0 && row < rows_ && col >= 0 && col < cols_;
}

CellType GridMap::getCell(int row, int col) const {
    if (!inBounds(row, col)) {
        return CellType::OBSTACLE;
    }
    return grid_[row][col];
}

bool GridMap::setCell(int row, int col, CellType type, std::string& errorMsg) {
    if (!inBounds(row, col)) {
        errorMsg = "坐标超出地图范围。";
        return false;
    }

    CellType current = grid_[row][col];
    if (current == type) {
        return true;
    }

    // 防止直接把唯一的起点或终点覆盖成空地或障碍物导致地图无起点/无终点
    if (current == CellType::START && type != CellType::START) {
        errorMsg = "该位置是当前唯一起点 'S'！请先将其他位置设为新起点 'S'，原起点会自动变为空地。";
        return false;
    }
    if (current == CellType::GOAL && type != CellType::GOAL) {
        errorMsg = "该位置是当前唯一终点 'G'！请先将其他位置设为新终点 'G'，原终点会自动变为空地。";
        return false;
    }

    if (type == CellType::START) {
        if (current == CellType::GOAL) {
            errorMsg = "不能直接把终点覆盖为起点，请先移动终点位置。";
            return false;
        }
        grid_[startPos_.row][startPos_.col] = CellType::EMPTY;
        startPos_ = Position{row, col};
        grid_[row][col] = CellType::START;
        return true;
    }

    if (type == CellType::GOAL) {
        if (current == CellType::START) {
            errorMsg = "不能直接把起点覆盖为终点，请先移动起点位置。";
            return false;
        }
        grid_[goalPos_.row][goalPos_.col] = CellType::EMPTY;
        goalPos_ = Position{row, col};
        grid_[row][col] = CellType::GOAL;
        return true;
    }

    grid_[row][col] = type;
    return true;
}

bool GridMap::isValid(std::string& errorMsg) const {
    if (rows_ < 2 || cols_ < 2) {
        errorMsg = "地图行列数过小。";
        return false;
    }
    int sCnt = 0, gCnt = 0;
    for (int i = 0; i < rows_; ++i) {
        for (int j = 0; j < cols_; ++j) {
            if (grid_[i][j] == CellType::START) ++sCnt;
            if (grid_[i][j] == CellType::GOAL) ++gCnt;
        }
    }
    if (sCnt != 1 || gCnt != 1) {
        errorMsg = "地图起点或终点数量不唯一。";
        return false;
    }
    return true;
}

StepOutcome GridMap::step(const Position& pos, Action action, const RewardConfig& rewardCfg) const {
    int dr = 0, dc = 0;
    switch (action) {
        case Action::UP:    dr = -1; break;
        case Action::DOWN:  dr =  1; break;
        case Action::LEFT:  dc = -1; break;
        case Action::RIGHT: dc =  1; break;
    }

    int nr = pos.row + dr;
    int nc = pos.col + dc;

    StepOutcome outcome;
    // 撞地图边界或撞静态障碍：留在原地，获得撞障碍惩罚，回合未结束
    if (!inBounds(nr, nc) || grid_[nr][nc] == CellType::OBSTACLE) {
        outcome.nextPos = pos;
        outcome.reward = rewardCfg.obstacleReward;
        outcome.done = false;
        outcome.hitObstacle = true;
        return outcome;
    }

    outcome.nextPos = Position{nr, nc};
    outcome.hitObstacle = false;
    if (grid_[nr][nc] == CellType::GOAL) {
        outcome.reward = rewardCfg.goalReward;
        outcome.done = true;
    } else {
        outcome.reward = rewardCfg.stepReward;
        outcome.done = false;
    }
    return outcome;
}

BFSResult GridMap::computeBFSShortestPath() const {
    BFSResult res;
    if (rows_ <= 0 || cols_ <= 0) {
        return res;
    }

    std::vector<std::vector<int>> dist(rows_, std::vector<int>(cols_, -1));
    std::vector<std::vector<Position>> parent(rows_, std::vector<Position>(cols_, Position{-1, -1}));
    std::queue<Position> q;

    dist[startPos_.row][startPos_.col] = 0;
    q.push(startPos_);
    int visited = 0;

    const int dr[4] = {-1, 1, 0, 0};
    const int dc[4] = {0, 0, -1, 1};

    while (!q.empty()) {
        Position cur = q.front();
        q.pop();
        ++visited;

        if (cur == goalPos_) {
            res.reachable = true;
            res.shortestSteps = dist[cur.row][cur.col];
            res.visitedNodes = visited;
            // 回溯还原路径
            std::vector<Position> revPath;
            Position p = goalPos_;
            while (p.row != -1 && p.col != -1) {
                revPath.push_back(p);
                if (p == startPos_) break;
                p = parent[p.row][p.col];
            }
            res.path.assign(revPath.rbegin(), revPath.rend());
            return res;
        }

        for (int k = 0; k < 4; ++k) {
            int nr = cur.row + dr[k];
            int nc = cur.col + dc[k];
            if (inBounds(nr, nc) && grid_[nr][nc] != CellType::OBSTACLE && dist[nr][nc] == -1) {
                dist[nr][nc] = dist[cur.row][cur.col] + 1;
                parent[nr][nc] = cur;
                q.push(Position{nr, nc});
            }
        }
    }

    res.reachable = false;
    res.shortestSteps = -1;
    res.visitedNodes = visited;
    return res;
}

int GridMap::countObstacles() const {
    int cnt = 0;
    for (int i = 0; i < rows_; ++i) {
        for (int j = 0; j < cols_; ++j) {
            if (grid_[i][j] == CellType::OBSTACLE) {
                ++cnt;
            }
        }
    }
    return cnt;
}

std::string GridMap::getSignature() const {
    std::ostringstream oss;
    oss << rows_ << "x" << cols_ << ":";
    for (int i = 0; i < rows_; ++i) {
        for (int j = 0; j < cols_; ++j) {
            oss << cellToChar(grid_[i][j]);
        }
        if (i + 1 < rows_) oss << "/";
    }
    return oss.str();
}

char GridMap::cellToChar(CellType type) {
    switch (type) {
        case CellType::EMPTY:    return '.';
        case CellType::OBSTACLE: return '#';
        case CellType::START:    return 'S';
        case CellType::GOAL:     return 'G';
    }
    return '.';
}

bool GridMap::charToCell(char c, CellType& outType) {
    switch (c) {
        case '.': outType = CellType::EMPTY;    return true;
        case '#': outType = CellType::OBSTACLE; return true;
        case 'S':
        case 's': outType = CellType::START;    return true;
        case 'G':
        case 'g': outType = CellType::GOAL;     return true;
        default:  return false;
    }
}
