# yolov9 · `yolov9s_part1-a1000`

NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `yolov9s`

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
| Latency (median) | **24.553 ms** (rounds: 24.553, 24.550, 24.553 ms, 20 inferences per round) |
| Equivalent rate | **40.73 FPS** |
| Probe latency | 24.569 ms |
| NPU memory | 54.1 MiB (weights 3.3 MiB, internal 48.2 MiB, I/O 2.6 MiB) |
| Stability | 201 inferences in 5.00 s, 0 failures |
| `yolov9s` (each package once) | **39.061 ms / 25.60 FPS** |
| Model UID | `0x0e4e8e1e` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 640 × 640 × 3 × 1 | UINT8 | WHD |
| out 0 | 192 × 40 × 40 × 1 | INT16 | DWH |
| out 1 | 128 × 80 × 80 × 1 | INT8 | DWH |
| out 2 | 256 × 20 × 20 × 1 | INT8 | DWH |

## Package

Directory `model/a1000/yolov9s_part1-a1000/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `weights.bin` | 3,466,880 | `78ed8ada065d5bc898c4c023abe6377bcd09926635f7cf8ca304558c29a65851` |
| `yolov9s_part1.ModelGraph.bin` | 1,640 | `837484bfc12643bf202afc847e3925adb2566ca7a44864fc7ba40ac65d8fc233` |
| `yolov9s_part1.ModelGraph.bin.txt` | 29,574 | `9a228e6471d68dd7f2d009d75fb4108c6d94e84d7a82f5fbb437f2c48f2f4665` |
| `yolov9s_part1.meta` | 2,677 | `c3c4794eade53d9af3d40eeb4e40cf3cecfa3a6fe96bc0bff6fc31c769f84f6d` |
| `yolov9s_part1.sdag.bin` | 137,984 | `f8ceb36b6a42c0be0e648f77e633c7e16898cc34d6c08500c16b109fa0670cb8` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/a1000/yolov9s_part1-a1000
```
