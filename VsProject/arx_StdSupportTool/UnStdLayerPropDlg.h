#pragma once

#include "resource.h"
//#include "c:\program files\microsoft visual studio 8\vc\atlmfc\include\afxwin.h"

class UnStdLayerPropDlg : public CDialog
{
	DECLARE_DYNAMIC(UnStdLayerPropDlg)

public:
	UnStdLayerPropDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~UnStdLayerPropDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_LAYER_MGRPROP1_DLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()

public:
	CAcadColorButton m_BtnColor;
	RgButtonST m_BtnLinetype;

	CPoint m_post;
	int m_mode;

	CString m_sName;
	CString m_sOn;
	CString m_sFreeze;
	CString m_sLock;
	CString m_sColor;
	CString m_sLinetype;
	CString m_sLineWeight;

	void SetColor(CAcadColorButton& rCButn, int nClr);

public:
	virtual BOOL OnInitDialog();
	virtual void OnOK();

	afx_msg void OnBnClickedBtnColor();
	afx_msg void OnBnClickedBtnLinetype();

};
