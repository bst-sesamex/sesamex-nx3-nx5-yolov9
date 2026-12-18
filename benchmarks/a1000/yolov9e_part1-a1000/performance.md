# yolov9 · `yolov9e_part1-a1000`

NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `yolov9e`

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
| Latency (median) | **95.741 ms** (rounds: 95.751, 95.741, 95.734 ms, 8 inferences per round) |
| Equivalent rate | **10.44 FPS** |
| Probe latency | 95.782 ms |
| NPU memory | 338.6 MiB (weights 18.0 MiB, internal 313.9 MiB, I/O 6.6 MiB) |
| Stability | 52 inferences in 5.01 s, 0 failures |
| Task accuracy | [Floating-point and quantized ONNX results](../../../evaluator/README.md) |
| `yolov9e` (each package once) | **129.197 ms / 7.74 FPS** |
| Model UID | `0x05eb9486` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 640 × 640 × 3 × 1 | UINT8 | WHD |
| out 0 | 1024 × 20 × 20 × 1 | INT8 | DWH |
| out 1 | 512 × 80 × 80 × 1 | INT8 | DWH |
| out 2 | 512 × 40 × 40 × 1 | INT16 | DWH |

## Package

Directory `model/a1000/yolov9e_part1-a1000/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `weights.bin` | 18,874,240 | `ff4ede5bf5d0a2fd5d2812664f4f91ea88951ea0fdea1a9ee7122470039c6b06` |
| `yolov9e_part1.ModelGraph.bin` | 1,968 | `802e25536aee51a3c6fb602294e615f6c57bcc3ec9e560a24a51acb2b51fa7ad` |
| `yolov9e_part1.ModelGraph.bin.txt` | 35,554 | `7152d49d4825a4cb210b8cddb4ed354a6b8813b863c62cfe58b6c1858d8e23bc` |
| `yolov9e_part1.meta` | 2,679 | `ab93188981667de17ecfc76e9b3f959ed1cad9dce80893457375e58c772a589f` |
| `yolov9e_part1.sdag.bin` | 172,032 | `852c824519fe6fea3bd1de45402237e017a09e39aec456f2ff8c56bc2f6ea460` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/a1000/yolov9e_part1-a1000
```
