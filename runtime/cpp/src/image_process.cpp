#include "image_process.h"
#include "coco_info.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <limits>
#include <numeric>
#include <sstream>
#include <vector>

using namespace std;

namespace {

inline float normal_sigmoid(float x) {
    return 1.0f / (1.0f + std::exp(-x));
}

inline float inverse_normal_sigmoid(float y) {
    return -std::log(1.0f / y - 1.0f);
}

inline float get_scale(const bsnn_tensor_attr& attr, int ch) {
    if (attr.quant == nullptr || attr.quant->channel_count <= 0) {
        return 1.0f;
    }
    int idx = (ch >= 0 && ch < attr.quant->channel_count) ? ch : 0;
    return attr.quant->quant_infos[idx].scale;
}

inline float read_elem_as_float(const void* base, bsnn_tensor_dtype dtype, size_t elem_idx) {
    switch (dtype) {
        case BSNN_TENSOR_INT8:
            return static_cast<float>(static_cast<const int8_t*>(base)[elem_idx]);
        case BSNN_TENSOR_INT16:
            return static_cast<float>(static_cast<const int16_t*>(base)[elem_idx]);
        case BSNN_TENSOR_UINT8:
            return static_cast<float>(static_cast<const uint8_t*>(base)[elem_idx]);
        case BSNN_TENSOR_UINT16:
            return static_cast<float>(static_cast<const uint16_t*>(base)[elem_idx]);
        case BSNN_TENSOR_FP32:
            return static_cast<const float*>(base)[elem_idx];
        default:
            return static_cast<float>(static_cast<const int8_t*>(base)[elem_idx]);
    }
}

inline int effective_d_pitch(const bsnn_tensor_attr& attr) {
    int c = static_cast<int>(attr.dims[0]);
    int p = static_cast<int>(attr.pitches[0]);
    return (p >= c) ? p : c;
}

inline void calc_gain_pad(int orig_w, int orig_h, int model_w, int model_h,
                          float& gain, float& pad_w, float& pad_h) {
    gain = std::min(model_w * 1.0f / orig_w, model_h * 1.0f / orig_h);
    pad_w = (model_w - orig_w * gain) * 0.5f;
    pad_h = (model_h - orig_h * gain) * 0.5f;
}

inline cv::Scalar darker(const cv::Scalar& c, double factor = 0.8) {
    return cv::Scalar(std::max(0.0, c[0] * factor),
                      std::max(0.0, c[1] * factor),
                      std::max(0.0, c[2] * factor));
}

inline void letterbox_params(int orig_w, int orig_h, int model_w, int model_h,
                             int& resize_w, int& resize_h, int& pad_left, int& pad_top) {
    double r = std::min(model_w / static_cast<double>(orig_w),
                        model_h / static_cast<double>(orig_h));
    resize_w = static_cast<int>(std::round(orig_w * r));
    resize_h = static_cast<int>(std::round(orig_h * r));
    double dw = (model_w - resize_w) / 2.0;
    double dh = (model_h - resize_h) / 2.0;
    pad_left = std::max(0, static_cast<int>(std::round(dw - 0.1)));
    pad_top  = std::max(0, static_cast<int>(std::round(dh - 0.1)));
}

} // namespace

void preprocess(const cv::Mat& src, cv::Mat& dst, int target_w, int target_h) {
    double width = src.cols;
    double height = src.rows;

    if (src.cols == target_w && src.rows == target_h) {
        dst = src.clone();
        return;
    }

    double r = std::min(target_w / width, target_h / height);
    int scale_width = static_cast<int>(std::round(width * r));
    int scale_height = static_cast<int>(std::round(height * r));
    double dw = (target_w - scale_width) / 2.0;
    double dh = (target_h - scale_height) / 2.0;

    cv::resize(src, dst, cv::Size(scale_width, scale_height), 0.0, 0.0, cv::INTER_LINEAR);
    int top    = static_cast<int>(std::round(dh - 0.1));
    int bottom = static_cast<int>(std::round(dh + 0.1));
    int left   = static_cast<int>(std::round(dw - 0.1));
    int right  = static_cast<int>(std::round(dw + 0.1));

    cv::copyMakeBorder(dst, dst, top, bottom, left, right,
                       cv::BORDER_CONSTANT, cv::Scalar(114, 114, 114));
    if (dst.cols != target_w || dst.rows != target_h) {
        cv::resize(dst, dst, cv::Size(target_w, target_h), 0.0, 0.0, cv::INTER_LINEAR);
    }
}

void preprocess_cls(const cv::Mat& src, cv::Mat& dst, int target_w, int target_h) {
    int h = src.rows;
    int w = src.cols;
    int m = std::min(h, w);
    int top = (h - m) / 2;
    int left = (w - m) / 2;
    cv::Mat crop = src(cv::Rect(left, top, m, m));
    cv::resize(crop, dst, cv::Size(target_w, target_h), 0.0, 0.0, cv::INTER_LINEAR);
}

