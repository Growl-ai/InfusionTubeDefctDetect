import cv2
import numpy as np
from extract_roi import extract_infusion_tube_roi as extract_infusion_tube

def detect_brown_spots(image_path):
    """检测医疗输液管上的棕色斑点"""
    roi, annotated_img, image = extract_infusion_tube(
        image_path,
        defect_type='brown_spots',
    )
    output_image = image.copy()
    
    # HSV颜色空间转换和棕色范围检测
    hsv_image = cv2.cvtColor(roi, cv2.COLOR_BGR2HSV)
    lower_brown = np.array([0, 50, 20])
    upper_brown = np.array([30, 255, 150])
    mask = cv2.inRange(hsv_image, lower_brown, upper_brown)

    # 形态学操作去噪
    kernel = np.ones((3, 3), np.uint8)
    mask = cv2.morphologyEx(mask, cv2.MORPH_OPEN, kernel, iterations=1)
    mask = cv2.morphologyEx(mask, cv2.MORPH_CLOSE, kernel, iterations=1)

    # 查找轮廓并筛选
    contours, _ = cv2.findContours(mask, cv2.RETR_EXTERNAL, cv2.CHAIN_APPROX_SIMPLE)
    
    detected_spots_count = 0
    for contour in contours:
        area = cv2.contourArea(contour)
        if 5 < area < 1000:  # 过滤面积范围
            x, y, w, h = cv2.boundingRect(contour)
            cv2.rectangle(output_image, (x, y), (x + w, y + h), (0, 255, 0), 2)
            detected_spots_count += 1

    print(f"检测到 {detected_spots_count} 个棕色斑点")
    return output_image, detected_spots_count

if __name__ == "__main__":
    image_path = 'brown_spots.bmp'
    result_img, count = detect_brown_spots(image_path)
    cv2.namedWindow("检测结果", cv2.WINDOW_NORMAL)
    cv2.imshow("检测结果", result_img)
    cv2.waitKey(0)
    cv2.destroyAllWindows()