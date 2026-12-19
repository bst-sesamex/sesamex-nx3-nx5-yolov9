[English](./README.md) | 简体中文

# YOLOv9 (Official) 模型转换与多段拆分

本目录记录 YOLOv9 全系列 7 个模型（15 个子模型）在 NX-5000-D016-M 与 NX-3000-D008-M（`bsnn_tools 8.3.1`，各 15 份 YAML 配置）上的导出、`CBFuse` 四维实现、无损切图与量化编译配置。

## 关键转换要点

1. **`CBFuse` 四维实现（`yolov9e` / `yolov9e-seg`）**　导出时将 Ultralytics `CBFuse` 中的五维 `torch.sum(torch.stack(...), dim=0)` 等价改写为依次执行的四维 `Add`。这样导出的张量最多为四维。
2. **256-DAG 限制与无损切图**：所有 7 个整图均超过 `bsnn_tools 8.3.1` 的 NX-5000-D016-M 256-DAG 上限（270–513 DAG）。我们在干净的模块边界切分（不截断 `Conv → SiLU`）并用 `onnxruntime` 验证分段拼接输出与整图 **位一致（`max_diff = 0.00e+00`）**。
3. **中间层 `.npy` 校准数据**：`part1` 使用原始图像校准；`part2` / `part3` 使用前序子模型在 50 张校准图上导出的 float32 `.npy` 中间特征张量进行校准。

## 子模型边界与 YAML 列表（15 份）

| 子模型 | DAG 数 | 边界张量（输入 → 输出） | NX-5000-D016-M YAML |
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

`assets/` 中归档了代表性 ONNX：`yolov9t`（整图与 `part1`/`part2`）以及 `yolov9c-seg`（`part1`/`part2`）。

## 编译命令示例

```bash
cd conversion
# NX-5000-D016-M（NX-3000-D008-M 将 configs/c1200/..._c1200.yaml 替换为 configs/a1000/..._a1000.yaml）
bstnnx_run --config configs/c1200/yolov9t_part1_c1200.yaml
bstnnx_run --config configs/c1200/yolov9t_part2_c1200.yaml
```


### 编译前检查

下表按 `conversion/` 下的 `model_path` 列出浮点图。未随附的图需按本页导出步骤准备并核对输入输出，使用预编译模型包无需导出。校准数据另行准备。

