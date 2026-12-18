# yolov9 · `yolov9s_part1-c1200`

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
| Latency (median) | **11.208 ms** (rounds: 11.192, 11.208, 11.212 ms, 50 inferences per round) |
| Equivalent rate | **89.22 FPS** |
| Probe latency | 11.183 ms |
| NPU memory | 56.8 MiB (weights 3.3 MiB, internal 50.9 MiB, I/O 2.6 MiB) |
| Stability | 438 inferences in 5.00 s, 0 failures |
| `yolov9s` (each package once) | **18.479 ms / 54.12 FPS** |
| Model UID | `0xa62b9cb9` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 640 × 640 × 3 × 1 | UINT8 | WHD |
| out 0 | 192 × 40 × 40 × 1 | INT16 | DWH |
| out 1 | 128 × 80 × 80 × 1 | INT8 | DWH |
| out 2 | 256 × 20 × 20 × 1 | INT8 | DWH |

## Package

Directory `model/c1200/yolov9s_part1-c1200/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `weights.bin` | 3,466,880 | `b9c73bb303c201be29343ddf47a351c0aa48107f9217d2ba6bfb253d69964e23` |
| `yolov9s_part1.ModelGraph.bin` | 1,640 | `837484bfc12643bf202afc847e3925adb2566ca7a44864fc7ba40ac65d8fc233` |
| `yolov9s_part1.ModelGraph.bin.txt` | 29,574 | `9a228e6471d68dd7f2d009d75fb4108c6d94e84d7a82f5fbb437f2c48f2f4665` |
| `yolov9s_part1.meta` | 2,676 | `7d53d5866279a011439f05640e160862ebcfe680d8615ab62da2e1f84f5c3ada` |
| `yolov9s_part1.sdag.bin` | 137,984 | `34e4f5696a91d2ebc583191b2e54cf09da6d6d2d1343a9a99d6fa12958986b28` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/c1200/yolov9s_part1-c1200
```
