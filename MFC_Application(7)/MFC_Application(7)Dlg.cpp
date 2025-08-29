
// MFC_Application(7)Dlg.cpp: 实现文件
//

#include "pch.h"
#include "framework.h"
#include "MFC_Application(7).h"
#include "MFC_Application(7)Dlg.h"
#include "afxdialogex.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif
#include <cassert>
#include "CTest.h"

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


// CMFCApplication7Dlg 对话框



CMFCApplication7Dlg::CMFCApplication7Dlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_MFC_APPLICATION7_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CMFCApplication7Dlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CMFCApplication7Dlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_BUTTON_1, &CMFCApplication7Dlg::OnBnClickedButton1)
	ON_BN_CLICKED(IDC_BUTTON_2, &CMFCApplication7Dlg::OnBnClickedButton2)
	ON_BN_CLICKED(IDC_BUTTON_3, &CMFCApplication7Dlg::OnBnClickedButton3)
	ON_BN_CLICKED(IDC_BUTTON_4, &CMFCApplication7Dlg::OnBnClickedButton4)
	ON_BN_CLICKED(IDC_BUTTON_5, &CMFCApplication7Dlg::OnBnClickedButton5)
	ON_BN_CLICKED(IDC_BUTTON_6, &CMFCApplication7Dlg::OnBnClickedButton6)
	ON_BN_CLICKED(IDC_BUTTON_7, &CMFCApplication7Dlg::OnBnClickedButton7)
	ON_BN_CLICKED(IDC_BUTTON_8, &CMFCApplication7Dlg::OnBnClickedButton8)
	ON_BN_CLICKED(IDC_BUTTON_9, &CMFCApplication7Dlg::OnBnClickedButton9)
	ON_BN_CLICKED(IDC_BUTTON_0, &CMFCApplication7Dlg::OnBnClickedButton0)
	ON_BN_CLICKED(IDC_BUTTON_EQUALS, &CMFCApplication7Dlg::OnBnClickedButtonEquals)
	ON_BN_CLICKED(IDC_BUTTON_ADDITION, &CMFCApplication7Dlg::OnBnClickedButtonAddition)
	ON_BN_CLICKED(IDC_BUTTONSUBTRACTION, &CMFCApplication7Dlg::OnBnClickedButtonsubtraction)
	ON_BN_CLICKED(IDC_BUTTON_MULTIPLICATION, &CMFCApplication7Dlg::OnBnClickedButtonMultiplication)
	ON_BN_CLICKED(IDC_BUTTON_DIVISION, &CMFCApplication7Dlg::OnBnClickedButtonDivision)
	ON_BN_CLICKED(IDC_CHANGESIGN, &CMFCApplication7Dlg::OnBnClickedChangesign)
	ON_BN_CLICKED(IDC_BUTTON_POINT, &CMFCApplication7Dlg::OnBnClickedButtonPoint)
	ON_BN_CLICKED(IDC_BUTTON_ONE_OVER_X, &CMFCApplication7Dlg::OnBnClickedButtonOneOverX)
	ON_BN_CLICKED(IDC_BUTTON_X_SQUARED, &CMFCApplication7Dlg::OnBnClickedButtonXSquared)
	ON_BN_CLICKED(IDC_BUTTON_THE_SQUARE_ROOT_OF_X, &CMFCApplication7Dlg::OnBnClickedButtonTheSquareRootOfX)
	ON_BN_CLICKED(IDC_BUTTON_PERCENT, &CMFCApplication7Dlg::OnBnClickedButtonPercent)
	ON_BN_CLICKED(IDC_BUTTON_CLEAR_ENTER, &CMFCApplication7Dlg::OnBnClickedButtonClearEnter)
	ON_BN_CLICKED(IDC_BUTTON_CLEAR, &CMFCApplication7Dlg::OnBnClickedButtonClear)
	ON_BN_CLICKED(IDC_BUTTON_DELETE, &CMFCApplication7Dlg::OnBnClickedButtonDelete)
	ON_STN_CLICKED(IDC_DISPLAY, &CMFCApplication7Dlg::OnStnClickedDisplay)

	ON_BN_CLICKED(IDC_TEST, &CMFCApplication7Dlg::OnBnClickedTest)
	ON_WM_UPDATEUISTATE()
	ON_WM_CTLCOLOR()

END_MESSAGE_MAP()


// CMFCApplication7Dlg 消息处理程序

