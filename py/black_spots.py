import cv2
import numpy as np
from extract_roi import extract_infusion_tube_roi as extract_infusion_tube

def detect_black_spots(image_path):
    """检测ROI中的黑色斑点并在原图上标记"""
    roi, annotated_img, img = extract_infusion_tube(
        image_path,
        defect_type='black_spots',
    )
    
    gray_roi = cv2.cvtColor(roi, cv2.COLOR_BGR2GRAY)
    blurred = cv2.GaussianBlur(gray_roi, (3, 3), 0)

    # 阈值分割提取黑色斑点
    _, thresh = cv2.threshold(blurred, 130, 255, cv2.THRESH_BINARY_INV)

    # 形态学操作增强斑点
    kernel = np.ones((3, 3), np.uint8)
    dilate = cv2.dilate(thresh, kernel, iterations=7)

    # 查找轮廓并筛选真实斑点
    contours, _ = cv2.findContours(dilate, cv2.RETR_EXTERNAL, cv2.CHAIN_APPROX_SIMPLE)
    min_area = 1
    max_area = 1000
    detected_spots = []

    for cnt in contours:
        area = cv2.contourArea(cnt)
        if min_area <= area < max_area:
            M = cv2.moments(cnt)
            if M["m00"] != 0:
                cx = int(M["m10"] / M["m00"])
                cy = int(M["m01"] / M["m00"])

                if 0 <= cx < img.shape[1] and 0 <= cy < img.shape[0]:
                    b, g, r = img[cy, cx]
                    if b < 160:  # 使用B通道值过滤
                        detected_spots.append(cnt)

    print(f"检测到 {len(detected_spots)} 个黑色斑点")

    # 在原图上标记斑点
    result_img = img.copy()
    for cnt in detected_spots:
        (cx, cy), radius = cv2.minEnclosingCircle(cnt)
        radius = max(2, int(radius))
        cv2.circle(result_img, (int(cx), int(cy)), radius, (0, 0, 255), 2)
        cv2.circle(result_img, (int(cx), int(cy)), 2, (255, 0, 0), -1)

    return result_img, len(detected_spots)

if __name__ == "__main__":
    image_path = "black_spots.bmp"
    result_img, count = detect_black_spots(image_path)
    cv2.namedWindow("检测结果", cv2.WINDOW_NORMAL)
    cv2.imshow("检测结果", result_img)
    cv2.waitKey(0)
    cv2.destroyAllWindows()