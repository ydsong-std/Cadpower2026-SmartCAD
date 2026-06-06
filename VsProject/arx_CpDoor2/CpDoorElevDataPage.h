#if !defined(AFX_CPDOORELEVDATAPAGE_H__7019BCCF_BB7D_4A43_BBE2_D18170E209AC__INCLUDED_)
#define AFX_CPDOORELEVDATAPAGE_H__7019BCCF_BB7D_4A43_BBE2_D18170E209AC__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CpDoorElevDataPage.h : header file
//
#include "Resource.h"

/////////////////////////////////////////////////////////////////////////////
// CpDoorElevDataPage dialog

class CpDoorElevDataPage : public CTabPageSSL
{
// Construction
public:
	CpDoorElevDataPage(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CpDoorElevDataPage)
	enum { IDD = IDD_DOD_DATA_PAGE };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CpDoorElevDataPage)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

public:	

	int				m_nType;		// 문유형
	double			m_dWidth;		// 폭
	double			m_dHeight;		// 높이
	BOOL			m_bBottomDraw;	// 문틀그리기
	int				m_nDir;			// 개폐방향(0:왼쪽,1:오른쪽)
	BOOL			m_bFixUpper;	// 고정창 상부
	BOOL			m_bFixLeft;		// 고정창 왼쪽
	BOOL			m_bFixRight;    // 고정창 오른쪽
	double			m_dFixWidth;	// 고정창 폭
	double			m_dFixHeight;	// 고정창 높이
	BOOL			m_bHinge;		// 힌지 그리기
	int				m_nHingeMode;	// 힌지 갯수(0:2개,1:3개)
	int				m_nHandle;		// 손잡이 종류

	double			m_dXpos;		// x간격
	double			m_dYpos;		// y간격
	

	CString			m_strDodLayer;
	int				m_nDodColor;
	
	void SetDoorType();
	void ResetFixMode();
	void ResetHingeMode();	
	void RegRead();
	void RegWrite();
	void SetColor(CComboLayer& cbLayer,CAcadColorButton& bcColor,int nColor);

private:
	CSlideButton	m_btnType;
	CSlideButton	m_btnHandleType[5];	

	CString			m_strRegPath;

	CComboLayer			m_cbLayer;
	CAcadColorButton	m_bcDoorColor;
	
// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CpDoorElevDataPage)
	virtual BOOL OnInitDialog();
	afx_msg void OnDirOption(UINT nID);
	afx_msg void OnHingeOption(UINT nID);
	afx_msg void OnDodHingeDraw();
	afx_msg void OnHandleOption(UINT nID);
	afx_msg void OnButtonDoorColor();
	//}}AFX_MSG
	afx_msg LRESULT OnLayerSelChanged(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CPDOORELEVDATAPAGE_H__7019BCCF_BB7D_4A43_BBE2_D18170E209AC__INCLUDED_)
