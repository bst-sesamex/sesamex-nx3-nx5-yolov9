/*******************************************************************************
 * Copyright(c) Black Sesame Technologies Inc., All right reserved.
 *
 * YOLOv8 / YOLOv9 BSNNRT (libbsnnrt) C++ inference & benchmark demo for C1200.
 * Supports: det, seg, pose, cls, and multi-part stitched models (-m p1,p2[,p3]).
 *******************************************************************************/

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <iomanip>
#include <iostream>
#include <memory>
#include <numeric>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

#include <opencv2/opencv.hpp>

#include "bsnn_model_load.h"
#include "image_process.h"

using namespace std;

namespace {

std::vector<std::string> split_comma(const std::string& s) {
    std::vector<std::string> parts;
    std::stringstream ss(s);
    std::string item;
    while (std::getline(ss, item, ',')) {
        if (!item.empty()) parts.push_back(item);
    }
    return parts;
}

inline float attr_scale0(const bsnn_tensor_attr& a) {
    if (a.quant == nullptr || a.quant->channel_count <= 0) return 1.0f;
    return a.quant->quant_infos[0].scale;
}

inline std::string attr_key(const bsnn_tensor_attr& a) {
    if (a.tensor_name != nullptr && a.tensor_name[0] != '\0') return std::string(a.tensor_name);
    if (a.name != nullptr && a.name[0] != '\0') return std::string(a.name);
    return {};
}

inline int8_t clamp_i8(float v) {
    long q = std::lround(v);
    if (q < -128) return -128;
    if (q > 127) return 127;
    return static_cast<int8_t>(q);
}

inline int16_t clamp_i16(float v) {
    long q = std::lround(v);
    if (q < -32768) return -32768;
    if (q > 32767) return 32767;
    return static_cast<int16_t>(q);
}

bool transfer_dwh_tensor(const bsnn_tensor_attr& src_attr, const void* src_ptr,
                         const bsnn_tensor_attr& dst_attr, void* dst_ptr) {
    if (src_ptr == nullptr || dst_ptr == nullptr) return false;
    const float s_src = attr_scale0(src_attr);
    const float s_dst = attr_scale0(dst_attr);
    const int src_ch_cnt = src_attr.quant ? src_attr.quant->channel_count : 1;
    const int dst_ch_cnt = dst_attr.quant ? dst_attr.quant->channel_count : 1;

    // Fast path: identical binary layout, dtype, and scale
    if (src_attr.dtype == dst_attr.dtype &&
        src_attr.size == dst_attr.size &&
        src_attr.pitches[0] == dst_attr.pitches[0] &&
        src_ch_cnt == 1 && dst_ch_cnt == 1 &&
        std::fabs(s_src - s_dst) <= 1e-12f) {
        std::memcpy(dst_ptr, src_ptr, dst_attr.size);
        return true;
    }

    const int C = static_cast<int>(dst_attr.dims[0]);
    const int W = static_cast<int>(dst_attr.dims[1]);
    const int H = static_cast<int>(dst_attr.dims[2]);
    if (static_cast<int>(src_attr.dims[0]) != C ||
        static_cast<int>(src_attr.dims[1]) != W ||
        static_cast<int>(src_attr.dims[2]) != H) {
        std::cerr << "transfer_dwh_tensor: shape mismatch src=("
                  << src_attr.dims[0] << "," << src_attr.dims[1] << "," << src_attr.dims[2]
                  << ") dst=("
                  << C << "," << W << "," << H << ")" << std::endl;
        return false;
    }

    const int src_pitch = std::max(C, static_cast<int>(src_attr.pitches[0]));
    const int dst_pitch = std::max(C, static_cast<int>(dst_attr.pitches[0]));
    const int hw = W * H;
    const float ratio = (s_dst > 0.0f) ? (s_src / s_dst) : 1.0f;

    if (dst_pitch > C) {
        std::memset(dst_ptr, 0, dst_attr.size);
    }

    if (src_attr.dtype == BSNN_TENSOR_INT8 && dst_attr.dtype == BSNN_TENSOR_INT8) {
        const int8_t* s = static_cast<const int8_t*>(src_ptr);
        int8_t* d = static_cast<int8_t*>(dst_ptr);
        if (std::fabs(ratio - 1.0f) <= 1e-7f) {
            for (int p = 0; p < hw; ++p) {
                std::memcpy(d + static_cast<size_t>(p) * dst_pitch,
                            s + static_cast<size_t>(p) * src_pitch, C);
            }
        } else {
            for (int p = 0; p < hw; ++p) {
                const int8_t* sp = s + static_cast<size_t>(p) * src_pitch;
                int8_t* dp = d + static_cast<size_t>(p) * dst_pitch;
                for (int c = 0; c < C; ++c) {
                    dp[c] = clamp_i8(sp[c] * ratio);
                }
            }
        }
        return true;
    }
    if (src_attr.dtype == BSNN_TENSOR_INT16 && dst_attr.dtype == BSNN_TENSOR_INT8) {
        const int16_t* s = static_cast<const int16_t*>(src_ptr);
        int8_t* d = static_cast<int8_t*>(dst_ptr);
        for (int p = 0; p < hw; ++p) {
            const int16_t* sp = s + static_cast<size_t>(p) * src_pitch;
            int8_t* dp = d + static_cast<size_t>(p) * dst_pitch;
            for (int c = 0; c < C; ++c) {
                dp[c] = clamp_i8(sp[c] * ratio);
            }
        }
        return true;
    }
    if (src_attr.dtype == BSNN_TENSOR_INT8 && dst_attr.dtype == BSNN_TENSOR_INT16) {
        const int8_t* s = static_cast<const int8_t*>(src_ptr);
        int16_t* d = static_cast<int16_t*>(dst_ptr);
        for (int p = 0; p < hw; ++p) {
            const int8_t* sp = s + static_cast<size_t>(p) * src_pitch;
            int16_t* dp = d + static_cast<size_t>(p) * dst_pitch;
            for (int c = 0; c < C; ++c) {
                dp[c] = clamp_i16(sp[c] * ratio);
            }
        }
        return true;
    }
    if (src_attr.dtype == BSNN_TENSOR_INT16 && dst_attr.dtype == BSNN_TENSOR_INT16) {
        const int16_t* s = static_cast<const int16_t*>(src_ptr);
        int16_t* d = static_cast<int16_t*>(dst_ptr);
        for (int p = 0; p < hw; ++p) {
            const int16_t* sp = s + static_cast<size_t>(p) * src_pitch;
            int16_t* dp = d + static_cast<size_t>(p) * dst_pitch;
            for (int c = 0; c < C; ++c) {
                dp[c] = clamp_i16(sp[c] * ratio);
            }
        }
        return true;
    }

    std::cerr << "transfer_dwh_tensor: unsupported dtype pair ("
              << src_attr.dtype << " -> " << dst_attr.dtype << ")" << std::endl;
    return false;
}

struct RouteLink {
    size_t src_stage = 0;
    size_t src_out_idx = 0;
    size_t dst_in_idx = 0;
};

class BSNN_PIPELINE {
public:
    bool Init(const std::vector<std::string>& model_paths, bool quiet) {
        models_.clear();
        routes_.clear();
        if (model_paths.empty()) return false;

        for (const auto& p : model_paths) {
            auto m = std::make_unique<BSNN_MODEL>(p, quiet);
            if (!m->model_init_succ_) {
                std::cerr << "Error: Failed to initialize model stage: " << p << std::endl;
                return false;
            }
            models_.push_back(std::move(m));
        }

        // Build tensor routing table for stages 1..N-1 by matching tensor_name
        routes_.resize(models_.size());
        std::unordered_map<std::string, std::pair<size_t, size_t>> available;
        auto register_outputs = [&](size_t stage) {
            const auto& outs = models_[stage]->OutputAttrs();
            for (size_t oi = 0; oi < outs.size(); ++oi) {
                std::string k = attr_key(outs[oi]);
                if (!k.empty()) available[k] = {stage, oi};
            }
        };

        register_outputs(0);
        for (size_t s = 1; s < models_.size(); ++s) {
            const auto& ins = models_[s]->InputAttrs();
            for (size_t ii = 0; ii < ins.size(); ++ii) {
                std::string k = attr_key(ins[ii]);
                auto it = available.find(k);
                if (it == available.end()) {
                    // Positional fallback if single previous stage has matching count
                    if (models_[s - 1]->OutputAttrs().size() == ins.size()) {
                        routes_[s].push_back(RouteLink{s - 1, ii, ii});
                    } else {
                        std::cerr << "Error: Stage " << s << " input[" << ii << "] ('" << k
                                  << "') not found in previous stage outputs." << std::endl;
                        return false;
                    }
                } else {
                    routes_[s].push_back(RouteLink{it->second.first, it->second.second, ii});
                }
            }
            register_outputs(s);
        }
        return true;
    }

