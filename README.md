# Navigation Practice 1 — 三维点云轨迹读取与可视化

> 大一导航入门级项目：C++ 读取三维坐标 (x, y, z) 文本数据，计算相邻点轨迹总长度；Python 绘制 3D 轨迹图。

![C++](https://img.shields.io/badge/C++-17-blue)
![Python](https://img.shields.io/badge/Python-3.x-green)
![matplotlib](https://img.shields.io/badge/matplotlib-3D-orange)
![License](https://img.shields.io/badge/License-MIT-lightgrey)

## ✨ 功能特性

- **C++ 面向过程实现**：`ifstream` 文件流读取、`ofstream` 转存，纯标准库，零第三方依赖；
- **轨迹总长度计算**：封装 `routineSum` 函数，用三维欧氏距离公式累加相邻点距离；
- **3D 可视化**：Python (`matplotlib`) 读取 C++ 处理后的数据，绘制三维轨迹图并高亮起点 / 终点；
- **防呆设计**：文件不存在、路径异常、空数据均有友好报错，不会直接崩溃。

## 🛠️ 技术栈

| 模块 | 技术 |
| --- | --- |
| 数据读写 | C++ STL `vector` + `fstream` 文件流 |
| 数学计算 | 三维欧氏距离 `√(Δx² + Δy² + Δz²)` |
| 可视化 | Python `matplotlib` 3D 绘图 |
| 文档 | Markdown（详见 [docs/点云读写与三维可视化.md](docs/点云读写与三维可视化.md)） |

## 📁 目录结构

```text
Navigation_practice1/
├── data/
│   └── data.txt           # 原始模拟数据（每行 x y z）
├── src/
│   ├── main.cpp           # C++ 主程序：读入、计算轨迹总长度、写回
│   └── plot.py            # Python 画图脚本：3D 轨迹 + 起点/终点高亮
├── output/
│   ├── output.txt         # C++ 写回的标准化结果
│   └── trajectory.png     # 3D 轨迹图
├── docs/
│   └── 点云读写与三维可视化.md   # 完整技术文档
├── README.md
└── .gitignore
```

## 🚀 快速开始

> 所有命令在**仓库根目录**执行（C++ 端路径按相对路径 `data/…`、`output/…` 设计）。

```bash
# 1. 编译（需 g++，支持 C++11 及以上）
g++ src/main.cpp -o main -std=c++11

# 2. 运行：回显读入点 → 打印轨迹总长度 → 生成 output/output.txt
./main            # Windows 下为 .\main.exe

# 3. 画图：需要 Python + matplotlib
python src/plot.py
```

运行后 `output/` 下会得到 `output.txt` 与 `trajectory.png`。

## 📈 运行结果

示例数据共 10 个点，控制台输出：

```text
1.25 3.5 10.1
...（逐行回显）
Total trajectory length = 3.83601
```

3D 轨迹图（红色折线，绿色起点、蓝色终点）：

![trajectory](output/trajectory.png)

## 📚 文档

实现细节、函数解析与常见问题排查见 **[docs/点云读写与三维可视化.md](docs/点云读写与三维可视化.md)**。