bool pack_rgb_to_bsnn_input(const cv::Mat& rgb_img, const bsnn_tensor_attr& in_attr, void* dst_buf) {
    if (rgb_img.empty() || dst_buf == nullptr) return false;
    const int w = static_cast<int>(in_attr.dims[0]);
    const int h = static_cast<int>(in_attr.dims[1]);
    const int c = static_cast<int>(in_attr.dims[2]);
    if (c != 3 || rgb_img.cols != w || rgb_img.rows != h || rgb_img.channels() != 3) {
        std::cerr << "pack_rgb_to_bsnn_input: shape mismatch img=(" << rgb_img.cols << "x"
                  << rgb_img.rows << "x" << rgb_img.channels() << ") attr=(" << w << "x" << h
                  << "x" << c << ")" << std::endl;
        return false;
    }

    const int pitch_w = std::max(w, static_cast<int>(in_attr.pitches[0]));
    const int pitch_h = std::max(h, static_cast<int>(in_attr.pitches[1]));
    const size_t required_bytes = static_cast<size_t>(c) * pitch_h * pitch_w;
    if (required_bytes > in_attr.size) {
        std::cerr << "pack_rgb_to_bsnn_input: required " << required_bytes
                  << " > attr.size " << in_attr.size << std::endl;
        return false;
    }

    cv::Mat cont = rgb_img.isContinuous() ? rgb_img : rgb_img.clone();
    const uint8_t* src = cont.data;
    uint8_t* dst = static_cast<uint8_t*>(dst_buf);
    uint8_t* plane0 = dst;
    uint8_t* plane1 = dst + static_cast<size_t>(pitch_h) * pitch_w;
    uint8_t* plane2 = dst + static_cast<size_t>(2) * pitch_h * pitch_w;

    for (int y = 0; y < h; ++y) {
        const uint8_t* row_src = src + static_cast<size_t>(y) * w * 3;
        uint8_t* r0 = plane0 + static_cast<size_t>(y) * pitch_w;
        uint8_t* r1 = plane1 + static_cast<size_t>(y) * pitch_w;
        uint8_t* r2 = plane2 + static_cast<size_t>(y) * pitch_w;
        for (int x = 0; x < w; ++x) {
            r0[x] = row_src[3 * x + 0];
            r1[x] = row_src[3 * x + 1];
            r2[x] = row_src[3 * x + 2];
        }
    }
    return true;
}

