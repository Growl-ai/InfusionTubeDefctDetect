// ForeignObjectDetector.h
#pragma once
#ifndef FOREIGN_OBJECT_H
#define FOREIGN_OBJECT_H

#include <string>
#include <vector>
#include <opencv2/opencv.hpp>
// 确保这个头文件存在，它包含了 DetectionResultBase 结构体
#include "DetectionResultBase.h" 

// 定义异物检测的结果结构体，继承自基础结构体
struct ForeignObjectDetectionResult : public DetectionResultBase {
    // 异物检测特有的成员
    cv::Mat hsvMask;       // ForeignObjectDetector.h 独有的 hsvMask
    cv::Mat contourImage;  // ForeignObjectDetector.h 独有的 contourImage
    int objectCount;       // 异物计数
    std::vector<double> objectAreas; // 异物面积列表
};

// 异物检测函数的声明
ForeignObjectDetectionResult detect_foreign_object(const std::string& image_path);

#endif // FOREIGN_OBJECT_H