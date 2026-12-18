# yolov9 · `yolov9s_part2-c1200`

NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolov9s`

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
| Latency (median) | **7.271 ms** (rounds: 7.270, 7.285, 7.271 ms, 50 inferences per round) |
| Equivalent rate | **137.53 FPS** |
| Probe latency | 7.263 ms |
| NPU memory | 35.9 MiB (weights 3.7 MiB, internal 29.5 MiB, I/O 2.7 MiB) |
| Stability | 666 inferences in 5.00 s, 0 failures |
| `yolov9s` (each package once) | **18.479 ms / 54.12 FPS** |
| Model UID | `0x12a7188d` |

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

Directory `model/c1200/yolov9s_part2-c1200/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `weights.bin` | 3,885,056 | `411962d48c6d9544cd5f06cbf0de6a1beb713f43fc0422873651deb3abe58c38` |
| `yolov9s_part2.ModelGraph.bin` | 1,316 | `1ded6b4789ff122e2818069c5706f96a653b96ea4df63abc6e390cc71b1455e2` |
| `yolov9s_part2.ModelGraph.bin.txt` | 23,549 | `90425570b98a896bd60fd5d4eca95277c29634d8caa1154ffd0c08a8098e70dd` |
| `yolov9s_part2.meta` | 9,746 | `e25160b40b4e83100c55f832ef3bbf90c33a2cf364e9e44e16951c030ec6ef81` |
| `yolov9s_part2.sdag.bin` | 110,080 | `9a358dada82585f6a5c3784dda840a3bed0fb6c48f361188a370af2f35b1c41f` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/c1200/yolov9s_part2-c1200
```