void yolov8_postprocess(const bsnn_tensor_attr& in_attr,
                        const std::vector<bsnn_tensor_attr>& output_attrs,
                        const std::vector<const void*>& output_data,
                        std::vector<ObjInfo>& det_objs,
                        bool fused_output,
                        InferenceType infer_type,
                        bool verbose) {
    det_objs.clear();
    if (output_attrs.empty() || output_attrs.size() != output_data.size()) {
        std::cerr << "Invalid BSNNRT output tensors for yolov8_postprocess." << std::endl;
        return;
    }

    const int img_w = static_cast<int>(in_attr.dims[0]);
    const int img_h = static_cast<int>(in_attr.dims[1]);

    std::vector<ObjInfo> result;
    result.reserve(128);
    std::vector<float> bbox_dfl_local(4);
    std::vector<float> regdeq(16);
    const float conf_thresh_inverse = inverse_normal_sigmoid(CONF_THRESHOLD);

    if (!fused_output && infer_type == INFER_DET) {
        int head_num = static_cast<int>(output_attrs.size()) / 2;
        for (int index = 0; index < head_num; ++index) {
            int reg_idx = index * 2;
            int cls_idx = index * 2 + 1;
            const bsnn_tensor_attr& reg_attr = output_attrs[reg_idx];
            const bsnn_tensor_attr& cls_attr = output_attrs[cls_idx];
            if (output_data[reg_idx] == nullptr || output_data[cls_idx] == nullptr) continue;

            int reg_channels = static_cast<int>(reg_attr.dims[0]);
            int out_w = static_cast<int>(reg_attr.dims[1]);
            int out_h = static_cast<int>(reg_attr.dims[2]);
            int num_classes = static_cast<int>(cls_attr.dims[0]);
            int reg_pitch = effective_d_pitch(reg_attr);
            int cls_pitch = effective_d_pitch(cls_attr);
            int stride = img_w / out_w;
            int reg_max = reg_channels / 4;
            if (static_cast<int>(regdeq.size()) < reg_max) regdeq.resize(reg_max);

            const int8_t* reg_base = static_cast<const int8_t*>(output_data[reg_idx]);
            const int8_t* cls_base = static_cast<const int8_t*>(output_data[cls_idx]);
            float quant_scale_reg = get_scale(reg_attr, 0);
            float quant_scale_cls = get_scale(cls_attr, 0);
            int8_t threshold_i8 = static_cast<int8_t>(
                std::max(-128.0f, std::min(127.0f, std::floor(conf_thresh_inverse / quant_scale_cls))));

            for (int h = 0; h < out_h; ++h) {
                for (int w = 0; w < out_w; ++w) {
                    int pixel_offset = h * out_w + w;
                    const int8_t* p_cls = cls_base + pixel_offset * cls_pitch;
                    int8_t max_cls_val = -128;
                    int cls_index = 0;
                    for (int cl = 0; cl < num_classes; ++cl) {
                        if (p_cls[cl] > max_cls_val) {
                            max_cls_val = p_cls[cl];
                            cls_index = cl;
                        }
                    }
                    if (max_cls_val <= threshold_i8) continue;
                    float cls_max = normal_sigmoid(max_cls_val * quant_scale_cls);
                    if (cls_max < CONF_THRESHOLD) continue;

                    const int8_t* p_reg = reg_base + pixel_offset * reg_pitch;
                    float grid_x = w + 0.5f;
                    float grid_y = h + 0.5f;
                    for (int lc = 0; lc < 4; ++lc) {
                        const int8_t* p_dist = p_reg + lc * reg_max;
                        float max_val = -1e30f;
                        for (int df = 0; df < reg_max; ++df) {
                            regdeq[df] = p_dist[df] * quant_scale_reg;
                            if (regdeq[df] > max_val) max_val = regdeq[df];
                        }
                        float sfsum = 0.0f;
                        for (int df = 0; df < reg_max; ++df) {
                            regdeq[df] = std::exp(regdeq[df] - max_val);
                            sfsum += regdeq[df];
                        }
                        float locval = 0.0f;
                        for (int df = 0; df < reg_max; ++df) {
                            locval += (regdeq[df] / sfsum) * df;
                        }
                        bbox_dfl_local[lc] = locval;
                    }

                    float xmin = std::max(0.0f, (grid_x - bbox_dfl_local[0]) * stride);
                    float ymin = std::max(0.0f, (grid_y - bbox_dfl_local[1]) * stride);
                    float xmax = std::min(static_cast<float>(img_w), (grid_x + bbox_dfl_local[2]) * stride);
                    float ymax = std::min(static_cast<float>(img_h), (grid_y + bbox_dfl_local[3]) * stride);
                    if (xmin < xmax && ymin < ymax) {
                        ObjInfo temp;
                        temp.x1 = xmin; temp.y1 = ymin; temp.x2 = xmax; temp.y2 = ymax;
                        temp.classId = cls_index + 1;
                        temp.score = cls_max;
                        temp.area = (xmax - xmin) * (ymax - ymin);
                        result.push_back(temp);
                    }
                }
            }
        }
    } else if (fused_output && infer_type == INFER_DET) {
        int head_num = static_cast<int>(output_attrs.size());
        for (int index = 0; index < head_num; ++index) {
            const bsnn_tensor_attr& out_attr = output_attrs[index];
            if (output_data[index] == nullptr) continue;

            int channels = static_cast<int>(out_attr.dims[0]);
            int out_w = static_cast<int>(out_attr.dims[1]);
            int out_h = static_cast<int>(out_attr.dims[2]);
            int pitch = effective_d_pitch(out_attr);

            int cls_channels = NUM_CLASSES;
            int reg_channels = channels - cls_channels;
            if (reg_channels <= 0 || reg_channels % 4 != 0) {
                std::cerr << "Unexpected DET channel layout for head " << index
                          << " (channels=" << channels << ")" << std::endl;
                continue;
            }
            int reg_max = reg_channels / 4;
            if (static_cast<int>(regdeq.size()) < reg_max) regdeq.resize(reg_max);
            int stride = img_w / out_w;

            // Precompute per-channel scales and per-class int8 thresholds
            std::vector<float> scales(channels);
            for (int c = 0; c < channels; ++c) scales[c] = get_scale(out_attr, c);

            if (out_attr.dtype == BSNN_TENSOR_INT8) {
                const int8_t* base = static_cast<const int8_t*>(output_data[index]);
                std::vector<int8_t> cls_thresh(cls_channels);
                for (int cl = 0; cl < cls_channels; ++cl) {
                    float t = conf_thresh_inverse / scales[reg_channels + cl];
                    cls_thresh[cl] = static_cast<int8_t>(std::max(-128.0f, std::min(127.0f, std::floor(t))));
                }
                for (int h = 0; h < out_h; ++h) {
                    for (int w = 0; w < out_w; ++w) {
                        const int8_t* p = base + static_cast<size_t>(h * out_w + w) * pitch;
                        const int8_t* p_cls = p + reg_channels;

                        float best_logit = conf_thresh_inverse;
                        int best_cls = -1;
                        for (int cl = 0; cl < cls_channels; ++cl) {
                            if (p_cls[cl] > cls_thresh[cl]) {
                                float logit = p_cls[cl] * scales[reg_channels + cl];
                                if (logit > best_logit) {
                                    best_logit = logit;
                                    best_cls = cl;
                                }
                            }
                        }
                        if (best_cls < 0) continue;

                        float cls_max = normal_sigmoid(best_logit);
                        if (cls_max < CONF_THRESHOLD) continue;

                        float grid_x = w + 0.5f;
                        float grid_y = h + 0.5f;
                        for (int lc = 0; lc < 4; ++lc) {
                            const int8_t* p_dist = p + lc * reg_max;
                            float max_val = -1e30f;
                            for (int df = 0; df < reg_max; ++df) {
                                regdeq[df] = p_dist[df] * scales[lc * reg_max + df];
                                if (regdeq[df] > max_val) max_val = regdeq[df];
                            }
                            float sfsum = 0.0f;
                            for (int df = 0; df < reg_max; ++df) {
                                regdeq[df] = std::exp(regdeq[df] - max_val);
                                sfsum += regdeq[df];
                            }
                            float locval = 0.0f;
                            for (int df = 0; df < reg_max; ++df) {
                                locval += (regdeq[df] / sfsum) * df;
                            }
                            bbox_dfl_local[lc] = locval;
                        }

                        float xmin = std::max(0.0f, (grid_x - bbox_dfl_local[0]) * stride);
                        float ymin = std::max(0.0f, (grid_y - bbox_dfl_local[1]) * stride);
                        float xmax = std::min(static_cast<float>(img_w), (grid_x + bbox_dfl_local[2]) * stride);
                        float ymax = std::min(static_cast<float>(img_h), (grid_y + bbox_dfl_local[3]) * stride);
                        if (xmin < xmax && ymin < ymax) {
                            ObjInfo temp;
                            temp.x1 = xmin; temp.y1 = ymin; temp.x2 = xmax; temp.y2 = ymax;
                            temp.classId = best_cls + 1;
                            temp.score = cls_max;
                            temp.area = (xmax - xmin) * (ymax - ymin);
                            result.push_back(temp);
                        }
                    }
                }
            }
        }
    } else if (fused_output && infer_type == INFER_SEG) {
        if (output_attrs.size() < 7) {
            std::cerr << "SEG expects >=7 outputs, got " << output_attrs.size() << std::endl;
            return;
        }
        const int det_head_num = 3;
        const int mask_head_start = 3;

        for (int index = 0; index < det_head_num; ++index) {
            const bsnn_tensor_attr& det_attr = output_attrs[index];
            const bsnn_tensor_attr& mask_attr = output_attrs[mask_head_start + index];
            if (output_data[index] == nullptr || output_data[mask_head_start + index] == nullptr) continue;

            int channels = static_cast<int>(det_attr.dims[0]);
            int out_w = static_cast<int>(det_attr.dims[1]);
            int out_h = static_cast<int>(det_attr.dims[2]);
            int pitch = effective_d_pitch(det_attr);

            int cls_channels = NUM_CLASSES;
            int reg_channels = channels - cls_channels;
            if (reg_channels <= 0 || reg_channels % 4 != 0) continue;
            int reg_max = reg_channels / 4;
            if (static_cast<int>(regdeq.size()) < reg_max) regdeq.resize(reg_max);
            int stride = img_w / out_w;

            std::vector<float> det_scales(channels);
            for (int c = 0; c < channels; ++c) det_scales[c] = get_scale(det_attr, c);

            int mask_channels = static_cast<int>(mask_attr.dims[0]);
            int mask_pitch = effective_d_pitch(mask_attr);
            float mask_scale = get_scale(mask_attr, 0);
            const void* mask_base = output_data[mask_head_start + index];

            const int8_t* det_base = static_cast<const int8_t*>(output_data[index]);
            std::vector<int8_t> cls_thresh(cls_channels);
            for (int cl = 0; cl < cls_channels; ++cl) {
                float t = conf_thresh_inverse / det_scales[reg_channels + cl];
                cls_thresh[cl] = static_cast<int8_t>(std::max(-128.0f, std::min(127.0f, std::floor(t))));
            }

            for (int h = 0; h < out_h; ++h) {
                for (int w = 0; w < out_w; ++w) {
                    size_t pixel_offset = static_cast<size_t>(h * out_w + w);
                    const int8_t* p = det_base + pixel_offset * pitch;
                    const int8_t* p_cls = p + reg_channels;

                    float best_logit = conf_thresh_inverse;
                    int best_cls = -1;
                    for (int cl = 0; cl < cls_channels; ++cl) {
                        if (p_cls[cl] > cls_thresh[cl]) {
                            float logit = p_cls[cl] * det_scales[reg_channels + cl];
                            if (logit > best_logit) {
                                best_logit = logit;
                                best_cls = cl;
                            }
                        }
                    }
                    if (best_cls < 0) continue;

                    float cls_max = normal_sigmoid(best_logit);
                    if (cls_max < CONF_THRESHOLD) continue;

                    float grid_x = w + 0.5f;
                    float grid_y = h + 0.5f;
                    for (int lc = 0; lc < 4; ++lc) {
                        const int8_t* p_dist = p + lc * reg_max;
                        float max_val = -1e30f;
                        for (int df = 0; df < reg_max; ++df) {
                            regdeq[df] = p_dist[df] * det_scales[lc * reg_max + df];
                            if (regdeq[df] > max_val) max_val = regdeq[df];
                        }
                        float sfsum = 0.0f;
                        for (int df = 0; df < reg_max; ++df) {
                            regdeq[df] = std::exp(regdeq[df] - max_val);
                            sfsum += regdeq[df];
                        }
                        float locval = 0.0f;
                        for (int df = 0; df < reg_max; ++df) {
                            locval += (regdeq[df] / sfsum) * df;
                        }
                        bbox_dfl_local[lc] = locval;
                    }

                    float xmin = std::max(0.0f, (grid_x - bbox_dfl_local[0]) * stride);
                    float ymin = std::max(0.0f, (grid_y - bbox_dfl_local[1]) * stride);
                    float xmax = std::min(static_cast<float>(img_w), (grid_x + bbox_dfl_local[2]) * stride);
                    float ymax = std::min(static_cast<float>(img_h), (grid_y + bbox_dfl_local[3]) * stride);
                    if (xmin < xmax && ymin < ymax) {
                        ObjInfo temp;
                        temp.x1 = xmin; temp.y1 = ymin; temp.x2 = xmax; temp.y2 = ymax;
                        temp.classId = best_cls + 1;
                        temp.score = cls_max;
                        temp.area = (xmax - xmin) * (ymax - ymin);
                        temp.mask_coeff.resize(mask_channels);
                        size_t m_off = pixel_offset * mask_pitch;
                        for (int mc = 0; mc < mask_channels; ++mc) {
                            temp.mask_coeff[mc] = read_elem_as_float(mask_base, mask_attr.dtype, m_off + mc) * mask_scale;
                        }
                        result.push_back(std::move(temp));
                    }
                }
            }
        }
    } else if (fused_output && infer_type == INFER_POSE) {
        if (output_attrs.size() < 6) {
            std::cerr << "POSE expects >=6 outputs, got " << output_attrs.size() << std::endl;
            return;
        }
        const int det_head_num = 3;
        const int kpt_head_start = 3;
        const int kpt_channels = 51;

        for (int index = 0; index < det_head_num; ++index) {
            const bsnn_tensor_attr& det_attr = output_attrs[index];
            const bsnn_tensor_attr& kpt_attr = output_attrs[kpt_head_start + index];
            if (output_data[index] == nullptr || output_data[kpt_head_start + index] == nullptr) continue;

            int channels = static_cast<int>(det_attr.dims[0]);
            int out_w = static_cast<int>(det_attr.dims[1]);
            int out_h = static_cast<int>(det_attr.dims[2]);
            int pitch = effective_d_pitch(det_attr);

            int kpt_pitch = effective_d_pitch(kpt_attr);
            int cls_channels = 1;
            int reg_channels = channels - cls_channels;
            if (reg_channels <= 0 || reg_channels % 4 != 0) continue;
            int reg_max = reg_channels / 4;
            if (static_cast<int>(regdeq.size()) < reg_max) regdeq.resize(reg_max);
            int stride = img_w / out_w;

            if (verbose) {
                printf("  [POSE] head %d: det C=%d W=%d H=%d pitch=%d | kpt C=%u pitch=%d\n",
                       index, channels, out_w, out_h, pitch, kpt_attr.dims[0], kpt_pitch);
            }

            std::vector<float> det_scales(channels);
            for (int c = 0; c < channels; ++c) det_scales[c] = get_scale(det_attr, c);
            float cls_scale_ch = det_scales[reg_channels];
            int8_t threshold_i8 = static_cast<int8_t>(
                std::max(-128.0f, std::min(127.0f, std::floor(conf_thresh_inverse / cls_scale_ch))));

            const int8_t* det_base = static_cast<const int8_t*>(output_data[index]);
            const void* kpt_base = output_data[kpt_head_start + index];
            float kpt_scale = get_scale(kpt_attr, 0);

            for (int h = 0; h < out_h; ++h) {
                for (int w = 0; w < out_w; ++w) {
                    size_t pixel_offset = static_cast<size_t>(h * out_w + w);
                    const int8_t* p = det_base + pixel_offset * pitch;
                    int8_t cls_val = p[reg_channels];
                    if (cls_val <= threshold_i8) continue;
                    float cls_score = normal_sigmoid(cls_val * cls_scale_ch);
                    if (cls_score < CONF_THRESHOLD) continue;

                    float anchor_x = w + 0.5f;
                    float anchor_y = h + 0.5f;
                    for (int lc = 0; lc < 4; ++lc) {
                        const int8_t* p_dist = p + lc * reg_max;
                        float max_val = -1e30f;
                        for (int df = 0; df < reg_max; ++df) {
                            regdeq[df] = p_dist[df] * det_scales[lc * reg_max + df];
                            if (regdeq[df] > max_val) max_val = regdeq[df];
                        }
                        float sfsum = 0.0f;
                        for (int df = 0; df < reg_max; ++df) {
                            regdeq[df] = std::exp(regdeq[df] - max_val);
                            sfsum += regdeq[df];
                        }
                        float locval = 0.0f;
                        for (int df = 0; df < reg_max; ++df) {
                            locval += (regdeq[df] / sfsum) * df;
                        }
                        bbox_dfl_local[lc] = locval;
                    }

                    float x1 = std::max(0.0f, (anchor_x - bbox_dfl_local[0]) * stride);
                    float y1 = std::max(0.0f, (anchor_y - bbox_dfl_local[1]) * stride);
                    float x2 = std::min(static_cast<float>(img_w), (anchor_x + bbox_dfl_local[2]) * stride);
                    float y2 = std::min(static_cast<float>(img_h), (anchor_y + bbox_dfl_local[3]) * stride);
                    if (!(x1 < x2 && y1 < y2)) continue;

                    size_t k_off = pixel_offset * kpt_pitch;
                    std::vector<float> kpts(kpt_channels);
                    for (int kp = 0; kp < 17; ++kp) {
                        float raw_x = read_elem_as_float(kpt_base, kpt_attr.dtype, k_off + kp * 3 + 0) * kpt_scale;
                        float raw_y = read_elem_as_float(kpt_base, kpt_attr.dtype, k_off + kp * 3 + 1) * kpt_scale;
                        float raw_c = read_elem_as_float(kpt_base, kpt_attr.dtype, k_off + kp * 3 + 2) * kpt_scale;
                        kpts[kp * 3 + 0] = (raw_x * 2.0f + (anchor_x - 0.5f)) * stride;
                        kpts[kp * 3 + 1] = (raw_y * 2.0f + (anchor_y - 0.5f)) * stride;
                        kpts[kp * 3 + 2] = normal_sigmoid(raw_c);
                    }

                    ObjInfo temp;
                    temp.x1 = x1; temp.y1 = y1; temp.x2 = x2; temp.y2 = y2;
                    temp.classId = 1;
                    temp.score = cls_score;
                    temp.area = (x2 - x1) * (y2 - y1);
                    temp.keypoints = std::move(kpts);
                    result.push_back(std::move(temp));
                }
            }
        }
    }

    soft_nms(result, det_objs, 3, 0.5, NMS_THRESHOLD, CONF_THRESHOLD);
}

