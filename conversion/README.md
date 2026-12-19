English | [简体中文](./README_cn.md)

# YOLOv9 (Official) Model Conversion & Splitting

This directory documents ONNX export, 4D `CBFuse` implementation, bit-exact graph splitting, and NX-5000-D016-M / NX-3000-D008-M quantization configs (15 NX-5000-D016-M + 15 NX-3000-D008-M YAMLs) for all 7 YOLOv9 models (15 sub-models) under `bsnn_tools 8.3.1`.

## Key Conversion Notes

1. **4D `CBFuse` for `yolov9e` and `yolov9e-seg`**　During export, a sequence of equivalent 4D `Add` operations replaces the 5D `torch.sum(torch.stack(...), dim=0)` in Ultralytics `CBFuse`. The exported tensors have at most four dimensions.
2. **Bit-Exact Splitting for 256-DAG Cap**: All 7 monolithic YOLOv9 graphs exceed `bsnn_tools 8.3.1`'s 256-DAG NX-5000-D016-M Stage 600 cap (`270–513` DAGs). Each model is split cleanly at module boundaries (never breaking `Conv → SiLU`) and verified bit-exact (`max_diff = 0.00e+00`) in `onnxruntime`.
3. **Intermediate `.npy` Calibration**: `part1` calibrates on input images; `part2`/`part3` calibrate on 50 float32 `.npy` intermediate feature tensors dumped from preceding parts.

## Sub-Model Boundaries & YAMLs (15 Configs)

| Sub-Model | DAGs | Boundary Tensors (In → Out) | NX-5000-D016-M YAML |
|---|:---:|---|---|
| `yolov9t_part1` | 201 | `images → feat0,feat1,feat2` | [`configs/c1200/yolov9t_part1_c1200.yaml`](./configs/c1200/yolov9t_part1_c1200.yaml) |
| `yolov9t_part2` | 160 | `feat0,feat1,feat2 → 3 det heads` | [`configs/c1200/yolov9t_part2_c1200.yaml`](./configs/c1200/yolov9t_part2_c1200.yaml) |
| `yolov9s_part1` | 201 | `images → feat0,feat1,feat2` | [`configs/c1200/yolov9s_part1_c1200.yaml`](./configs/c1200/yolov9s_part1_c1200.yaml) |
| `yolov9s_part2` | 160 | `feat0,feat1,feat2 → 3 det heads` | [`configs/c1200/yolov9s_part2_c1200.yaml`](./configs/c1200/yolov9s_part2_c1200.yaml) |
| `yolov9m_part1` | 131 | `images → feat0,feat1,feat2` | [`configs/c1200/yolov9m_part1_c1200.yaml`](./configs/c1200/yolov9m_part1_c1200.yaml) |
| `yolov9m_part2` | 138 | `feat0,feat1,feat2 → 3 det heads` | [`configs/c1200/yolov9m_part2_c1200.yaml`](./configs/c1200/yolov9m_part2_c1200.yaml) |
| `yolov9c_part1` | 134 | `images → feat0,feat1,feat2` | [`configs/c1200/yolov9c_part1_c1200.yaml`](./configs/c1200/yolov9c_part1_c1200.yaml) |
| `yolov9c_part2` | 140 | `feat0,feat1,feat2 → 3 det heads` | [`configs/c1200/yolov9c_part2_c1200.yaml`](./configs/c1200/yolov9c_part2_c1200.yaml) |
| `yolov9c-seg_part1` | 134 | `images → feat0,feat1,feat2` | [`configs/c1200/yolov9c-seg_part1_c1200.yaml`](./configs/c1200/yolov9c-seg_part1_c1200.yaml) |
| `yolov9c-seg_part2` | 157 | `feat0,feat1,feat2 → 7 seg heads` | [`configs/c1200/yolov9c-seg_part2_c1200.yaml`](./configs/c1200/yolov9c-seg_part2_c1200.yaml) |
| `yolov9e_part1` | 241 | `images → feat0,feat1,feat2` | [`configs/c1200/yolov9e_part1_c1200.yaml`](./configs/c1200/yolov9e_part1_c1200.yaml) |
| `yolov9e_part2` | 254 | `feat0,feat1,feat2 → 3 det heads` | [`configs/c1200/yolov9e_part2_c1200.yaml`](./configs/c1200/yolov9e_part2_c1200.yaml) |
| `yolov9e-seg_part1` | 240 | `images → feat0,feat1,feat2` | [`configs/c1200/yolov9e-seg_part1_c1200.yaml`](./configs/c1200/yolov9e-seg_part1_c1200.yaml) |
| `yolov9e-seg_part2` | 84 | `feat0,feat2 → mid0,mid1` | [`configs/c1200/yolov9e-seg_part2_c1200.yaml`](./configs/c1200/yolov9e-seg_part2_c1200.yaml) |
| `yolov9e-seg_part3` | 189 | `feat1,mid0,mid1 → 7 seg heads` | [`configs/c1200/yolov9e-seg_part3_c1200.yaml`](./configs/c1200/yolov9e-seg_part3_c1200.yaml) |

