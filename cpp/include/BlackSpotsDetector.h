// BlackSpotsDetector.h
#pragma once
#ifndef BLACK_SPOTS_H
#define BLACK_SPOTS_H

#include "DetectionResultBase.h" // 包含基础结构体头文件
#include <vector>

// 继承自 DetectionResultBase，并添加特定成员
struct BlackSpotDetectionResult : public DetectionResultBase {
    int spotCount;
};

// 函数声明，使用新的特定类型
BlackSpotDetectionResult detect_black_spots(const std::string& image_path);

#endif // BLACK_SPOTS_H