void yolov8_cls_postprocess(const std::vector<bsnn_tensor_attr>& output_attrs,
                            const std::vector<const void*>& output_data,
                            std::vector<ClsResult>& topk,
                            int k) {
    topk.clear();
    if (output_attrs.empty() || output_data.empty() || output_data[0] == nullptr) return;

    const bsnn_tensor_attr& attr = output_attrs[0];
    const void* base = output_data[0];
    int n = static_cast<int>(attr.dims[0]);
    if (n <= 0) return;

    std::vector<float> vals(n);
    float min_v = 1e30f, max_v = -1e30f;
    double sum_v = 0.0;
    for (int i = 0; i < n; ++i) {
        float v = read_elem_as_float(base, attr.dtype, i) * get_scale(attr, i);
        vals[i] = v;
        if (v < min_v) min_v = v;
        if (v > max_v) max_v = v;
        sum_v += v;
    }

    // Apply softmax only if output is logits rather than probabilities
    bool is_probs = (min_v >= -1e-2f && max_v <= 1.05f && sum_v > 0.8 && sum_v < 1.2);
    if (!is_probs) {
        double exp_sum = 0.0;
        for (int i = 0; i < n; ++i) {
            vals[i] = std::exp(vals[i] - max_v);
            exp_sum += vals[i];
        }
        if (exp_sum > 0.0) {
            for (int i = 0; i < n; ++i) vals[i] = static_cast<float>(vals[i] / exp_sum);
        }
    }

    std::vector<int> idx(n);
    std::iota(idx.begin(), idx.end(), 0);
    int top_n = std::min(k, n);
    std::partial_sort(idx.begin(), idx.begin() + top_n, idx.end(),
                      [&vals](int a, int b) { return vals[a] > vals[b]; });
    topk.reserve(top_n);
    for (int i = 0; i < top_n; ++i) {
        topk.push_back(ClsResult{idx[i], vals[idx[i]]});
    }
}

