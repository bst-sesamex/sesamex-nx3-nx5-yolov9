# yolov9 · `yolov9t_part1-c1200`

NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolov9t`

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
| Latency (median) | **9.322 ms** (rounds: 9.333, 9.322, 9.315 ms, 50 inferences per round) |
| Equivalent rate | **107.27 FPS** |
| Probe latency | 9.398 ms |
| NPU memory | 38.1 MiB (weights 0.9 MiB, internal 35.3 MiB, I/O 1.9 MiB) |
| Stability | 526 inferences in 5.00 s, 0 failures |
| `yolov9t` (each package once) | **15.341 ms / 65.18 FPS** |
| Model UID | `0xa06880dc` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 640 × 640 × 3 × 1 | UINT8 | WHD |
| out 0 | 96 × 40 × 40 × 1 | INT16 | DWH |
| out 1 | 64 × 80 × 80 × 1 | INT8 | DWH |
| out 2 | 128 × 20 × 20 × 1 | INT8 | DWH |

## Package

Directory `model/c1200/yolov9t_part1-c1200/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `weights.bin` | 935,808 | `af39dceb12ebb83da9ccbc6e0ee89ff2f4beb7f5b498eac5a4c5e8945ff0fdc3` |
| `yolov9t_part1.ModelGraph.bin` | 1,640 | `837484bfc12643bf202afc847e3925adb2566ca7a44864fc7ba40ac65d8fc233` |
| `yolov9t_part1.ModelGraph.bin.txt` | 29,574 | `9a228e6471d68dd7f2d009d75fb4108c6d94e84d7a82f5fbb437f2c48f2f4665` |
| `yolov9t_part1.meta` | 2,672 | `344b91b1baa0ff68d901ba06e6bea9bac65ae58dbfa01680d8f907e22f099cbc` |
| `yolov9t_part1.sdag.bin` | 137,984 | `cdb4ffd854d8cb0a9edcd3ddb221e7de4bdb5b18df8963e749f1becaa9483a57` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/c1200/yolov9t_part1-c1200
```
