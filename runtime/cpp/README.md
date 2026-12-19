English | [简体中文](./README_cn.md)

# YOLOv9 (Official) C++ Cross-Compilation & Multi-Part Deployment

Use the SDK container supplied for the target platform. Run platform examples separately, starting in a fresh shell at the repository root and loading only the target SDK environment.

## SDK Cross-Compilation (Aura C1200 & Kalos A1000)

Run inside the C1200 SDK Docker (`C1200 SDK`) or A1000 SDK Docker (`A1000 SDK`):

```bash
(cd runtime/cpp && source /opt/bstos/c1200-jammy-arm64-sdk/environment-setup-sdk && bash build.sh c1200)
(cd runtime/cpp && source /opt/bstos/a1000b-jammy-arm64-sdk/environment-setup-sdk && bash build.sh a1000)
```

Output binaries: `../prebuild/yolov9_official-c1200` and `../prebuild/yolov9_official-a1000`.

## On-Board Execution

On NX-5000-D016-M, enter `runtime/cpp`:

```bash
# Run default 2-part detection (yolov9t) and 2-part segmentation (yolov9c-seg)
./run_demo.sh
```

Pass comma-separated sub-model directories via `-m` to enable automatic `tensor_name` skip-connection routing and requantization (supports 2-part and 3-part pipelines):

```bash
# 2-part detection (yolov9c)
../prebuild/yolov9_official-c1200   -i ../../test_data/bus.jpg   -m ../../model/c1200/yolov9c_part1-c1200,../../model/c1200/yolov9c_part2-c1200   -t det -w 3 -n 10   -o ./output/bus_yolov9c.jpg

# 3-part segmentation (yolov9e-seg)
../prebuild/yolov9_official-c1200   -i ../../test_data/bus.jpg   -m ../../model/c1200/yolov9e-seg_part1-c1200,../../model/c1200/yolov9e-seg_part2-c1200,../../model/c1200/yolov9e-seg_part3-c1200   -t seg -w 3 -n 10   -o ./output/bus_yolov9e_seg.jpg
```

## CLI Options

| Flag | Description |
|---|---|
| `-i <image>` | Input image path |
| `-m <p1,p2[,p3]>` | Comma-separated sub-model package directories |
| `-t <task>` | Task mode: `det` / `seg` |
| `-o <output>` | Output image path |
| `-w <warmup>` / `-n <runs>` | Warmup and timed iteration counts |
| `-q` | Quiet benchmark mode |
