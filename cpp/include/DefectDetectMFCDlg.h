
// DefectDetectMFCDlg.h: 头文件
#pragma once
//#include <commctrl.h>
#include "FeatureExtractor.h"
#include "ExtractROI.h"
#include "BlackSpotsDetector.h"
#include "BrownSpotDetector.h"
#include "DentDetector.h"
#include "ForeignObjectDetector.h"
#include <opencv2/opencv.hpp>
#include <string>

// CDefectDetectMFCDlg 对话框
class CDefectDetectMFCDlg : public CDialogEx
{
// 构造
public:
	CDefectDetectMFCDlg(CWnd* pParent = nullptr);	// 标准构造函数

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DEFECTDETECTMFC_DIALOG };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 支持


// 实现
protected:
	HICON m_hIcon;

	// 生成的消息映射函数
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnClickedButtonSelectImage();
	afx_msg void OnClickedButtonStartDetect();
	afx_msg void OnClickedButtonExit();
	// **辅助函数声明**：用于将OpenCV Mat转换为CImage
	bool MatToCImage(cv::Mat& mat, CImage& cimage);
	// 添加 ShowCImageInPictureCtrl 函数声明
	void ShowCImageInPictureCtrl(CImage& cimage, CStatic& pictureCtrl);
private: // 通常把成员变量放在 private 下
	CString m_strImagePath;		
public:
	CEdit m_editImagePath;
	CStatic m_pictureOriginal;
	CStatic m_pictureResult;
	CStatic m_staticImagePath;
	CStatic m_staticResult;	
};
