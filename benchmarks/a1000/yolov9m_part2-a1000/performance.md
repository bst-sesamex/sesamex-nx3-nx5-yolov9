# yolov9 · `yolov9m_part2-a1000`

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
| Latency (median) | **18.467 ms** (rounds: 18.457, 18.467, 18.469 ms, 20 inferences per round) |
| Equivalent rate | **54.15 FPS** |
| Probe latency | 18.491 ms |
| NPU memory | 66.7 MiB (weights 11.8 MiB, internal 51.6 MiB, I/O 3.4 MiB) |
| Stability | 261 inferences in 5.01 s, 0 failures |
| `yolov9m` (each package once) | **51.286 ms / 19.50 FPS** |
| Model UID | `0x615199b3` |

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

Directory `model/a1000/yolov9m_part2-a1000/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `weights.bin` | 12,338,432 | `11a5f521843f534ff85125b867165fbd25bfdce5605aa5119ee7b06220678da9` |
| `yolov9m_part2.ModelGraph.bin` | 1,144 | `89d8565a286303ba58d879c22bb24f16a0818f42c1d10bfc1a097bc5831a1ed5` |
| `yolov9m_part2.ModelGraph.bin.txt` | 20,309 | `7ca42ed6a09da03b45974fe5c7abaf0fbcd630d08f18238b57680fd52cf4bc83` |
| `yolov9m_part2.meta` | 9,744 | `4f7c70729d4e37588273b9e6709725f78cf1ae1ddb13a3ec7ba08d8a153a0331` |
| `yolov9m_part2.sdag.bin` | 94,464 | `516e4be2d74b21a2303b6d29724051e7b27e114e14b24571d29b203bab6a53bc` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/a1000/yolov9m_part2-a1000
```
