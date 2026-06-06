#pragma once

#include "Resource.h"
#include "ToolsMan.h"
// CloudeDlg 대화 상자입니다.

class CloudeDlg : public CDialog
{
	DECLARE_DYNAMIC(CloudeDlg)

public:
	CloudeDlg(CloudeData* cData, CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CloudeDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_CLOUDE_DLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()

public:
	CloudeData* m_pData;

	CBitmap      m_TypeImg;  //Type 이미지

	CAcadColorButton   m_BtnColor;
	CSpinButtonCtrl    m_SpinCtrl;

public:
	virtual BOOL OnInitDialog();
	virtual void OnOK();

	void TypeChange(int type);
	void SetColor(CAcadColorButton& rCButn, int nClr);
public:
	afx_msg void OnBnClickedType1();
	afx_msg void OnBnClickedType2();
	afx_msg void OnBnClickedBtnColor1();
	afx_msg void OnBnClickedChkNum();
	afx_msg void OnBnClickedChkHold();
};
