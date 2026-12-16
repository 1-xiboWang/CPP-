# 数据文件格式与字段含义说明 (`DATA_FORMAT.md`)

本目录 (`data/`) 用于存放 **项目15：网格机器人强化学习系统** 运行所需的网格地图数据、Q 表模型文件、逐回合训练日志以及历史训练记录数据库。所有路径均采用**相对路径**（相对于工程根目录），无需任何绝对路径配置即可在任意电脑或新目录中直接运行。

---

## 一、目录结构

```text
data/
├── maps/                                 # 预设与自定义网格地图文件 (.txt)
│   ├── map_01_basic_6x6.txt              # 案例1：6x6 经典静态障碍教学网格（BFS最短10步）
│   ├── map_02_maze_8x8.txt               # 案例2：8x8 蛇形迷宫与死胡同网格（BFS最短18步）
│   ├── map_03_corridor_7x7.txt           # 案例3：7x7 双通道绕行网格（用于动态封路重训练实验）
│   ├── map_04_challenge_10x10.txt        # 案例4：10x10 综合挑战大网格（100状态空间）
│   ├── map_05_unreachable_5x5.txt        # 案例5（边界测试）：5x5 终点被障碍封死不可达案例
│   └── map_06_invalid_format.txt         # 案例6（异常测试）：含非法字符且缺少终点的损坏文件
├── models/                               # 保存的 Q 表与训练超参数模型文件 (.qtable)
├── records/                              # 训练记录与实验评估输出目录 (.db / .csv)
└── DATA_FORMAT.md                        # 本数据格式说明文件
```

---

## 二、各类数据文件格式与字段说明

### 1. 网格地图文件 (`data/maps/*.txt`)

采用人类可读的键值对头部 + 字符矩阵格式（同时也向下兼容纯字符矩阵格式），以 `#` 或 `;` 开头的头部行为注释。

**示例**：
```text
# GridRobotRL Map File v1.0
NAME=经典6x6障碍网格(map_01)
ROWS=6
COLS=6
GRID:
S..#..
.#.#..
.#...#
..##..
#..#.#
.....G
```

**字段含义**：
| 字段 / 符号 | 类型 | 含义与约束说明 |
| :--- | :--- | :--- |
| `NAME` | 字符串 | 地图显示名称 |
| `ROWS` | 整数 | 网格行数（有效范围 `2 ~ 25`） |
| `COLS` | 整数 | 网格列数（有效范围 `2 ~ 25`） |
| `GRID:` | 标记行 | 标识下方开始为 `ROWS` 行、`COLS` 列的网格字符矩阵 |
| `S` | 地图字符 | **起点 (Start)**，每张合法地图必须有且仅有 1 个 `S` |
| `G` | 地图字符 | **终点 (Goal)**，每张合法地图必须有且仅有 1 个 `G` |
| `#` | 地图字符 | **静态障碍 (Obstacle)**，机器人撞上后停留在原格并受到撞障惩罚 |
| `.` | 地图字符 | **可通行空地 (Empty)** |

---

### 2. Q 表模型文件 (`data/models/*.qtable`)

记录训练完成后的完整 Q 表数值以及训练时对应的地图尺寸、地图结构签名、超参数与奖励参数。加载时程序会自动校验 `ROWS`、`COLS` 与 `MAP_SIGNATURE`，防止将错误尺寸的 Q 表加载到不匹配的地图上。

**字段含义**：
- **元数据头部**：
  - `SAVED_AT`：保存时间戳（`YYYY-MM-DD HH:MM:SS`）
  - `MAP_NAME` / `ROWS` / `COLS`：所属地图名称与行列尺寸
  - `MAP_SIGNATURE`：地图拓扑指纹（如 `6x6:S..#../.#.#../...`），用于校验障碍物是否发生过变动
  - `EPISODES` / `MAX_STEPS` / `ALPHA` / `GAMMA` / `EPSILON` / `SEED`：训练超参数
  - `REWARD_GOAL` / `REWARD_STEP` / `REWARD_OBSTACLE`：奖励配置参数
- **数值区 (`Q_DATA:` 之后)**：
  每一行包含 7 个以空格分隔的字段：
  ```text
  state  row  col  Q_UP  Q_DOWN  Q_LEFT  Q_RIGHT
  ```
  - `state`：一维状态编号（`state = row * COLS + col`）
  - `row`, `col`：网格二维行列坐标（从 `0` 开始）
  - `Q_UP`, `Q_DOWN`, `Q_LEFT`, `Q_RIGHT`：在该位置分别采取 **上、下、左、右** 四个动作的动作价值 $Q(s, a)$（保留 6 位小数）

---

### 3. 历史训练摘要库 (`data/records/session_history.db`)

采用竖线 `|` 分隔的结构化文本表，程序启动时自动加载，每次完成训练或退出程序时同步更新，并依据 `sessionId` 进行重复记录检测。

**每行 22 个字段依次为**：
1. `sessionId`：唯一标识（地图名 + 随机种子 + 核心参数组合）
2. `timestamp`：训练完成时间
3. `mapName`：地图名称
4. `rows`：行数
5. `cols`：列数
6. `bfsShortestSteps`：BFS 理论最短步数（不可达为 `-1`）
7. `episodes`：训练总回合数
8. `maxStepsPerEpisode`：每回合最大步数上限
9. `alpha`：学习率 $\alpha$
10. `gamma`：折扣因子 $\gamma$
11. `epsilon`：初始探索率 $\epsilon$
12. `seed`：随机数种子
13. `goalReward`：终点奖励
14. `stepReward`：每步常规反馈
15. `obstacleReward`：撞障惩罚
16. `trainSuccessRate`：训练阶段总成功率（`%`）
17. `last50SuccessRate`：最后 50 回合成功率（`%`）
18. `firstSuccessEpisode`：首次成功到达终点的回合号
19. `convergeEpisode`：连续稳定收敛起始回合号
20. `evalSuccess`：关闭随机探索（$\epsilon=0$）正式评估是否成功（`1`=成功，`0`=失败）
21. `evalSteps`：正式评估（$\epsilon=0$）所走步数
22. `evalReward`：正式评估（$\epsilon=0$）累计总奖励

---

### 4. 逐回合训练日志与实验对比表 (`data/records/*.csv`)

标准 UTF-8 CSV 表格文件，可直接由本系统菜单 `[5]` 重新导入查看收敛曲线，也可直接用 Excel / Python 打开绘图：

- **逐回合训练日志 (`episodes_*.csv`) 列说明**：
  - `episode`：回合编号（`1 ~ N`）
  - `steps`：本回合执行步数
  - `total_reward`：本回合累计奖励
  - `obstacle_hits`：本回合撞击静态障碍或边界的次数
  - `reached_goal`：是否成功到达终点（`1`=成功，`0`=超时未达）
  - `epsilon`：本回合实际使用的探索率 $\epsilon$
- **多种子正式验收评估表 (`eval_multiseed_report.csv`) 列说明**：
  - `map_name, seed, bfs_shortest_steps, train_episodes, train_success_rate_pct, train_success_avg_steps, first_success_ep, converge_ep, formal_eval_success, formal_eval_steps, diff_from_bfs, formal_eval_reward`