bool build_proto(const std::vector<bsnn_tensor_attr>& output_attrs,
                 const std::vector<const void*>& output_data,
                 int proto_idx,
                 cv::Mat& proto,
                 int& proto_w,
                 int& proto_h) {
    if (proto_idx < 0 || static_cast<size_t>(proto_idx) >= output_attrs.size() ||
        output_data[proto_idx] == nullptr) {
        return false;
    }
    const bsnn_tensor_attr& proto_attr = output_attrs[proto_idx];
    const void* base = output_data[proto_idx];

    int c = static_cast<int>(proto_attr.dims[0]);
    proto_w = static_cast<int>(proto_attr.dims[1]);
    proto_h = static_cast<int>(proto_attr.dims[2]);
    int pitch = effective_d_pitch(proto_attr);
    float scale = get_scale(proto_attr, 0);

    proto = cv::Mat(c, proto_w * proto_h, CV_32F);
    const int hw = proto_w * proto_h;
    if (proto_attr.dtype == BSNN_TENSOR_INT16) {
        const int16_t* p16 = static_cast<const int16_t*>(base);
        for (int col = 0; col < hw; ++col) {
            const int16_t* pix = p16 + static_cast<size_t>(col) * pitch;
            for (int ch = 0; ch < c; ++ch) {
                proto.at<float>(ch, col) = static_cast<float>(pix[ch]) * scale;
            }
        }
    } else if (proto_attr.dtype == BSNN_TENSOR_INT8) {
        const int8_t* p8 = static_cast<const int8_t*>(base);
        for (int col = 0; col < hw; ++col) {
            const int8_t* pix = p8 + static_cast<size_t>(col) * pitch;
            for (int ch = 0; ch < c; ++ch) {
                proto.at<float>(ch, col) = static_cast<float>(pix[ch]) * scale;
            }
        }
    } else {
        for (int col = 0; col < hw; ++col) {
            size_t off = static_cast<size_t>(col) * pitch;
            for (int ch = 0; ch < c; ++ch) {
                proto.at<float>(ch, col) = read_elem_as_float(base, proto_attr.dtype, off + ch) * scale;
            }
        }
    }
    return true;
}

