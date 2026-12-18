# yolov9 · `yolov9e-seg_part2-a1000`

NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `yolov9e-seg`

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
| Latency (median) | **9.722 ms** (rounds: 9.719, 9.722, 9.722 ms, 50 inferences per round) |
| Equivalent rate | **102.86 FPS** |
| Probe latency | 9.737 ms |
| NPU memory | 36.0 MiB (weights 11.9 MiB, internal 21.1 MiB, I/O 2.9 MiB) |
| Stability | 496 inferences in 5.00 s, 0 failures |
| `yolov9e-seg` (each package once) | **137.524 ms / 7.27 FPS** |
| Model UID | `0x39a8feb6` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 1024 × 20 × 20 × 1 | INT8 | DWH |
| in 1 | 512 × 40 × 40 × 1 | INT8 | DWH |
| out 0 | 512 × 20 × 20 × 1 | INT8 | DWH |
| out 1 | 512 × 40 × 40 × 1 | INT16 | DWH |

## Package

Directory `model/a1000/yolov9e-seg_part2-a1000/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `weights.bin` | 12,472,192 | `b20da92c9e43c99427c06f25d5010f1b24b340900d299f112c842b448d2cc830` |
| `yolov9e-seg_part2.ModelGraph.bin` | 704 | `23ec214b43218393868bd0a7461a1244d0bbb7d9b972e5380107056b9417d310` |
| `yolov9e-seg_part2.ModelGraph.bin.txt` | 12,407 | `81a463697c6be333cb94ec76f5636e3bbe5489385b04aad72dfafe55f6c7fc67` |
| `yolov9e-seg_part2.meta` | 2,684 | `c604f7fae4cd8afc02527fb28c933bcc5df0017676bc6c028fd0f22c518132fa` |
| `yolov9e-seg_part2.sdag.bin` | 59,136 | `c2c5532272663f39df485821d5619dd81e0a449c77161b12486c02b4189ad0c2` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/a1000/yolov9e-seg_part2-a1000
```
