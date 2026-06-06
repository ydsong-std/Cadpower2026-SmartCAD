#pragma once

#include "Resource.h"
#include "SignsMan.h"

class WindowSignDlg : public CDialog
{
	DECLARE_DYNAMIC(WindowSignDlg)

public:
	WindowSignDlg(WindowSignData* pData, CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~WindowSignDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_WINDOWSIGN_DLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()

public:
	WindowSignData* m_pData;

	CBitmap      m_TypeImg;  //Type 이미지

	CAcadColorButton   m_BtnLineColor;

	void TypeChange(int type);
	void SetColor(CAcadColorButton& rCButn, int nClr);

public:
	virtual BOOL OnInitDialog();
	virtual void OnOK();

	afx_msg void OnBnClickedTypeRadio1();
	afx_msg void OnBnClickedTypeRadio2();
	afx_msg void OnBnClickedBtnColor1();
	afx_msg void OnDeltaposSpin(NMHDR *pNMHDR, LRESULT *pResult);

	
};
