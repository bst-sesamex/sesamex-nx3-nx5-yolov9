import glob
import json
import os
import time

import cv2
import numpy as np
from pybsnn import BSNNLite


def sigmoid(x):
    return 1.0 / (1.0 + np.exp(-x))


def softmax(x, axis=-1):
    e_x = np.exp(x - np.max(x, axis=axis, keepdims=True))
    return e_x / (e_x.sum(axis=axis, keepdims=True) + 1e-6)


def _load_meta_io(model_dir):
    metas = sorted(glob.glob(os.path.join(model_dir, "*.meta")))
    if not metas:
        raise FileNotFoundError(f"No .meta found in {model_dir}")
    with open(metas[0], "r", encoding="utf-8") as f:
        meta = json.load(f)

    def _parse(section):
        specs = []
        for i in range(int(section.get("num", 0))):
            t = section[f"tensor_{i}"]
            scales = t.get("dequant_scale") or [1.0]
            specs.append({
                "name": t.get("tensor_name") or t.get("name"),
                "dtype": t.get("dtype", "INT8"),
                "dorder": t.get("dorder", "DWH"),
                "size": [int(v) for v in t["Dim"]["size"]],
                "pitch": [int(v) for v in t["Dim"]["pitch"]],
                "scale": float(scales[0]),
            })
        return specs

    return _parse(meta["in_tensors"]), _parse(meta["out_tensors"])


def _pack_intermediate(arr_f32, spec):
    """Requantize a float32 HWC tensor into a BSNN DWH padded uint8 byte buffer."""
    c, w, h = spec["size"][0], spec["size"][1], spec["size"][2]
    pc = max(c, spec["pitch"][0])
    scale = spec["scale"] if spec["scale"] > 0 else 1.0
    dtype_str = spec["dtype"]

    arr = np.asarray(arr_f32, dtype=np.float32)
    if arr.shape != (h, w, c):
        arr = arr.reshape(h, w, c)

    if dtype_str == "INT16":
        q = np.clip(np.round(arr / scale), -32768, 32767).astype(np.int16)
        if pc > c:
            buf = np.zeros((h, w, pc), dtype=np.int16)
            buf[:, :, :c] = q
            q = buf
        return np.ascontiguousarray(q).view(np.uint8).ravel()
    elif dtype_str == "UINT8":
        q = np.clip(np.round(arr / scale), 0, 255).astype(np.uint8)
        if pc > c:
            buf = np.zeros((h, w, pc), dtype=np.uint8)
            buf[:, :, :c] = q
            q = buf
        return np.ascontiguousarray(q).ravel()
    else:
        q = np.clip(np.round(arr / scale), -128, 127).astype(np.int8)
        if pc > c:
            buf = np.zeros((h, w, pc), dtype=np.int8)
            buf[:, :, :c] = q
            q = buf
        return np.ascontiguousarray(q).view(np.uint8).ravel()


class BSNNStitchedPipeline:
    """Multi-part BSNNLite pipeline with automatic tensor_name skip-connection routing."""

    def __init__(self, model_dirs):
        self.model_dirs = list(model_dirs)
        self.models = []
        self.in_specs = []
        self.out_specs = []
        for d in self.model_dirs:
            ins, outs = _load_meta_io(d)
            self.in_specs.append(ins)
            self.out_specs.append(outs)
            self.models.append(BSNNLite(d))

    def inference(self, primary_input):
        available = {}
        last_outputs = None
        for idx, model in enumerate(self.models):
            if idx == 0:
                stage_inputs = [primary_input]
            else:
                stage_inputs = []
                for spec in self.in_specs[idx]:
                    tname = spec["name"]
                    if tname not in available:
                        raise KeyError(f"Stage {idx} input {tname!r} not found in {list(available.keys())}")
                    stage_inputs.append(_pack_intermediate(available[tname], spec))
            last_outputs = model.inference(stage_inputs)
            for out_spec, out_arr in zip(self.out_specs[idx], last_outputs):
                available[out_spec["name"]] = out_arr
        return last_outputs


def letterbox_rgb_chw(img, input_size=(640, 640)):
    h, w = img.shape[:2]
    r = min(input_size[0] / h, input_size[1] / w)
    sw, sh = int(round(w * r)), int(round(h * r))
    dw, dh = (input_size[1] - sw) / 2, (input_size[0] - sh) / 2
    inter = cv2.resize(img, (sw, sh), interpolation=cv2.INTER_LINEAR)
    padded = cv2.copyMakeBorder(
        inter,
        int(round(dh - 0.1)), int(round(dh + 0.1)),
        int(round(dw - 0.1)), int(round(dw + 0.1)),
        cv2.BORDER_CONSTANT, value=(114, 114, 114),
    )
    return np.ascontiguousarray(cv2.cvtColor(padded, cv2.COLOR_BGR2RGB).transpose(2, 0, 1), dtype=np.uint8)


def decode_det(raw_outputs, conf_threshold=0.25, iou_threshold=0.45):
    strides = [8, 16, 32]
    dfl_conv = np.arange(16, dtype=np.float32)
    all_boxes, all_scores, all_cids = [], [], []
    for i, stride in enumerate(strides):
        out = raw_outputs[i]
        reg, cls = out[:, :, :64], out[:, :, 64:]
        probs = sigmoid(cls)
        ys, xs = np.where(np.max(probs, axis=-1) > conf_threshold)
        for y, x in zip(ys, xs):
            ltrb = np.dot(softmax(reg[y, x].reshape(4, 16), axis=1), dfl_conv)
            gx, gy = x + 0.5, y + 0.5
            all_boxes.append([(gx - ltrb[0]) * stride, (gy - ltrb[1]) * stride,
                              (gx + ltrb[2]) * stride, (gy + ltrb[3]) * stride])
            all_scores.append(float(np.max(probs[y, x])))
            all_cids.append(int(np.argmax(probs[y, x])))
    if not all_boxes:
        return []
    indices = cv2.dnn.NMSBoxes(all_boxes, all_scores, conf_threshold, iou_threshold)
    results = []
    if len(indices) > 0:
        for idx in indices.flatten():
            results.append({"box": all_boxes[idx], "score": all_scores[idx], "class_id": all_cids[idx]})
    return results


def draw_det(img, results):
    h, w = img.shape[:2]
    gain = min(640 / h, 640 / w)
    pad_w, pad_h = (640 - w * gain) / 2, (640 - h * gain) / 2
    for res in results:
        x1, y1, x2, y2 = res["box"]
        x1, y1 = int((x1 - pad_w) / gain), int((y1 - pad_h) / gain)
        x2, y2 = int((x2 - pad_w) / gain), int((y2 - pad_h) / gain)
        cv2.rectangle(img, (x1, y1), (x2, y2), (0, 255, 0), 2)
        label = f"class {res['class_id']} {res['score']:.2f}"
        cv2.putText(img, label, (x1, max(15, y1 - 8)), cv2.FONT_HERSHEY_SIMPLEX, 0.5, (0, 255, 0), 2)
    return img