void draw_bboxes(cv::Mat& img, const std::vector<ObjInfo>& result, int model_w, int model_h) {
    float gain, pad_w, pad_h;
    calc_gain_pad(img.cols, img.rows, model_w, model_h, gain, pad_w, pad_h);

    for (size_t i = 0; i < result.size(); ++i) {
        int cls_id = std::min<int>(static_cast<int>(coco_classes.size()) - 1, std::max(0, result[i].classId));
        const std::string& cls_name = coco_classes[cls_id];

        int x1 = static_cast<int>((result[i].x1 - pad_w) / gain);
        int y1 = static_cast<int>((result[i].y1 - pad_h) / gain);
        int x2 = static_cast<int>((result[i].x2 - pad_w) / gain);
        int y2 = static_cast<int>((result[i].y2 - pad_h) / gain);

        cv::Scalar color = coco_colors[cls_id];
        cv::rectangle(img, cv::Rect(cv::Point2i(x1, y1), cv::Point2i(x2, y2)), color, 2);
        char buf[64];
        snprintf(buf, sizeof(buf), "%s %.2f", cls_name.c_str(), result[i].score);
        cv::putText(img, buf, cv::Point2i(x1, std::max(12, y1 - 6)),
                    cv::FONT_HERSHEY_SIMPLEX, 0.5, color, 2, cv::LINE_AA);
    }
}

