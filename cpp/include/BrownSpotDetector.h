// BrownSpotDetector.h
#pragma once
#ifndef BROWN_SPOT_H
#define BROWN_SPOT_H

#include <string>
#include <opencv2/opencv.hpp>
// 确保这个头文件存在，它包含了 DetectionResultBase 结构体
#include "DetectionResultBase.h" 

// 定义棕斑检测的结果结构体，继承自基础结构体
struct BrownSpotDetectionResult : public DetectionResultBase {
    // 棕斑检测特有的成员
    cv::Mat maskImage; // BrownSpotDetector.h 独有的 maskImage
    int spotCount;     // 斑点计数
};

// 棕斑检测函数的声明
BrownSpotDetectionResult detect_brown_spots(const std::string& image_path);

#endif // BROWN_SPOT_H