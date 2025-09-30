import cv2
import os

# 导入已经完成的四个检测模块
from brown_spot import detect_brown_spots
from black_spots import detect_black_spots
from dent import detect_dent
from foreign_object import detect_foreign_object

# --- 特征提取与相似度分类 ---
try:
    import torch
    import torch.nn.functional as F
    from torchvision import models, transforms
except ImportError:
    print("错误：PyTorch库未安装。请运行以下命令安装：")
    print("pip install torch torchvision")
    exit()

# 定义图像预处理转换
preprocess = transforms.Compose([
    transforms.Resize(256),
    transforms.CenterCrop(224),
    transforms.ToTensor(),
    transforms.Normalize(mean=[0.485, 0.456, 0.406], std=[0.229, 0.224, 0.225]),
])

# 加载预训练的ResNet模型作为特征提取器
# 如果无法访问外网，需要离线下载模型权重
model = models.resnet18(weights=models.ResNet18_Weights.IMAGENET1K_V1)
# 移除模型的最后一层全连接层，以获取特征向量
model = torch.nn.Sequential(*list(model.children())[:-1])
model.eval()


def get_image_embedding(image_path):
    """
    使用预训练模型提取图像的特征向量。
    """
    img = cv2.imread(image_path)
    if img is None:
        return None

    # 将BGR格式转换为RGB
    img = cv2.cvtColor(img, cv2.COLOR_BGR2RGB)

    # 转换为PIL Image格式并进行预处理
    from PIL import Image
    pil_img = Image.fromarray(img)
    input_tensor = preprocess(pil_img)
    input_batch = input_tensor.unsqueeze(0)  # 创建一个小批量

    with torch.no_grad():
        embedding = model(input_batch)

    # 展平特征向量
    return embedding.squeeze().numpy()


def classify_by_similarity(image_path):
    """
    根据图片与原型图片的相似度进行分类。
    """
    # 1. 定义原型图片路径
    prototypes = {
        'brown_spot': 'brown_spots.bmp',
        'black_spots': 'black_spots.bmp',
        'dent': 'dent.bmp',
        'foreign_object': 'foreign_object.bmp'
    }

    # 2. 提取待分类图片的特征向量
    target_embedding = get_image_embedding(image_path)
    if target_embedding is None:
        return 'unknown'

    # 转换为张量，以便进行余弦相似度计算
    target_tensor = torch.from_numpy(target_embedding).unsqueeze(0)

    max_similarity = -1.0
    best_match_type = 'unknown'

    # 3. 遍历原型，计算相似度
    for defect_type, proto_path in prototypes.items():
        proto_embedding = get_image_embedding(proto_path)
        if proto_embedding is not None:
            proto_tensor = torch.from_numpy(proto_embedding).unsqueeze(0)

            # 计算余弦相似度
            similarity = F.cosine_similarity(target_tensor, proto_tensor).item()

            print(f"与原型 '{defect_type}' 的相似度：{similarity:.4f}")

            # 找到最高相似度
            if similarity > max_similarity:
                max_similarity = similarity
                best_match_type = defect_type

    # 设置一个阈值，避免误判
    if max_similarity < 0.8:
        return 'unknown'

    return best_match_type


def main_detector(image_path):
    """
    主检测函数，根据图像内容调用相应的缺陷检测函数。
    """
    print(f"--- 正在分析图片: {os.path.basename(image_path)} ---")

    # --- 调用分类函数 ---
    defect_type = classify_by_similarity(image_path)

    if defect_type == 'brown_spot':
        print("检测到棕色斑点特征，正在启动棕色斑点检测程序。")
        detect_brown_spots(image_path)
    elif defect_type == 'black_spots':
        print("检测到黑点特征，正在启动黑点检测程序。")
        detect_black_spots(image_path)
    elif defect_type == 'dent':
        print("检测到凹陷特征，正在启动凹陷检测程序。")
        detect_dent(image_path)
    elif defect_type == 'foreign_object':
        print("检测到异物特征，正在启动异物检测程序。")
        detect_foreign_object(image_path)
    else:
        print("未检测到已知的缺陷类型。")

    print("---------------------------------------")
    cv2.waitKey(1000)


if __name__ == "__main__":
    # image_path = 'dent.bmp'
    # image_path = 'black_spots.bmp'
    # image_path = 'brown_spots.bmp'
    image_path = 'foreign_object.bmp'
    main_detector(image_path)