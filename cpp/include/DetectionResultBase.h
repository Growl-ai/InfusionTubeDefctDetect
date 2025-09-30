// DetectionResultBase.h
#pragma once

#include <opencv2/opencv.hpp>
#include <string>

struct DetectionResultBase {
    cv::Mat resultImage;      // 原始处理后的图像
    cv::Mat roiImage;         // 提取的 ROI 图像
    cv::Mat annotatedImage;   // 绘制了标注的图像
    bool success;             // 标志是否成功检测
    std::string errorMessage; // 如果失败，存储错误信息

    // 默认构造函数
    DetectionResultBase() = default;

    // 拷贝构造函数：实现深复制
    DetectionResultBase(const DetectionResultBase& other)
        : success(other.success), errorMessage(other.errorMessage) {
        other.resultImage.copyTo(this->resultImage);
        other.roiImage.copyTo(this->roiImage);
        other.annotatedImage.copyTo(this->annotatedImage);
    }

    // 赋值运算符重载：实现深复制
    DetectionResultBase& operator=(const DetectionResultBase& other) {
        if (this != &other) {
            other.resultImage.copyTo(this->resultImage);
            other.roiImage.copyTo(this->roiImage);
            other.annotatedImage.copyTo(this->annotatedImage);

            this->success = other.success;
            this->errorMessage = other.errorMessage;
        }
        return *this;
    }
};