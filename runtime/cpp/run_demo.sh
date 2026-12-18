#!/bin/sh
set -e

SCRIPT_DIR=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
cd "$SCRIPT_DIR"

detect_platform() {
    if [ -n "${BST_PLATFORM:-}" ]; then
        echo "$BST_PLATFORM" | tr '[:upper:]' '[:lower:]'
        return
    fi
    _info=""
    for _f in /proc/device-tree/compatible /proc/device-tree/model /etc/os-release; do
        [ -r "$_f" ] && _info="$_info $(tr '\000' ' ' < "$_f" 2>/dev/null || true)"
    done
    _info="$_info $(uname -a 2>/dev/null || true)"
    case "$(printf '%s' "$_info" | tr '[:upper:]' '[:lower:]')" in
        *a1000*) echo "a1000" ;;
        *)       echo "c1200" ;;
    esac
}

PLATFORM=""
if [ "${1:-}" = "a1000" ] || [ "${1:-}" = "-A1000" ] || [ "${1:-}" = "-a1000" ]; then
    PLATFORM="a1000"; shift
elif [ "${1:-}" = "c1200" ] || [ "${1:-}" = "-C1200" ] || [ "${1:-}" = "-c1200" ]; then
    PLATFORM="c1200"; shift
else
    PLATFORM=$(detect_platform)
fi

BIN=""
for cand in \
    "$SCRIPT_DIR/../prebuild/yolov9_official-$PLATFORM" \
    "$SCRIPT_DIR/yolov9_official-$PLATFORM" \
    "$SCRIPT_DIR/build-$PLATFORM/yolov9_official"; do
    if [ -x "$cand" ]; then
        BIN="$cand"
        break
    fi
done
if [ -z "$BIN" ]; then
    echo "yolov9_official-$PLATFORM binary not found. Run ./build.sh $PLATFORM in SDK container first." >&2
    exit 1
fi

MODEL_ROOT="$SCRIPT_DIR/../../model/$PLATFORM"
IMG="$SCRIPT_DIR/../../test_data/bus.jpg"
mkdir -p "$SCRIPT_DIR/output"

echo "============== Running YOLOv9-Official Det (yolov9t, 2-part, $PLATFORM) =============="
"$BIN" -i "$IMG" -m "$MODEL_ROOT/yolov9t_part1-$PLATFORM,$MODEL_ROOT/yolov9t_part2-$PLATFORM" -o "$SCRIPT_DIR/output/bus_det.jpg" -t det -w 3 -n 10

echo "============== Running YOLOv9-Official Seg (yolov9c-seg, 2-part, $PLATFORM) =============="
"$BIN" -i "$IMG" -m "$MODEL_ROOT/yolov9c-seg_part1-$PLATFORM,$MODEL_ROOT/yolov9c-seg_part2-$PLATFORM" -o "$SCRIPT_DIR/output/bus_seg.jpg" -t seg -w 3 -n 10
