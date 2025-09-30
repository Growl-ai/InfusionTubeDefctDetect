#include "pch.h"
#include "FeatureExtractor.h"
#include <iostream>

// 构造函数，用于加载模型
FeatureExtractor::FeatureExtractor(const std::string& model_path) {
    try {
        // 使用 torch::jit::load() 加载 TorchScript 模型 (CPU)
        module = torch::jit::load(model_path, torch::kCPU);
        module.eval(); // 设置为评估模式
        std::cout << "Model loaded successfully from " << model_path << std::endl;
    }
    catch (const c10::Error& e) {
        std::cerr << "Error loading the model: " << e.what() << std::endl;
    }
}

// 提取图像特征向量的实现
at::Tensor FeatureExtractor::get_image_embedding(const std::string& image_path) {
    cv::Mat img = cv::imread(image_path, cv::IMREAD_COLOR);
    if (img.empty()) {
        std::cerr << "Error: Could not read image " << image_path << std::endl;
        return {}; // 返回空张量
    }

    // 1. 预处理：BGR转RGB，调整大小，标准化
    cv::cvtColor(img, img, cv::COLOR_BGR2RGB);
    cv::resize(img, img, cv::Size(224, 224), 0, 0, cv::INTER_LINEAR);
    img.convertTo(img, CV_32FC3, 1.0 / 255.0);

    // 2. OpenCV Mat → Tensor (NCHW)，并 clone() 避免悬空指针
    auto input_tensor = torch::from_blob(img.data, { 1, img.rows, img.cols, img.channels() }, torch::kFloat32).clone();
    input_tensor = input_tensor.permute({ 0, 3, 1, 2 }); // NHWC → NCHW

    // 3. 归一化 (对应 Python transforms.Normalize)
    auto mean = torch::tensor({ 0.485, 0.456, 0.406 }, torch::kFloat32).view({ 1, 3, 1, 1 });
    auto std = torch::tensor({ 0.229, 0.224, 0.225 }, torch::kFloat32).view({ 1, 3, 1, 1 });
    mean = mean.to(input_tensor.device());
    std = std.to(input_tensor.device());
    input_tensor = (input_tensor - mean) / std;

    // 4. 前向传播
    at::Tensor embedding;
    {
        torch::NoGradGuard no_grad;
        embedding = module.forward({ input_tensor }).toTensor();
    }

    // 5. 展平并返回特征向量
    return embedding.squeeze();
}

// 分类函数：缓存 prototype embeddings
std::string classify_by_similarity(FeatureExtractor& extractor, const std::string& image_path) {
    static std::map<std::string, at::Tensor> prototype_embeddings;
    if (prototype_embeddings.empty()) {
        std::map<std::string, std::string> prototypes = {
            {"brown_spot", "test_imgs/brown_spots.bmp"},
            {"black_spots", "test_imgs/black_spots.bmp"},
            {"dent", "test_imgs/dent.bmp"},
            {"foreign_object", "test_imgs/foreign_object.bmp"}
        };
        for (const auto& pair : prototypes) {
            prototype_embeddings[pair.first] = extractor.get_image_embedding(pair.second);
        }
    }

    at::Tensor target_embedding = extractor.get_image_embedding(image_path);
    if (target_embedding.numel() == 0) {
        return "unknown";
    }

    float max_similarity = -1.0f;
    std::string best_match_type = "unknown";

    for (const auto& pair : prototype_embeddings) {
        if (pair.second.numel() != 0) {
            float similarity = torch::cosine_similarity(
                target_embedding.unsqueeze(0),
                pair.second.unsqueeze(0)
            ).item<float>();

            std::cout << "Similarity with '" << pair.first << "': " << similarity << std::endl;

            if (similarity > max_similarity) {
                max_similarity = similarity;
                best_match_type = pair.first;
            }
        }
    }

    return (max_similarity < 0.8f) ? "unknown" : best_match_type;
}


// 主检测函数
void main_detector(const std::string& image_path, FeatureExtractor& extractor) {
    std::cout << "--- Analyzing image: " << image_path << " ---" << std::endl;

    std::string defect_type = classify_by_similarity(extractor, image_path);

    if (defect_type == "brown_spot") {
        std::cout << "Detected brown spot feature, launching brown spot detection program." << std::endl;
        BrownSpotDetectionResult result = detect_brown_spots(image_path);
        cv::namedWindow("result Image", cv::WINDOW_NORMAL);
        cv::imshow("result Image", result.resultImage);
    }
    else if (defect_type == "black_spots") {
        std::cout << "Detected black spots feature, launching black spots detection program." << std::endl;
        BlackSpotDetectionResult result = detect_black_spots(image_path);
        cv::namedWindow("result Image", cv::WINDOW_NORMAL);
        cv::imshow("result Image", result.resultImage);
    }
    else if (defect_type == "dent") {
        std::cout << "Detected dent feature, launching dent detection program." << std::endl;
        DentDetectionResult result = detect_dent(image_path);
        cv::namedWindow("result Image", cv::WINDOW_NORMAL);
        cv::imshow("result Image", result.resultImage);
    }
    else if (defect_type == "foreign_object") {
        std::cout << "Detected foreign object feature, launching foreign object detection program." << std::endl;
        ForeignObjectDetectionResult result = detect_foreign_object(image_path);
        cv::namedWindow("result Image", cv::WINDOW_NORMAL);
        cv::imshow("result Image", result.resultImage);
    }
    else {
        std::cout << "No known defect type detected." << std::endl;
    }
    //cv::namedWindow("Extracted ROI", cv::WINDOW_NORMAL);
    //cv::imshow("Extracted ROI", result.roiImage);
    cv::waitKey(0);
    std::cout << "---------------------------------------" << std::endl;
}
