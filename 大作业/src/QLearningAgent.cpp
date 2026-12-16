#include "QLearningAgent.h"
#include <algorithm>
#include <cmath>
#include <sstream>

QLearningAgent::QLearningAgent()
    : rows_(0), cols_(0), trained_(false), rng_(42) {}

void QLearningAgent::resetQTable(int rows, int cols) {
    rows_ = rows;
    cols_ = cols;
    trained_ = false;
    int totalStates = std::max(0, rows * cols);
    qTable_.assign(totalStates, {0.0, 0.0, 0.0, 0.0});
}

void QLearningAgent::setSeed(unsigned int seed) {
    rng_.seed(seed);
}

bool QLearningAgent::isInitializedFor(int rows, int cols) const {
    return rows_ == rows && cols_ == cols &&
           static_cast<int>(qTable_.size()) == rows * cols && rows > 0 && cols > 0;
}

Action QLearningAgent::selectAction(int state, double epsilon) {
    std::uniform_real_distribution<double> probDist(0.0, 1.0);
    // 以概率 epsilon 随机探索
    if (epsilon > 0.0 && probDist(rng_) < epsilon) {
        std::uniform_int_distribution<int> actDist(0, NUM_ACTIONS - 1);
        return static_cast<Action>(actDist(rng_));
    }

    // 以概率 1 - epsilon 按已有最大 Q 值贪心利用（并列最大值采用随机破平局）
    const auto& qVals = qTable_[state];
    double maxQ = qVals[0];
    for (int a = 1; a < NUM_ACTIONS; ++a) {
        if (qVals[a] > maxQ) {
            maxQ = qVals[a];
        }
    }

    std::vector<int> bestActions;
    bestActions.reserve(NUM_ACTIONS);
    for (int a = 0; a < NUM_ACTIONS; ++a) {
        if (std::fabs(qVals[a] - maxQ) <= 1e-12) {
            bestActions.push_back(a);
        }
    }

    if (bestActions.size() == 1) {
        return static_cast<Action>(bestActions[0]);
    }
    std::uniform_int_distribution<size_t> tieDist(0, bestActions.size() - 1);
    return static_cast<Action>(bestActions[tieDist(rng_)]);
}

Action QLearningAgent::selectGreedyActionDeterministic(int state) const {
    const auto& qVals = qTable_[state];
    int bestIdx = 0;
    double maxQ = qVals[0];
    for (int a = 1; a < NUM_ACTIONS; ++a) {
        if (qVals[a] > maxQ + 1e-12) {
            maxQ = qVals[a];
            bestIdx = a;
        }
    }
    return static_cast<Action>(bestIdx);
}

void QLearningAgent::updateQ(int state, Action action, double reward, int nextState, bool reachedGoal,
                             double alpha, double gamma) {
    int actIdx = static_cast<int>(action);
    double currentQ = qTable_[state][actIdx];

    // 关键算法规则（符合题目实现提示）：
    // 到达终点（终止状态）时，不再计算后续状态的价值！
    double tdTarget = reward;
    if (!reachedGoal) {
        const auto& nextQVals = qTable_[nextState];
        double maxNextQ = *std::max_element(nextQVals.begin(), nextQVals.end());
        tdTarget = reward + gamma * maxNextQ;
    }

    qTable_[state][actIdx] = currentQ + alpha * (tdTarget - currentQ);
}

std::vector<EpisodeRecord> QLearningAgent::train(
    const GridMap& map,
    const TrainConfig& trainCfg,
    const RewardConfig& rewardCfg,
    bool resetBeforeTrain,
    std::function<void(const EpisodeRecord&)> onEpisodeEnd) {

    if (resetBeforeTrain || !isInitializedFor(map.getRows(), map.getCols())) {
        resetQTable(map.getRows(), map.getCols());
    }

    setSeed(trainCfg.seed);
    std::vector<EpisodeRecord> history;
    history.reserve(trainCfg.episodes);

    double curEpsilon = trainCfg.epsilon;

    for (int ep = 1; ep <= trainCfg.episodes; ++ep) {
        Position curPos = map.getStartPos();
        EpisodeRecord rec;
        rec.episodeIndex = ep;
        rec.usedEpsilon = curEpsilon;

        for (int stepIdx = 1; stepIdx <= trainCfg.maxStepsPerEpisode; ++stepIdx) {
            int state = map.posToState(curPos);
            Action act = selectAction(state, curEpsilon);
            StepOutcome outcome = map.step(curPos, act, rewardCfg);
            int nextState = map.posToState(outcome.nextPos);

            updateQ(state, act, outcome.reward, nextState, outcome.done,
                    trainCfg.alpha, trainCfg.gamma);

            curPos = outcome.nextPos;
            rec.steps = stepIdx;
            rec.totalReward += outcome.reward;
            if (outcome.hitObstacle) {
                ++rec.obstacleHits;
            }
            if (outcome.done) {
                rec.reachedGoal = true;
                break;
            }
        }

        if (trainCfg.useEpsilonDecay) {
            curEpsilon = std::max(trainCfg.minEpsilon, curEpsilon * trainCfg.epsilonDecay);
        }

        history.push_back(rec);
        if (onEpisodeEnd) {
            onEpisodeEnd(rec);
        }
    }

    trained_ = true;
    return history;
}

