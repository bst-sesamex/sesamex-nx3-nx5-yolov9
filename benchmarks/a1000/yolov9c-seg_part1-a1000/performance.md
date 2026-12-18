# yolov9 · `yolov9c-seg_part1-a1000`

NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `yolov9c-seg`

## Test environment

| Item | Value |
|---|---|
| Board | Kalos · NX-3 (A1000) |
| System | BST OS `2.1.0_20261117-001338_371859`, kernel `5.10.59+2.0.0-rt52` |
| Runtime | libbsnnrt `0.13.0`, bstnpu `0.1.5`, firmware `master-v8.0.0`, auto engine |
| Tool | `tools/bench/bsnn_bench` (native C++17 build) |
| Method | Random input, batch 1. One untimed warm-up. Each of three rounds averages N synchronous `bsnn_run` + `bsnn_wait` calls. Report the median of the round means. Exclude input copies, explicit memory synchronization, CPU preprocessing and postprocessing. |
| Round length | A separate probe selects 50, 20, 8 or 3 calls per round at thresholds of 15, 80 and 300 ms. |
| Stability | Separate back-to-back run for at least 5 seconds after timing. |
| Date | 2026-12-18 |

## Results

| Item | Value |
|---|---|
| Timing status | Completed |
| Latency (median) | **34.193 ms** (rounds: 34.220, 34.193, 34.189 ms, 20 inferences per round) |
| Equivalent rate | **29.25 FPS** |
| Probe latency | 34.549 ms |
| NPU memory | 119.1 MiB (weights 9.1 MiB, internal 103.9 MiB, I/O 6.1 MiB) |
| Stability | 145 inferences in 5.03 s, 0 failures |
| `yolov9c-seg` (each package once) | **61.456 ms / 16.27 FPS** |
| Model UID | `0x92444fdf` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 640 × 640 × 3 × 1 | UINT8 | WHD |
| out 0 | 512 × 40 × 40 × 1 | INT16 | DWH |
| out 1 | 512 × 80 × 80 × 1 | INT8 | DWH |
| out 2 | 512 × 20 × 20 × 1 | INT8 | DWH |

## Package

Directory `model/a1000/yolov9c-seg_part1-a1000/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `weights.bin` | 9,561,984 | `4136d6080d5afd4962e7098aa4587ff0256bbc449f403684b22163f07161aed9` |
| `yolov9c-seg_part1.ModelGraph.bin` | 1,104 | `15592ebe862f0ccbaf271945af082edb881a9d227db9a7fd8e7866820d0d3d6a` |
| `yolov9c-seg_part1.ModelGraph.bin.txt` | 19,712 | `92160d567a5e7a3a534d016434e791d5032711f1210253c93f6db0329c98f4e9` |
| `yolov9c-seg_part1.meta` | 2,682 | `e53d11a8c17ee7032b876b1ee35d739f6d1dd68d42c486c799542735ed41708e` |
| `yolov9c-seg_part1.sdag.bin` | 91,904 | `a542c08be6cd6bc70a09f216ef97845949478d6cbde5599691846bc0ca1005c8` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/a1000/yolov9c-seg_part1-a1000
```
