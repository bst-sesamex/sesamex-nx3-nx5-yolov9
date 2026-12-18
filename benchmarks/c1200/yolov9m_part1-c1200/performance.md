# yolov9 · `yolov9m_part1-c1200`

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
| Latency (median) | **16.369 ms** (rounds: 16.403, 16.317, 16.369 ms, 20 inferences per round) |
| Equivalent rate | **61.09 FPS** |
| Probe latency | 16.409 ms |
| NPU memory | 100.6 MiB (weights 8.1 MiB, internal 88.5 MiB, I/O 3.9 MiB) |
| Stability | 301 inferences in 5.00 s, 0 failures |
| `yolov9m` (each package once) | **27.232 ms / 36.72 FPS** |
| Model UID | `0x9137527f` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 640 × 640 × 3 × 1 | UINT8 | WHD |
| out 0 | 360 × 40 × 40 × 1 | INT16 | DWH |
| out 1 | 240 × 80 × 80 × 1 | INT8 | DWH |
| out 2 | 480 × 20 × 20 × 1 | INT8 | DWH |

## Package

Directory `model/c1200/yolov9m_part1-c1200/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `weights.bin` | 8,492,928 | `5f18bdc18b0187668b0e61b00b4c9f36e9c9ff48a0a96ce4bbb30c6d1f4563a6` |
| `yolov9m_part1.ModelGraph.bin` | 1,080 | `0b8185548b578868dcb25f374d3647a9ec5bfe72bdd0c201bd8fec9c8055ec52` |
| `yolov9m_part1.ModelGraph.bin.txt` | 19,252 | `d87118fdcbca3f2589be8f8634b385d53353facc5307cfc9d9b0ceb0c1adbd17` |
| `yolov9m_part1.meta` | 2,673 | `0f3f07cdbd805f88869fcfd63b18af53f245042902ea3f9c18ad3c49c92041e2` |
| `yolov9m_part1.sdag.bin` | 89,600 | `72d7dd01716bc6bc549c86c50f103b3561720b06bddf795d838c077355fb10a8` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/c1200/yolov9m_part1-c1200
```
