English | [简体中文](./README_cn.md)

# YOLOv9 (Official)

Supported platforms: **NX-3000-D008-M** and **NX-5000-D016-M**.

This directory provides multi-part compiled packages, conversion configs, Python/C++ stitched pipelines, and benchmark/accuracy reports for all **7 Official YOLOv9 models** (`yolov9{t,s,m,c,e}` Detection and `yolov9{c,e}-seg` Instance Segmentation).

## Overview

- **Tasks**: Object Detection / Instance Segmentation
- **Paper**: https://arxiv.org/abs/2402.13616
- **Official Implementation**: ultralytics/ultralytics (AGPL-3.0) — https://github.com/ultralytics/ultralytics
- **Multi-Part Splitting**: Monolithic YOLOv9 graphs contain `270–513` DAGs, exceeding `bsnn_tools 8.3.1`'s 256-DAG NX-5000-D016-M Stage 600 codegen limit. All 7 models are split bit-exact (`max_diff = 0.00e+00`) at module boundaries into **15 sub-models** (2 parts for `t/s/m/c/c-seg/e`; 3 parts for 513-DAG `yolov9e-seg`) and stitched automatically via `tensor_name` routing and requantization in C++ and Python.

See the [evaluation results](./evaluator/README.md) for COCO validation metrics and sample outputs from both boards.

## NPU inference benchmark

Each package runs with random inputs and batch size 1. After one warm-up, a monotonic clock on the board measures only `bsnn_run` and `bsnn_wait`. Input copies, explicit memory synchronization and CPU pre- and post-processing are excluded. Each of three rounds averages N calls. The reported latency is the median of the three round means. Equivalent FPS is 1000 divided by latency in milliseconds. For split models, each package contributes its independently measured latency once. This sum excludes inter-stage processing and repeated calls. It does not measure full task throughput.

| Model | Packages | NX-3000-D008-M (ms / FPS) | NX-5000-D016-M (ms / FPS) |
|---|---:|---:|---:|
| `yolov9c-seg` | 2 | 61.456 / 16.27 ([1](benchmarks/a1000/yolov9c-seg_part1-a1000/performance.md) [2](benchmarks/a1000/yolov9c-seg_part2-a1000/performance.md)) | 32.307 / 30.95 ([1](benchmarks/c1200/yolov9c-seg_part1-c1200/performance.md) [2](benchmarks/c1200/yolov9c-seg_part2-c1200/performance.md)) |
| `yolov9c` | 2 | 53.454 / 18.71 ([1](benchmarks/a1000/yolov9c_part1-a1000/performance.md) [2](benchmarks/a1000/yolov9c_part2-a1000/performance.md)) | 28.486 / 35.10 ([1](benchmarks/c1200/yolov9c_part1-c1200/performance.md) [2](benchmarks/c1200/yolov9c_part2-c1200/performance.md)) |
| `yolov9e-seg` | 3 | 137.524 / 7.27 ([1](benchmarks/a1000/yolov9e-seg_part1-a1000/performance.md) [2](benchmarks/a1000/yolov9e-seg_part2-a1000/performance.md) [3](benchmarks/a1000/yolov9e-seg_part3-a1000/performance.md)) | 68.392 / 14.62 ([1](benchmarks/c1200/yolov9e-seg_part1-c1200/performance.md) [2](benchmarks/c1200/yolov9e-seg_part2-c1200/performance.md) [3](benchmarks/c1200/yolov9e-seg_part3-c1200/performance.md)) |
| `yolov9e` | 2 | 129.197 / 7.74 ([1](benchmarks/a1000/yolov9e_part1-a1000/performance.md) [2](benchmarks/a1000/yolov9e_part2-a1000/performance.md)) | 64.328 / 15.55 ([1](benchmarks/c1200/yolov9e_part1-c1200/performance.md) [2](benchmarks/c1200/yolov9e_part2-c1200/performance.md)) |
| `yolov9m` | 2 | 51.286 / 19.50 ([1](benchmarks/a1000/yolov9m_part1-a1000/performance.md) [2](benchmarks/a1000/yolov9m_part2-a1000/performance.md)) | 27.232 / 36.72 ([1](benchmarks/c1200/yolov9m_part1-c1200/performance.md) [2](benchmarks/c1200/yolov9m_part2-c1200/performance.md)) |
| `yolov9s` | 2 | 39.061 / 25.60 ([1](benchmarks/a1000/yolov9s_part1-a1000/performance.md) [2](benchmarks/a1000/yolov9s_part2-a1000/performance.md)) | 18.479 / 54.12 ([1](benchmarks/c1200/yolov9s_part1-c1200/performance.md) [2](benchmarks/c1200/yolov9s_part2-c1200/performance.md)) |
| `yolov9t` | 2 | 35.411 / 28.24 ([1](benchmarks/a1000/yolov9t_part1-a1000/performance.md) [2](benchmarks/a1000/yolov9t_part2-a1000/performance.md)) | 15.341 / 65.18 ([1](benchmarks/c1200/yolov9t_part1-c1200/performance.md) [2](benchmarks/c1200/yolov9t_part2-c1200/performance.md)) |

Numbered links lead to individual reports. See [test conditions and reproduction commands](./evaluator/README.md).