Representative ONNX files (`yolov9t` full + `part1/2`, `yolov9c-seg` `part1/2`) are archived under `assets/`.

## Example Compilation Commands

```bash
cd conversion
# NX-5000-D016-M (replace configs/c1200/..._c1200.yaml with configs/a1000/..._a1000.yaml for NX-3000-D008-M)
bstnnx_run --config configs/c1200/yolov9t_part1_c1200.yaml
bstnnx_run --config configs/c1200/yolov9t_part2_c1200.yaml
```


### Before compiling

Paths below follow `model_path` relative to `conversion/`. Export any missing graphs as described here and verify the input and output layout. The precompiled packages do not require export. Prepare calibration data separately.

| Configuration | Float graph | ONNX source |
|---|---|---|
| [configs/a1000/yolov9c-seg_part1_a1000.yaml](./configs/a1000/yolov9c-seg_part1_a1000.yaml) | `./assets/yolov9c-seg_part1/yolov9c-seg_part1.onnx` | Included |
| [configs/a1000/yolov9c-seg_part2_a1000.yaml](./configs/a1000/yolov9c-seg_part2_a1000.yaml) | `./assets/yolov9c-seg_part2/yolov9c-seg_part2.onnx` | Included |
| [configs/a1000/yolov9c_part1_a1000.yaml](./configs/a1000/yolov9c_part1_a1000.yaml) | `./assets/yolov9c_part1/yolov9c_part1.onnx` | Export first |
| [configs/a1000/yolov9c_part2_a1000.yaml](./configs/a1000/yolov9c_part2_a1000.yaml) | `./assets/yolov9c_part2/yolov9c_part2.onnx` | Export first |
| [configs/a1000/yolov9e-seg_part1_a1000.yaml](./configs/a1000/yolov9e-seg_part1_a1000.yaml) | `./assets/yolov9e-seg_part1/yolov9e-seg_part1.onnx` | Export first |
| [configs/a1000/yolov9e-seg_part2_a1000.yaml](./configs/a1000/yolov9e-seg_part2_a1000.yaml) | `./assets/yolov9e-seg_part2/yolov9e-seg_part2.onnx` | Export first |
| [configs/a1000/yolov9e-seg_part3_a1000.yaml](./configs/a1000/yolov9e-seg_part3_a1000.yaml) | `./assets/yolov9e-seg_part3/yolov9e-seg_part3.onnx` | Export first |
| [configs/a1000/yolov9e_part1_a1000.yaml](./configs/a1000/yolov9e_part1_a1000.yaml) | `./assets/yolov9e_part1/yolov9e_part1.onnx` | Export first |
| [configs/a1000/yolov9e_part2_a1000.yaml](./configs/a1000/yolov9e_part2_a1000.yaml) | `./assets/yolov9e_part2/yolov9e_part2.onnx` | Export first |
| [configs/a1000/yolov9m_part1_a1000.yaml](./configs/a1000/yolov9m_part1_a1000.yaml) | `./assets/yolov9m_part1/yolov9m_part1.onnx` | Export first |
| [configs/a1000/yolov9m_part2_a1000.yaml](./configs/a1000/yolov9m_part2_a1000.yaml) | `./assets/yolov9m_part2/yolov9m_part2.onnx` | Export first |
| [configs/a1000/yolov9s_part1_a1000.yaml](./configs/a1000/yolov9s_part1_a1000.yaml) | `./assets/yolov9s_part1/yolov9s_part1.onnx` | Export first |
| [configs/a1000/yolov9s_part2_a1000.yaml](./configs/a1000/yolov9s_part2_a1000.yaml) | `./assets/yolov9s_part2/yolov9s_part2.onnx` | Export first |
| [configs/a1000/yolov9t_part1_a1000.yaml](./configs/a1000/yolov9t_part1_a1000.yaml) | `./assets/yolov9t_part1/yolov9t_part1.onnx` | Included |
| [configs/a1000/yolov9t_part2_a1000.yaml](./configs/a1000/yolov9t_part2_a1000.yaml) | `./assets/yolov9t_part2/yolov9t_part2.onnx` | Included |
| [configs/c1200/yolov9c-seg_part1_c1200.yaml](./configs/c1200/yolov9c-seg_part1_c1200.yaml) | `./assets/yolov9c-seg_part1/yolov9c-seg_part1.onnx` | Included |
| [configs/c1200/yolov9c-seg_part2_c1200.yaml](./configs/c1200/yolov9c-seg_part2_c1200.yaml) | `./assets/yolov9c-seg_part2/yolov9c-seg_part2.onnx` | Included |
| [configs/c1200/yolov9c_part1_c1200.yaml](./configs/c1200/yolov9c_part1_c1200.yaml) | `./assets/yolov9c_part1/yolov9c_part1.onnx` | Export first |
| [configs/c1200/yolov9c_part2_c1200.yaml](./configs/c1200/yolov9c_part2_c1200.yaml) | `./assets/yolov9c_part2/yolov9c_part2.onnx` | Export first |
| [configs/c1200/yolov9e-seg_part1_c1200.yaml](./configs/c1200/yolov9e-seg_part1_c1200.yaml) | `./assets/yolov9e-seg_part1/yolov9e-seg_part1.onnx` | Export first |
| [configs/c1200/yolov9e-seg_part2_c1200.yaml](./configs/c1200/yolov9e-seg_part2_c1200.yaml) | `./assets/yolov9e-seg_part2/yolov9e-seg_part2.onnx` | Export first |
| [configs/c1200/yolov9e-seg_part3_c1200.yaml](./configs/c1200/yolov9e-seg_part3_c1200.yaml) | `./assets/yolov9e-seg_part3/yolov9e-seg_part3.onnx` | Export first |
| [configs/c1200/yolov9e_part1_c1200.yaml](./configs/c1200/yolov9e_part1_c1200.yaml) | `./assets/yolov9e_part1/yolov9e_part1.onnx` | Export first |
| [configs/c1200/yolov9e_part2_c1200.yaml](./configs/c1200/yolov9e_part2_c1200.yaml) | `./assets/yolov9e_part2/yolov9e_part2.onnx` | Export first |
| [configs/c1200/yolov9m_part1_c1200.yaml](./configs/c1200/yolov9m_part1_c1200.yaml) | `./assets/yolov9m_part1/yolov9m_part1.onnx` | Export first |
| [configs/c1200/yolov9m_part2_c1200.yaml](./configs/c1200/yolov9m_part2_c1200.yaml) | `./assets/yolov9m_part2/yolov9m_part2.onnx` | Export first |
| [configs/c1200/yolov9s_part1_c1200.yaml](./configs/c1200/yolov9s_part1_c1200.yaml) | `./assets/yolov9s_part1/yolov9s_part1.onnx` | Export first |
| [configs/c1200/yolov9s_part2_c1200.yaml](./configs/c1200/yolov9s_part2_c1200.yaml) | `./assets/yolov9s_part2/yolov9s_part2.onnx` | Export first |
| [configs/c1200/yolov9t_part1_c1200.yaml](./configs/c1200/yolov9t_part1_c1200.yaml) | `./assets/yolov9t_part1/yolov9t_part1.onnx` | Included |
| [configs/c1200/yolov9t_part2_c1200.yaml](./configs/c1200/yolov9t_part2_c1200.yaml) | `./assets/yolov9t_part2/yolov9t_part2.onnx` | Included |
