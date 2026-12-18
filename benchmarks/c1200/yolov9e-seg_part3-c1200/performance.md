# yolov9 · `yolov9e-seg_part3-c1200`

NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolov9e-seg`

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
| Latency (median) | **17.857 ms** (rounds: 17.857, 17.850, 17.872 ms, 20 inferences per round) |
| Equivalent rate | **56.00 FPS** |
| Probe latency | 17.865 ms |
| NPU memory | 119.4 MiB (weights 28.0 MiB, internal 84.0 MiB, I/O 7.5 MiB) |
| Stability | 269 inferences in 5.02 s, 0 failures |
| `yolov9e-seg` (each package once) | **68.392 ms / 14.62 FPS** |
| Model UID | `0xe10558d7` |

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

Directory `model/c1200/yolov9e-seg_part3-c1200/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `weights.bin` | 29,324,160 | `db85ac350205a38e8de722e5c12dfc07a0b7a066c9daa0a3feb1d4fb8d2743b4` |
| `yolov9e-seg_part3.ModelGraph.bin` | 1,564 | `f8ee8c19e3a979009529ce7cefa0514945098b39057703f643eeb195c9c24d6a` |
| `yolov9e-seg_part3.ModelGraph.bin.txt` | 27,847 | `c0ccbbfd2e4f1aa2ac1bea17e1ef410b47e76c06ed1b56e90e51f9e874d3fc0e` |
| `yolov9e-seg_part3.meta` | 12,144 | `7763acb037070a5cf507df992fca64b1d6650868def3829391c8dd774fb9caae` |
| `yolov9e-seg_part3.sdag.bin` | 130,048 | `3a861fce998009196dd3cc43436da0d3236de46dfecadc5b732d62216ac86d1b` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/c1200/yolov9e-seg_part3-c1200
```
