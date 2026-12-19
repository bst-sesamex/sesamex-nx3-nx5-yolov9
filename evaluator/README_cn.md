[English](./README.md) | 简体中文

# YOLOv9 (Official) 性能与精度评测

## NPU 推理基准

2026-12-18 · libbsnnrt 0.13.0 · 固件 master-v8.0.0 · 自动选核。

| 板卡 | 系统 | 内核 | bstnpu 驱动 |
|---|---|---|---|
| NX-3000-D008-M | 2.1.0_20261117-001338_371859 | 5.10.59+2.0.0-rt52 | 0.1.5 |
| NX-5000-D016-M | V2.1.1_20261210-224245_391612 | 6.1.64-rt17 | 0.2.3 |

每个模型包使用随机输入，batch 为 1。首次预热后，在板端用单调时钟仅测量 `bsnn_run` 和 `bsnn_wait`，不计输入复制、显式内存同步及 CPU 前后处理。每轮执行 N 次并计算平均时延，取 3 轮平均时延的中位数。折算 FPS 为 1000 除以时延（毫秒）。多段模型按每个包独立测得的时延各计一次后求和，未计入段间处理和重复调用。此值不能代表完整任务吞吐量。

先独立探测两次调用的平均时延。低于 15 ms、15 至不足 80 ms、80 至不足 300 ms、300 ms 及以上分别使用 50、20、8、3 次。单包折算速率由工具使用未舍入时延计算。多包使用各段报告中的毫秒值相加。稳定性测试另行连续运行至少 5 秒，按执行状态统计调用次数。数字链接指向逐包报告。本次测试不验证精度。

| 模型 | 包数 | NX-3000-D008-M (ms / FPS) | NX-5000-D016-M (ms / FPS) |
|---|---:|---:|---:|
| `yolov9c-seg` | 2 | 61.456 / 16.27 ([1](../benchmarks/a1000/yolov9c-seg_part1-a1000/performance.md) [2](../benchmarks/a1000/yolov9c-seg_part2-a1000/performance.md)) | 32.307 / 30.95 ([1](../benchmarks/c1200/yolov9c-seg_part1-c1200/performance.md) [2](../benchmarks/c1200/yolov9c-seg_part2-c1200/performance.md)) |
| `yolov9c` | 2 | 53.454 / 18.71 ([1](../benchmarks/a1000/yolov9c_part1-a1000/performance.md) [2](../benchmarks/a1000/yolov9c_part2-a1000/performance.md)) | 28.486 / 35.10 ([1](../benchmarks/c1200/yolov9c_part1-c1200/performance.md) [2](../benchmarks/c1200/yolov9c_part2-c1200/performance.md)) |
| `yolov9e-seg` | 3 | 137.524 / 7.27 ([1](../benchmarks/a1000/yolov9e-seg_part1-a1000/performance.md) [2](../benchmarks/a1000/yolov9e-seg_part2-a1000/performance.md) [3](../benchmarks/a1000/yolov9e-seg_part3-a1000/performance.md)) | 68.392 / 14.62 ([1](../benchmarks/c1200/yolov9e-seg_part1-c1200/performance.md) [2](../benchmarks/c1200/yolov9e-seg_part2-c1200/performance.md) [3](../benchmarks/c1200/yolov9e-seg_part3-c1200/performance.md)) |
| `yolov9e` | 2 | 129.197 / 7.74 ([1](../benchmarks/a1000/yolov9e_part1-a1000/performance.md) [2](../benchmarks/a1000/yolov9e_part2-a1000/performance.md)) | 64.328 / 15.55 ([1](../benchmarks/c1200/yolov9e_part1-c1200/performance.md) [2](../benchmarks/c1200/yolov9e_part2-c1200/performance.md)) |
| `yolov9m` | 2 | 51.286 / 19.50 ([1](../benchmarks/a1000/yolov9m_part1-a1000/performance.md) [2](../benchmarks/a1000/yolov9m_part2-a1000/performance.md)) | 27.232 / 36.72 ([1](../benchmarks/c1200/yolov9m_part1-c1200/performance.md) [2](../benchmarks/c1200/yolov9m_part2-c1200/performance.md)) |
| `yolov9s` | 2 | 39.061 / 25.60 ([1](../benchmarks/a1000/yolov9s_part1-a1000/performance.md) [2](../benchmarks/a1000/yolov9s_part2-a1000/performance.md)) | 18.479 / 54.12 ([1](../benchmarks/c1200/yolov9s_part1-c1200/performance.md) [2](../benchmarks/c1200/yolov9s_part2-c1200/performance.md)) |
| `yolov9t` | 2 | 35.411 / 28.24 ([1](../benchmarks/a1000/yolov9t_part1-a1000/performance.md) [2](../benchmarks/a1000/yolov9t_part2-a1000/performance.md)) | 15.341 / 65.18 ([1](../benchmarks/c1200/yolov9t_part1-c1200/performance.md) [2](../benchmarks/c1200/yolov9t_part2-c1200/performance.md)) |

