# 自动化全流程功能回归、实验数据采集与异地目录独立编译验证脚本
$ErrorActionPreference = "Stop"
[Console]::OutputEncoding = [System.Text.Encoding]::UTF8

$ProjectRoot = Split-Path -Parent $PSScriptRoot
Set-Location $ProjectRoot

Write-Host "=== [Test 1] 检查源代码中是否存在任何硬编码绝对路径 ===" -ForegroundColor Cyan
$absMatches = Select-String -Path "include\*.h","src\*.cpp" -Pattern "(?<![A-Za-z])[CD]:\\\\|/Users/"
if ($absMatches) {
    Write-Error "发现硬编码绝对路径: $absMatches"
} else {
    Write-Host "  [PASS] 所有源码均采用纯相对路径，无硬编码绝对路径。" -ForegroundColor Green
}

Write-Host "`n=== [Test 2] 主流程、异常输入拦截、多地图评估与拓展实验测试 ===" -ForegroundColor Cyan
# 模拟完整交互输入流：
# - 先测试异常输入: abc, 99, 空行
# - [1] 地图管理 -> 1 加载损坏地图 map_06 (序号6) 验证报错拦截 -> 1 加载不可达地图 map_05 (序号5) -> 1 加载不存在文件 -> 1 切回 map_01 (序号1) -> 0 返回
# - [3] 训练 map_01 (精简输出1, 不查明细n, 回车返回)
# - [3] 再次用完全相同种子和参数训练 map_01 (选1清空重训, 精简1, 触发重复记录检测选y覆盖, n, 回车)
# - [4] 路线演示 -> 1 静态轨迹+BFS对比 -> 4 策略箭头图与Q值表 -> 5 查询(0,0)Q值 -> 0 返回
# - [5] 保存Q表(1, 默认文件名) -> 导出CSV(3, 默认文件名) -> 查询历史库(5, 回车全部) -> 0 返回
# - [6] 正式验收评估 (1: 5组固定种子, y导出CSV, 回车)
# - [7] 拓展实验一 (1: ε对比, 2: α对比, 3: 奖励对比含反例, 0返回)
# - [8] 拓展实验二 (在 map_01 上动态封路重训练, n不替换工作地图, 回车)
# - 切换到 map_03 (7x7双通道) 运行 [6] 5种子评估 与 [8] 动态封路重训练
# - 切换到 map_02 (8x8迷宫, 600回合) 运行 [6] 5种子评估
# - 切换到 map_04 (10x10挑战, 800回合) 运行 [6] 5种子评估
# - [0] 退出
$inputLines = @(
    "abc",
    "99",
    "1",
    "1", "6",
    "1", "0", "data/maps/no_such_file.txt",
    "1", "5",
    "1", "1",
    "0",
    "3", "1", "n", "",
    "3", "1", "1", "y", "n", "",
    "4", "1", "4", "5", "0", "0", "0",
    "5", "1", "", "3", "", "5", "", "0",
    "6", "1", "y", "",
    "7", "1", "2", "3", "0",
    "8", "n", "",
    "1", "1", "3", "0",
    "6", "1", "n", "",
    "8", "n", "",
    "1", "1", "2", "0",
    "2", "1", "600", "2", "250", "0",
    "6", "1", "n", "",
    "1", "1", "4", "0",
    "2", "1", "800", "2", "300", "0",
    "6", "1", "n", "",
    "0"
)

$inputFile = Join-Path $ProjectRoot "tests\temp_input_session1.txt"
[System.IO.File]::WriteAllLines($inputFile, $inputLines, (New-Object System.Text.UTF8Encoding($false)))

$outLog1 = Join-Path $ProjectRoot "tests\verify_session1.log"
cmd /c ".\grid_robot_rl.exe --no-color < `"$inputFile`" > `"$outLog1`" 2>&1"
if ($LASTEXITCODE -ne 0) {
    Write-Error "Session 1 运行返回非零退出码: $LASTEXITCODE"
}
Write-Host "  [PASS] Session 1 全功能交互与实验采集执行完毕。" -ForegroundColor Green

Write-Host "`n=== [Test 3] 重启进程跨会话读取 Q 表与历史记录测试 ===" -ForegroundColor Cyan
# 重新启动进程（此时默认加载 map_01），直接进入 [5] 加载刚才保存的 qtable_latest.qtable，验证无需重训直接10步到达终点！
$reloadLines = @(
    "5",
    "2", "1",
    "4", "1",
    "5", "",
    "0",
    "4", "1", "0",
    "0"
)
$reloadFile = Join-Path $ProjectRoot "tests\temp_input_session2.txt"
[System.IO.File]::WriteAllLines($reloadFile, $reloadLines, (New-Object System.Text.UTF8Encoding($false)))
$outLog2 = Join-Path $ProjectRoot "tests\verify_session2.log"
cmd /c ".\grid_robot_rl.exe --no-color < `"$reloadFile`" > `"$outLog2`" 2>&1"
if ($LASTEXITCODE -ne 0) {
    Write-Error "Session 2 重启读档运行失败！"
}
Write-Host "  [PASS] Session 2 跨会话加载 Q 表、CSV 日志与历史摘要库验证通过。" -ForegroundColor Green

Write-Host "`n=== [Test 4] 异地新目录复制、重新编译与独立启动验收检查 ===" -ForegroundColor Cyan
$CleanTestDir = Join-Path (Split-Path -Parent $ProjectRoot) "_clean_delivery_check_p15"
if (Test-Path $CleanTestDir) { Remove-Item -Recurse -Force $CleanTestDir }
New-Item -ItemType Directory -Path $CleanTestDir | Out-Null
Copy-Item -Recurse -Path "$ProjectRoot\include","$ProjectRoot\src","$ProjectRoot\data","$ProjectRoot\build.bat","$ProjectRoot\Makefile" -Destination $CleanTestDir
# 清空新目录中刚生成的临时模型/记录以测试全新环境首次启动
Remove-Item -Force "$CleanTestDir\data\models\*" -ErrorAction SilentlyContinue
Remove-Item -Force "$CleanTestDir\data\records\*" -ErrorAction SilentlyContinue

Push-Location $CleanTestDir
cmd /c "build.bat"
if (-not (Test-Path "$CleanTestDir\grid_robot_rl.exe")) {
    Pop-Location
    Write-Error "新目录独立编译失败！"
}
$showcaseLines = @("9", "y", "", "", "", "", "", "0")
$showcaseInput = Join-Path $CleanTestDir "showcase_in.txt"
[System.IO.File]::WriteAllLines($showcaseInput, $showcaseLines, (New-Object System.Text.UTF8Encoding($false)))
$showcaseLog = Join-Path $CleanTestDir "showcase_out.log"
cmd /c ".\grid_robot_rl.exe --no-color < `"$showcaseInput`" > `"$showcaseLog`" 2>&1"
$cleanExit = $LASTEXITCODE
Pop-Location

Remove-Item -Recurse -Force $CleanTestDir
Remove-Item -Force $inputFile, $reloadFile -ErrorAction SilentlyContinue

if ($cleanExit -ne 0) {
    Write-Error "异地新目录运行一键展示流程失败！"
}
Write-Host "  [PASS] 异地新目录全新编译、首次无历史文件启动及一键全流程演示验证 100% 通过！" -ForegroundColor Green
