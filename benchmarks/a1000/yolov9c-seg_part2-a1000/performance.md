# yolov9 · `yolov9c-seg_part2-a1000`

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
| Latency (median) | **27.263 ms** (rounds: 27.258, 27.263, 27.272 ms, 20 inferences per round) |
| Equivalent rate | **36.68 FPS** |
| Probe latency | 27.255 ms |
| NPU memory | 98.2 MiB (weights 17.6 MiB, internal 73.5 MiB, I/O 7.1 MiB) |
| Stability | 174 inferences in 5.00 s, 0 failures |
| `yolov9c-seg` (each package once) | **61.456 ms / 16.27 FPS** |
| Model UID | `0xd6c5e487` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 512 × 40 × 40 × 1 | INT8 | DWH |
| in 1 | 512 × 80 × 80 × 1 | INT8 | DWH |
| in 2 | 512 × 20 × 20 × 1 | INT8 | DWH |
| out 0 | 144 × 80 × 80 × 1 | INT8 | DWH |
| out 1 | 144 × 40 × 40 × 1 | INT8 | DWH |
| out 2 | 144 × 20 × 20 × 1 | INT8 | DWH |
| out 3 | 32 × 80 × 80 × 1 | INT8 | DWH |
| out 4 | 32 × 40 × 40 × 1 | INT8 | DWH |
| out 5 | 32 × 20 × 20 × 1 | INT8 | DWH |
| out 6 | 32 × 160 × 160 × 1 | INT16 | DWH |

## Package

Directory `model/a1000/yolov9c-seg_part2-a1000/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `weights.bin` | 18,423,936 | `cd58e2f1a36aa3dbe218791dfb90c2780c4d75c69190fb5e0330a4561a008e7a` |
| `yolov9c-seg_part2.ModelGraph.bin` | 1,308 | `13db0f2e41f4aab506d4da79d998e070fbb95cdb136cdf2d2f952edc84ff79ca` |
| `yolov9c-seg_part2.ModelGraph.bin.txt` | 23,128 | `3501c37e9031f786b7b38433f0b5dbd2f1cbfc80e6598436d1734ca1106c7216` |
| `yolov9c-seg_part2.meta` | 12,146 | `4cf66a0ed40f3aaccaecccd2daa457e04cc8787bd9c66fd5c60a402ebb349f1a` |
| `yolov9c-seg_part2.sdag.bin` | 107,008 | `e3acfedd1ef58191ab8493dd342f9fc57a737887274cbd77b99840f0535cd16c` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/a1000/yolov9c-seg_part2-a1000
```
