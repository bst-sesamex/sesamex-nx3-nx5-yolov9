# yolov9 · `yolov9e_part1-c1200`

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
| Latency (median) | **43.975 ms** (rounds: 43.975, 43.997, 43.957 ms, 20 inferences per round) |
| Equivalent rate | **22.74 FPS** |
| Probe latency | 44.208 ms |
| NPU memory | 339.0 MiB (weights 18.0 MiB, internal 314.4 MiB, I/O 6.6 MiB) |
| Stability | 113 inferences in 5.01 s, 0 failures |
| Task accuracy | [Floating-point and quantized ONNX results](../../../evaluator/README.md) |
| `yolov9e` (each package once) | **64.328 ms / 15.55 FPS** |
| Model UID | `0x2607019b` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 640 × 640 × 3 × 1 | UINT8 | WHD |
| out 0 | 1024 × 20 × 20 × 1 | INT8 | DWH |
| out 1 | 512 × 80 × 80 × 1 | INT8 | DWH |
| out 2 | 512 × 40 × 40 × 1 | INT16 | DWH |

## Package

Directory `model/c1200/yolov9e_part1-c1200/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `weights.bin` | 18,874,240 | `f3933780823fed7ee873a120c8cd1884bd17cc37433663e43fd2214ff1f0bd9a` |
| `yolov9e_part1.ModelGraph.bin` | 1,968 | `802e25536aee51a3c6fb602294e615f6c57bcc3ec9e560a24a51acb2b51fa7ad` |
| `yolov9e_part1.ModelGraph.bin.txt` | 35,554 | `7152d49d4825a4cb210b8cddb4ed354a6b8813b863c62cfe58b6c1858d8e23bc` |
| `yolov9e_part1.meta` | 2,678 | `cc12e12999be0734e022452f996fd0ea58a96d64acb505507cdb4dc9249a24f9` |
| `yolov9e_part1.sdag.bin` | 172,032 | `87ac6952ba0190b64524b28b96b8753fffbeca74940f1c8aead81d18975c8f40` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/c1200/yolov9e_part1-c1200
```
