// DefectDetectMFCDlg.cpp: 实现文件

#include "pch.h"
#include "framework.h"
#include "DefectDetectMFC.h"
#include "DefectDetectMFCDlg.h"
#include "afxdialogex.h"
//#include <afxwin.h>   
//#include <afxext.h> 
#include <atlimage.h>  // 对于 CImage 类
#include "Resource.h" // 确保有这行或者被间接包含
#include <string>
#include <opencv2/opencv.hpp>
#include <algorithm>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// 用于应用程序“关于”菜单项的 CAboutDlg 对话框

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

// 实现
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CDefectDetectMFCDlg 对话框



CDefectDetectMFCDlg::CDefectDetectMFCDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DEFECTDETECTMFC_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CDefectDetectMFCDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT_IMAGE_PATH, m_editImagePath);
	DDX_Control(pDX, IDC_PICTURE_ORIGINAL, m_pictureOriginal);
	DDX_Control(pDX, IDC_PICTURE_RESULT, m_pictureResult);
	DDX_Control(pDX, IDC_STATIC_IMAGE_PATH, m_staticImagePath);
	DDX_Control(pDX, IDC_STATIC_RESULT, m_staticResult);
}

BEGIN_MESSAGE_MAP(CDefectDetectMFCDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_BUTTON_SELECT_IMAGE, &CDefectDetectMFCDlg::OnClickedButtonSelectImage)
	ON_BN_CLICKED(IDC_BUTTON_START_DETECT, &CDefectDetectMFCDlg::OnClickedButtonStartDetect)
	ON_BN_CLICKED(IDC_BUTTON_EXIT, &CDefectDetectMFCDlg::OnClickedButtonExit)
	
END_MESSAGE_MAP()


// CDefectDetectMFCDlg 消息处理程序

BOOL CDefectDetectMFCDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 将“关于...”菜单项添加到系统菜单中。

	// IDM_ABOUTBOX 必须在系统命令范围内。
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != nullptr)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// 设置此对话框的图标。  当应用程序主窗口不是对话框时，框架将自动
	//  执行此操作
	SetIcon(m_hIcon, TRUE);			// 设置大图标
	SetIcon(m_hIcon, FALSE);		// 设置小图标

	// TODO: 在此添加额外的初始化代码
	// === 添加 List Control 的初始化代码 ===
	
	return TRUE;  // 除非将焦点设置到控件，否则返回 TRUE
}

void CDefectDetectMFCDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// 如果向对话框添加最小化按钮，则需要下面的代码
//  来绘制该图标。  对于使用文档/视图模型的 MFC 应用程序，
//  这将由框架自动完成。

void CDefectDetectMFCDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 用于绘制的设备上下文

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 使图标在工作区矩形中居中
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 绘制图标
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

//当用户拖动最小化窗口时系统调用此函数取得光标
//显示。
HCURSOR CDefectDetectMFCDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}


void CDefectDetectMFCDlg::OnClickedButtonSelectImage()
{
	// TODO: 在此添加控件通知处理程序代码
	// CFileDialog 是 MFC 提供的文件对话框类，参数如下：
	// 一 FALSE 表示“打开”对话框，TRUE 表示“保存”对话框
	// 二是默认文件扩展名；三是默认文件名；五是文件类型过滤器
	// 第四个参数是对话框样式，OFN_FILEMUSTEXIST 表示用户选择的文件必须存在
	
	CFileDialog fileDlg(TRUE, _T("*.jpg"), NULL, OFN_FILEMUSTEXIST | OFN_HIDEREADONLY, _T("Image Files (*.jpg;*.jpeg;*.png;*.bmp)|*.jpg;*.jpeg;*.png;*.bmp|All Files (*.*)|*.*||"), this);

	// 显示文件选择对话框
	if (fileDlg.DoModal() == IDOK)
	{
		// 如果用户点击了“确定”,则获取用户选择的文件完整路径
		CString strFilePath = fileDlg.GetPathName();

		// 将文件路径保存到一个成员变量中，在程序内部存储数据，方便不同函数间共享
		m_strImagePath = strFilePath;
		// 编辑框在界面上显示路径
		 CEdit* pEdit = (CEdit*)GetDlgItem(IDC_EDIT_IMAGE_PATH); // IDC_EDIT_PATH 是你编辑框的ID
		 if (pEdit)
		 {
		     pEdit->SetWindowText(strFilePath);
		 }
		 // 添加立即显示图片的代码
		 std::string imagePath = CT2A(m_strImagePath.GetString());
		 cv::Mat originalImage = cv::imread(imagePath);
		 if (!originalImage.empty())
		 {
			 CImage cimageOriginal;
			 if (MatToCImage(originalImage, cimageOriginal)) {
				 ShowCImageInPictureCtrl(cimageOriginal, m_pictureOriginal);
			 }
			 else {
				 AfxMessageBox(_T("图片转换失败"));
			 }
		 }
	}
}