### 复测步骤

在目标板安装 g++（C++17）、libbsnnrt 和 libbsrpc 开发文件。从仓库根目录在 Bash 中执行，按板卡选择一个平台。

```bash
CHIP=c1200  # NX-5000-D016-M: c1200, NX-3000-D008-M: a1000
sh tools/bench/build.sh
for pkg in model/"$CHIP"/*/; do
    [ -f "$pkg/weights.bin" ] || continue
    printf "%s\n" "$pkg"
    sh tools/benchmark.sh "$pkg" || break
done
```

> 以下运行示例和历史测量仅作单独参考。精度数据沿用此前的评测结果，本轮仅测试性能。原 C++ 示例计入输入与输出内存同步。

本目录汇总 YOLOv9 全系列 7 个多段拆分模型在 SesameX **NX-5000-D016-M** 与 **NX-3000-D008-M** 上的板端拼接吞吐与 100 张独立 COCO `val2017` 浮点 vs 量化 ONNX 精度指标。

## 1. Aura C1200 端到端多段拼接性能（C++ `libbsnnrt`，`640×640`）

测试条件：NX-5000-D016-M（`libbsnnrt.so.0.13.0`），预热 10 轮后 50 轮均值。

| 模型 | 任务 | 段数 | `-p 1` 各段和 (ms / FPS) | C++ NPU Mean (ms) | C++ NPU FPS | CPU 拼接 (ms) | C++ Infer 总计 (ms / FPS) | Prep / Post (ms) | C++ E2E (ms / FPS) | `bus.jpg` 检出 |
|---|---|:---:|:---:|---:|---:|---:|:---:|---:|:---:|:---:|
| `yolov9t` | det | 2 | 16.15 / 61.91 | **15.69** | **63.75** | 0.43 | 16.11 / 62.06 | 2.50 / 0.93 | 19.54 / 51.17 | 5 |
| `yolov9s` | det | 2 | 19.33 / 51.73 | **18.86** | **53.02** | 0.84 | 19.70 / 50.75 | 2.58 / 0.94 | 23.22 / 43.07 | 5 |
| `yolov9m` | det | 2 | 28.76 / 34.78 | **27.71** | **36.09** | 1.60 | 29.31 / 34.12 | 2.94 / 0.94 | 33.19 / 30.13 | 5 |
| `yolov9c` | det | 2 | 29.88 / 33.47 | **28.99** | **34.49** | 2.74 | 31.73 / 31.51 | 2.88 / 0.94 | 35.56 / 28.12 | 5 |
| `yolov9c-seg` | seg | 2 | 34.10 / 29.33 | **32.89** | **30.41** | 2.32 | 35.21 / 28.40 | 2.71 / 1.06 | 38.98 / 25.66 | 5 |
| `yolov9e` | det | 2 | 65.97 / 15.16 | **64.94** | **15.40** | 9.86 | 74.80 / 13.37 | 2.94 / 0.89 | 78.63 / 12.72 | 0 |
| `yolov9e-seg` | seg | 3 | 70.09 / 14.27 | **69.22** | **14.45** | 10.41 | 79.63 / 12.56 | 2.91 / 1.01 | 83.55 / 11.97 | 1 |

检出数来自单张示例图 `bus.jpg`。`yolov9e` 和 `yolov9e-seg` 的第一段各使用 `0.31 GB` 中间缓存（240–241 个 DAG）。其余 5 个模型（`t/s/m/c/c-seg`）的 CPU 拼接耗时为 `0.43–2.74 ms`。

---

## 2. 浮点 vs 量化 ONNX 精度评测（100 张独立 COCO `val2017`）

### 2.1 目标检测