BOOL CMFCApplication7Dlg::OnInitDialog()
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

	m_brushBlue.CreateSolidBrush(RGB(0, 120, 215));

	// 创建一个大字体
	m_displayFont.CreateFont(
		120,                        // 字高（像素），越大字越大
		0,                         // 字符宽度（0 表示自适应）
		0,                         // 字体角度（0 表示不旋转）
		0,                         // 倾斜角度
		FW_BOLD,                   // 字重：FW_NORMAL, FW_BOLD
		FALSE,                     // 是否斜体
		FALSE,                     // 是否下划线
		FALSE,                     // 是否删除线
		DEFAULT_CHARSET,           // 字符集
		OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY,
		DEFAULT_PITCH | FF_SWISS,
		L"微软雅黑"              // 字体名称   备用"Courier New" 
	);

	m_NumFont.CreateFont(
		33,                         // 字高（逻辑单位）
		0,                          // 字符宽度
		0,                          // 字体角度（0度）
		0,                          // 基线偏移角度
		FW_NORMAL,                  // 字重（FW_BOLD 加粗）
		FALSE,                      // 非斜体
		FALSE,                      // 非下划线
		FALSE,                      // 非删除线
		ANSI_CHARSET,
		OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY,
		DEFAULT_PITCH | FF_SWISS,
		_T("微软雅黑")				// 字体名称
	);             

	m_OperationFont.CreateFont(
		32,                         // 字高（逻辑单位）
		0,                          // 字符宽度
		0,                          // 字体角度（0度）
		0,                          // 基线偏移角度
		FW_NORMAL,                  // 字重（FW_BOLD 加粗）
		FALSE,                      // 非斜体
		FALSE,                      // 非下划线
		FALSE,                      // 非删除线
		ANSI_CHARSET,
		OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY,
		DEFAULT_PITCH | FF_SWISS,
		_T("微软雅黑")				// 字体名称
	);

	// 将字体应用到静态文本控件
	GetDlgItem(IDC_DISPLAY)->SetFont(&m_displayFont);
	UINT buttonNumIDs[] = {
	   IDC_BUTTON_0,
	   IDC_BUTTON_1,
	   IDC_BUTTON_2,
	   IDC_BUTTON_3,
	   IDC_BUTTON_4,
	   IDC_BUTTON_5,
	   IDC_BUTTON_6,
	   IDC_BUTTON_7,
	   IDC_BUTTON_8,
	   IDC_BUTTON_9
	};

	for (int i = 0; i < _countof(buttonNumIDs); i++)
	{
		CButton* pBtn = (CButton*)GetDlgItem(buttonNumIDs[i]);
		if (pBtn)
		{
			pBtn->SetFont(&m_NumFont);
		}
	}

	GetDlgItem(IDC_DISPLAY)->SetFont(&m_displayFont);
	UINT buttonOperationIDs[] = {
		//IDC_BUTTON_ONE_OVER_X,
		//IDC_BUTTON_X_SQUARED,
		//IDC_BUTTON_THE_SQUARE_ROOT_OF_X,
		IDC_BUTTON_DIVISION,
		IDC_BUTTON_MULTIPLICATION,
		IDC_BUTTONSUBTRACTION,
		IDC_BUTTON_ADDITION,
		IDC_BUTTON_EQUALS,
		IDC_BUTTON_POINT,
		IDC_CHANGESIGN,
		//IDC_BUTTON_DELETE
	};

	for (int i = 0; i < _countof(buttonOperationIDs); i++)
	{
		CButton* pBtn = (CButton*)GetDlgItem(buttonOperationIDs[i]);
		if (pBtn)
		{
			pBtn->SetFont(&m_OperationFont);
		}
	}

	return TRUE;  // 除非将焦点设置到控件，否则返回 TRUE
}

void CMFCApplication7Dlg::OnSysCommand(UINT nID, LPARAM lParam)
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

void CMFCApplication7Dlg::OnPaint()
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
HCURSOR CMFCApplication7Dlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}


void CMFCApplication7Dlg::OnBnClickedButton1()
{
	// TODO: 在此添加控件通知处理程序代码
	calculator.mixedVec.push_back(1.0);
	calculator.UpdateDisplayWithDigit();
	UpdateDisplay();
}

void CMFCApplication7Dlg::OnBnClickedButton2()
{
	// TODO: 在此添加控件通知处理程序代码
	calculator.mixedVec.push_back(2.0);
	calculator.UpdateDisplayWithDigit();
	UpdateDisplay();
}

void CMFCApplication7Dlg::OnBnClickedButton3()
{
	// TODO: 在此添加控件通知处理程序代码
	calculator.mixedVec.push_back(3.0);
	calculator.UpdateDisplayWithDigit();
	UpdateDisplay();
}

