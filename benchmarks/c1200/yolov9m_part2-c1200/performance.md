# yolov9 · `yolov9m_part2-c1200`

NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolov9m`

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
| Latency (median) | **10.863 ms** (rounds: 10.863, 10.871, 10.856 ms, 50 inferences per round) |
| Equivalent rate | **92.06 FPS** |
| Probe latency | 10.839 ms |
| NPU memory | 69.5 MiB (weights 11.8 MiB, internal 54.0 MiB, I/O 3.7 MiB) |
| Stability | 443 inferences in 5.00 s, 0 failures |
| `yolov9m` (each package once) | **27.232 ms / 36.72 FPS** |
| Model UID | `0x22744496` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 360 × 40 × 40 × 1 | INT8 | DWH |
| in 1 | 240 × 80 × 80 × 1 | INT8 | DWH |
| in 2 | 480 × 20 × 20 × 1 | INT8 | DWH |
| out 0 | 144 × 80 × 80 × 1 | INT8 | DWH |
| out 1 | 144 × 40 × 40 × 1 | INT8 | DWH |
| out 2 | 144 × 20 × 20 × 1 | INT8 | DWH |

## Package

Directory `model/c1200/yolov9m_part2-c1200/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `weights.bin` | 12,338,432 | `a1bce1f16f430860a6d598a735b53befa7b100fd342388d03f262df28efafc01` |
| `yolov9m_part2.ModelGraph.bin` | 1,144 | `89d8565a286303ba58d879c22bb24f16a0818f42c1d10bfc1a097bc5831a1ed5` |
| `yolov9m_part2.ModelGraph.bin.txt` | 20,309 | `7ca42ed6a09da03b45974fe5c7abaf0fbcd630d08f18238b57680fd52cf4bc83` |
| `yolov9m_part2.meta` | 9,741 | `b956083a3e9bcc101e237c493c3b6523fe329b42fc7e2ac0b5d0eee395540a85` |
| `yolov9m_part2.sdag.bin` | 94,464 | `49aeace0248eddaa531dd2d1e05a35dc27085d5a878612aad8dc8961f5b6ebbc` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/c1200/yolov9m_part2-c1200
```
