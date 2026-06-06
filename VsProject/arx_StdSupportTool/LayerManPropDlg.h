#pragma once

#include "Resource.h"

#include "Std_LayerDB.h"
#include "afxwin.h"

class LayerManPropDlg : public CDialog
{
	DECLARE_DYNAMIC(LayerManPropDlg)

public:
	LayerManPropDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~LayerManPropDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_LAYER_MAN_PROP_DlG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	afx_msg void OnCbnSelchangeComboGroup1();
	afx_msg void OnCbnSelchangeComboGroup2();
	afx_msg void OnBnClickedBtnColor();

	DECLARE_MESSAGE_MAP()

public:
	CComboBox		   m_ComGroup1;
	CComboBox          m_ComGroup2;
	CComboBox          m_ComGroup3;
	CAcadColorButton   m_BtnColor;
	CComboBox          m_ComLineWeight;
	CButton            m_BtnOk;
	CButton            m_BtnCancel;

	STDLAY*			   m_LayInfo;
	StdLayList		   m_stdLayList;
	CString			   m_title;
	
	int                m_DlgMode;
	int                m_iColor;

public:
	virtual BOOL OnInitDialog();

	void SetColor(CAcadColorButton& rCButn, int nClr);

protected:
	virtual void OnOK();
};
