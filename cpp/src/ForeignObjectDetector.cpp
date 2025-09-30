#include "pch.h"
#include "ForeignObjectDetector.h"
#include "ExtractROI.h" // 包含ROI提取模块
#include <iostream>
#include <vector>
#include <algorithm>

ForeignObjectDetectionResult detect_foreign_object(const std::string& image_path) {
    ForeignObjectDetectionResult result;
    result.success = false;
    result.objectCount = 0;

    try {
        // 1. 提取ROI区域
        ExtractionResult extraction = extract_infusion_tube(image_path, "foreign_object");
        if (!extraction.success) {
            throw std::runtime_error("ROI提取失败: " + extraction.errorMessage);
        }

        cv::Mat roi = extraction.roi;
        cv::Mat annotated_img = extraction.annotatedImage;
        cv::Mat img = extraction.originalImage;

        cv::Mat original_img = img.clone();
        int h = img.rows;
        int w = img.cols;

        // 2. HSV颜色空间分割
        cv::Mat hsv;
        cv::cvtColor(roi, hsv, cv::COLOR_BGR2HSV);

        cv::Scalar lower_hsv_bound(0, 0, 159);
        cv::Scalar upper_hsv_bound(180, 56, 255);

        cv::Mat hsv_mask;
        cv::inRange(hsv, lower_hsv_bound, upper_hsv_bound, hsv_mask);

        // 3. 轮廓检测
        std::vector<std::vector<cv::Point>> contours;
        cv::findContours(hsv_mask, contours, cv::RETR_LIST, cv::CHAIN_APPROX_SIMPLE);

        std::cout << "找到的轮廓数量 (RETR_LIST): " << contours.size() << std::endl;

        // 绘制所有轮廓
        cv::Mat contour_img = roi.clone();
        cv::drawContours(contour_img, contours, -1, cv::Scalar(255, 0, 0), 2);

        cv::Mat output_img = original_img.clone();
        int detected_count = 0;
        std::vector<double> contour_areas;

        // 遍历所有找到的轮廓
        for (const auto& contour : contours) {
            // 获取轮廓的边界框
            cv::Rect rect = cv::boundingRect(contour);
            int x = rect.x;
            int y = rect.y;
            int width = rect.width;
            int height = rect.height;

            if (height > 0 && width > 0) {
                double aspect_ratio = static_cast<double>(width) / height; // 计算长宽比

                // 计算轮廓面积
                double area = cv::contourArea(contour);

                // 结合面积、形状进行精准筛选
                if (area > 300 && area < 3000 && aspect_ratio > 0.8 && aspect_ratio < 1.4) {
                    contour_areas.push_back(area);
                    std::cout << "轮廓边界框尺寸: w=" << width << ", h=" << height << std::endl;
                    detected_count++;

                    // 绘制绿色边界框，表示成功检测到异物
                    cv::rectangle(output_img, rect, cv::Scalar(0, 255, 0), 2);

                    std::cout << "检测到异物！ 边界框: w=" << width << ", h=" << height
                        << ", 面积=" << area << ", 长宽比=" << aspect_ratio << std::endl;
                }
            }
        }

        // 4. 设置结果
        result.objectCount = detected_count;
        result.objectAreas = contour_areas;
        result.resultImage = output_img;
        result.hsvMask = hsv_mask;
        result.contourImage = contour_img;
        result.roiImage = roi;
        result.annotatedImage = annotated_img;
        result.success = true;

        if (detected_count > 0) {
            std::cout << "检测到 " << detected_count << " 个异物" << std::endl;
        //cv::namedWindow("Extracted ROI", cv::WINDOW_NORMAL);
        //cv::namedWindow("Annotated Image", cv::WINDOW_NORMAL);
        //cv::imshow("Extracted ROI", result.roiImage);
        //cv::imshow("Annotated Image", result.annotatedImage);
        }
        else {
            std::cout << "未检测到异物。" << std::endl;
        }

    }
    catch (const std::exception& e) {
        result.errorMessage = e.what();
        result.success = false;
    }

    return result;
}