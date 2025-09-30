# 医疗输液管缺陷检测系统

## 项目简介

基于 MFC 和 OpenCV 的医疗输液管综合缺陷检测系统，能够自动检测输液管中的多种缺陷类型，包括黑点、棕点、凹陷和异物。

## 项目结构

```
项目根目录/
├── cpp/                    # C++ MFC 应用程序
│   ├── include/           # 头文件
│   ├── src/               # 源文件
│   ├── DefectDetectMFC.vcxproj          # Visual Studio 项目文件
│   └── DefectDetectMFC.vcxproj.filters  # 项目过滤器
├── py/                    # Python 检测脚本
│   ├── black_spots.py     # 黑点检测
│   ├── brown_spot.py      # 棕点检测
│   ├── dent.py            # 凹陷检测
│   ├── foreign_object.py  # 异物检测
│   ├── extract_roi.py     # ROI 区域提取
│   ├── export_model.py    # 模型导出
│   └── main.py            # Python 主程序
├── models/                # 训练好的模型文件
├── imgs/                  # 测试图像资源
├── requirements.txt       # Python 依赖包列表
└── .gitignore            # Git 忽略规则
```

## 功能特性

- 🔍 **黑点检测** - 基于阈值分割和形态学操作
- 🔍 **棕点检测** - 使用 HSV 颜色空间分析
- 🔍 **凹陷检测** - 形态学差异检测方法
- 🔍 **异物检测** - 轮廓形状和长宽比分析
- 🎯 **ROI 自动提取** - 精确提取输液管区域
- 🤖 **深度学习模型** - 基于 PyTorch 的特征提取

## 环境要求

### C++ 部分
- Windows 10/11
- Visual Studio 2019+
- MFC 组件
- OpenCV 4.x
- LibTorch (PyTorch C++ API)

### Python 部分
- Python 3.8+
- OpenCV-Python
- PyTorch
- NumPy

## 快速开始

### Python 脚本使用
1. 安装依赖：
```bash
pip install -r requirements.txt
```

2. 运行检测脚本：
```bash
cd py
python main.py                 # 运行主程序
python black_spots.py         # 单独运行黑点检测
python brown_spot.py          # 单独运行棕点检测
python dent.py                # 单独运行凹陷检测
python foreign_object.py      # 单独运行异物检测
```

### C++ 应用程序编译
1. 使用 Visual Studio 打开 `cpp/DefectDetectMFC.vcxproj`
2. 配置项目依赖（OpenCV、LibTorch）
3. 选择 x64 平台编译
4. 运行生成的可执行文件

## 检测算法说明

### 黑点检测
- 灰度转换和自适应阈值分割
- 形态学膨胀操作增强斑点
- 基于面积和颜色特征的斑点筛选

### 棕点检测
- HSV 颜色空间棕色范围检测
- 形态学开闭运算去噪
- 轮廓面积过滤

### 凹陷检测
- HSV 颜色分割提取输液管主体
- 形态学闭运算填补空洞
- 水平核开运算检测凹陷差异

### 异物检测
- HSV 高亮度区域分割
- 轮廓形状和长宽比分析
- 多特征融合识别

## 模型文件

- `models/feature_extractor.pt` - PyTorch 特征提取模型
- 用于深度学习辅助的特征提取和分类

## 许可证

MIT License

## 技术支持

如有问题请联系项目维护者