    const bsnn_tensor_attr& PrimaryInputAttr() const { return models_[0]->InputAttrs()[0]; }
    void* PrimaryInputData() { return models_[0]->InputData(0); }
    const std::vector<bsnn_tensor_attr>& FinalOutputAttrs() const {
        return models_.back()->OutputAttrs();
    }
    std::vector<const void*> FinalOutputData() const {
        return models_.back()->AllOutputData();
    }
    size_t StageCount() const { return models_.size(); }

    bool Run(double& npu_ms, double& stitch_ms) {
        npu_ms = 0.0;
        stitch_ms = 0.0;
        Timer t;

        for (size_t s = 0; s < models_.size(); ++s) {
            if (s > 0) {
                t.reset();
                const auto& dst_ins = models_[s]->InputAttrs();
                for (const auto& link : routes_[s]) {
                    const auto& src_attr = models_[link.src_stage]->OutputAttrs()[link.src_out_idx];
                    const void* src_ptr  = models_[link.src_stage]->OutputData(link.src_out_idx);
                    const auto& dst_attr = dst_ins[link.dst_in_idx];
                    void* dst_ptr        = models_[s]->InputData(link.dst_in_idx);
                    if (!transfer_dwh_tensor(src_attr, src_ptr, dst_attr, dst_ptr)) {
                        return false;
                    }
                }
                stitch_ms += t.elapsed_micro() / 1000.0;
            }

            t.reset();
            if (!models_[s]->RunPrepared()) return false;
            npu_ms += t.elapsed_micro() / 1000.0;
        }
        return true;
    }

private:
    std::vector<std::unique_ptr<BSNN_MODEL>> models_;
    std::vector<std::vector<RouteLink>> routes_;
};

struct RunTiming {
    double preprocess_ms = 0.0;
    double npu_ms = 0.0;
    double stitch_ms = 0.0;
    double infer_total_ms = 0.0;
    double postprocess_ms = 0.0;
    double e2e_ms = 0.0;
    int num_objects = 0;
    int top1_cls = -1;
    float top1_conf = 0.0f;
};

struct Stats {
    double mean = 0.0;
    double median = 0.0;
    double min_v = 0.0;
    double max_v = 0.0;
    double std_v = 0.0;
};

Stats compute_stats(std::vector<double> vals) {
    Stats st;
    if (vals.empty()) return st;
    std::sort(vals.begin(), vals.end());
    st.min_v = vals.front();
    st.max_v = vals.back();
    size_t n = vals.size();
    st.median = (n % 2 == 1) ? vals[n / 2] : 0.5 * (vals[n / 2 - 1] + vals[n / 2]);
    double sum = std::accumulate(vals.begin(), vals.end(), 0.0);
    st.mean = sum / n;
    double var = 0.0;
    for (double v : vals) var += (v - st.mean) * (v - st.mean);
    st.std_v = std::sqrt(var / n);
    return st;
}

void print_usage(const char* prog) {
    cout << "Usage: " << prog << " [options]\n"
         << "Options:\n"
         << "  -i <path>            Input image path (default: ./bus.jpg)\n"
         << "  -m <p1[,p2[,p3]]>    Model dir/.meta path(s), comma-separated for split models\n"
         << "  -o <path|none>       Output visualization image path (default: none)\n"
         << "  -t, --type <type>    Task type: det | seg | pose | cls (default: det)\n"
         << "  -w, --warmup <W>     Warmup iterations before timing (default: 0)\n"
         << "  -n, --num-runs <N>   Timed iterations (default: 1)\n"
         << "  -q, --quiet          Suppress per-run verbose logs\n"
         << "  -v, --verbose        Show detailed output\n"
         << "  -h, --help           Show this help\n";
}

} // namespace

