# yolov9 · `yolov9e-seg_part3-a1000`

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
| Latency (median) | **32.239 ms** (rounds: 32.237, 32.251, 32.239 ms, 20 inferences per round) |
| Equivalent rate | **31.02 FPS** |
| Probe latency | 32.169 ms |
| NPU memory | 119.6 MiB (weights 28.0 MiB, internal 84.5 MiB, I/O 7.1 MiB) |
| Stability | 149 inferences in 5.03 s, 0 failures |
| `yolov9e-seg` (each package once) | **137.524 ms / 7.27 FPS** |
| Model UID | `0xc1a060c8` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 512 × 80 × 80 × 1 | INT8 | DWH |
| in 1 | 512 × 20 × 20 × 1 | INT8 | DWH |
| in 2 | 512 × 40 × 40 × 1 | INT8 | DWH |
| out 0 | 144 × 80 × 80 × 1 | INT8 | DWH |
| out 1 | 144 × 40 × 40 × 1 | INT8 | DWH |
| out 2 | 144 × 20 × 20 × 1 | INT8 | DWH |
| out 3 | 32 × 80 × 80 × 1 | INT8 | DWH |
| out 4 | 32 × 40 × 40 × 1 | INT8 | DWH |
| out 5 | 32 × 20 × 20 × 1 | INT8 | DWH |
| out 6 | 32 × 160 × 160 × 1 | INT16 | DWH |

## Package

Directory `model/a1000/yolov9e-seg_part3-a1000/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `weights.bin` | 29,324,160 | `1b684b24113696710791b6cd250ec592aa7699ceee7ce64763ea230f35820494` |
| `yolov9e-seg_part3.ModelGraph.bin` | 1,564 | `f8ee8c19e3a979009529ce7cefa0514945098b39057703f643eeb195c9c24d6a` |
| `yolov9e-seg_part3.ModelGraph.bin.txt` | 27,847 | `c0ccbbfd2e4f1aa2ac1bea17e1ef410b47e76c06ed1b56e90e51f9e874d3fc0e` |
| `yolov9e-seg_part3.meta` | 12,146 | `cb69382d5c21792df4eb82c45b01c2fc579b1c214ef6ae283005c9216a686565` |
| `yolov9e-seg_part3.sdag.bin` | 130,048 | `f6bd47d2cc4acd65eea56f4b6707c6fa8385684adf04d9f9b2100bc14c22e972` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/a1000/yolov9e-seg_part3-a1000
```