void CDefectDetectMFCDlg::OnClickedButtonStartDetect()
{
	// 1. 获取图片路径并检查
	if (m_strImagePath.IsEmpty())
	{
		AfxMessageBox(_T("请先选择图片文件！"));
		return;
	}

	// 2. 将 CString 路径转换为 std::string
	std::string imagePath = CT2A(m_strImagePath.GetString());

	// 3. 使用 OpenCV 加载原始图片
	cv::Mat originalImage = cv::imread(imagePath);
	if (originalImage.empty())
	{
		AfxMessageBox(_T("图片加载失败，请检查文件是否存在。"));
		return;
	}

	// 显示原始图片在左侧 Picture Control
	// 获取 Picture Control 的设备上下文 (DC)
	//CDC* pOriginalDC = m_pictureOriginal.GetDC();
	//// 如果获取成功
	//if (pOriginalDC)
	//{
	//	CRect rectOriginal;
	//	m_pictureOriginal.GetClientRect(&rectOriginal);
	//	CImage cimageOriginal = MatToCImage(originalImage);
	//	cimageOriginal.StretchBlt(pOriginalDC->GetSafeHdc(), rectOriginal, SRCCOPY);
	//	// 释放设备上下文
	//	m_pictureOriginal.ReleaseDC(pOriginalDC);
	//}
	
	// 5. 调用核心的综合检测算法
	try
	{
		// 实例化特征提取器，传入模型路径。你可以在对话框类中将其作为成员变量，
		// 以避免每次点击都重新加载模型，这里为了演示方便，我直接实例化。
		// 检查模型文件是否存在
		CString modelPath = _T("models/feature_extractor.pt");
		if (!PathFileExists(modelPath))
		{
			AfxMessageBox(_T("模型文件不存在！"));
			return;
		}
		// 实例化特征提取器
		FeatureExtractor extractor(std::string(CT2A(modelPath.GetString())));
		//FeatureExtractor extractor("models/feature_extractor.pt");

		// 调用主检测函数，它会根据深度学习结果调用对应的具体检测器
		std::string defect_type = classify_by_similarity(extractor, imagePath);

		// 定义一个 Mat 用于存储最终结果图像
		cv::Mat resultImage;
		std::string resultText = "未检测到已知缺陷";
		int defectCount = 0;

		if (defect_type == "brown_spot") {
			// 调用棕斑检测
			BrownSpotDetectionResult result = detect_brown_spots(imagePath);
			resultImage = result.resultImage;
			resultText = "棕斑";
			defectCount = result.spotCount;
		}
		else if (defect_type == "black_spots") {
			// 调用黑斑检测
			BlackSpotDetectionResult result = detect_black_spots(imagePath);
			resultImage = result.resultImage;
			resultText = "黑斑";
			defectCount = result.spotCount;
		}
		else if (defect_type == "dent") {
			// 调用凹陷检测
			DentDetectionResult result = detect_dent(imagePath);
			resultImage = result.resultImage;
			resultText = "凹陷";
			defectCount = result.dentCount;
		}
		else if (defect_type == "foreign_object") {
			// 调用异物检测
			ForeignObjectDetectionResult result = detect_foreign_object(imagePath);
			resultImage = result.resultImage;
			resultText = "异物";
			defectCount = result.objectCount;
		}

		// 6. 显示结果图像
		if (!resultImage.empty())
		{
			/*CDC* pResultDC = m_pictureResult.GetDC();
			if (pResultDC)
			{
				CRect rectResult;
				m_pictureResult.GetClientRect(&rectResult);
				CImage cimageResult;
				if (!MatToCImage(resultImage, cimageResult)) {
					AfxMessageBox(_T("图片转换失败"));
					return;
				}
				cimageResult.StretchBlt(pResultDC->GetSafeHdc(), rectResult, SRCCOPY);
				m_pictureResult.ReleaseDC(pResultDC);
			}*/
			CImage cimageResult;
			if (MatToCImage(resultImage, cimageResult)) {
				ShowCImageInPictureCtrl(cimageResult, m_pictureResult);
			}
			else {
				AfxMessageBox(_T("结果图转换失败"));
			}
		}

		// 7. 更新 List Control 中的结果
		CString resultDisplay;
		if (defectCount > 0)
		{
			resultDisplay.Format(_T("缺陷类型: %s\n数量: %d"),
				CString(resultText.c_str()), defectCount);
		}
		else
		{
			resultDisplay = _T("未检测到已知缺陷");
		}
		m_staticResult.SetWindowText(resultDisplay);
	}
	catch (const c10::Error& e)
	{
		std::string errMsg = "Torch 错误: " + std::string(e.what());
		AfxMessageBox(CA2W(errMsg.c_str()));
	}
	catch (const std::exception& e)
	{
		std::string errMsg = "算法运行错误: " + std::string(e.what());
		AfxMessageBox(CA2W(errMsg.c_str()));
	}
	catch (...)
	{
		AfxMessageBox(_T("发生未知异常！"));
	}

	AfxMessageBox(_T("缺陷检测完成！"));
}

