# yolov9 · `yolov9c-seg_part2-c1200`

NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolov9c-seg`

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
| Latency (median) | **15.081 ms** (rounds: 15.081, 15.093, 15.064 ms, 20 inferences per round) |
| Equivalent rate | **66.31 FPS** |
| Probe latency | 15.094 ms |
| NPU memory | 98.0 MiB (weights 17.6 MiB, internal 73.0 MiB, I/O 7.5 MiB) |
| Stability | 316 inferences in 5.01 s, 0 failures |
| `yolov9c-seg` (each package once) | **32.307 ms / 30.95 FPS** |
| Model UID | `0x4f39b2cd` |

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

Directory `model/c1200/yolov9c-seg_part2-c1200/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `weights.bin` | 18,423,936 | `12c614f176c6c20cffc8293c1b0af143446ce08014ddf79dc040ff8c5fbe8366` |
| `yolov9c-seg_part2.ModelGraph.bin` | 1,308 | `13db0f2e41f4aab506d4da79d998e070fbb95cdb136cdf2d2f952edc84ff79ca` |
| `yolov9c-seg_part2.ModelGraph.bin.txt` | 23,128 | `3501c37e9031f786b7b38433f0b5dbd2f1cbfc80e6598436d1734ca1106c7216` |
| `yolov9c-seg_part2.meta` | 12,144 | `a7eb88dd86a97efa6e536f6c39d28200c903cd5df51db9668cf35c950657bb3c` |
| `yolov9c-seg_part2.sdag.bin` | 107,008 | `9935becaea52375c2998a70cbfbd99d2c70b3f2bbe685f71e45a1762dea4007a` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/c1200/yolov9c-seg_part2-c1200
```
