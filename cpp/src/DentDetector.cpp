#include "pch.h"
#include "DentDetector.h"
#include "ExtractROI.h" // 包含ROI提取模块
#include <iostream>
#include <vector>
#include <algorithm>

DentDetectionResult detect_dent(const std::string& image_path) {
    DentDetectionResult result;
    result.success = false;
    result.dentCount = 0;

    try {
        // 1. 提取ROI区域
        ExtractionResult extraction = extract_infusion_tube(image_path, "dent");
        if (!extraction.success) {
            throw std::runtime_error("ROI提取失败: " + extraction.errorMessage);
        }

        cv::Mat roi = extraction.roi;
        cv::Mat annotated_img = extraction.annotatedImage;
        cv::Mat img = extraction.originalImage;

        cv::Mat output_img = img.clone();

        // 2. 转换为HSV色彩空间
        cv::Mat hsv_img;
        cv::cvtColor(roi, hsv_img, cv::COLOR_BGR2HSV);

        // 3. 区域分割：使用HSV阈值提取输液管主体
        cv::Scalar lower_blue(0, 123, 35);
        cv::Scalar upper_blue(180, 255, 255);

        cv::Mat hsv_mask;
        cv::inRange(hsv_img, lower_blue, upper_blue, hsv_mask);

        // 4. 形态学操作：先闭运算填补，再开运算移除凹陷
        // 闭运算: 填补因凹陷和不规则性产生的空洞
        cv::Mat kernel_close = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(9, 9));
        cv::Mat closed_mask;
        cv::morphologyEx(hsv_mask, closed_mask, cv::MORPH_CLOSE, kernel_close, cv::Point(-1, -1), 2);

        // 5. 形态学开运算: 使用特定的核来移除凹陷区域
        cv::Mat kernel_open = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(45, 5));
        cv::Mat opened_mask;
        cv::morphologyEx(closed_mask, opened_mask, cv::MORPH_OPEN, kernel_open, cv::Point(-1, -1), 1);

        // 6. 计算差异：找出被开运算移除的区域，即凹陷所在
        cv::Mat diff_mask;
        cv::absdiff(closed_mask, opened_mask, diff_mask);

        // 7. 轮廓查找与筛选
        std::vector<std::vector<cv::Point>> contours;
        cv::findContours(diff_mask, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

        int dent_detected = 0;
        std::vector<int> detected_areas;
        std::vector<cv::Rect> valid_dents_coords;

        if (!contours.empty()) {
            // 获取输液管主轮廓的边界框，用于位置筛选
            std::vector<std::vector<cv::Point>> main_contours;
            cv::findContours(closed_mask, main_contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

            if (!main_contours.empty()) {
                int y_start = static_cast<int>(img.rows * 0.4);
                int y_end = static_cast<int>(img.rows * 0.5);

                for (size_t i = 0; i < contours.size(); ++i) {
                    double area = cv::contourArea(contours[i]);
                    cv::Rect rect = cv::boundingRect(contours[i]);

                    std::cout << "轮廓 " << i + 1 << ": 面积=" << static_cast<int>(area)
                        << ", Y=" << rect.y << std::endl;

                    // 筛选条件：根据凹陷的最小面积和位置进行判断
                    if (area > 10 && rect.y > y_start && rect.y < y_end) {                        
                        detected_areas.push_back(static_cast<int>(area));
                        valid_dents_coords.push_back(rect);
                    }
                }
            }
        }

        // 绘制最终的包含所有有效凹陷的矩形框
        if (!valid_dents_coords.empty()) {
            dent_detected++;
            // 计算包含所有有效凹陷的最小外接矩形
            int min_x = img.cols, min_y = img.rows, max_x = 0, max_y = 0;

            for (const auto& rect : valid_dents_coords) {
                min_x = std::min(min_x, rect.x);
                min_y = std::min(min_y, rect.y);
                max_x = std::max(max_x, rect.x + rect.width);
                max_y = std::max(max_y, rect.y + rect.height);
            }

            // 添加内边距
            int x_padding = 20, y_padding = 5;
            int final_x1 = std::max(0, min_x - x_padding);
            int final_y1 = std::max(0, min_y - y_padding);
            int final_x2 = std::min(img.cols, max_x + x_padding);
            int final_y2 = std::min(img.rows, max_y + y_padding);

            cv::rectangle(output_img,
                cv::Point(final_x1, final_y1),
                cv::Point(final_x2, final_y2),
                cv::Scalar(0, 0, 255), 2);
        }

        // 8. 设置结果
        result.dentCount = dent_detected;
        result.dentAreas = detected_areas;
        result.resultImage = output_img;
        result.hsvMask = hsv_mask;
        result.closedMask = closed_mask;
        result.openedMask = opened_mask;
        result.diffMask = diff_mask;
        result.roiImage = roi;
        result.annotatedImage = annotated_img;
        result.success = true;

        std::cout << "检测到的凹陷数量: " << dent_detected << std::endl;  //不准确，这计算的是差分后的凹陷碎块区域
       /* std::cout << "检测到的凹陷面积列表: ";
        for (int area : detected_areas) {
            std::cout << area << " ";
        }
        std::cout << std::endl;*/

    }
    catch (const std::exception& e) {
        result.errorMessage = e.what();
        result.success = false;
    }

    return result;
}