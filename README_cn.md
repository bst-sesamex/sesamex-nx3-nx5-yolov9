[English](./README.md) | 简体中文

# YOLOv9 (Official) 模型说明

适用平台为 **NX-3000-D008-M** 和 **NX-5000-D016-M**。

本目录提供 **YOLOv9 官方权重** 全系列 **7 个模型**（目标检测 `yolov9{t,s,m,c,e}` + 实例分割 `yolov9{c,e}-seg`）的完整多段拆分部署包、转换配置、Python / C++ 拼接推理管线与实测性能精度报告。

## 算法概述

- **任务**：目标检测（Detect）/ 实例分割（Segment）
- **论文**：https://arxiv.org/abs/2402.13616
- **官方实现**：ultralytics/ultralytics (AGPL-3.0) —— https://github.com/ultralytics/ultralytics
- **多段拆分部署**：`bsnn_tools 8.3.1` 在 NX-5000-D016-M Stage 600 代码生成阶段存在 **256 DAG 上限**，而完整 YOLOv9 计算图包含 `270–513` 个 DAG。本目录在模块边界将 7 个模型无损（`max_diff = 0.00e+00`）拆分为 **15 个子模型**（6 个模型拆为 2 段；`yolov9e-seg` 共 513 DAG 拆为 3 段），运行时由 `BSNN_PIPELINE` / `BSNNStitchedPipeline` 按张量名自动完成跨段路由与重量化拼接。

选型时可对照[评测结果](./evaluator/README_cn.md)中的 COCO 验证集指标和两块板的示例输出。

## NPU 推理基准

每个模型包使用随机输入，batch 为 1。首次预热后，在板端用单调时钟仅测量 `bsnn_run` 和 `bsnn_wait`，不计输入复制、显式内存同步及 CPU 前后处理。每轮执行 N 次并计算平均时延，取 3 轮平均时延的中位数。折算 FPS 为 1000 除以时延（毫秒）。多段模型按每个包独立测得的时延各计一次后求和，未计入段间处理和重复调用。此值不能代表完整任务吞吐量。

| 模型 | 包数 | NX-3000-D008-M (ms / FPS) | NX-5000-D016-M (ms / FPS) |
|---|---:|---:|---:|
| `yolov9c-seg` | 2 | 61.456 / 16.27 ([1](benchmarks/a1000/yolov9c-seg_part1-a1000/performance.md) [2](benchmarks/a1000/yolov9c-seg_part2-a1000/performance.md)) | 32.307 / 30.95 ([1](benchmarks/c1200/yolov9c-seg_part1-c1200/performance.md) [2](benchmarks/c1200/yolov9c-seg_part2-c1200/performance.md)) |
| `yolov9c` | 2 | 53.454 / 18.71 ([1](benchmarks/a1000/yolov9c_part1-a1000/performance.md) [2](benchmarks/a1000/yolov9c_part2-a1000/performance.md)) | 28.486 / 35.10 ([1](benchmarks/c1200/yolov9c_part1-c1200/performance.md) [2](benchmarks/c1200/yolov9c_part2-c1200/performance.md)) |
| `yolov9e-seg` | 3 | 137.524 / 7.27 ([1](benchmarks/a1000/yolov9e-seg_part1-a1000/performance.md) [2](benchmarks/a1000/yolov9e-seg_part2-a1000/performance.md) [3](benchmarks/a1000/yolov9e-seg_part3-a1000/performance.md)) | 68.392 / 14.62 ([1](benchmarks/c1200/yolov9e-seg_part1-c1200/performance.md) [2](benchmarks/c1200/yolov9e-seg_part2-c1200/performance.md) [3](benchmarks/c1200/yolov9e-seg_part3-c1200/performance.md)) |
| `yolov9e` | 2 | 129.197 / 7.74 ([1](benchmarks/a1000/yolov9e_part1-a1000/performance.md) [2](benchmarks/a1000/yolov9e_part2-a1000/performance.md)) | 64.328 / 15.55 ([1](benchmarks/c1200/yolov9e_part1-c1200/performance.md) [2](benchmarks/c1200/yolov9e_part2-c1200/performance.md)) |
| `yolov9m` | 2 | 51.286 / 19.50 ([1](benchmarks/a1000/yolov9m_part1-a1000/performance.md) [2](benchmarks/a1000/yolov9m_part2-a1000/performance.md)) | 27.232 / 36.72 ([1](benchmarks/c1200/yolov9m_part1-c1200/performance.md) [2](benchmarks/c1200/yolov9m_part2-c1200/performance.md)) |
| `yolov9s` | 2 | 39.061 / 25.60 ([1](benchmarks/a1000/yolov9s_part1-a1000/performance.md) [2](benchmarks/a1000/yolov9s_part2-a1000/performance.md)) | 18.479 / 54.12 ([1](benchmarks/c1200/yolov9s_part1-c1200/performance.md) [2](benchmarks/c1200/yolov9s_part2-c1200/performance.md)) |
| `yolov9t` | 2 | 35.411 / 28.24 ([1](benchmarks/a1000/yolov9t_part1-a1000/performance.md) [2](benchmarks/a1000/yolov9t_part2-a1000/performance.md)) | 15.341 / 65.18 ([1](benchmarks/c1200/yolov9t_part1-c1200/performance.md) [2](benchmarks/c1200/yolov9t_part2-c1200/performance.md)) |

数字链接为逐包报告。详见 [测试环境和复测命令](./evaluator/README_cn.md)。

以下运行示例和历史测量仅作单独参考。精度数据沿用此前的评测结果，本轮仅测试性能。原 C++ 示例计入输入与输出内存同步。

