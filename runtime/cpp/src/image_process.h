#ifndef __IMAGE_PROCESS_H__
#define __IMAGE_PROCESS_H__

#include <opencv2/opencv.hpp>
#include <vector>
#include "bsnn.h"
#include "zutils.h"

#define IMG_WIDTH          640
#define IMG_HEIGHT         640

#define NUM_CLASSES        80

#define CONF_THRESHOLD     0.25f
#define NMS_THRESHOLD      0.7f

enum InferenceType {
    INFER_DET  = 0,
    INFER_SEG  = 1,
    INFER_POSE = 2,
    INFER_CLS  = 3
};

struct ClsResult {
    int class_id = -1;
    float score = 0.0f;
};

// Letterbox resize for det/seg/pose (target_w x target_h)
void preprocess(const cv::Mat& src, cv::Mat& dst, int target_w = IMG_WIDTH, int target_h = IMG_HEIGHT);

// Center-crop resize for classification (target_w x target_h)
void preprocess_cls(const cv::Mat& src, cv::Mat& dst, int target_w = 224, int target_h = 224);

// Pack an RGB HWC uint8 cv::Mat into a BSNN input buffer respecting dims and pitches
bool pack_rgb_to_bsnn_input(const cv::Mat& rgb_img, const bsnn_tensor_attr& in_attr, void* dst_buf);

// Unified YOLOv8 / YOLOv9 BSNNRT postprocess for det / seg / pose
void yolov8_postprocess(const bsnn_tensor_attr& in_attr,
                        const std::vector<bsnn_tensor_attr>& output_attrs,
                        const std::vector<const void*>& output_data,
                        std::vector<ObjInfo>& det_objs,
                        bool fused_output = true,
                        InferenceType infer_type = INFER_DET,
                        bool verbose = false);

// Classification Top-K postprocess (handles INT8 / INT16 outputs)
void yolov8_cls_postprocess(const std::vector<bsnn_tensor_attr>& output_attrs,
                            const std::vector<const void*>& output_data,
                            std::vector<ClsResult>& topk,
                            int k = 5);

// Build proto matrix (C x H*W CV_32F) for segmentation (handles INT8 / INT16)
bool build_proto(const std::vector<bsnn_tensor_attr>& output_attrs,
                 const std::vector<const void*>& output_data,
                 int proto_idx,
                 cv::Mat& proto,
                 int& proto_w,
                 int& proto_h);

void draw_bboxes(cv::Mat& img, const std::vector<ObjInfo>& result,
                 int model_w = IMG_WIDTH, int model_h = IMG_HEIGHT);
void draw_seg(cv::Mat& img, const std::vector<ObjInfo>& result,
              const cv::Mat& proto, int proto_w, int proto_h,
              int orig_w, int orig_h,
              int model_w = IMG_WIDTH, int model_h = IMG_HEIGHT);
void draw_pose(cv::Mat& img, const std::vector<ObjInfo>& result,
               int orig_w, int orig_h,
               int model_w = IMG_WIDTH, int model_h = IMG_HEIGHT,
               bool verbose = false);

#endif
