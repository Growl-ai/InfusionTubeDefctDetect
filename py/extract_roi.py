import cv2
import numpy as np


def extract_infusion_tube_roi(image_path, defect_type, min_area=5000):
    """
    根据缺陷类型，使用不同的方法提取输液管ROI。

    参数:
    image_path (str): 图像文件路径。
    defect_type (str): 缺陷类型，可选值："black_spots", "brown_spots", "dent", "foreign_object"
    min_area (int): 最小轮廓面积，用于过滤小噪声。

    返回:
    tuple: (提取出的ROI图像, 原始图像上带有ROI框的图像)。
    None: 如果没有找到合适的轮廓。
    """
    try:
        # 1. 读取图像
        image = cv2.imread(image_path)
        if image is None:
            raise ValueError("无法读取图像，请检查路径")
        origin = image.copy()

        # 2. 根据缺陷类型设置HSV阈值范围
        hsv_ranges = {
            "black_spots": {"lower": np.array([80, 15, 120]), "upper": np.array([130, 255, 255])},
            "brown_spots": {"lower": np.array([0, 14, 100]), "upper": np.array([160, 255, 230])},
            "dent": {"lower": np.array([104, 41, 60]), "upper": np.array([180, 255, 255])},
            "foreign_object": {"lower": np.array([104, 16, 36]), "upper": np.array([135, 255, 215])}
        }
        if defect_type not in hsv_ranges:
            raise ValueError(f"不支持的缺陷类型: {defect_type}")

        lower_hsv = hsv_ranges[defect_type]["lower"]
        upper_hsv = hsv_ranges[defect_type]["upper"]

        # 3. HSV阈值分割与形态学处理
        hsv = cv2.cvtColor(image, cv2.COLOR_BGR2HSV)
        mask_hsv = cv2.inRange(hsv, lower_hsv, upper_hsv)

        kernel_open = np.ones((5, 5), np.uint8)
        opened_mask = cv2.morphologyEx(mask_hsv, cv2.MORPH_OPEN, kernel_open, iterations=1)

        kernel_close = np.ones((15, 15), np.uint8)
        closed_mask = cv2.morphologyEx(opened_mask, cv2.MORPH_CLOSE, kernel_close, iterations=3)

        # 4. 寻找并筛选最大轮廓
        contours, _ = cv2.findContours(closed_mask, cv2.RETR_EXTERNAL, cv2.CHAIN_APPROX_SIMPLE)
        if not contours:
            raise ValueError("未检测到任何轮廓")
        max_contour = max(contours, key=cv2.contourArea)

        if cv2.contourArea(max_contour) < min_area:
            raise ValueError("最大轮廓面积过小，可能不是输液管")

        # 5. 根据缺陷类型选择ROI提取方式
        annotated_image = origin.copy()
        final_roi = None

        if defect_type == "dent":
            # 使用多边形掩膜提取ROI，适用于弯曲和变形
            mask = np.zeros_like(image, dtype=np.uint8)
            cv2.drawContours(mask, [max_contour], 0, (255, 255, 255), -1)
            final_roi = cv2.bitwise_and(origin, mask)

            # 绘制轮廓
            cv2.drawContours(annotated_image, [max_contour], 0, (0, 255, 0), 2)

        else:  # "black_spots", "brown_spots", "foreign_object"
            # 使用最小外接矩形提取ROI，适用于规则形状
            rect = cv2.minAreaRect(max_contour)
            box = cv2.boxPoints(rect)
            box = np.int0(box)

            # 生成最小外接矩形的掩膜
            mask = np.zeros_like(image, dtype=np.uint8)
            cv2.drawContours(mask, [box], 0, (255, 255, 255), -1)
            final_roi = cv2.bitwise_and(origin, mask)

            # 绘制最小外接矩形
            cv2.drawContours(annotated_image, [box], 0, (0, 255, 0), 2)

        # 6. 显示结果
        cv2.namedWindow('Closed_Mask', cv2.WINDOW_NORMAL)
        cv2.imshow('Closed_Mask', closed_mask)
        cv2.namedWindow('Annotated_Image_with_ROI', cv2.WINDOW_NORMAL)
        cv2.imshow('Annotated_Image_with_ROI', annotated_image)
        cv2.namedWindow('Final_ROI', cv2.WINDOW_NORMAL)
        cv2.imshow('Final_ROI', final_roi)

        return final_roi, annotated_image, origin

    except Exception as e:
        print(f"处理失败：{e}")
        return None, None


# 使用示例
if __name__ == "__main__":
    defect_types = ["black_spots", "brown_spots", "dent", "foreign_object"]
    image_list = ["black_spots.bmp", "brown_spots.bmp", "dent.bmp", "foreign_object.bmp"]
    index = 0
    current_type = defect_types[index]  # 当前处理的缺陷类型
    # image_file = "foreign2.bmp"
    image_file = image_list[index]

    roi_img, annotated_img = extract_infusion_tube_roi(
        image_file,
        defect_type=current_type
    )

    if roi_img is not None:
        cv2.waitKey(0)
    cv2.destroyAllWindows()