void draw_seg(cv::Mat& img, const std::vector<ObjInfo>& result,
              const cv::Mat& proto, int proto_w, int proto_h,
              int orig_w, int orig_h, int model_w, int model_h) {
    if (result.empty() || proto.empty()) return;

    float gain, pad_w, pad_h;
    calc_gain_pad(orig_w, orig_h, model_w, model_h, gain, pad_w, pad_h);

    int resize_w = 0, resize_h = 0, pad_left = 0, pad_top = 0;
    letterbox_params(orig_w, orig_h, model_w, model_h, resize_w, resize_h, pad_left, pad_top);

    int mask_c = proto.rows;
    if (proto_w * proto_h != proto.cols || proto_w <= 0 || proto_h <= 0) return;

    for (const auto& det : result) {
        if (det.mask_coeff.size() != static_cast<size_t>(mask_c)) continue;

        cv::Mat coeff(1, mask_c, CV_32F, const_cast<float*>(det.mask_coeff.data()));
        cv::Mat mask_flat = coeff * proto;
        for (int i = 0; i < mask_flat.cols; ++i) {
            float& v = mask_flat.at<float>(0, i);
            v = normal_sigmoid(v);
        }
        cv::Mat mask(proto_h, proto_w, CV_32F, mask_flat.data);

        float width_ratio = proto_w / static_cast<float>(model_w);
        float height_ratio = proto_h / static_cast<float>(model_h);
        int px1 = std::max(0, std::min(static_cast<int>(det.x1 * width_ratio), proto_w - 1));
        int py1 = std::max(0, std::min(static_cast<int>(det.y1 * height_ratio), proto_h - 1));
        int px2 = std::max(px1 + 1, std::min(static_cast<int>(det.x2 * width_ratio), proto_w));
        int py2 = std::max(py1 + 1, std::min(static_cast<int>(det.y2 * height_ratio), proto_h));

        cv::Mat mask_crop = cv::Mat::zeros(proto_h, proto_w, CV_32F);
        mask(cv::Rect(px1, py1, px2 - px1, py2 - py1))
            .copyTo(mask_crop(cv::Rect(px1, py1, px2 - px1, py2 - py1)));

        cv::Mat mask_up;
        cv::resize(mask_crop, mask_up, cv::Size(model_w, model_h), 0, 0, cv::INTER_LINEAR);

        int crop_w = std::max(1, std::min(resize_w, model_w - pad_left));
        int crop_h = std::max(1, std::min(resize_h, model_h - pad_top));
        cv::Rect roi = cv::Rect(pad_left, pad_top, crop_w, crop_h) & cv::Rect(0, 0, model_w, model_h);
        cv::Mat mask_nopad = mask_up(roi);

        cv::Mat mask_original;
        cv::resize(mask_nopad, mask_original, cv::Size(orig_w, orig_h), 0, 0, cv::INTER_NEAREST);

        cv::Mat mask_bin_float, mask_bin;
        cv::threshold(mask_original, mask_bin_float, 0.5, 1.0, cv::THRESH_BINARY);
        mask_bin_float.convertTo(mask_bin, CV_8U);

        int cls_idx = std::min<int>(static_cast<int>(coco_colors.size()) - 1, std::max(0, det.classId));
        cv::Scalar color = darker(coco_colors[cls_idx]);

        cv::Mat overlay = img.clone();
        overlay.setTo(color, mask_bin);
        cv::addWeighted(overlay, 0.6, img, 0.4, 0.0, img);
    }
}

