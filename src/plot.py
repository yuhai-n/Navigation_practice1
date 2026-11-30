import sys
from pathlib import Path

import matplotlib.pyplot as plt

# 以脚本所在位置定位仓库根目录，任何工作目录下运行都不会找不到文件
ROOT = Path(__file__).resolve().parent.parent
INPUT = ROOT / "output" / "output.txt"
OUTPUT = ROOT / "output" / "trajectory.png"

# 防呆：输入文件不存在时给出友好提示
if not INPUT.exists():
    print(f"[ERROR] {INPUT} 不存在，请先编译运行 C++ 程序生成该文件。")
    sys.exit(1)

xs, ys, zs = [], [], []
with open(INPUT, "r", encoding="utf-8") as f:
    for line in f:
        parts = line.split()
        if len(parts) == 3:            # 容错：跳过空行 / 残缺行
            try:
                xs.append(float(parts[0]))
                ys.append(float(parts[1]))
                zs.append(float(parts[2]))
            except ValueError:         # 容错：跳过含非法字符的行
                print(f"[WARN] skip line: {line.strip()}")

fig = plt.figure(figsize=(8, 6))
ax = fig.add_subplot(111, projection="3d")

ax.plot(xs, ys, zs, marker="o", color="red", label="Trajectory")
# 高亮起点与终点
ax.scatter(xs[0], ys[0], zs[0], color="green", s=80, label="Start")
ax.scatter(xs[-1], ys[-1], zs[-1], color="blue", s=80, label="End")

ax.set_xlabel("x")
ax.set_ylabel("y")
ax.set_zlabel("z")
ax.set_title("My First Navigation Plot")
ax.legend()
plt.tight_layout()
plt.savefig(OUTPUT, dpi=150)
plt.show()
