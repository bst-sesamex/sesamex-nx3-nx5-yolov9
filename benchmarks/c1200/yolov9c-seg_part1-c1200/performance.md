# yolov9 · `yolov9c-seg_part1-c1200`

NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolov9c-seg`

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
| Latency (median) | **17.226 ms** (rounds: 17.226, 17.233, 17.224 ms, 20 inferences per round) |
| Equivalent rate | **58.05 FPS** |
| Probe latency | 17.161 ms |
| NPU memory | 119.1 MiB (weights 9.1 MiB, internal 103.9 MiB, I/O 6.1 MiB) |
| Stability | 286 inferences in 5.01 s, 0 failures |
| `yolov9c-seg` (each package once) | **32.307 ms / 30.95 FPS** |
| Model UID | `0x4fd870ac` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 640 × 640 × 3 × 1 | UINT8 | WHD |
| out 0 | 512 × 40 × 40 × 1 | INT16 | DWH |
| out 1 | 512 × 80 × 80 × 1 | INT8 | DWH |
| out 2 | 512 × 20 × 20 × 1 | INT8 | DWH |

## Package

Directory `model/c1200/yolov9c-seg_part1-c1200/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `weights.bin` | 9,561,984 | `2e05c939839de65383b7b1d22e06af4a5347ecdd2f3bd5bf9d2131d4207180da` |
| `yolov9c-seg_part1.ModelGraph.bin` | 1,104 | `15592ebe862f0ccbaf271945af082edb881a9d227db9a7fd8e7866820d0d3d6a` |
| `yolov9c-seg_part1.ModelGraph.bin.txt` | 19,712 | `92160d567a5e7a3a534d016434e791d5032711f1210253c93f6db0329c98f4e9` |
| `yolov9c-seg_part1.meta` | 2,680 | `e132053a82c9cf9912b5ad74e5709547ae1ac567fe8db697b3813db92b5bf857` |
| `yolov9c-seg_part1.sdag.bin` | 91,904 | `00e612dce70a668bd37a77bf39454ddaf1dce97d265778a9076a0833fe1e4681` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/c1200/yolov9c-seg_part1-c1200
```
