#include "pch.h"
#include "BlackSpotsDetector.h"
#include "ExtractROI.h" // 包含之前翻译的ROI提取函数
#include <iostream>
#include <vector>
#include <algorithm>

BlackSpotDetectionResult detect_black_spots(const std::string& image_path) {
    BlackSpotDetectionResult result;
    result.success = false;
    result.spotCount = 0;

    try {
        // 1. 提取ROI区域
        ExtractionResult extraction = extract_infusion_tube(image_path, "black_spots");
        if (!extraction.success) {
            throw std::runtime_error("ROI提取失败: " + extraction.errorMessage);
        }

        cv::Mat roi = extraction.roi;
        cv::Mat annotated_img = extraction.annotatedImage;
        cv::Mat img = extraction.originalImage;

        // 2. 转换为灰度图并去噪
        cv::Mat gray_roi;
        cv::cvtColor(roi, gray_roi, cv::COLOR_BGR2GRAY);

        cv::Mat blurred;
        cv::GaussianBlur(gray_roi, blurred, cv::Size(3, 3), 0);

        // 3. 阈值分割：提取黑色斑点
        cv::Mat thresh;
        cv::threshold(blurred, thresh, 130, 255, cv::THRESH_BINARY_INV);

        // 4. 形态学操作 - 膨胀
        cv::Mat kernel = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(3, 3));
        cv::Mat dilate;
        cv::dilate(thresh, dilate, kernel, cv::Point(-1, -1), 7);

        // 5. 查找轮廓
        std::vector<std::vector<cv::Point>> contours;
        cv::findContours(dilate, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

        // 设置面积范围
        double min_area = 1.0;
        double max_area = 1000.0;
        std::vector<std::vector<cv::Point>> detected_spots;

        // 6. 筛选真实斑点
        for (const auto& cnt : contours) {
            double area = cv::contourArea(cnt);
            if (area >= min_area && area < max_area) {
                cv::Moments M = cv::moments(cnt);
                if (M.m00 != 0) {
                    int cx = static_cast<int>(M.m10 / M.m00);
                    int cy = static_cast<int>(M.m01 / M.m00);

                    if (cx >= 0 && cx < img.cols && cy >= 0 && cy < img.rows) {
                        // 获取中心点的BGR像素值
                        cv::Vec3b pixel = img.at<cv::Vec3b>(cy, cx);
                        uchar b = pixel[0];

                        // 使用B通道值过滤
                        if (b < 160) {
                            detected_spots.push_back(cnt);
                        }
                    }
                }
            }
        }

        result.spotCount = static_cast<int>(detected_spots.size());
        std::cout << "检测到 " << result.spotCount << " 个斑点 (面积范围: "
            << min_area << "-" << max_area << "像素)" << std::endl;

        // 7. 在原图上标记斑点
        cv::Mat result_img = img.clone();
        for (const auto& cnt : detected_spots) {
            cv::Point2f center;
            float radius;
            cv::minEnclosingCircle(cnt, center, radius);

            radius = std::max(2.0f, radius);
            cv::circle(result_img, center, static_cast<int>(radius), cv::Scalar(0, 0, 255), 2);
            cv::circle(result_img, center, 2, cv::Scalar(255, 0, 0), -1);
        }

        result.resultImage = result_img;
        result.roiImage = roi;
        result.annotatedImage = annotated_img;
        result.success = true;

    }
    catch (const std::exception& e) {
        result.errorMessage = e.what();
        result.success = false;
    }

    return result;
}