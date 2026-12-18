# yolov9 · `yolov9t_part2-a1000`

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
| Latency (median) | **13.018 ms** (rounds: 13.018, 13.059, 13.017 ms, 50 inferences per round) |
| Equivalent rate | **76.81 FPS** |
| Probe latency | 13.011 ms |
| NPU memory | 18.8 MiB (weights 1.2 MiB, internal 15.8 MiB, I/O 1.7 MiB) |
| Stability | 379 inferences in 5.01 s, 0 failures |
| `yolov9t` (each package once) | **35.411 ms / 28.24 FPS** |
| Model UID | `0xc9aa7c99` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 96 × 40 × 40 × 1 | INT8 | DWH |
| in 1 | 64 × 80 × 80 × 1 | INT8 | DWH |
| in 2 | 128 × 20 × 20 × 1 | INT8 | DWH |
| out 0 | 144 × 80 × 80 × 1 | INT8 | DWH |
| out 1 | 144 × 40 × 40 × 1 | INT8 | DWH |
| out 2 | 144 × 20 × 20 × 1 | INT8 | DWH |

## Package

Directory `model/a1000/yolov9t_part2-a1000/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `weights.bin` | 1,307,136 | `6de7cd02fe0338e0009c9e36eac07da22f1a83e4aeb7492b69b49173d7434f30` |
| `yolov9t_part2.ModelGraph.bin` | 1,316 | `1ded6b4789ff122e2818069c5706f96a653b96ea4df63abc6e390cc71b1455e2` |
| `yolov9t_part2.ModelGraph.bin.txt` | 23,549 | `90425570b98a896bd60fd5d4eca95277c29634d8caa1154ffd0c08a8098e70dd` |
| `yolov9t_part2.meta` | 9,603 | `018ca6a61373b0533449cf48111089076f4c789361debf080ffc28b2ce22b992` |
| `yolov9t_part2.sdag.bin` | 110,080 | `e5499be61e093dbaf0f55cb55eaf10c78db3c91cbb017fe1cd63152f961e4f15` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/a1000/yolov9t_part2-a1000
```
