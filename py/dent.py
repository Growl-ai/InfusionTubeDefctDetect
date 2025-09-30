import cv2
import numpy as np
from extract_roi import extract_infusion_tube_roi as extract_infusion_tube

def detect_dent(image_path):
    """使用HSV颜色分割与形态学差异检测方法识别输液管的凹陷"""
    roi, annotated_img, img = extract_infusion_tube(
        image_path,
        defect_type='dent',
    )
    output_img = img.copy()
    
    # HSV颜色空间转换
    hsv_img = cv2.cvtColor(roi, cv2.COLOR_BGR2HSV)
    
    # HSV阈值提取输液管主体
    lower_blue = np.array([0, 123, 35])
    upper_blue = np.array([180, 255, 255])
    hsv_mask = cv2.inRange(hsv_img, lower_blue, upper_blue)

    # 形态学操作检测凹陷
    kernel_close = np.ones((9, 9), np.uint8)
    closed_mask = cv2.morphologyEx(hsv_mask, cv2.MORPH_CLOSE, kernel_close, iterations=2)

    kernel_open = cv2.getStructuringElement(cv2.MORPH_RECT, (45, 5))
    opened_mask = cv2.morphologyEx(closed_mask, cv2.MORPH_OPEN, kernel_open, iterations=1)

    # 计算差异找出凹陷区域
    diff_mask = cv2.absdiff(closed_mask, opened_mask)

    # 轮廓查找与筛选
    contours, _ = cv2.findContours(diff_mask, cv2.RETR_EXTERNAL, cv2.CHAIN_APPROX_SIMPLE)

    dent_detected = 0
    valid_dents_coords = []
    
    if contours:
        main_contours, _ = cv2.findContours(closed_mask, cv2.RETR_EXTERNAL, cv2.CHAIN_APPROX_SIMPLE)
        if main_contours:
            y_start = img.shape[0] * 0.4   
            y_end = img.shape[0] * 0.5  
            
            for contour in contours:
                area = cv2.contourArea(contour)
                x, y, w, h = cv2.boundingRect(contour)

                if area > 10 and y_start < y < y_end:
                    dent_detected += 1
                    valid_dents_coords.append((x, y, w, h))

    # 绘制检测结果
    if valid_dents_coords:
        all_x1 = [c[0] for c in valid_dents_coords]
        all_y1 = [c[1] for c in valid_dents_coords]
        all_x2 = [c[0] + c[2] for c in valid_dents_coords]
        all_y2 = [c[1] + c[3] for c in valid_dents_coords]

        final_x1 = min(all_x1)
        final_y1 = min(all_y1)
        final_x2 = max(all_x2)
        final_y2 = max(all_y2)

        x_padding, y_padding = 20, 5
        final_x1_padded = max(0, final_x1 - x_padding)
        final_y1_padded = max(0, final_y1 - y_padding)
        final_x2_padded = min(img.shape[1], final_x2 + x_padding)
        final_y2_padded = min(img.shape[0], final_y2 + y_padding)

        cv2.rectangle(output_img, (final_x1_padded, final_y1_padded),
                      (final_x2_padded, final_y2_padded), (0, 0, 255), 2)

    print(f"检测到的凹陷数量: {dent_detected}")
    return output_img, dent_detected

if __name__ == "__main__":
    image_path = 'dent.bmp'
    result_img, count = detect_dent(image_path)
    cv2.namedWindow("检测结果", cv2.WINDOW_NORMAL)
    cv2.imshow("检测结果", result_img)
    cv2.waitKey(0)
    cv2.destroyAllWindows()