void CMFCApplication7Dlg::OnBnClickedButton4()
{
	// TODO: 在此添加控件通知处理程序代码
	calculator.mixedVec.push_back(4.0);
	calculator.UpdateDisplayWithDigit();
	UpdateDisplay();
}

void CMFCApplication7Dlg::OnBnClickedButton5()
{
	// TODO: 在此添加控件通知处理程序代码
	calculator.mixedVec.push_back(5.0);
	calculator.UpdateDisplayWithDigit();
	UpdateDisplay();
}

void CMFCApplication7Dlg::OnBnClickedButton6()
{
	// TODO: 在此添加控件通知处理程序代码
	calculator.mixedVec.push_back(6.0);
	calculator.UpdateDisplayWithDigit();
	UpdateDisplay();
}

void CMFCApplication7Dlg::OnBnClickedButton7()
{
	// TODO: 在此添加控件通知处理程序代码
	calculator.mixedVec.push_back(7.0);
	calculator.UpdateDisplayWithDigit();
	UpdateDisplay();
}

void CMFCApplication7Dlg::OnBnClickedButton8()
{
	// TODO: 在此添加控件通知处理程序代码
	calculator.mixedVec.push_back(8.0);
	calculator.UpdateDisplayWithDigit();
	UpdateDisplay();
}

void CMFCApplication7Dlg::OnBnClickedButton9()
{
	// TODO: 在此添加控件通知处理程序代码
	calculator.mixedVec.push_back(9.0);
	calculator.UpdateDisplayWithDigit();
	UpdateDisplay();
}

void CMFCApplication7Dlg::OnBnClickedButton0()
{
	// TODO: 在此添加控件通知处理程序代码
	calculator.mixedVec.push_back(0.0);
	calculator.UpdateDisplayWithDigit();
	UpdateDisplay();
}

// 等于号
void CMFCApplication7Dlg::OnBnClickedButtonEquals()
{
	// TODO: 在此添加控件通知处理程序代码

	CString tempStr;
	calculator.Calculate();

	if (!calculator.hasCalculatorProblem) {
		tempStr = calculator.VariantToCString(calculator.result);

		// 标记记忆布尔
		calculator.hasMemory = true;

		// 显示结果
		calculator.displayStr = tempStr;
		UpdateDisplay();
	}
	else {
		tempStr = L"ERROR";

		// 重置计算错误标记
		calculator.hasCalculatorProblem = false;

		// 显示结果
		calculator.displayStr = tempStr;
		UpdateDisplay();

		// 还原控件显示文字
		calculator.displayStr = "";
	}

	// 清空当前输入，但保留记忆（m_values）
	calculator.mixedVec.clear();
}

void CMFCApplication7Dlg::OnBnClickedButtonAddition()
{
	// TODO: 在此添加控件通知处理程序代码
	calculator.mixedVec.push_back(CString(L"+"));
	calculator.UpdateDisplayWithDigit();
	UpdateDisplay();
}

void CMFCApplication7Dlg::OnBnClickedButtonsubtraction()
{
	// TODO: 在此添加控件通知处理程序代码
	calculator.mixedVec.push_back(CString(L"-"));
	calculator.UpdateDisplayWithDigit();
	UpdateDisplay();
}

void CMFCApplication7Dlg::OnBnClickedButtonMultiplication()
{
	// TODO: 在此添加控件通知处理程序代码
	calculator.mixedVec.push_back(CString(L"×"));
	calculator.UpdateDisplayWithDigit();
	UpdateDisplay();
}

void CMFCApplication7Dlg::OnBnClickedButtonDivision()
{
	// TODO: 在此添加控件通知处理程序代码
	calculator.mixedVec.push_back(CString(L"÷"));
	calculator.UpdateDisplayWithDigit();
	UpdateDisplay();
}

void CMFCApplication7Dlg::OnBnClickedChangesign()
{
	// TODO: 在此添加控件通知处理程序代码
	calculator.mixedVec.push_back(CString(L"±"));
	calculator.UpdateDisplayWithDigit();
	UpdateDisplay();

}

void CMFCApplication7Dlg::OnBnClickedButtonPoint()
{
	// TODO: 在此添加控件通知处理程序代码
	calculator.mixedVec.push_back(CString(L"."));
	calculator.UpdateDisplayWithDigit();
	UpdateDisplay();
}

void CMFCApplication7Dlg::OnBnClickedButtonOneOverX()
{
	// TODO: 在此添加控件通知处理程序代码
	calculator.mixedVec.push_back(CString(L"/")); // L"1/x"
	calculator.UpdateDisplayWithDigit();
	UpdateDisplay();
}

