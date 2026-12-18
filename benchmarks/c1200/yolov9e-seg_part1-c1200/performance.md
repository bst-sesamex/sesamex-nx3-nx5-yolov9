# yolov9 · `yolov9e-seg_part1-c1200`

NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolov9e-seg`

## Test environment

| Item | Value |
|---|---|
| Board | Aura · NX-5 (C1200) |
| System | BST OS `V2.1.1_20261210-224245_391612`, kernel `6.1.64-rt17` |
| Runtime | libbsnnrt `0.13.0`, bstnpu `0.2.3`, firmware `master-v8.0.0`, auto engine |
| Tool | `tools/bench/bsnn_bench` (native C++17 build) |
| Method | Random input, batch 1. One untimed warm-up. Each of three rounds averages N synchronous `bsnn_run` + `bsnn_wait` calls. Report the median of the round means. Exclude input copies, explicit memory synchronization, CPU preprocessing and postprocessing. |
| Round length | A separate probe selects 50, 20, 8 or 3 calls per round at thresholds of 15, 80 and 300 ms. |
| Stability | Separate back-to-back run for at least 5 seconds after timing. |
| Date | 2026-12-18 |

## Results

| Item | Value |
|---|---|
| Timing status | Completed |
| Latency (median) | **43.852 ms** (rounds: 43.845, 43.852, 43.864 ms, 20 inferences per round) |
| Equivalent rate | **22.80 FPS** |
| Probe latency | 43.999 ms |
| NPU memory | 338.0 MiB (weights 17.7 MiB, internal 314.4 MiB, I/O 5.9 MiB) |
| Stability | 114 inferences in 5.04 s, 0 failures |
| Task accuracy | [Floating-point and quantized ONNX results](../../../evaluator/README.md) |
| `yolov9e-seg` (each package once) | **68.392 ms / 14.62 FPS** |
| Model UID | `0xa7214fb7` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 640 × 640 × 3 × 1 | UINT8 | WHD |
| out 0 | 1024 × 20 × 20 × 1 | INT8 | DWH |
| out 1 | 512 × 80 × 80 × 1 | INT8 | DWH |
| out 2 | 512 × 40 × 40 × 1 | INT8 | DWH |

## Package

Directory `model/c1200/yolov9e-seg_part1-c1200/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `weights.bin` | 18,608,000 | `48fa12a3925e520c988244e0223c1dc80fed7f87f4fca32ac3f070887ccc1604` |
| `yolov9e-seg_part1.ModelGraph.bin` | 1,956 | `c278c92c62159b6c7b6a1ffaab33779a23d709c984ff8f1d5d1309263f372ffd` |
| `yolov9e-seg_part1.ModelGraph.bin.txt` | 35,399 | `4eda458a1d7aeee4a3610e927c961695afd57bc6e404ae7a84216798c5628274` |
| `yolov9e-seg_part1.meta` | 2,673 | `7fc395406e39a092986c4fd4f1365ebec60cccf17e8c48dae464d3bce4faaa58` |
| `yolov9e-seg_part1.sdag.bin` | 171,264 | `bf29043537e4de5364910d7eeb3e03b36ea5745a041cc33ee48884b1df95d73d` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/c1200/yolov9e-seg_part1-c1200
```