| 模型 | Float mAP50-95 | Quant mAP50-95 | Δ mAP50-95 | Float mAP50 | Quant mAP50 | Δ mAP50 | Float P / R | Quant P / R |
|---|---:|---:|---:|---:|---:|---:|:---:|:---:|
| `yolov9t` | 0.4809 | 0.4053 | -0.0756 | 0.6451 | 0.5653 | -0.0798 | 0.7020 / 0.5379 | 0.5766 / 0.5337 |
| `yolov9s` | 0.5697 | 0.5470 | -0.0227 | 0.7299 | 0.7017 | -0.0282 | 0.6497 / 0.6842 | 0.7405 / 0.5995 |
| `yolov9m` | 0.6316 | 0.6210 | **-0.0106** | 0.7995 | 0.7836 | -0.0159 | 0.7012 / 0.7445 | 0.6306 / 0.7408 |
| `yolov9c` | 0.6447 | 0.6289 | **-0.0158** | 0.8076 | 0.8039 | **-0.0037** | 0.7337 / 0.7168 | 0.7379 / 0.7045 |
| `yolov9e` | 0.6698 | 0.5786 | -0.0912 | 0.8272 | 0.7420 | -0.0852 | 0.7752 / 0.7307 | 0.6890 / 0.6666 |

### 2.2 实例分割

| 模型 | Float Box mAP50-95 | Quant Box mAP50-95 | Δ Box | Float Mask mAP50-95 | Quant Mask mAP50-95 | Δ Mask | Float / Quant Mask mAP50 |
|---|---:|---:|---:|---:|---:|---:|:---:|
| `yolov9c-seg` | 0.6323 | 0.6149 | -0.0174 | 0.5318 | 0.5175 | -0.0143 | 0.7803 / 0.7567 |
| `yolov9e-seg` | 0.6664 | 0.6181 | -0.0483 | 0.5640 | 0.5121 | -0.0519 | 0.7999 / 0.7550 |

在这 100 张 COCO 图像上，以量化值减去浮点值，`yolov9m` 和 `yolov9c` 的框 mAP50-95 差值分别为 −1.06 和 −1.58 个百分点，`yolov9c-seg` 的掩码 mAP50-95 差值为 −1.43 个百分点。

---

## 3. Kalos A1000 板端实测（BSTNNX 8.3.1）

测试条件：NX-3000-D008-M（`libbsnnrt.so.0.13.0`），C++ `yolov9_official-a1000 -i bus.jpg -w 5 -n 20 -q`。全部 15 个子模型与 NX-5000-D016-M 使用完全一致的 ONNX、校准集与量化参数，第 2 节浮点 vs 量化精度同样适用。

### 3.1 端到端多段拼接性能（`640×640`）

| 模型 | 任务 | 段数 | C++ NPU Mean / Med (ms) | C++ NPU FPS | CPU 拼接 (ms) | C++ Infer 总计 (ms / FPS) | Prep / Post (ms) | C++ E2E (ms / FPS) | `bus.jpg` 检出 |
|---|---|:---:|---:|---:|---:|:---:|---:|:---:|:---:|
| `yolov9t` | det | 2 | **37.97** / 37.57 | **26.34** | 2.08 | 40.05 / 24.97 | 13.61 / 2.75 | 56.41 / 17.73 | 5 |
| `yolov9s` | det | 2 | **41.27** / 41.25 | **24.23** | 4.03 | 45.30 / 22.07 | 11.63 / 2.72 | 59.65 / 16.76 | 5 |
| `yolov9m` | det | 2 | **53.55** / 53.48 | **18.68** | 7.38 | 60.93 / 16.41 | 10.55 / 2.70 | 74.18 / 13.48 | 5 |
| `yolov9c` | det | 2 | **56.50** / 56.31 | **17.70** | 13.08 | 69.58 / 14.37 | 11.43 / 2.70 | 83.71 / 11.95 | 5 |
| `yolov9c-seg` | seg | 2 | **64.57** / 64.45 | **15.49** | 10.67 | 75.24 / 13.29 | 10.32 / 3.02 | 88.58 / 11.29 | 5 |
| `yolov9e` | det | 2 | **135.01** / 134.51 | **7.41** | 52.70 | 187.71 / 5.33 | 11.54 / 2.68 | 201.93 / 4.95 | 5 |
| `yolov9e-seg` | seg | 3 | **142.55** / 141.38 | **7.02** | 55.27 | 197.82 / 5.06 | 10.32 / 2.78 | 210.91 / 4.74 | 5 |

### 3.2 各子模型 `bsnn_sample_internal` 吞吐（15 个子模型，Kalos A1000）

| 子模型目录 | 总显存占用 | 默认队列 FPS | `-p 1` 单帧 FPS |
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

Python PyBSNN 示例在 NX-3000-D008-M 上均已验证通过：`pybsnn_demo.py`（`yolov9t`，`97.28 ms`，5 目标）与 `pybsnn_seg_demo.py`（`yolov9c-seg`，`338.65 ms`，5 目标含掩码）。
