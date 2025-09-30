#include "pch.h"
#include "ExtractROI.h"
#include <iostream>
#include <stdexcept>
#include <map>
#include <algorithm>

ExtractionResult extract_infusion_tube(
    const std::string& image_path,
    const std::string& defect_type,
    int min_area) {

    ExtractionResult result;
    result.success = false;

    try {
        // 1. 读取图像
        cv::Mat image = cv::imread(image_path);
        if (image.empty()) {
            throw std::runtime_error("无法读取图像，请检查路径: " + image_path);
        }

        cv::Mat origin = image.clone();

        // 2. 根据缺陷类型设置HSV阈值范围
        std::map<std::string, std::pair<cv::Scalar, cv::Scalar>> hsv_ranges = {
            {"black_spots", {cv::Scalar(80, 15, 120), cv::Scalar(130, 255, 255)}},
            {"brown_spots", {cv::Scalar(0, 14, 100), cv::Scalar(160, 255, 230)}},
            {"dent", {cv::Scalar(104, 41, 60), cv::Scalar(180, 255, 255)}},
            {"foreign_object", {cv::Scalar(104, 16, 36), cv::Scalar(135, 255, 215)}}
        };

        // 验证缺陷类型
        if (hsv_ranges.find(defect_type) == hsv_ranges.end()) {
            throw std::runtime_error("不支持的缺陷类型: " + defect_type);
        }

        auto range = hsv_ranges[defect_type];
        cv::Scalar lower_hsv = range.first;
        cv::Scalar upper_hsv = range.second;

        // 3. HSV阈值分割与形态学处理
        cv::Mat hsv;
        cv::cvtColor(image, hsv, cv::COLOR_BGR2HSV);

        cv::Mat mask_hsv;
        cv::inRange(hsv, lower_hsv, upper_hsv, mask_hsv);

        // 开运算
        cv::Mat kernel_open = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(5, 5));
        cv::Mat opened_mask;
        cv::morphologyEx(mask_hsv, opened_mask, cv::MORPH_OPEN, kernel_open, cv::Point(-1, -1), 1);

        // 闭运算
        cv::Mat kernel_close = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(15, 15));
        cv::Mat closed_mask;
        cv::morphologyEx(opened_mask, closed_mask, cv::MORPH_CLOSE, kernel_close, cv::Point(-1, -1), 3);

        // 4. 寻找并筛选最大轮廓
        std::vector<std::vector<cv::Point>> contours;
        cv::findContours(closed_mask, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

        if (contours.empty()) {
            throw std::runtime_error("未检测到任何轮廓");
        }

        // 找到最大轮廓
        auto max_contour = *std::max_element(contours.begin(), contours.end(),
            [](const std::vector<cv::Point>& a, const std::vector<cv::Point>& b) {
                return cv::contourArea(a) < cv::contourArea(b);
            });

        if (cv::contourArea(max_contour) < min_area) {
            throw std::runtime_error("最大轮廓面积过小，可能不是输液管");
        }

        // 5. 根据缺陷类型选择ROI提取方式
        cv::Mat annotated_image = origin.clone();
        cv::Mat final_roi;

        if (defect_type == "dent") {
            // 使用多边形掩膜提取ROI，适用于弯曲和变形
            cv::Mat mask = cv::Mat::zeros(image.size(), image.type());
            cv::drawContours(mask, std::vector<std::vector<cv::Point>>{max_contour}, 0, cv::Scalar(255, 255, 255), -1);
            cv::bitwise_and(origin, mask, final_roi);

            // 绘制轮廓
            cv::drawContours(annotated_image, std::vector<std::vector<cv::Point>>{max_contour}, 0, cv::Scalar(0, 255, 0), 2);
        }
        else {
            // 使用最小外接矩形提取ROI，适用于规则形状
            cv::RotatedRect rect = cv::minAreaRect(max_contour);
            cv::Point2f box_points[4];
            rect.points(box_points);

            // 转换为整数点
            std::vector<cv::Point> box;
            for (int i = 0; i < 4; ++i) {
                box.push_back(cv::Point(static_cast<int>(box_points[i].x), static_cast<int>(box_points[i].y)));
            }

            // 生成最小外接矩形的掩膜
            cv::Mat mask = cv::Mat::zeros(image.size(), image.type());
            cv::drawContours(mask, std::vector<std::vector<cv::Point>>{box}, 0, cv::Scalar(255, 255, 255), -1);
            cv::bitwise_and(origin, mask, final_roi);

            // 绘制最小外接矩形
            cv::drawContours(annotated_image, std::vector<std::vector<cv::Point>>{box}, 0, cv::Scalar(0, 255, 0), 2);
        }

        // 设置结果
        result.roi = final_roi;
        result.annotatedImage = annotated_image;
        result.originalImage = origin;
        result.success = true;

    }
    catch (const std::exception& e) {
        result.errorMessage = e.what();
        result.success = false;
    }

    return result;
}