| 配置 | 浮点图 | ONNX 来源 |
|---|---|---|
| [configs/a1000/yolov9c-seg_part1_a1000.yaml](./configs/a1000/yolov9c-seg_part1_a1000.yaml) | `./assets/yolov9c-seg_part1/yolov9c-seg_part1.onnx` | 随附 |
| [configs/a1000/yolov9c-seg_part2_a1000.yaml](./configs/a1000/yolov9c-seg_part2_a1000.yaml) | `./assets/yolov9c-seg_part2/yolov9c-seg_part2.onnx` | 随附 |
| [configs/a1000/yolov9c_part1_a1000.yaml](./configs/a1000/yolov9c_part1_a1000.yaml) | `./assets/yolov9c_part1/yolov9c_part1.onnx` | 需先导出 |
| [configs/a1000/yolov9c_part2_a1000.yaml](./configs/a1000/yolov9c_part2_a1000.yaml) | `./assets/yolov9c_part2/yolov9c_part2.onnx` | 需先导出 |
| [configs/a1000/yolov9e-seg_part1_a1000.yaml](./configs/a1000/yolov9e-seg_part1_a1000.yaml) | `./assets/yolov9e-seg_part1/yolov9e-seg_part1.onnx` | 需先导出 |
| [configs/a1000/yolov9e-seg_part2_a1000.yaml](./configs/a1000/yolov9e-seg_part2_a1000.yaml) | `./assets/yolov9e-seg_part2/yolov9e-seg_part2.onnx` | 需先导出 |
| [configs/a1000/yolov9e-seg_part3_a1000.yaml](./configs/a1000/yolov9e-seg_part3_a1000.yaml) | `./assets/yolov9e-seg_part3/yolov9e-seg_part3.onnx` | 需先导出 |
| [configs/a1000/yolov9e_part1_a1000.yaml](./configs/a1000/yolov9e_part1_a1000.yaml) | `./assets/yolov9e_part1/yolov9e_part1.onnx` | 需先导出 |
| [configs/a1000/yolov9e_part2_a1000.yaml](./configs/a1000/yolov9e_part2_a1000.yaml) | `./assets/yolov9e_part2/yolov9e_part2.onnx` | 需先导出 |
| [configs/a1000/yolov9m_part1_a1000.yaml](./configs/a1000/yolov9m_part1_a1000.yaml) | `./assets/yolov9m_part1/yolov9m_part1.onnx` | 需先导出 |
| [configs/a1000/yolov9m_part2_a1000.yaml](./configs/a1000/yolov9m_part2_a1000.yaml) | `./assets/yolov9m_part2/yolov9m_part2.onnx` | 需先导出 |
| [configs/a1000/yolov9s_part1_a1000.yaml](./configs/a1000/yolov9s_part1_a1000.yaml) | `./assets/yolov9s_part1/yolov9s_part1.onnx` | 需先导出 |
| [configs/a1000/yolov9s_part2_a1000.yaml](./configs/a1000/yolov9s_part2_a1000.yaml) | `./assets/yolov9s_part2/yolov9s_part2.onnx` | 需先导出 |
| [configs/a1000/yolov9t_part1_a1000.yaml](./configs/a1000/yolov9t_part1_a1000.yaml) | `./assets/yolov9t_part1/yolov9t_part1.onnx` | 随附 |
| [configs/a1000/yolov9t_part2_a1000.yaml](./configs/a1000/yolov9t_part2_a1000.yaml) | `./assets/yolov9t_part2/yolov9t_part2.onnx` | 随附 |
| [configs/c1200/yolov9c-seg_part1_c1200.yaml](./configs/c1200/yolov9c-seg_part1_c1200.yaml) | `./assets/yolov9c-seg_part1/yolov9c-seg_part1.onnx` | 随附 |
| [configs/c1200/yolov9c-seg_part2_c1200.yaml](./configs/c1200/yolov9c-seg_part2_c1200.yaml) | `./assets/yolov9c-seg_part2/yolov9c-seg_part2.onnx` | 随附 |
| [configs/c1200/yolov9c_part1_c1200.yaml](./configs/c1200/yolov9c_part1_c1200.yaml) | `./assets/yolov9c_part1/yolov9c_part1.onnx` | 需先导出 |
| [configs/c1200/yolov9c_part2_c1200.yaml](./configs/c1200/yolov9c_part2_c1200.yaml) | `./assets/yolov9c_part2/yolov9c_part2.onnx` | 需先导出 |
| [configs/c1200/yolov9e-seg_part1_c1200.yaml](./configs/c1200/yolov9e-seg_part1_c1200.yaml) | `./assets/yolov9e-seg_part1/yolov9e-seg_part1.onnx` | 需先导出 |
| [configs/c1200/yolov9e-seg_part2_c1200.yaml](./configs/c1200/yolov9e-seg_part2_c1200.yaml) | `./assets/yolov9e-seg_part2/yolov9e-seg_part2.onnx` | 需先导出 |
| [configs/c1200/yolov9e-seg_part3_c1200.yaml](./configs/c1200/yolov9e-seg_part3_c1200.yaml) | `./assets/yolov9e-seg_part3/yolov9e-seg_part3.onnx` | 需先导出 |
| [configs/c1200/yolov9e_part1_c1200.yaml](./configs/c1200/yolov9e_part1_c1200.yaml) | `./assets/yolov9e_part1/yolov9e_part1.onnx` | 需先导出 |
| [configs/c1200/yolov9e_part2_c1200.yaml](./configs/c1200/yolov9e_part2_c1200.yaml) | `./assets/yolov9e_part2/yolov9e_part2.onnx` | 需先导出 |
| [configs/c1200/yolov9m_part1_c1200.yaml](./configs/c1200/yolov9m_part1_c1200.yaml) | `./assets/yolov9m_part1/yolov9m_part1.onnx` | 需先导出 |
| [configs/c1200/yolov9m_part2_c1200.yaml](./configs/c1200/yolov9m_part2_c1200.yaml) | `./assets/yolov9m_part2/yolov9m_part2.onnx` | 需先导出 |
| [configs/c1200/yolov9s_part1_c1200.yaml](./configs/c1200/yolov9s_part1_c1200.yaml) | `./assets/yolov9s_part1/yolov9s_part1.onnx` | 需先导出 |
| [configs/c1200/yolov9s_part2_c1200.yaml](./configs/c1200/yolov9s_part2_c1200.yaml) | `./assets/yolov9s_part2/yolov9s_part2.onnx` | 需先导出 |
| [configs/c1200/yolov9t_part1_c1200.yaml](./configs/c1200/yolov9t_part1_c1200.yaml) | `./assets/yolov9t_part1/yolov9t_part1.onnx` | 随附 |
| [configs/c1200/yolov9t_part2_c1200.yaml](./configs/c1200/yolov9t_part2_c1200.yaml) | `./assets/yolov9t_part2/yolov9t_part2.onnx` | 随附 |
