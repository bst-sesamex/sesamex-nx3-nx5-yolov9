# yolov9 · `yolov9e_part2-a1000`

NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `yolov9e`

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
| Latency (median) | **33.456 ms** (rounds: 33.472, 33.449, 33.456 ms, 20 inferences per round) |
| Equivalent rate | **29.89 FPS** |
| Probe latency | 33.435 ms |
| NPU memory | 132.9 MiB (weights 37.4 MiB, internal 90.1 MiB, I/O 5.5 MiB) |
| Stability | 144 inferences in 5.03 s, 0 failures |
| `yolov9e` (each package once) | **129.197 ms / 7.74 FPS** |
| Model UID | `0xc13a9a7c` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 1024 × 20 × 20 × 1 | INT8 | DWH |
| in 1 | 512 × 80 × 80 × 1 | INT8 | DWH |
| in 2 | 512 × 40 × 40 × 1 | INT8 | DWH |
| out 0 | 144 × 80 × 80 × 1 | INT8 | DWH |
| out 1 | 144 × 40 × 40 × 1 | INT8 | DWH |
| out 2 | 144 × 20 × 20 × 1 | INT8 | DWH |

## Package

Directory `model/a1000/yolov9e_part2-a1000/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `weights.bin` | 39,215,872 | `d04c101fff5e352fe94160628cbc66272177fa1574882197f1cd7601f22fc60e` |
| `yolov9e_part2.ModelGraph.bin` | 2,080 | `a9738acaf778402d5be81f317731a40f9252df5665ae3873b4349fb3d5b11cb8` |
| `yolov9e_part2.ModelGraph.bin.txt` | 37,422 | `31fda17ac51fb6f1c541286a211a45c73b5c5f940ccc791672ed249ade55e6e7` |
| `yolov9e_part2.meta` | 9,754 | `b58ba89c1741819fbd555af38890e2fc1319f875eee96f8f5f4504590ac6d441` |
| `yolov9e_part2.sdag.bin` | 175,360 | `559b72b823be7cb3ebc4569bd7fa421084c9b1f7ce985055bef7d725473bf1d6` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/a1000/yolov9e_part2-a1000
```
