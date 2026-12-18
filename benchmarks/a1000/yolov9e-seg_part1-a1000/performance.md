# yolov9 · `yolov9e-seg_part1-a1000`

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
| Latency (median) | **95.563 ms** (rounds: 95.562, 95.563, 95.581 ms, 8 inferences per round) |
| Equivalent rate | **10.46 FPS** |
| Probe latency | 95.567 ms |
| NPU memory | 337.5 MiB (weights 17.7 MiB, internal 313.9 MiB, I/O 5.8 MiB) |
| Stability | 52 inferences in 5.00 s, 0 failures |
| Task accuracy | [Floating-point and quantized ONNX results](../../../evaluator/README.md) |
| `yolov9e-seg` (each package once) | **137.524 ms / 7.27 FPS** |
| Model UID | `0x3bd260a0` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 640 × 640 × 3 × 1 | UINT8 | WHD |
| out 0 | 1024 × 20 × 20 × 1 | INT8 | DWH |
| out 1 | 512 × 80 × 80 × 1 | INT8 | DWH |
| out 2 | 512 × 40 × 40 × 1 | INT8 | DWH |

## Package

Directory `model/a1000/yolov9e-seg_part1-a1000/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `weights.bin` | 18,608,000 | `8489945c0815feb3d4e799e0067561bb5c6dc7b824c31c2dc61546a105c752be` |
| `yolov9e-seg_part1.ModelGraph.bin` | 1,956 | `c278c92c62159b6c7b6a1ffaab33779a23d709c984ff8f1d5d1309263f372ffd` |
| `yolov9e-seg_part1.ModelGraph.bin.txt` | 35,399 | `4eda458a1d7aeee4a3610e927c961695afd57bc6e404ae7a84216798c5628274` |
| `yolov9e-seg_part1.meta` | 2,675 | `ace42461e665ade34c71b6d2320c15c3aec1df8bb3c13e1d069b924676db4b14` |
| `yolov9e-seg_part1.sdag.bin` | 171,264 | `39fe4090a913164071b54f45520e5efa6e54d48aa0d6351aa12b639b5441acd6` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/a1000/yolov9e-seg_part1-a1000
```
