[English](./README.md) | 简体中文

# YOLOv9 (Official) C++ 交叉编译与多段拼接部署

主机编译请使用目标平台配套的 SDK 容器。以下各平台示例独立执行。在新终端中从仓库根目录开始，按目标平台加载一个 SDK 环境。

## SDK 交叉编译（Aura C1200 与 Kalos A1000）

在本地 C1200 SDK 容器或 A1000 SDK 容器内执行：

```bash
(cd runtime/cpp && source /opt/bstos/c1200-jammy-arm64-sdk/environment-setup-sdk && bash build.sh c1200)
(cd runtime/cpp && source /opt/bstos/a1000b-jammy-arm64-sdk/environment-setup-sdk && bash build.sh a1000)
```

编译产物输出至 `../prebuild/yolov9_official-c1200` 与 `../prebuild/yolov9_official-a1000`。

## 板端运行

在 NX-5000-D016-M 板端进入 `runtime/cpp` 目录：

```bash
# 运行默认 2-part 检测（yolov9t）与 2-part 实例分割（yolov9c-seg）
./run_demo.sh
```

通过 `-m` 传入逗号分隔的多段模型目录即可自动启用按 `tensor_name` 路由与重量化拼接（支持 2 段及 3 段跳连，如 `yolov9e-seg`）：

```bash
# 2-part 检测示例（yolov9c）
../prebuild/yolov9_official-c1200   -i ../../test_data/bus.jpg   -m ../../model/c1200/yolov9c_part1-c1200,../../model/c1200/yolov9c_part2-c1200   -t det -w 3 -n 10   -o ./output/bus_yolov9c.jpg

# 3-part 分割示例（yolov9e-seg）
../prebuild/yolov9_official-c1200   -i ../../test_data/bus.jpg   -m ../../model/c1200/yolov9e-seg_part1-c1200,../../model/c1200/yolov9e-seg_part2-c1200,../../model/c1200/yolov9e-seg_part3-c1200   -t seg -w 3 -n 10   -o ./output/bus_yolov9e_seg.jpg
```

## 命令行参数

| 参数 | 说明 |
|---|---|
| `-i <image>` | 输入图像路径 |
| `-m <p1,p2[,p3]>` | 逗号分隔的子模型目录列表（自动按张量名路由并重量化） |
| `-t <task>` | 任务类型：`det` / `seg` |
| `-o <output>` | 结果图保存路径 |
| `-w <warmup>` / `-n <runs>` | 预热与计时迭代次数 |
| `-q` | 静默模式（仅输出耗时统计） |
