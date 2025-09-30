import cv2
import numpy as np
from extract_roi import extract_infusion_tube_roi as extract_infusion_tube

def detect_foreign_object(image_path):
    """通过HSV颜色空间分割检测输液管中的白色异物"""
    roi, annotated_img, img = extract_infusion_tube(
        image_path,
        defect_type='foreign_object',
    )
    original_img = img.copy()
    
    # HSV颜色空间分割
    hsv = cv2.cvtColor(roi, cv2.COLOR_BGR2HSV)
    lower_hsv_bound = np.array([0, 0, 159])
    upper_hsv_bound = np.array([180, 56, 255])
    hsv_mask = cv2.inRange(hsv, lower_hsv_bound, upper_hsv_bound)

    # 轮廓检测
    contours, _ = cv2.findContours(hsv_mask, cv2.RETR_LIST, cv2.CHAIN_APPROX_SIMPLE)
    print(f"找到的轮廓数量: {len(contours)}")

    output_img = original_img.copy()
    detected_count = 0

    for contour in contours:
        x, y, w, h = cv2.boundingRect(contour)
        if h > 0 and w > 0:            
            aspect_ratio = w / h
        else:            
            continue

        area = cv2.contourArea(contour)

        # 基于面积和形状筛选
        if 300 < area < 3000 and 0.8 < aspect_ratio < 1.4:
            detected_count += 1
            cv2.rectangle(output_img, (x, y), (x + w, y + h), (0, 255, 0), 2)
            print(f"检测到异物 - 尺寸: w={w}, h={h}, 面积={area}, 长宽比={aspect_ratio:.2f}")

    print(f"检测到 {detected_count} 个异物" if detected_count else "未检测到异物")
    return output_img, detected_count

if __name__ == "__main__":
    result_img, count = detect_foreign_object('foreign2.bmp')
    cv2.namedWindow("检测结果", cv2.WINDOW_NORMAL)
    cv2.imshow("检测结果", result_img)
    cv2.waitKey(0)
    cv2.destroyAllWindows()