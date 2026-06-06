#if !defined(AFX_STAIRLAYERDLG_H__DFC2CD23_A6DB_11D2_8B60_0000C01271EC__INCLUDED_)
#define AFX_STAIRLAYERDLG_H__DFC2CD23_A6DB_11D2_8B60_0000C01271EC__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// StairLayerDlg.h : header file
//

#include "Resource.h"
//#include "SXButton.h"
//#include "cbbutton.h"	//-- by iknow... 2006.5.15 --//
//#include "colorbtn.h"

/////////////////////////////////////////////////////////////////////////////
// CStairLayerDlg dialog

class CStairLayerDlg : public CDialog
{
// Construction
public:
	CStairLayerDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CStairLayerDlg)
	enum { IDD = IDD_STAIR_LAYER_DLG };
	//CSXButton	m_LayerImage;
	CCBButton	m_LayerImage;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CStairLayerDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	BOOL			InitImage();
	BOOL			InitStairLayer();
	BOOL			InitStairColor();
	BOOL			InitSymbolColor();
	BOOL			InitTextColor();

	void			SetStairColor();
	void			SetSymbolColor();
	void			SetTextColor();

	// Generated message map functions
	//{{AFX_MSG(CStairLayerDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSelchangeStairCorLayer();
	afx_msg void OnSelchangeStairSymLayer();
	afx_msg void OnSelchangeStairTxtLayer();
	afx_msg void OnStairCorColor();
	afx_msg void OnStairSymColor();
	afx_msg void OnStairTxtColor();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

private:
	CButtonColor		m_StairColor;//-- by iknow... 2006.5.22 --// MFC4.2 충돌로 대체 CColorButton->CButtonColor
	CButtonColor		m_SymbolColor;
	CButtonColor		m_TextColor;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_STAIRLAYERDLG_H__DFC2CD23_A6DB_11D2_8B60_0000C01271EC__INCLUDED_)
