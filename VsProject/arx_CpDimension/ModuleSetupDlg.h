#if !defined(AFX_MODULESETUPDLG_H__F5EE3763_94CA_11D2_8DD2_0000C05171EC__INCLUDED_)
#define AFX_MODULESETUPDLG_H__F5EE3763_94CA_11D2_8DD2_0000C05171EC__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// ModuleSetupDlg.h : header file
//#include "colorbtn.h"
//#include "cbbutton.h"
#include "layerComboBox.h"
#include "resource.h"
//

/////////////////////////////////////////////////////////////////////////////
// CModuleSetupDlg dialog

class CModuleSetupDlg : public CDialog
{
// Construction
public:
	void LoadProfile();
	void SaveProfile();
	int UpdateModuleBlock(int N, _TCHAR *blockname);
	int CreateModuleBlock(int N, _TCHAR *blockname);
	void MakeModuleBlock();
	COLORREF GetRGBColor(int nColor);
	CModuleSetupDlg(CWnd* pParent = NULL);   // standard constructor

	//Variable
	//CCBButton m_infobtn;
	CButtonColor m_colorbtn;//-- by iknow... 2006.5.22 --// MFC4.2 충돌로 대체 CColorButton->CButtonColor
	int m_layercolor;
	CString m_layer;
// Dialog Data
	//{{AFX_DATA(CModuleSetupDlg)
	enum { IDD = IDD_MODULE_SETUP_DLG };
	CLayerComboBox	m_layercombo;
	double	m_length;
	double	m_diameter;
	BOOL	m_fix;
	double	m_pos;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CModuleSetupDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CModuleSetupDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnColorBtn();
	virtual void OnOK();
	afx_msg void OnSelchangeLayerCombo();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MODULESETUPDLG_H__F5EE3763_94CA_11D2_8DD2_0000C05171EC__INCLUDED_)
