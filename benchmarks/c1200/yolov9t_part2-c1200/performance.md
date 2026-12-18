# yolov9 · `yolov9t_part2-c1200`

NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolov9t`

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
| Latency (median) | **6.019 ms** (rounds: 6.107, 6.002, 6.019 ms, 50 inferences per round) |
| Equivalent rate | **166.14 FPS** |
| Probe latency | 6.054 ms |
| NPU memory | 24.7 MiB (weights 1.2 MiB, internal 21.3 MiB, I/O 2.1 MiB) |
| Stability | 813 inferences in 5.00 s, 0 failures |
| `yolov9t` (each package once) | **15.341 ms / 65.18 FPS** |
| Model UID | `0x0f442b5a` |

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

Directory `model/c1200/yolov9t_part2-c1200/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `weights.bin` | 1,307,136 | `9b72c5b10899842a7873823e1912c8cef9e53fc21c2e102232ded9ff4c689e02` |
| `yolov9t_part2.ModelGraph.bin` | 1,316 | `1ded6b4789ff122e2818069c5706f96a653b96ea4df63abc6e390cc71b1455e2` |
| `yolov9t_part2.ModelGraph.bin.txt` | 23,549 | `90425570b98a896bd60fd5d4eca95277c29634d8caa1154ffd0c08a8098e70dd` |
| `yolov9t_part2.meta` | 9,600 | `f4d1884d7bd7f535fa2df68ea8f2d98ba9ef17c94960c3eb6bdc51509d16b933` |
| `yolov9t_part2.sdag.bin` | 110,080 | `c17497c7cd7974238b781f508be0bf75050093e3b38a883848bc486d8f908861` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/c1200/yolov9t_part2-c1200
```
