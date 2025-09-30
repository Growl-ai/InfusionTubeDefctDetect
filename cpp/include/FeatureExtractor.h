#pragma once

#include <string>
#include <torch/script.h>
#include <torch/torch.h>
#include <opencv2/opencv.hpp>

// 包含独立检测模块头文件
#include "DetectionResultBase.h"
#include "BrownSpotDetector.h"
#include "BlackSpotsDetector.h"
#include "DentDetector.h"
#include "ForeignObjectDetector.h"

// 定义一个类来封装特征提取的逻辑
class FeatureExtractor {
public:
    FeatureExtractor(const std::string& model_path);
    at::Tensor get_image_embedding(const std::string& image_path);

private:
    torch::jit::script::Module module;
};

// 重新定义你的主分类和检测函数，它们现在可以调用已声明的函数了
std::string classify_by_similarity(FeatureExtractor& extractor, const std::string& image_path);
void main_detector(const std::string& image_path, FeatureExtractor& extractor);