// DentDetector.h
#pragma once
#ifndef DENT_DETECTOR_H
#define DENT_DETECTOR_H

#include "DetectionResultBase.h" // 包含基础结构体头文件
#include <vector>

// 继承自 DetectionResultBase，并添加特定成员
struct DentDetectionResult : public DetectionResultBase {
    cv::Mat hsvMask;
    cv::Mat closedMask;
    cv::Mat openedMask;
    cv::Mat diffMask;
    int dentCount;
    std::vector<int> dentAreas;
};

// 函数声明，使用新的特定类型
DentDetectionResult detect_dent(const std::string& image_path);

#endif // DENT_DETECTOR_H