The following demo measurements are separate references. Accuracy results are from earlier evaluations. This benchmark measured performance only. The original C++ demo includes input and output memory synchronization.

## Performance by Variant (Aura C1200, `640×640`)

| Model | Task | Parts | Sum of compiled part DAG counts | CPU Stitch | C++ E2E FPS | Objects in `bus.jpg` |
| --- | --- | :---: | :---: | ---: | ---: | :---: |
| `yolov9t` | Detection | 2 | 361 | 0.43 ms | 51.17 | 5 |
| `yolov9s` | Detection | 2 | 361 | 0.84 ms | 43.07 | 5 |
| `yolov9m` | Detection | 2 | 269 | 1.60 ms | 30.13 | 5 |
| `yolov9c` | Detection | 2 | 274 | 2.74 ms | 28.12 | 5 |
| `yolov9c-seg` | Segmentation | 2 | 291 | 2.32 ms | 25.66 | 5 |
| `yolov9e` | Detection | 2 | 495 | 9.86 ms | 12.72 | 0 |
| `yolov9e-seg` | Segmentation | 3 | 513 | 10.41 ms | 11.97 | 1 |

The first stage of `yolov9e` and `yolov9e-seg` uses `0.31 GB` of intermediate memory per model (240–241 DAGs). The object counts refer to one sample image. See the [evaluation guide](./evaluator/README.md) for dataset metrics.

## Performance by Variant (Kalos A1000, `640×640`)

| Model | Task | Parts | Sum of compiled part DAG counts | CPU Stitch | C++ E2E FPS | Objects in `bus.jpg` |
| --- | --- | :---: | :---: | ---: | ---: | :---: |
| `yolov9t` | Detection | 2 | 361 | 2.08 ms | 17.73 | 5 |
| `yolov9s` | Detection | 2 | 361 | 4.03 ms | 16.76 | 5 |
| `yolov9m` | Detection | 2 | 269 | 7.38 ms | 13.48 | 5 |
| `yolov9c` | Detection | 2 | 274 | 13.08 ms | 11.95 | 5 |
| `yolov9c-seg` | Segmentation | 2 | 291 | 10.67 ms | 11.29 | 5 |
| `yolov9e` | Detection | 2 | 495 | 52.70 ms | 4.95 | 5 |
| `yolov9e-seg` | Segmentation | 3 | 513 | 55.27 ms | 4.74 | 5 |

> [!NOTE]
> On NX-3000-D008-M, all 7 stitched models detected 5 objects on `bus.jpg`. The PyBSNN demos also detected 5 objects each (`yolov9t` in `97.28 ms` and `yolov9c-seg` in `338.65 ms`).

## Directory Structure

```text
.
├── conversion/                   # 15 NX-5000-D016-M + 15 NX-3000-D008-M sub-model YAMLs and representative ONNX assets
├── evaluator/                    # NX-5000-D016-M & NX-3000-D008-M benchmarks and 100-image COCO accuracy
├── model/                        # 15 NX-5000-D016-M (c1200/) + 15 NX-3000-D008-M (a1000/) precompiled 5-file sub-model packages
├── runtime/python/               # PyBSNN stitched pipeline (bs_pipeline.py, det, seg; auto-detects NX-5000-D016-M/NX-3000-D008-M)
├── runtime/cpp/                  # C++ stitched runtime source, build.sh [c1200|a1000], run_demo.sh
├── runtime/prebuild/             # Cross-compiled binaries (yolov9_official-c1200, yolov9_official-a1000)
└── test_data/                    # Sample input bus.jpg and verified board outputs
```

## Quick start

Copy the repository to the target board with its directory structure and executable permissions intact. Use `a1000` for NX-3000-D008-M and `c1200` for NX-5000-D016-M. The board needs libbsnnrt 0.13.0. The Python examples also require PyBSNN for the installed image, NumPy and OpenCV. Run each example separately from the repository root on the board.

### Python

```bash
(cd runtime/python && python3 pybsnn_demo.py)
(cd runtime/python && python3 pybsnn_seg_demo.py)
```

### C++

Skip compilation when using the supplied binaries. The launcher selects the package for the detected board.

```bash
(cd runtime/cpp && bash run_demo.sh)
```

### Optional host cross-compilation

From the repository root in the SDK container supplied for the target board, choose one command for that platform.

```bash
# NX-5000-D016-M
(cd runtime/cpp && source /opt/bstos/c1200-jammy-arm64-sdk/environment-setup-sdk && bash build.sh c1200)
# NX-3000-D008-M
(cd runtime/cpp && source /opt/bstos/a1000b-jammy-arm64-sdk/environment-setup-sdk && bash build.sh a1000)
```

Deploy the resulting binary from `runtime/prebuild/` with the repository, including `model/`, `test_data/` and runtime dependencies. Run the C++ example above on the board.

## On-Board Visual Results

| Detection (`yolov9t`, 2-part) | Segmentation (`yolov9c-seg`, 2-part) |
|---|---|
| ![det](./test_data/bus_det.jpg) | ![seg](./test_data/bus_seg.jpg) |

## Evaluation

Full per-sub-model throughput, 7-model stitched C++ latency, and Float vs Quant COCO mAP tables are in [`evaluator/README.md`](./evaluator/README.md).