## 分型号实测性能（Aura C1200，`640×640`）

| 模型 | 任务 | 拆分段数 | 分段编译后的 DAG 数合计 | CPU 拼接 | C++ E2E FPS | `bus.jpg` 检出数 |
| --- | --- | :---: | :---: | ---: | ---: | :---: |
| `yolov9t` | 目标检测 | 2 | 361 | 0.43 ms | 51.17 | 5 |
| `yolov9s` | 目标检测 | 2 | 361 | 0.84 ms | 43.07 | 5 |
| `yolov9m` | 目标检测 | 2 | 269 | 1.60 ms | 30.13 | 5 |
| `yolov9c` | 目标检测 | 2 | 274 | 2.74 ms | 28.12 | 5 |
| `yolov9c-seg` | 实例分割 | 2 | 291 | 2.32 ms | 25.66 | 5 |
| `yolov9e` | 目标检测 | 2 | 495 | 9.86 ms | 12.72 | 0 |
| `yolov9e-seg` | 实例分割 | 3 | 513 | 10.41 ms | 11.97 | 1 |

`yolov9e` 和 `yolov9e-seg` 的第一段各使用 `0.31 GB` 中间缓存（240–241 个 DAG）。表中的检出数来自单张示例图，数据集精度见[评测说明](./evaluator/README_cn.md)。

## 分型号实测性能（Kalos A1000，`640×640`）

| 模型 | 任务 | 拆分段数 | 分段编译后的 DAG 数合计 | CPU 拼接 | C++ E2E FPS | `bus.jpg` 检出数 |
| --- | --- | :---: | :---: | ---: | ---: | :---: |
| `yolov9t` | 目标检测 | 2 | 361 | 2.08 ms | 17.73 | 5 |
| `yolov9s` | 目标检测 | 2 | 361 | 4.03 ms | 16.76 | 5 |
| `yolov9m` | 目标检测 | 2 | 269 | 7.38 ms | 13.48 | 5 |
| `yolov9c` | 目标检测 | 2 | 274 | 13.08 ms | 11.95 | 5 |
| `yolov9c-seg` | 实例分割 | 2 | 291 | 10.67 ms | 11.29 | 5 |
| `yolov9e` | 目标检测 | 2 | 495 | 52.70 ms | 4.95 | 5 |
| `yolov9e-seg` | 实例分割 | 3 | 513 | 55.27 ms | 4.74 | 5 |

> [!NOTE]
> 在 NX-3000-D008-M 上，全部 7 个拼接模型在 `bus.jpg` 上均检出 5 个目标。PyBSNN 示例也各检出 5 个目标（`yolov9t` 耗时 `97.28 ms`，`yolov9c-seg` 耗时 `338.65 ms`）。

## 目录结构

```text
.
├── conversion/                   # 15 份 NX-5000-D016-M + 15 份 NX-3000-D008-M 子模型 YAML 配置与代表性 ONNX 资产
├── evaluator/                    # NX-5000-D016-M 与 NX-3000-D008-M 拼接管线性能 + 100 张 COCO 精度报告
├── model/                        # 15 个 NX-5000-D016-M（c1200/）+ 15 个 NX-3000-D008-M（a1000/）子模型五件套包
├── runtime/python/               # PyBSNN 多段拼接管线（bs_pipeline.py, det, seg；自动识别 NX-5000-D016-M/NX-3000-D008-M）
├── runtime/cpp/                  # C++ 多段拼接推理源码、build.sh [c1200|a1000]、run_demo.sh
├── runtime/prebuild/             # 交叉编译可执行文件（yolov9_official-c1200、yolov9_official-a1000）
└── test_data/                    # 输入图 bus.jpg 与板端验证结果图
```

## 快速开始

将完整仓库复制到目标板并保留目录结构和执行权限。NX-3000-D008-M 使用 `a1000`，NX-5000-D016-M 使用 `c1200`。板端需安装 libbsnnrt 0.13.0。Python 示例还需要与系统镜像匹配的 PyBSNN、NumPy 和 OpenCV。以下命令在板端仓库根目录分别执行，任选所需示例。

### Python

```bash
(cd runtime/python && python3 pybsnn_demo.py)
(cd runtime/python && python3 pybsnn_seg_demo.py)
```

### C++

使用随附的预编译程序即可跳过编译。启动脚本根据板卡选择模型。

```bash
(cd runtime/cpp && bash run_demo.sh)
```

### 可选的主机交叉编译

在目标板配套的 SDK 容器内，从仓库根目录选择对应平台的一条命令。

```bash
# NX-5000-D016-M
(cd runtime/cpp && source /opt/bstos/c1200-jammy-arm64-sdk/environment-setup-sdk && bash build.sh c1200)
# NX-3000-D008-M
(cd runtime/cpp && source /opt/bstos/a1000b-jammy-arm64-sdk/environment-setup-sdk && bash build.sh a1000)
```

将生成的 `runtime/prebuild/` 中对应平台的程序随仓库部署到板端，保留 `model/`、`test_data/` 和运行时依赖，再执行上面的 C++ 示例。

## 板端效果预览

| 目标检测 (`yolov9t`, 2-part) | 实例分割 (`yolov9c-seg`, 2-part) |
|---|---|
| ![det](./test_data/bus_det.jpg) | ![seg](./test_data/bus_seg.jpg) |

## 评测说明

完整的 15 子模型性能、7 模型端到端拼接耗时与浮点 vs 量化 COCO mAP 对比见 [`evaluator/README_cn.md`](./evaluator/README_cn.md)。
