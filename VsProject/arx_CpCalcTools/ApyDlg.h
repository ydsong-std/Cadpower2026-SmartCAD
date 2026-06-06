#pragma once


#include "ApyImp.h"


// ApyDlg 대화 상자입니다.

class ApyDlg : public CDialog
{
	DECLARE_DYNAMIC(ApyDlg)

public:
	ApyDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~ApyDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_APY_DLG };	  
	CAcadColorButton	m_bcColor;
	CComboBox	m_cbLayer;
	CComboBox	m_cbStyle;


protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()

public:
	void SetImp(ApyImp* pApyImp)	{ m_pApyImp = pApyImp; }
	void DlgData(bool bLoad = TRUE);

	void SetColor(int nColor);


public:
	virtual BOOL OnInitDialog();

protected:
	virtual void OnOK();

	ApyImp* m_pApyImp;

public:
	afx_msg void OnBnClickedBtnColorText();
	afx_msg void OnCbnSelchangeComboLayerText();

};