static const int skeleton[19][2] = {
    {16,14},{14,12},{17,15},{15,13},{12,13},{6,12},{7,13},{6,7},
    {6,8},{7,9},{8,10},{9,11},{2,3},{1,2},{1,3},{2,4},{3,5},{4,6},{5,7}
};

static const cv::Scalar kpt_color[17] = {
    {0,255,0},   {0,255,0},   {0,255,0},   {0,255,0},   {0,255,0},
    {255,128,0}, {255,128,0}, {255,128,0}, {255,128,0}, {255,128,0}, {255,128,0},
    {51,153,255},{51,153,255},{51,153,255},{51,153,255},{51,153,255},{51,153,255}
};

static const cv::Scalar limb_color[19] = {
    {51,153,255},{51,153,255},{51,153,255},{51,153,255},
    {255,51,255},{255,51,255},{255,51,255},
    {255,128,0}, {255,128,0}, {255,128,0}, {255,128,0}, {255,128,0},
    {0,255,0},   {0,255,0},   {0,255,0},   {0,255,0},   {0,255,0},{0,255,0},{0,255,0}
};

void draw_pose(cv::Mat& img, const std::vector<ObjInfo>& result,
               int orig_w, int orig_h, int model_w, int model_h, bool verbose) {
    if (result.empty()) return;

    float gain = std::min(static_cast<float>(model_w) / orig_w, static_cast<float>(model_h) / orig_h);
    float box_pad_x = std::round((model_w - orig_w * gain) / 2.0f - 0.1f);
    float box_pad_y = std::round((model_h - orig_h * gain) / 2.0f - 0.1f);
    float kpt_pad_x = (model_w - orig_w * gain) / 2.0f;
    float kpt_pad_y = (model_h - orig_h * gain) / 2.0f;

    for (size_t di = 0; di < result.size(); ++di) {
        const auto& det = result[di];
        if (det.keypoints.size() < 51) continue;

        float kpts_scaled[17][3];
        for (int k = 0; k < 17; ++k) {
            float ox = std::max(0.0f, std::min((det.keypoints[k * 3 + 0] - kpt_pad_x) / gain, static_cast<float>(orig_w)));
            float oy = std::max(0.0f, std::min((det.keypoints[k * 3 + 1] - kpt_pad_y) / gain, static_cast<float>(orig_h)));
            kpts_scaled[k][0] = ox;
            kpts_scaled[k][1] = oy;
            kpts_scaled[k][2] = det.keypoints[k * 3 + 2];
        }

        for (int k = 0; k < 17; ++k) {
            int ix = static_cast<int>(kpts_scaled[k][0]);
            int iy = static_cast<int>(kpts_scaled[k][1]);
            if (ix % orig_w == 0 || iy % orig_h == 0 || kpts_scaled[k][2] < 0.5f) continue;
            cv::circle(img, cv::Point(ix, iy), 5, kpt_color[k], -1, cv::LINE_AA);
        }

        for (int li = 0; li < 19; ++li) {
            int a = skeleton[li][0] - 1;
            int b = skeleton[li][1] - 1;
            if (kpts_scaled[a][2] < 0.5f || kpts_scaled[b][2] < 0.5f) continue;
            int ax = static_cast<int>(kpts_scaled[a][0]), ay = static_cast<int>(kpts_scaled[a][1]);
            int bx = static_cast<int>(kpts_scaled[b][0]), by = static_cast<int>(kpts_scaled[b][1]);
            if (ax % orig_w == 0 || ay % orig_h == 0 || ax < 0 || ay < 0) continue;
            if (bx % orig_w == 0 || by % orig_h == 0 || bx < 0 || by < 0) continue;
            cv::line(img, cv::Point(ax, ay), cv::Point(bx, by), limb_color[li], 2, cv::LINE_AA);
        }

        int ix1 = static_cast<int>(std::round(std::max(0.0f, std::min((det.x1 - box_pad_x) / gain, static_cast<float>(orig_w)))));
        int iy1 = static_cast<int>(std::round(std::max(0.0f, std::min((det.y1 - box_pad_y) / gain, static_cast<float>(orig_h)))));
        int ix2 = static_cast<int>(std::round(std::max(0.0f, std::min((det.x2 - box_pad_x) / gain, static_cast<float>(orig_w)))));
        int iy2 = static_cast<int>(std::round(std::max(0.0f, std::min((det.y2 - box_pad_y) / gain, static_cast<float>(orig_h)))));

        int cls_idx = std::min<int>(static_cast<int>(coco_colors.size()) - 1, std::max(0, det.classId));
        cv::Scalar bbox_color = coco_colors[cls_idx];
        cv::rectangle(img, cv::Point(ix1, iy1), cv::Point(ix2, iy2), bbox_color, 2);

        char buf[64];
        snprintf(buf, sizeof(buf), "%s (%.2f)", coco_classes[cls_idx].c_str(), det.score);
        cv::putText(img, buf, cv::Point(ix1, std::max(12, iy1 - 10)),
                    cv::FONT_HERSHEY_SIMPLEX, 0.5, bbox_color, 2);
        if (verbose) {
            printf("  [draw_pose] det[%zu]: bbox=(%d,%d,%d,%d) score=%.4f\n",
                   di, ix1, iy1, ix2, iy2, det.score);
        }
    }
}