void CMFCApplication7Dlg::OnBnClickedButtonXSquared()
{
	// TODO: 在此添加控件通知处理程序代码
	calculator.mixedVec.push_back(CString(L"²")); // L"x^2"
	calculator.UpdateDisplayWithDigit();
	UpdateDisplay();
}

void CMFCApplication7Dlg::OnBnClickedButtonTheSquareRootOfX()
{
	// TODO: 在此添加控件通知处理程序代码
	calculator.mixedVec.push_back(CString(L"√")); // L"√x"
	calculator.UpdateDisplayWithDigit();
	UpdateDisplay();
}

void CMFCApplication7Dlg::OnBnClickedButtonPercent()
{
	// TODO: 在此添加控件通知处理程序代码
	calculator.mixedVec.push_back(CString(L"%"));
	calculator.UpdateDisplayWithDigit();
	UpdateDisplay();
}

void CMFCApplication7Dlg::OnBnClickedButtonClearEnter()
{
	// TODO: 在此添加控件通知处理程序代码

	if (calculator.mixedVec.empty()) {
		return;
	}

	// 查询栈，清除最后一个元素（即一直删除数字直到操作符）

	//AfxMessageBox(L"清除最后一个数字");
	while (!calculator.mixedVec.empty()) {
		if (std::holds_alternative<double>(calculator.mixedVec.back())) {
			calculator.mixedVec.pop_back();
			//AfxMessageBox(L"清除最后一个数字");

			// 删除最后一个字符
			if (!calculator.displayStr.IsEmpty()) {
				calculator.displayStr.Delete(calculator.displayStr.GetLength() - 1);
			}
		}
		else if (std::holds_alternative<CString>(calculator.mixedVec.back()) && std::get<CString>(calculator.mixedVec.back()) == L".") {
			calculator.mixedVec.pop_back();
			//AfxMessageBox(L"清除最后一个数字");

			// 删除最后一个字符
			if (!calculator.displayStr.IsEmpty()) {
				calculator.displayStr.Delete(calculator.displayStr.GetLength() - 1);
			}
		}
		else {
			break;
		}
	}
	UpdateDisplay();
}


void CMFCApplication7Dlg::OnBnClickedButtonClear()
{
	// TODO: 在此添加控件通知处理程序代码
	calculator.mixedVec.clear();
	calculator.f_values.clear();
	calculator.m_values.clear();
	calculator.displayStr.Empty();

	calculator.hasMemory = false;

	SetDlgItemText(IDC_DISPLAY, L"0");  // 显示到静态文本控件
}

void CMFCApplication7Dlg::OnBnClickedButtonDelete()
{
	// TODO: 在此添加控件通知处理程序代码
	if (calculator.mixedVec.empty()) {
		return;
	}
	calculator.mixedVec.pop_back();

	// 删除最后一个字符
	if (!calculator.displayStr.IsEmpty()) {
		calculator.displayStr.Delete(calculator.displayStr.GetLength() - 1);
	}
	UpdateDisplay();
}

void CMFCApplication7Dlg::OnStnClickedDisplay()
{
	// TODO: 在此添加控件通知处理程序代码


}

// 更新显示内容
void CMFCApplication7Dlg::UpdateDisplay()
{
	SetDlgItemText(IDC_DISPLAY, calculator.displayStr);  // 显示到静态文本控件
}

void CMFCApplication7Dlg::OnUpdateUIState(UINT /*nAction*/, UINT /*nUIElement*/)
{
	// 该功能要求使用 Windows 2000 或更高版本。
	// 符号 _WIN32_WINNT 和 WINVER 必须 >= 0x0500。
	// TODO: 在此处添加消息处理程序代码
}

//void CMFCApplication7Dlg::OnBnClickedButtonMemoryShow()
//{
//	// 显示记忆内容
//	CString memoryInfo;
//	const auto& memory = calculator.GetMemory();
//
//	for (const auto& item : memory) {
//		memoryInfo += calculator.VariantToCString(item) + L" ";
//	}
//
//	AfxMessageBox(L"记忆内容: " + memoryInfo);
//}

HBRUSH CMFCApplication7Dlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);

	// TODO:  在此更改 DC 的任何特性
	UINT nID = pWnd->GetDlgCtrlID();

	// TODO:  如果默认的不是所需画笔，则返回另一个画笔
	return hbr;
}


void CMFCApplication7Dlg::OnBnClickedTest() {

	AfxMessageBox(L"开始测试");
	CTest tester;
	tester.TestAllFunctions();

}
