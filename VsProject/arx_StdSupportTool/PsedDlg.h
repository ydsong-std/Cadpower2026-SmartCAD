#pragma once

#include "resource.h"
#include "SignsMan.h"

class PsedDlg : public CDialog
{
	DECLARE_DYNAMIC(PsedDlg)

public:
	PsedDlg(PsedData* pData, CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~PsedDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_PSED_DLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()

public:
	PsedData*    m_pData;

	CBitmap      m_TypeImg;  //Type 이미지

	CAcadColorButton   m_BtnSignColor;
	
	CSpinButtonCtrl    m_SpinCtrl;
	CSpinButtonCtrl    m_SpinCtrl2;

public:
	void SetColor(CAcadColorButton& rCButn, int nClr);
	void CtrlEnable(int imgType);
	void TypeChange(int type, BOOL bInit = FALSE);
	void ResetImage();

public:
	virtual BOOL OnInitDialog();
	virtual void OnOK();

	afx_msg void OnBnClickedType();
	afx_msg void OnBnClickedType1();
	afx_msg void OnBnClickedType2();
	afx_msg void OnBnClickedType3();
	afx_msg void OnBnClickedType4();	
	afx_msg void OnBnClickedBtnColor1();
	afx_msg void OnDeltaposSpin(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnDeltaposSpin2(NMHDR *pNMHDR, LRESULT *pResult);
	
};