void CDefectDetectMFCDlg::OnClickedButtonExit()
{
	// TODO: 在此添加控件通知处理程序代码
	// 调用 OnOK() 函数，关闭对话框
	OnOK();
}
// **实现：将 cv::Mat 转换为 CImage**
// 原理：CImage 是 MFC/ATL 提供的图像处理类，比 CBitmap 灵活，易于在控件中显示。
// 修改后的 MatToCImage 函数
bool CDefectDetectMFCDlg::MatToCImage(cv::Mat& mat, CImage& cimage)
{
	if (mat.empty())
		return false;

	// 确保目标 CImage 对象是空的
	if (!cimage.IsNull())
		cimage.Destroy();

	int nChannels = mat.channels();
	if (nChannels == 3) {
		// 创建 32 位图像而不是 24 位，这样可以避免对齐问题
		if (!cimage.Create(mat.cols, mat.rows, 32))
			return false;

		// BGR 到 RGB 的转换
		cv::Mat matRGB;
		cv::cvtColor(mat, matRGB, cv::COLOR_BGR2RGB);

		// 逐像素复制数据（避免内存对齐问题）
		for (int y = 0; y < mat.rows; y++) {
			BYTE* pDest = (BYTE*)cimage.GetBits() + y * cimage.GetPitch();
			BYTE* pSrc = matRGB.ptr(y);

			for (int x = 0; x < mat.cols; x++) {
				pDest[0] = pSrc[2]; // R
				pDest[1] = pSrc[1]; // G
				pDest[2] = pSrc[0]; // B
				pDest[3] = 0;       // A (不透明)

				pDest += 4;
				pSrc += 3;
			}
		}
	}
	else if (nChannels == 1) {
		if (!cimage.Create(mat.cols, mat.rows, 8))
			return false;

		// 创建灰度调色板
		RGBQUAD palette[256];
		for (int i = 0; i < 256; i++) {
			palette[i].rgbBlue = palette[i].rgbGreen = palette[i].rgbRed = (BYTE)i;
			palette[i].rgbReserved = 0;
		}
		cimage.SetColorTable(0, 256, palette);

		// 复制数据
		for (int y = 0; y < mat.rows; y++) {
			BYTE* pDest = (BYTE*)cimage.GetBits() + y * cimage.GetPitch();
			BYTE* pSrc = mat.ptr(y);
			memcpy(pDest, pSrc, mat.cols);
		}
	}
	else {
		return false;
	}

	return true;
}

// 新增：通用函数 - 在 Picture Control 中显示 CImage
// 修改后的 ShowCImageInPictureCtrl 函数
void CDefectDetectMFCDlg::ShowCImageInPictureCtrl(CImage& cimage, CStatic& pictureCtrl)
{
	if (cimage.IsNull()) {
		AfxMessageBox(_T("图片数据无效"));
		return;
	}

	CDC* pDC = pictureCtrl.GetDC();
	if (!pDC) return;

	CRect rectCtrl;
	pictureCtrl.GetClientRect(&rectCtrl);

	// 创建内存DC用于双缓冲
	CDC memDC;
	memDC.CreateCompatibleDC(pDC);

	// 不要使用 Detach()，而是创建临时位图副本
	CBitmap tempBitmap;
	tempBitmap.CreateCompatibleBitmap(pDC, cimage.GetWidth(), cimage.GetHeight());
	CBitmap* pOldBmp = memDC.SelectObject(&tempBitmap);

	// 将 CImage 绘制到内存DC
	cimage.BitBlt(memDC.GetSafeHdc(), 0, 0, SRCCOPY);

	// 计算缩放：保持宽高比，居中控件显示
	double scaleX = (double)rectCtrl.Width() / cimage.GetWidth();
	double scaleY = (double)rectCtrl.Height() / cimage.GetHeight();
	double scale = std::min(scaleX, scaleY);

	int newW = (int)(cimage.GetWidth() * scale);
	int newH = (int)(cimage.GetHeight() * scale);
	int x = (rectCtrl.Width() - newW) / 2;
	int y = (rectCtrl.Height() - newH) / 2;

	// 设置拉伸模式并绘制
	pDC->SetStretchBltMode(COLORONCOLOR);
	pDC->StretchBlt(x, y, newW, newH,
		&memDC, 0, 0,
		cimage.GetWidth(), cimage.GetHeight(),
		SRCCOPY);

	memDC.SelectObject(pOldBmp); // 恢复原来的位图
	pictureCtrl.ReleaseDC(pDC);
}

