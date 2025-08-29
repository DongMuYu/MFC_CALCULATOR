
// MFC_Application(7)Dlg.h: 头文件
//

#pragma once
#include "Calculator.h"

// CMFCApplication7Dlg 对话框
class CMFCApplication7Dlg : public CDialogEx
{
// 构造
public:
	CMFCApplication7Dlg(CWnd* pParent = nullptr);	// 标准构造函数

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_MFC_APPLICATION7_DIALOG };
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


	CFont m_displayFont; // 用于显示窗口上数字输出的字体
	CFont m_NumFont;	 // 用于加大数字按钮上的字体
	CFont m_OperationFont;	 // 用于加大操作符按钮上的字体
public:

	afx_msg void OnBnClickedButton1();
	afx_msg void OnBnClickedButton2();
	afx_msg void OnBnClickedButton3();
	afx_msg void OnBnClickedButton4();
	afx_msg void OnBnClickedButton5();
	afx_msg void OnBnClickedButton6();
	afx_msg void OnBnClickedButton7();
	afx_msg void OnBnClickedButton8();
	afx_msg void OnBnClickedButton9();
	afx_msg void OnBnClickedButton0();
	afx_msg void OnBnClickedButtonEquals();
	afx_msg void OnBnClickedButtonAddition();
	afx_msg void OnBnClickedButtonsubtraction();
	afx_msg void OnBnClickedButtonMultiplication();
	afx_msg void OnBnClickedButtonDivision();
	afx_msg void OnBnClickedChangesign();
	afx_msg void OnBnClickedButtonPoint();
	afx_msg void OnBnClickedButtonOneOverX();
	afx_msg void OnBnClickedButtonXSquared();
	afx_msg void OnBnClickedButtonTheSquareRootOfX();
	afx_msg void OnBnClickedButtonPercent();
	afx_msg void OnBnClickedButtonClearEnter();
	afx_msg void OnBnClickedButtonClear();
	afx_msg void OnBnClickedButtonDelete();
	afx_msg void OnStnClickedDisplay();
	afx_msg void OnUpdateUIState(UINT /*nAction*/, UINT /*nUIElement*/);

	void OnBnClickedButtonMemoryShow();
	void UpdateDisplay();

	// 实例化计算器
	Calculator calculator;
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);

private:

	CBrush m_brushBlue;


	// 测试对象
	Calculator calc;
public:
	
	afx_msg void OnBnClickedTest();
};

	
