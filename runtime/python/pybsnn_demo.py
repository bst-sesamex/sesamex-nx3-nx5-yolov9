import argparse
import os
import sys
import time

import cv2

from bs_pipeline import BSNNStitchedPipeline, decode_det, draw_det, letterbox_rgb_chw


def main():
    base_dir = os.path.dirname(os.path.abspath(__file__))
    sys.path.insert(0, os.path.normpath(os.path.join(base_dir, "../../../../../utils/py_utils/deploy")))
    from pybsnn_paths import resolve_model_dir, resolve_prebuild_asset

    default_parts = [
        resolve_model_dir(base_dir, "yolov9t_part1"),
        resolve_model_dir(base_dir, "yolov9t_part2"),
    ]
    parser = argparse.ArgumentParser(description="YOLOv9 Official Multi-Part PyBSNN Det Demo")
    parser.add_argument("--models", default=",".join(default_parts), help="Comma-separated model part dirs")
    parser.add_argument("--image", default=resolve_prebuild_asset(base_dir, "bus.jpg"))
    parser.add_argument("--output", default="pybsnn_result.jpg")
    parser.add_argument("--conf", type=float, default=0.25)
    parser.add_argument("--iou", type=float, default=0.45)
    args = parser.parse_args()

    model_dirs = [m.strip() for m in args.models.split(",") if m.strip()]
    print(f"Running YOLOv9 Official Det Demo ({len(model_dirs)} parts)...\nModels: {model_dirs}\nImage: {args.image}")

    img = cv2.imread(args.image)
    if img is None:
        print(f"Error: Could not read image {args.image}")
        sys.exit(1)

    pipe = BSNNStitchedPipeline(model_dirs)
    inp = letterbox_rgb_chw(img)
    _ = pipe.inference(inp)
    t0 = time.perf_counter()
    raw_outputs = pipe.inference(inp)
    print(f"-> bsnn model inference time : {(time.perf_counter() - t0) * 1000.0:.3f} ms")

    results = decode_det(raw_outputs, args.conf, args.iou)
    vis = draw_det(img.copy(), results)
    cv2.imwrite(args.output, vis)
    print(f"Detected {len(results)} objects. Saved result to {args.output}")


if __name__ == "__main__":
    main()
