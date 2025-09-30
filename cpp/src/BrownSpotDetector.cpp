#include "pch.h"
#include "BrownSpotDetector.h"
#include "ExtractROI.h" // 包含ROI提取模块
#include <iostream>
#include <vector>

BrownSpotDetectionResult detect_brown_spots(const std::string& image_path) {
    BrownSpotDetectionResult result;
    result.success = false;
    result.spotCount = 0;

    try {
        // 1. 提取ROI区域
        ExtractionResult extraction = extract_infusion_tube(image_path, "brown_spots");
        if (!extraction.success) {
            throw std::runtime_error("ROI提取失败: " + extraction.errorMessage);
        }

        cv::Mat roi = extraction.roi;
        cv::Mat annotated_img = extraction.annotatedImage;
        cv::Mat image = extraction.originalImage;

        cv::Mat output_image = image.clone();

        // 2. 将图像从BGR颜色空间转换为HSV颜色空间
        cv::Mat hsv_image;
        cv::cvtColor(roi, hsv_image, cv::COLOR_BGR2HSV);

        // 3. 定义棕色斑点的HSV颜色范围
        cv::Scalar lower_brown(0, 50, 20);   // 较低的色相, 中等饱和度, 较低亮度
        cv::Scalar upper_brown(30, 255, 150); // 较高的色相, 高饱和度, 中等亮度

        // 创建一个掩膜，只包含指定HSV范围内的像素
        cv::Mat mask;
        cv::inRange(hsv_image, lower_brown, upper_brown, mask);

        // 4. 形态学操作：去除噪声并平滑斑点
        cv::Mat kernel = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(3, 3));

        // 开运算：去除小的孤立噪声点
        cv::morphologyEx(mask, mask, cv::MORPH_OPEN, kernel, cv::Point(-1, -1), 1);

        // 闭运算：连接断裂的斑点区域，填充小的孔洞
        cv::morphologyEx(mask, mask, cv::MORPH_CLOSE, kernel, cv::Point(-1, -1), 1);

        // 5. 查找轮廓
        std::vector<std::vector<cv::Point>> contours;
        cv::findContours(mask, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

        // 绘制所有轮廓
        cv::drawContours(output_image, contours, -1, cv::Scalar(0, 0, 255), 2); // 红色轮廓

        // 6. 筛选并绘制检测到的斑点
        int detected_spots_count = 0;
        for (const auto& contour : contours) {
            // 计算轮廓的面积
            double area = cv::contourArea(contour);

            // 过滤掉面积过小的轮廓（可能是噪声）或过大的轮廓（可能是背景的一部分）
            if (area > 5 && area < 1000) {
                // 计算轮廓的边界框
                cv::Rect rect = cv::boundingRect(contour);

                // 在原始图像副本上绘制矩形框
                cv::rectangle(image, rect, cv::Scalar(0, 255, 0), 2); // 绿色矩形框
                detected_spots_count++;
            }
        }

        result.spotCount = detected_spots_count;
        result.resultImage = image;
        result.maskImage = mask;
        result.roiImage = roi;
        result.annotatedImage = annotated_img;
        result.success = true;

        std::cout << "检测到 " << detected_spots_count << " 个潜在棕色斑点。" << std::endl;

    }
    catch (const std::exception& e) {
        result.errorMessage = e.what();
        result.success = false;
    }

    return result;
}