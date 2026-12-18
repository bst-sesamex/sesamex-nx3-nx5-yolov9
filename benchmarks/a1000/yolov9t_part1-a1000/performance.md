# yolov9 · `yolov9t_part1-a1000`

NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `yolov9t`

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
| Latency (median) | **22.393 ms** (rounds: 22.399, 22.393, 22.388 ms, 20 inferences per round) |
| Equivalent rate | **44.66 FPS** |
| Probe latency | 22.457 ms |
| NPU memory | 28.0 MiB (weights 0.9 MiB, internal 25.2 MiB, I/O 1.9 MiB) |
| Stability | 221 inferences in 5.02 s, 0 failures |
| `yolov9t` (each package once) | **35.411 ms / 28.24 FPS** |
| Model UID | `0x39bdc51e` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 640 × 640 × 3 × 1 | UINT8 | WHD |
| out 0 | 96 × 40 × 40 × 1 | INT16 | DWH |
| out 1 | 64 × 80 × 80 × 1 | INT8 | DWH |
| out 2 | 128 × 20 × 20 × 1 | INT8 | DWH |

## Package

Directory `model/a1000/yolov9t_part1-a1000/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `weights.bin` | 935,808 | `c4068179a27fe0398d0d29331301c1851e70cc150a27b1bdcd35f9eeb0a465b3` |
| `yolov9t_part1.ModelGraph.bin` | 1,640 | `837484bfc12643bf202afc847e3925adb2566ca7a44864fc7ba40ac65d8fc233` |
| `yolov9t_part1.ModelGraph.bin.txt` | 29,574 | `9a228e6471d68dd7f2d009d75fb4108c6d94e84d7a82f5fbb437f2c48f2f4665` |
| `yolov9t_part1.meta` | 2,673 | `feff3343cf6fe4e93dff630522e025f430f847575b814340b31877bbb319a88f` |
| `yolov9t_part1.sdag.bin` | 137,984 | `2f9546688d960755d83a82ff5f880d8314ea4359e09f44088b544a8938d701b2` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/a1000/yolov9t_part1-a1000
```
