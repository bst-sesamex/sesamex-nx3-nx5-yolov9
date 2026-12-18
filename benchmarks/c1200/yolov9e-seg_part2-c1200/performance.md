# yolov9 · `yolov9e-seg_part2-c1200`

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
| Latency (median) | **6.683 ms** (rounds: 6.683, 6.675, 6.687 ms, 50 inferences per round) |
| Equivalent rate | **149.63 FPS** |
| Probe latency | 6.758 ms |
| NPU memory | 36.0 MiB (weights 11.9 MiB, internal 21.1 MiB, I/O 2.9 MiB) |
| Stability | 724 inferences in 5.01 s, 0 failures |
| `yolov9e-seg` (each package once) | **68.392 ms / 14.62 FPS** |
| Model UID | `0x60402031` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 1024 × 20 × 20 × 1 | INT8 | DWH |
| in 1 | 512 × 40 × 40 × 1 | INT8 | DWH |
| out 0 | 512 × 20 × 20 × 1 | INT8 | DWH |
| out 1 | 512 × 40 × 40 × 1 | INT16 | DWH |

## Package

Directory `model/c1200/yolov9e-seg_part2-c1200/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `weights.bin` | 12,472,192 | `cf94ea83bfb5d5faf6776f0b5eea3d58d0fb9d50112062fcbaf09709f6ac6b50` |
| `yolov9e-seg_part2.ModelGraph.bin` | 704 | `23ec214b43218393868bd0a7461a1244d0bbb7d9b972e5380107056b9417d310` |
| `yolov9e-seg_part2.ModelGraph.bin.txt` | 12,407 | `81a463697c6be333cb94ec76f5636e3bbe5489385b04aad72dfafe55f6c7fc67` |
| `yolov9e-seg_part2.meta` | 2,683 | `90a8e0477feeb99a22912858767efaa16703002ca209b77ccd987c0aa2380571` |
| `yolov9e-seg_part2.sdag.bin` | 59,136 | `edb187ecfa8ad967e4c74c45ef0a34da80eeb2dbe48bb1b1f8c5d4d87976bec4` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/c1200/yolov9e-seg_part2-c1200
```
