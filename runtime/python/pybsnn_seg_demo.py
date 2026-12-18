import argparse
import os
import sys
import time

import cv2
import numpy as np

from bs_pipeline import BSNNStitchedPipeline, letterbox_rgb_chw, sigmoid, softmax


def decode_seg(raw_outputs, conf_threshold=0.25, iou_threshold=0.45):
    det_heads, coeff_heads = raw_outputs[0:3], raw_outputs[3:6]
    proto = raw_outputs[6].astype(np.float32)
    strides = [8, 16, 32]
    dfl_conv = np.arange(16, dtype=np.float32)
    all_boxes, all_scores, all_cids, all_coeffs = [], [], [], []
    for i, stride in enumerate(strides):
        det_out, coeff_out = det_heads[i], coeff_heads[i]
        reg, cls = det_out[:, :, :64], det_out[:, :, 64:]
        probs = sigmoid(cls)
        ys, xs = np.where(np.max(probs, axis=-1) > conf_threshold)
        for y, x in zip(ys, xs):
            ltrb = np.dot(softmax(reg[y, x].reshape(4, 16), axis=1), dfl_conv)
            gx, gy = x + 0.5, y + 0.5
            all_boxes.append([(gx - ltrb[0]) * stride, (gy - ltrb[1]) * stride,
                              (gx + ltrb[2]) * stride, (gy + ltrb[3]) * stride])
            all_scores.append(float(np.max(probs[y, x])))
            all_cids.append(int(np.argmax(probs[y, x])))
            all_coeffs.append(coeff_out[y, x].astype(np.float32))
    if not all_boxes:
        return []
    indices = cv2.dnn.NMSBoxes(all_boxes, all_scores, conf_threshold, iou_threshold)
    results = []
    if len(indices) > 0:
        for idx in indices.flatten():
            results.append({
                "box": all_boxes[idx],
                "score": all_scores[idx],
                "class_id": all_cids[idx],
                "mask_raw": sigmoid(np.dot(proto, all_coeffs[idx])),
            })
    return results


def draw_seg(img, results):
    h, w = img.shape[:2]
    gain = min(640 / h, 640 / w)
    pad_w, pad_h = (640 - w * gain) / 2, (640 - h * gain) / 2
    rng = np.random.default_rng(42)
    palette = rng.integers(40, 255, size=(81, 3), dtype=np.uint8)
    overlay = np.zeros_like(img, dtype=np.uint8)
    for res in results:
        x1, y1, x2, y2 = res["box"]
        color = palette[res["class_id"] % 81].tolist()
        cv2.rectangle(
            img,
            (int((x1 - pad_w) / gain), int((y1 - pad_h) / gain)),
            (int((x2 - pad_w) / gain), int((y2 - pad_h) / gain)),
            color, 2,
        )
        mask_full = cv2.resize(res["mask_raw"], (640, 640), interpolation=cv2.INTER_LINEAR)
        box_mask = np.zeros((640, 640), dtype=bool)
        ix1, iy1, ix2, iy2 = [max(0, min(640, int(round(v)))) for v in (x1, y1, x2, y2)]
        box_mask[iy1:iy2, ix1:ix2] = True
        mf = (mask_full > 0.5) & box_mask
        mf = mf[int(round(pad_h)):int(round(640 - pad_h)), int(round(pad_w)):int(round(640 - pad_w))]
        if mf.size > 0:
            m_res = cv2.resize(mf.astype(np.uint8), (w, h), interpolation=cv2.INTER_NEAREST)
            overlay[m_res > 0] = color
    return cv2.addWeighted(img, 0.6, overlay, 0.4, 0)


def main():
    base_dir = os.path.dirname(os.path.abspath(__file__))
    sys.path.insert(0, os.path.normpath(os.path.join(base_dir, "../../../../../utils/py_utils/deploy")))
    from pybsnn_paths import resolve_model_dir, resolve_prebuild_asset

    default_parts = [
        resolve_model_dir(base_dir, "yolov9c-seg_part1"),
        resolve_model_dir(base_dir, "yolov9c-seg_part2"),
    ]
    parser = argparse.ArgumentParser(description="YOLOv9 Official Multi-Part PyBSNN Seg Demo")
    parser.add_argument("--models", default=",".join(default_parts), help="Comma-separated model part dirs")
    parser.add_argument("--image", default=resolve_prebuild_asset(base_dir, "bus.jpg"))
    parser.add_argument("--output", default="pybsnn_seg_result.jpg")
    args = parser.parse_args()

    model_dirs = [m.strip() for m in args.models.split(",") if m.strip()]
    print(f"Running YOLOv9 Official Seg Demo ({len(model_dirs)} parts)...\nModels: {model_dirs}\nImage: {args.image}")

    img = cv2.imread(args.image)
    if img is None:
        sys.exit(1)

    pipe = BSNNStitchedPipeline(model_dirs)
    inp = letterbox_rgb_chw(img)
    _ = pipe.inference(inp)
    t0 = time.perf_counter()
    raw_outputs = pipe.inference(inp)
    print(f"-> bsnn model inference time : {(time.perf_counter() - t0) * 1000.0:.3f} ms")

    results = decode_seg(raw_outputs)
    vis = draw_seg(img.copy(), results)
    cv2.imwrite(args.output, vis)
    print(f"Detected {len(results)} objects with masks. Saved to {args.output}")


if __name__ == "__main__":
    main()
