# yolov9 · `yolov9m_part1-a1000`

NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `yolov9m`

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
| Latency (median) | **32.819 ms** (rounds: 32.819, 32.810, 33.014 ms, 20 inferences per round) |
| Equivalent rate | **30.47 FPS** |
| Probe latency | 32.855 ms |
| NPU memory | 98.9 MiB (weights 8.1 MiB, internal 86.8 MiB, I/O 3.9 MiB) |
| Stability | 151 inferences in 5.02 s, 0 failures |
| `yolov9m` (each package once) | **51.286 ms / 19.50 FPS** |
| Model UID | `0x0d8842cc` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 640 × 640 × 3 × 1 | UINT8 | WHD |
| out 0 | 360 × 40 × 40 × 1 | INT16 | DWH |
| out 1 | 240 × 80 × 80 × 1 | INT8 | DWH |
| out 2 | 480 × 20 × 20 × 1 | INT8 | DWH |

## Package

Directory `model/a1000/yolov9m_part1-a1000/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `weights.bin` | 8,492,928 | `aa7f980fb98d42d1076a533412f26930efdc156636caccf346a8e19ce1bfa0b5` |
| `yolov9m_part1.ModelGraph.bin` | 1,080 | `0b8185548b578868dcb25f374d3647a9ec5bfe72bdd0c201bd8fec9c8055ec52` |
| `yolov9m_part1.ModelGraph.bin.txt` | 19,252 | `d87118fdcbca3f2589be8f8634b385d53353facc5307cfc9d9b0ceb0c1adbd17` |
| `yolov9m_part1.meta` | 2,674 | `35a86e5d20c4b390e4945a6ef98c71c2570aebf4f84e533a45142e0f7f4cd546` |
| `yolov9m_part1.sdag.bin` | 89,600 | `03b554d6ce57763475482ccabaad3ff19e78e8f4b33eaef40fb38a2160d0d52e` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/a1000/yolov9m_part1-a1000
```