GreedyRollout QLearningAgent::rolloutGreedy(
    const GridMap& map,
    const RewardConfig& rewardCfg,
    int maxSteps) const {

    GreedyRollout rollout;
    if (!isInitializedFor(map.getRows(), map.getCols())) {
        return rollout;
    }

    Position curPos = map.getStartPos();
    rollout.trajectory.push_back(curPos);

    // 用于检测确定性贪心策略下的死循环（在纯贪心确定性策略下，重复访问同一格必然无限循环）
    std::vector<int> visitCount(map.getStateCount(), 0);
    visitCount[map.posToState(curPos)] = 1;

    for (int stepIdx = 1; stepIdx <= maxSteps; ++stepIdx) {
        int state = map.posToState(curPos);
        Action act = selectGreedyActionDeterministic(state);
        StepOutcome outcome = map.step(curPos, act, rewardCfg);

        rollout.actions.push_back(act);
        rollout.trajectory.push_back(outcome.nextPos);
        rollout.steps = stepIdx;
        rollout.totalReward += outcome.reward;
        if (outcome.hitObstacle) {
            ++rollout.obstacleHits;
        }

        curPos = outcome.nextPos;
        if (outcome.done) {
            rollout.reachedGoal = true;
            break;
        }

        int nextState = map.posToState(curPos);
        visitCount[nextState]++;
        if (visitCount[nextState] >= 3) {
            rollout.detectedLoop = true;
        }
    }

    return rollout;
}

double QLearningAgent::getQValue(int row, int col, Action action) const {
    if (row < 0 || row >= rows_ || col < 0 || col >= cols_) return 0.0;
    return qTable_[row * cols_ + col][static_cast<int>(action)];
}

double QLearningAgent::getQValueByState(int state, int actionIdx) const {
    if (state < 0 || state >= static_cast<int>(qTable_.size()) || actionIdx < 0 || actionIdx >= NUM_ACTIONS) {
        return 0.0;
    }
    return qTable_[state][actionIdx];
}

void QLearningAgent::setQValueByState(int state, int actionIdx, double value) {
    if (state >= 0 && state < static_cast<int>(qTable_.size()) && actionIdx >= 0 && actionIdx < NUM_ACTIONS) {
        qTable_[state][actionIdx] = value;
    }
}

double QLearningAgent::getMaxQValue(int row, int col) const {
    if (row < 0 || row >= rows_ || col < 0 || col >= cols_) return 0.0;
    const auto& arr = qTable_[row * cols_ + col];
    return *std::max_element(arr.begin(), arr.end());
}

Action QLearningAgent::getBestAction(int row, int col) const {
    if (row < 0 || row >= rows_ || col < 0 || col >= cols_) return Action::UP;
    return selectGreedyActionDeterministic(row * cols_ + col);
}

bool QLearningAgent::isStateAllZero(int row, int col) const {
    if (row < 0 || row >= rows_ || col < 0 || col >= cols_) return true;
    const auto& arr = qTable_[row * cols_ + col];
    for (double v : arr) {
        if (std::fabs(v) > 1e-12) return false;
    }
    return true;
}

TrainingSessionSummary QLearningAgent::summarizeSession(
    const GridMap& map,
    const TrainConfig& trainCfg,
    const RewardConfig& rewardCfg,
    const std::vector<EpisodeRecord>& records,
    const GreedyRollout& evalRollout,
    const std::string& timestamp) {

    TrainingSessionSummary sum;
    BFSResult bfs = map.computeBFSShortestPath();

    std::ostringstream idStream;
    idStream << map.getName() << "_S" << trainCfg.seed
             << "_E" << trainCfg.episodes
             << "_a" << trainCfg.alpha
             << "_g" << trainCfg.gamma
             << "_eps" << trainCfg.epsilon;

    sum.sessionId = idStream.str();
    sum.timestamp = timestamp;
    sum.mapName = map.getName();
    sum.rows = map.getRows();
    sum.cols = map.getCols();
    sum.bfsShortestSteps = bfs.reachable ? bfs.shortestSteps : -1;
    sum.trainCfg = trainCfg;
    sum.rewardCfg = rewardCfg;

    if (!records.empty()) {
        int successCnt = 0;
        for (const auto& r : records) {
            if (r.reachedGoal) {
                ++successCnt;
                if (sum.firstSuccessEpisode == -1) {
                    sum.firstSuccessEpisode = r.episodeIndex;
                }
            }
        }
        sum.trainSuccessRate = 100.0 * static_cast<double>(successCnt) / static_cast<double>(records.size());

        int tailWindow = std::min(50, static_cast<int>(records.size()));
        int tailSuccess = 0;
        for (int i = static_cast<int>(records.size()) - tailWindow; i < static_cast<int>(records.size()); ++i) {
            if (records[i].reachedGoal) ++tailSuccess;
        }
        sum.last50SuccessRate = 100.0 * static_cast<double>(tailSuccess) / static_cast<double>(tailWindow);

        // 检测收敛回合：连续 10 个回合全部到达终点，且平均步数不超过 1.35 * BFS最短步数（考虑到训练期带探索率ε随机偏移）
        int streak = 0;
        double stepLimit = bfs.reachable ? (bfs.shortestSteps * 1.45 + 3.0) : trainCfg.maxStepsPerEpisode;
        for (size_t i = 0; i < records.size(); ++i) {
            if (records[i].reachedGoal && records[i].steps <= stepLimit) {
                ++streak;
                if (streak >= 10 && sum.convergeEpisode == -1) {
                    sum.convergeEpisode = records[i - 9].episodeIndex;
                }
            } else {
                streak = 0;
            }
        }
    }

    sum.evalSuccess = evalRollout.reachedGoal;
    sum.evalSteps = evalRollout.steps;
    sum.evalReward = evalRollout.totalReward;
    return sum;
}
