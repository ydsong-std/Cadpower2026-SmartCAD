#if !defined(AFX_NALDLG_H__CC5032E3_E110_11D2_BD6D_004845807D0F__INCLUDED_)
#define AFX_NALDLG_H__CC5032E3_E110_11D2_BD6D_004845807D0F__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// NalDlg.h : header file
//#include "cbbutton.h"
#include "layercombobox.h"
//

/////////////////////////////////////////////////////////////////////////////
// CNalDlg dialog

class CNalDlg : public CDialog
{
// Construction
public:
	void SetBtnStatus();
	void ErrorEnd();
	void ErrorStart();
	void LoadProfile();
	void SaveProfile();
	void SetPreviewBmp();
	CNalDlg(CWnd* pParent = NULL);   // standard constructor

	CCBButton m_preview;
	CString m_textlayer;
	int m_drawtype;//영문 , 숫자
	CString m_digitStart, m_digitEnd;
	CString m_alphaStart, m_alphaEnd;
// Dialog Data
	//{{AFX_DATA(CNalDlg)
	enum { IDD = IDD_NAL_DLG };
	CLayerComboBox	m_layercombo;
	double	m_angle;
	int		m_drawmethod; //연속, 위치지정
	CString	m_end;
	CString	m_start;
	double	m_textheight;
	double	m_gab;
	int		m_inc;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CNalDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CNalDlg)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnPreview();
	afx_msg void OnDrawChange();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_NALDLG_H__CC5032E3_E110_11D2_BD6D_004845807D0F__INCLUDED_)
