# export_model.py
import torch
import torchvision.models as models
import torch.nn as nn


# 1. 创建并修改模型结构
model = models.resnet18(weights=models.ResNet18_Weights.IMAGENET1K_V1)
# 移除最后一层以获取特征向量
model = nn.Sequential(*list(model.children())[:-1])
model.eval()

# 2. 定义与 main.py 相同的预处理
# 输入张量的大小必须与实际图片经过预处理后的大小一致 (1, 3, 224, 224)
# (批量大小, 通道数, 高, 宽)
example_input = torch.randn(1, 3, 224, 224)

# 3. 使用 torch.jit.trace 跟踪并导出模型
traced_script_module = torch.jit.trace(model, example_input)

# 4. 保存为 TorchScript 文件
traced_script_module.save("feature_extractor.pt")

print("模型已成功导出为 feature_extractor.pt")