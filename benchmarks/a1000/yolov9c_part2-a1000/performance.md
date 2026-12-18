# yolov9 · `yolov9c_part2-a1000`

NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `yolov9c`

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
| Latency (median) | **19.258 ms** (rounds: 19.245, 19.269, 19.258 ms, 20 inferences per round) |
| Equivalent rate | **51.93 FPS** |
| Probe latency | 19.258 ms |
| NPU memory | 77.4 MiB (weights 15.4 MiB, internal 56.8 MiB, I/O 5.3 MiB) |
| Stability | 243 inferences in 5.02 s, 0 failures |
| `yolov9c` (each package once) | **53.454 ms / 18.71 FPS** |
| Model UID | `0xa2df47cd` |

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

## Package

Directory `model/a1000/yolov9c_part2-a1000/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `weights.bin` | 16,109,696 | `89823001d615d18793a2feb6640641d1a27d772c9676a1f763acb0add5d3fc2a` |
| `yolov9c_part2.ModelGraph.bin` | 1,168 | `1911259ec14f645e8895b1ffa1a4c624bb5cff5cba65ee0dd55a89a61c0c0e0e` |
| `yolov9c_part2.ModelGraph.bin.txt` | 20,617 | `25dceb9ea22f57db0cbb1f62492592ab642108bb44168f367b79d8cd6c5ca9b9` |
| `yolov9c_part2.meta` | 9,745 | `516792ce6316d74562730a8816a05dea28803657f101cc69791719a24e52bc58` |
| `yolov9c_part2.sdag.bin` | 95,744 | `f43bd5d5253ffa7743c89d344de4c164af23e8ef7733de04a0c16d601d8a2032` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/a1000/yolov9c_part2-a1000
```
