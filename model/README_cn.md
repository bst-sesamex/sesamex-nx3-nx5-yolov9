[English](./README.md) | 简体中文

# YOLOv9 (Official) 模型文件

本版 [统一测速结果](../README_cn.md) 与 [分包计时方法](../evaluator/README_cn.md) 使用同一测试流程。以下运行示例和历史测量仅作单独参考。精度数据沿用此前的评测结果，本轮仅测试性能。原 C++ 示例计入输入与输出内存同步。

NX-5000-D016-M 多段量化子模型包位于 `model/c1200/<submodel>-c1200/`，NX-3000-D008-M 多段量化子模型包位于 `model/a1000/<submodel>-a1000/`，各自包含 15 个五件套目录（对应 7 个完整模型）。

## 默认模型

- 目标检测：`yolov9t_part1-c1200` + `yolov9t_part2-c1200`
- 实例分割：`yolov9c-seg_part1-c1200` + `yolov9c-seg_part2-c1200`

## 子模型清单与单段性能（`bsnn_sample_internal`）

每个 `<submodel>-c1200/` 目录均包含 `weights.bin`、`<submodel>.meta`、`<submodel>.ModelGraph.bin`、`<submodel>.ModelGraph.bin.txt`、`<submodel>.sdag.bin`。

| 子模型目录 | 权重 / 总内存分配 | `bsnn_sample` Default FPS (ms) | `bsnn_sample` `-p 1` FPS (ms) |
|---|:---:|---:|---:|
| `yolov9t_part1-c1200` | 0.89 MB / 0.04 GB | 108.86 (9.19) | 103.46 (9.67) |
| `yolov9t_part2-c1200` | 1.25 MB / 0.02 GB | 169.26 (5.91) | 154.19 (6.49) |
| `yolov9s_part1-c1200` | 3.31 MB / 0.06 GB | 90.43 (11.06) | 84.87 (11.78) |
| `yolov9s_part2-c1200` | 3.71 MB / 0.04 GB | 139.89 (7.15) | 132.50 (7.55) |
| `yolov9m_part1-c1200` | 8.10 MB / 0.10 GB | 61.34 (16.30) | 58.71 (17.03) |
| `yolov9m_part2-c1200` | 11.77 MB / 0.07 GB | 92.90 (10.76) | 85.31 (11.72) |
| `yolov9c_part1-c1200` | 9.12 MB / 0.12 GB | 58.55 (17.08) | 55.21 (18.11) |
| `yolov9c_part2-c1200` | 15.36 MB / 0.08 GB | 90.27 (11.08) | 85.02 (11.76) |
| `yolov9c-seg_part1-c1200` | 9.12 MB / 0.12 GB | 58.35 (17.14) | 55.28 (18.09) |
| `yolov9c-seg_part2-c1200` | 17.57 MB / 0.10 GB | 67.11 (14.90) | 62.46 (16.01) |
| `yolov9e_part1-c1200` | 18.00 MB / 0.33 GB | 22.88 (43.71) | 22.39 (44.66) |
| `yolov9e_part2-c1200` | 0.04 GB / 0.13 GB | 49.51 (20.20) | 46.94 (21.30) |
| `yolov9e-seg_part1-c1200` | 17.75 MB / 0.33 GB | 22.94 (43.59) | 22.49 (44.46) |
| `yolov9e-seg_part2-c1200` | 11.89 MB / 0.04 GB | 152.13 (6.57) | 133.27 (7.50) |
| `yolov9e-seg_part3-c1200` | 0.03 GB / 0.12 GB | 56.49 (17.70) | 55.17 (18.13) |

`yolov9e_part1` 与 `yolov9e-seg_part1` 各使用 `0.31 GB` 中间缓存，总分配量各为 `0.33 GB`。如需进一步控制内存占用，可将 `part1` 拆为两个子图，每个子图的目标为少于 150 个 DAG、中间缓存低于 0.15 GB。重新编译后，请在目标板上[评测检测精度](../evaluator/README_cn.md)。

## Kalos A1000 子模型包（`model/a1000/<submodel>-a1000/`）

| 子模型目录 | 总内存分配 | `bsnn_sample` Default FPS | `bsnn_sample` `-p 1` FPS |
|---|---:|---:|---:|
| `yolov9t_part1-a1000` | 0.03 GB | 51.02 | 41.31 |
| `yolov9t_part2-a1000` | 18.91 MB | 92.58 | 69.99 |
| `yolov9s_part1-a1000` | 0.05 GB | 48.33 | 38.34 |
| `yolov9s_part2-a1000` | 0.03 GB | 80.16 | 60.55 |
| `yolov9m_part1-a1000` | 0.10 GB | 36.23 | 29.14 |
| `yolov9m_part2-a1000` | 0.07 GB | 65.84 | 52.62 |
| `yolov9c_part1-a1000` | 0.12 GB | 32.72 | 28.15 |
| `yolov9c_part2-a1000` | 0.08 GB | 65.25 | 50.08 |
| `yolov9c-seg_part1-a1000` | 0.12 GB | 33.77 | 26.53 |
| `yolov9c-seg_part2-a1000` | 0.10 GB | 46.84 | 33.97 |
| `yolov9e_part1-a1000` | 0.33 GB | 12.07 | 10.01 |
| `yolov9e_part2-a1000` | 0.13 GB | 38.18 | 29.05 |
| `yolov9e-seg_part1-a1000` | 0.33 GB | 12.27 | 9.88 |
| `yolov9e-seg_part2-a1000` | 0.04 GB | 126.31 | 91.40 |
| `yolov9e-seg_part3-a1000` | 0.12 GB | 39.33 | 29.76 |
