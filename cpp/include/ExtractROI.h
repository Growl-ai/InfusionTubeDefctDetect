#pragma once
#ifndef EXTRACT_ROI_H
#define EXTRACT_ROI_H

#include <opencv2/opencv.hpp>
#include <string>
#include <vector>
#include <map>

struct ExtractionResult {
    cv::Mat roi;
    cv::Mat annotatedImage;
    cv::Mat originalImage;
    bool success;
    std::string errorMessage;
};

ExtractionResult extract_infusion_tube(
    const std::string& image_path,
    const std::string& defect_type,
    int min_area = 5000
);

#endif // EXTRACT_ROI_H