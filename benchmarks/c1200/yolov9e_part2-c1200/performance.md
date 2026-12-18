# yolov9 · `yolov9e_part2-c1200`

NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolov9e`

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
| Latency (median) | **20.353 ms** (rounds: 20.351, 20.355, 20.353 ms, 20 inferences per round) |
| Equivalent rate | **49.13 FPS** |
| Probe latency | 20.407 ms |
| NPU memory | 132.9 MiB (weights 37.4 MiB, internal 89.7 MiB, I/O 5.8 MiB) |
| Stability | 237 inferences in 5.00 s, 0 failures |
| `yolov9e` (each package once) | **64.328 ms / 15.55 FPS** |
| Model UID | `0x2c2f2df7` |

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

Directory `model/c1200/yolov9e_part2-c1200/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `weights.bin` | 39,215,872 | `2cd19da5eb7e033d310a01ae969e607c086b765fe810e0b4985856166e8f1794` |
| `yolov9e_part2.ModelGraph.bin` | 2,080 | `a9738acaf778402d5be81f317731a40f9252df5665ae3873b4349fb3d5b11cb8` |
| `yolov9e_part2.ModelGraph.bin.txt` | 37,422 | `31fda17ac51fb6f1c541286a211a45c73b5c5f940ccc791672ed249ade55e6e7` |
| `yolov9e_part2.meta` | 9,751 | `5df73e37e89b033d599b2f52bc22fbb96751c4e9851018c2c1bd5531ef68c8f6` |
| `yolov9e_part2.sdag.bin` | 175,360 | `9be689f116b614878794104a878335ebb3a4b2cb9c7a1e0342bc3a7e447d0de2` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/c1200/yolov9e_part2-c1200
```
