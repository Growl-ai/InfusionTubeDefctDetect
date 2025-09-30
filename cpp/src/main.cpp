#include "pch.h"
#include "FeatureExtractor.h"
#include <iostream>
#include <torch/script.h>
//#include <filesystem>
//#include "ExtractROI.h"
//#include "BlackSpotsDetector.h"
//#include "BrownSpotDetector.h"
//#include "DentDetector.h"
//#include "ForeignObjectDetector.h"

int main() {
    //---------------测试ExtractROI.cpp----------------------------------------------------
    //const std::string image_path = "test_imgs/foreign_object.bmp";
    //const std::string defect_type = "foreign_object"; // 或者 "black_spots", "brown_spots", "dent"
    // 使用 std::vector 存储缺陷类型、图片路径
    std::vector<std::string> defect_types = { "black_spots", "brown_spots", "dent", "foreign_object" };
    std::vector<std::string> image_list = { "test_imgs/black_spots.bmp", "test_imgs/brown_spots.bmp", "test_imgs/dent.bmp", "test_imgs/foreign_object.bmp" };
    int index = 3;  // 访问索引
    std::string defect_type = defect_types[index];
    std::string image_path = image_list[index];
    //std::cout << "正在测试 'extract_infusion_tube' 函数..." << std::endl;
    //// 调用提取函数
    //ExtractionResult result = extract_infusion_tube(image_path, defect_type);
    //// 检查结果
    //if (result.success) {
    //    std::cout << "ROI 提取成功！" << std::endl;
    //    // 打印提取出的 ROI 的信息
    //    if (!result.roi.empty()) {
    //        std::cout << "ROI 图像尺寸: " << result.roi.rows << "x" << result.roi.cols << std::endl;
    //        cv::namedWindow("Extracted ROI", cv::WINDOW_NORMAL);
    //        cv::namedWindow("Annotated Image", cv::WINDOW_NORMAL);
    //        cv::imshow("Extracted ROI", result.roi);
    //        cv::imshow("Annotated Image", result.annotatedImage);
    //        cv::waitKey(0);
    //    }
    //    else {
    //        std::cout << "提取的 ROI 图像为空。" << std::endl;
    //    }
    //}
    //else {
    //    std::cerr << "ROI 提取失败！错误信息: " << result.errorMessage << std::endl;
    //}
    
    // -------------- - 测试缺陷检测.cpp----------------------------------------------------
    // 调用斑点检测函数
    //BlackSpotDetectionResult result = detect_black_spots(image_path);
    //BrownSpotDetectionResult result = detect_brown_spots(image_path);
    //DentDetectionResult result = detect_dent(image_path);
    //ForeignObjectDetectionResult result = detect_foreign_object(image_path);
    // 检查结果是否成功
    //if (result.success) {
        //std::cout << "斑点检测成功！" << std::endl;
        //std::cout << "共检测到 " << result.spotCount << " 个斑点。" << std::endl;   
        //std::cout << "凹陷检测成功！" << std::endl;
    //    std::cout << "异物检测成功！" << std::endl;
    //    std::cout << "共检测到 " << result.objectCount << " 个异物。" << std::endl;
    //    cv::namedWindow("Result Image", cv::WINDOW_NORMAL);
    //    cv::namedWindow("Extracted ROI", cv::WINDOW_NORMAL);        
    //    cv::imshow("Result Image", result.resultImage);
    //    cv::imshow("Extracted ROI", result.roiImage);
    //    cv::waitKey(0);
    //}
    //else {
    //    // 如果失败，打印错误信息
    //    std::cerr << "斑点检测失败！" << std::endl;
    //    std::cerr << "错误信息: " << result.errorMessage << std::endl;
    //}
    
    //-------------- - 测试综合检测程序----------------------------------------------------
    // 实例化特征提取器，传入你导出的模型路径
    FeatureExtractor extractor("models/feature_extractor.pt");    
    // 调用主检测函数
    main_detector(image_path, extractor);
    std::cout << "Press enter to exit." << std::endl;
    std::cin.get();
    //-----------测试模型加载------------------------------------
    //std::cout << "Current working directory: "
    //    << std::filesystem::current_path() << std::endl;
    //try {
    //    torch::jit::script::Module module;
    //    //module = torch::jit::load("D:/CppProject/DefectDetectMFC/x64/Debug/models/feature_extractor.pt");
    //    module = torch::jit::load("models/feature_extractor.pt");
    //    std::cout << "模型加载成功！" << std::endl;
    //}
    //catch (const c10::Error& e) {
    //    std::cerr << "模型加载失败: " << e.msg() << std::endl;
    //    return -1;
    //}

    return 0;
}