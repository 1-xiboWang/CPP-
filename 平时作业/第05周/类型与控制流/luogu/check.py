"""入门练习本地测试，使用 C++17。"""
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import os, tempfile, subprocess, time
os.chdir(Path(__file__).resolve().parent)

cases = {
    "P1001":[("20 30","50"),("-10 9","-1")],
    "P5703":[("3 4","12"),("1000000000 1000000000","1000000000000000000")],
    "P5705":[("123.4","4.321"),("100.0","0.001")]
}
def check(name):
    exe=out/(name+".exe")
    subprocess.run(["g++","-std=c++17","-Wall","-Wextra",name+".cpp","-o",exe],check=True)
    lines=[]
    for stdin,expected in cases[name]:
        actual=subprocess.check_output([exe],text=True,input=stdin).rstrip("\n")
        assert actual == expected,(name,stdin,actual,expected)
        lines.append(f"{name}: {stdin!r} -> {actual!r} PASS")
    return "\n".join(lines)

with tempfile.TemporaryDirectory(dir=".") as d, ThreadPoolExecutor(3) as pool:
    out=Path(d)
    report="\n".join(pool.map(check,cases))+"\n"
    Path("results.txt").write_text(report,encoding="utf8")
    time.sleep(1)  # Windows 可能稍晚释放可执行文件句柄
    print(len(cases),"programs,",len(report.splitlines()),"local tests passed.")