int main(int argc, char* argv[]) {
    std::string in_image_path = "./bus.jpg";
    std::string model_paths_arg = "./model";
    std::string out_image_path = "";
    std::string infer_flag = "det";
    int warmup_runs = 0;
    int num_runs = 1;
    bool quiet = false;
    bool verbose_explicit = false;
    bool fused_output = true;

    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "-i") == 0 && i + 1 < argc) {
            in_image_path = argv[++i];
        } else if (strcmp(argv[i], "-m") == 0 && i + 1 < argc) {
            model_paths_arg = argv[++i];
        } else if (strcmp(argv[i], "-o") == 0 && i + 1 < argc) {
            out_image_path = argv[++i];
            if (out_image_path == "none" || out_image_path == "NONE") out_image_path.clear();
        } else if ((strcmp(argv[i], "-t") == 0 || strcmp(argv[i], "--type") == 0) && i + 1 < argc) {
            infer_flag = argv[++i];
        } else if ((strcmp(argv[i], "-w") == 0 || strcmp(argv[i], "--warmup") == 0) && i + 1 < argc) {
            warmup_runs = std::max(0, atoi(argv[++i]));
        } else if ((strcmp(argv[i], "-n") == 0 || strcmp(argv[i], "--num-runs") == 0) && i + 1 < argc) {
            num_runs = std::max(1, atoi(argv[++i]));
        } else if (strcmp(argv[i], "-q") == 0 || strcmp(argv[i], "--quiet") == 0) {
            quiet = true;
        } else if (strcmp(argv[i], "-v") == 0 || strcmp(argv[i], "--verbose") == 0) {
            verbose_explicit = true;
            quiet = false;
        } else if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            print_usage(argv[0]);
            return 0;
        }
    }

    if (argc > 1 && argv[1][0] != '-') {
        in_image_path = argv[1];
        if (argc >= 3) model_paths_arg = argv[2];
    }

    InferenceType infer_type = INFER_DET;
    if (infer_flag == "seg" || infer_flag == "SEG") {
        infer_type = INFER_SEG;
        infer_flag = "seg";
    } else if (infer_flag == "pose" || infer_flag == "POSE") {
        infer_type = INFER_POSE;
        infer_flag = "pose";
    } else if (infer_flag == "cls" || infer_flag == "CLS") {
        infer_type = INFER_CLS;
        infer_flag = "cls";
    } else {
        infer_type = INFER_DET;
        infer_flag = "det";
    }

    std::vector<std::string> model_paths = split_comma(model_paths_arg);
    BSNN_PIPELINE pipeline;
    if (!pipeline.Init(model_paths, quiet)) {
        cerr << "Error: Pipeline initialization failed" << endl;
        return -1;
    }

    cv::Mat orig_img = cv::imread(in_image_path);
    if (orig_img.empty()) {
        cerr << "Error: Failed to load image: " << in_image_path << endl;
        return -1;
    }

    const bsnn_tensor_attr& in_attr = pipeline.PrimaryInputAttr();
    const int model_w = static_cast<int>(in_attr.dims[0]);
    const int model_h = static_cast<int>(in_attr.dims[1]);

    // Auto-detect non-fused 6-head det models
    if (infer_type == INFER_DET && pipeline.FinalOutputAttrs().size() == 6) {
        fused_output = false;
    }

    auto execute_once = [&](RunTiming& timing, std::vector<ObjInfo>& objects,
                            std::vector<ClsResult>& cls_topk, bool log_detail) -> bool {
        Timer t;
        cv::Mat prep_bgr, prep_rgb;

        // 1. Preprocess + RGB planar packing
        t.reset();
        if (infer_type == INFER_CLS) {
            preprocess_cls(orig_img, prep_bgr, model_w, model_h);
        } else {
            preprocess(orig_img, prep_bgr, model_w, model_h);
        }
        cv::cvtColor(prep_bgr, prep_rgb, cv::COLOR_BGR2RGB);
        if (!pack_rgb_to_bsnn_input(prep_rgb, in_attr, pipeline.PrimaryInputData())) {
            return false;
        }
        timing.preprocess_ms = t.elapsed_micro() / 1000.0;

        // 2. NPU inference (+ optional inter-stage stitching)
        if (!pipeline.Run(timing.npu_ms, timing.stitch_ms)) {
            return false;
        }
        timing.infer_total_ms = timing.npu_ms + timing.stitch_ms;

        // 3. Postprocess
        t.reset();
        const auto& out_attrs = pipeline.FinalOutputAttrs();
        auto out_data = pipeline.FinalOutputData();
        objects.clear();
        cls_topk.clear();

        if (infer_type == INFER_CLS) {
            yolov8_cls_postprocess(out_attrs, out_data, cls_topk, 5);
            timing.num_objects = static_cast<int>(cls_topk.size());
            if (!cls_topk.empty()) {
                timing.top1_cls = cls_topk[0].class_id;
                timing.top1_conf = cls_topk[0].score;
            }
        } else {
            yolov8_postprocess(in_attr, out_attrs, out_data, objects, fused_output, infer_type, log_detail);
            timing.num_objects = static_cast<int>(objects.size());
        }
        timing.postprocess_ms = t.elapsed_micro() / 1000.0;
        timing.e2e_ms = timing.preprocess_ms + timing.infer_total_ms + timing.postprocess_ms;
        return true;
    };

    std::vector<ObjInfo> last_objects;
    std::vector<ClsResult> last_cls;

    // Warmup iterations
    for (int w = 0; w < warmup_runs; ++w) {
        RunTiming dummy;
        if (!execute_once(dummy, last_objects, last_cls, false)) {
            cerr << "Error: Warmup run " << (w + 1) << " failed" << endl;
            return -1;
        }
    }

    // Timed iterations
    std::vector<RunTiming> timings;
    timings.reserve(num_runs);
    const bool log_each = !quiet && (num_runs == 1 || verbose_explicit);

    for (int r = 0; r < num_runs; ++r) {
        RunTiming rt;
        if (!execute_once(rt, last_objects, last_cls, log_each)) {
            cerr << "Error: Timed run " << (r + 1) << " failed" << endl;
            return -1;
        }
        timings.push_back(rt);
        if (log_each) {
            printf("[Run %d/%d] prep=%.2f ms | npu=%.2f ms (%.2f FPS) | stitch=%.2f ms | post=%.2f ms | e2e=%.2f ms | objs=%d\n",
                   r + 1, num_runs, rt.preprocess_ms, rt.npu_ms,
                   rt.npu_ms > 0 ? 1000.0 / rt.npu_ms : 0.0,
                   rt.stitch_ms, rt.postprocess_ms, rt.e2e_ms, rt.num_objects);
        }
    }

    if (!quiet) {
        if (infer_type == INFER_CLS) {
            cout << "-> Top-5 classes:" << endl;
            for (size_t i = 0; i < last_cls.size(); ++i) {
                printf("   [%zu] class_id=%d  score=%.4f\n", i, last_cls[i].class_id, last_cls[i].score);
            }
        } else {
            cout << "-> Objects detected: " << last_objects.size() << endl;
            for (size_t i = 0; i < last_objects.size(); ++i) {
                printf("   [%zu] class=%d  score=%.4f  bbox=(%.1f, %.1f, %.1f, %.1f)\n",
                       i, last_objects[i].classId, last_objects[i].score,
                       last_objects[i].x1, last_objects[i].y1, last_objects[i].x2, last_objects[i].y2);
            }
        }
    }

    // Optional visualization on final output
    if (!out_image_path.empty() && infer_type != INFER_CLS) {
        cv::Mat vis = orig_img.clone();
        if (infer_type == INFER_SEG) {
            cv::Mat proto;
            int proto_w = 0, proto_h = 0;
            if (build_proto(pipeline.FinalOutputAttrs(), pipeline.FinalOutputData(),
                            6, proto, proto_w, proto_h)) {
                draw_seg(vis, last_objects, proto, proto_w, proto_h,
                         orig_img.cols, orig_img.rows, model_w, model_h);
            }
            draw_bboxes(vis, last_objects, model_w, model_h);
        } else if (infer_type == INFER_POSE) {
            draw_pose(vis, last_objects, orig_img.cols, orig_img.rows, model_w, model_h, !quiet);
        } else {
            draw_bboxes(vis, last_objects, model_w, model_h);
        }
        cv::imwrite(out_image_path, vis);
        if (!quiet) cout << "-> Saved result to: " << out_image_path << endl;
    }

    // Aggregate stats
    std::vector<double> v_prep, v_npu, v_stitch, v_infer, v_post, v_e2e;
    v_prep.reserve(num_runs);
    v_npu.reserve(num_runs);
    v_stitch.reserve(num_runs);
    v_infer.reserve(num_runs);
    v_post.reserve(num_runs);
    v_e2e.reserve(num_runs);
    for (const auto& t : timings) {
        v_prep.push_back(t.preprocess_ms);
        v_npu.push_back(t.npu_ms);
        v_stitch.push_back(t.stitch_ms);
        v_infer.push_back(t.infer_total_ms);
        v_post.push_back(t.postprocess_ms);
        v_e2e.push_back(t.e2e_ms);
    }

    Stats s_prep   = compute_stats(v_prep);
    Stats s_npu    = compute_stats(v_npu);
    Stats s_stitch = compute_stats(v_stitch);
    Stats s_infer  = compute_stats(v_infer);
    Stats s_post   = compute_stats(v_post);
    Stats s_e2e    = compute_stats(v_e2e);

    double npu_fps_mean   = s_npu.mean   > 0.0 ? 1000.0 / s_npu.mean   : 0.0;
    double npu_fps_med    = s_npu.median > 0.0 ? 1000.0 / s_npu.median : 0.0;
    double infer_fps_mean = s_infer.mean > 0.0 ? 1000.0 / s_infer.mean : 0.0;
    double e2e_fps_mean   = s_e2e.mean   > 0.0 ? 1000.0 / s_e2e.mean   : 0.0;

    printf("BENCH_SUMMARY type=%s stages=%zu warmup=%d runs=%d "
           "prep_mean_ms=%.3f npu_mean_ms=%.3f npu_med_ms=%.3f npu_min_ms=%.3f npu_max_ms=%.3f npu_fps_mean=%.2f npu_fps_med=%.2f "
           "stitch_mean_ms=%.3f infer_mean_ms=%.3f infer_fps_mean=%.2f "
           "post_mean_ms=%.3f e2e_mean_ms=%.3f e2e_fps_mean=%.2f "
           "objects=%d top1_cls=%d top1_conf=%.4f\n",
           infer_flag.c_str(), pipeline.StageCount(), warmup_runs, num_runs,
           s_prep.mean, s_npu.mean, s_npu.median, s_npu.min_v, s_npu.max_v, npu_fps_mean, npu_fps_med,
           s_stitch.mean, s_infer.mean, infer_fps_mean,
           s_post.mean, s_e2e.mean, e2e_fps_mean,
           timings.back().num_objects, timings.back().top1_cls, timings.back().top1_conf);

    printf("-> bsnn model inference time : %.3f ms\n", s_npu.median);
    printf("SUCCESS\n");
    return 0;
}
