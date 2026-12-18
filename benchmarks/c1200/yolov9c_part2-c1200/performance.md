# yolov9 · `yolov9c_part2-c1200`

NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolov9c`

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
| Latency (median) | **11.237 ms** (rounds: 11.241, 11.237, 11.224 ms, 50 inferences per round) |
| Equivalent rate | **88.99 FPS** |
| Probe latency | 11.195 ms |
| NPU memory | 77.3 MiB (weights 15.4 MiB, internal 56.3 MiB, I/O 5.6 MiB) |
| Stability | 418 inferences in 5.00 s, 0 failures |
| `yolov9c` (each package once) | **28.486 ms / 35.10 FPS** |
| Model UID | `0x0b0f0082` |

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

Directory `model/c1200/yolov9c_part2-c1200/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `weights.bin` | 16,109,696 | `c38a84a7de865e2e8f7084f9bf14886d03e7d63b4442d64eea800f50494b12fe` |
| `yolov9c_part2.ModelGraph.bin` | 1,168 | `1911259ec14f645e8895b1ffa1a4c624bb5cff5cba65ee0dd55a89a61c0c0e0e` |
| `yolov9c_part2.ModelGraph.bin.txt` | 20,617 | `25dceb9ea22f57db0cbb1f62492592ab642108bb44168f367b79d8cd6c5ca9b9` |
| `yolov9c_part2.meta` | 9,742 | `6209270a64edd227e2f9cc2eb7ea4f09a2cf68332cd2a538388de53eaaa17491` |
| `yolov9c_part2.sdag.bin` | 95,744 | `a709a00f5cb6934327e9166700a43bb9dddbc5d775e7b1c6e9e1102041a0dfe9` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/c1200/yolov9c_part2-c1200
```
