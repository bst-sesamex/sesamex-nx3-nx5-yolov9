# yolov9 · `yolov9s_part2-a1000`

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
| Latency (median) | **14.508 ms** (rounds: 14.638, 14.508, 14.501 ms, 50 inferences per round) |
| Equivalent rate | **68.93 FPS** |
| Probe latency | 14.642 ms |
| NPU memory | 34.6 MiB (weights 3.7 MiB, internal 28.6 MiB, I/O 2.3 MiB) |
| Stability | 337 inferences in 5.00 s, 0 failures |
| `yolov9s` (each package once) | **39.061 ms / 25.60 FPS** |
| Model UID | `0x039999c0` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 192 × 40 × 40 × 1 | INT8 | DWH |
| in 1 | 128 × 80 × 80 × 1 | INT8 | DWH |
| in 2 | 256 × 20 × 20 × 1 | INT8 | DWH |
| out 0 | 144 × 80 × 80 × 1 | INT8 | DWH |
| out 1 | 144 × 40 × 40 × 1 | INT8 | DWH |
| out 2 | 144 × 20 × 20 × 1 | INT8 | DWH |

## Package

Directory `model/a1000/yolov9s_part2-a1000/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `weights.bin` | 3,885,056 | `1d974e379b0c555dd179ffcc40bd90061f14e0def26ebbd584150f4e121dbd9e` |
| `yolov9s_part2.ModelGraph.bin` | 1,316 | `1ded6b4789ff122e2818069c5706f96a653b96ea4df63abc6e390cc71b1455e2` |
| `yolov9s_part2.ModelGraph.bin.txt` | 23,549 | `90425570b98a896bd60fd5d4eca95277c29634d8caa1154ffd0c08a8098e70dd` |
| `yolov9s_part2.meta` | 9,747 | `274d23eb790333e46a251699de667f1741de62a6961ffadee7c2bd80b06135a5` |
| `yolov9s_part2.sdag.bin` | 110,080 | `b48014a2d85bb7b6ba723f992458061a70657cb2e283a42f1563051b80d6de13` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/a1000/yolov9s_part2-a1000
```
