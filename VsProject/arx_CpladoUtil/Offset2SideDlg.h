#if !defined(AFX_OFFSET2SIDEDLG_H__21791B8C_13A7_434B_A06D_F3FFE542CD7D__INCLUDED_)
#define AFX_OFFSET2SIDEDLG_H__21791B8C_13A7_434B_A06D_F3FFE542CD7D__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Offset2SideDlg.h : header file
//

#include "ComboLayer.h"
#include "ComboLType.h"
//#include "AcadColorButton.h"

/////////////////////////////////////////////////////////////////////////////
// COffset2SideDlg dialog

class COffset2SideDlg : public CDialog
{
// Construction
public:
	COffset2SideDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(COffset2SideDlg)
	enum { IDD = IDD_OFFSET2SIDE_DLG };
	CAcadColorButton2	m_bcColor;
	CComboLType	m_cbLType;
	CComboLayer	m_cbLayer;
	BOOL	m_bSetMode;
	//}}AFX_DATA

	CString m_strLayer;
	CString m_strLType;
	int m_nColor;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(COffset2SideDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(COffset2SideDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnCheckSettingMode();
	virtual void OnOK();
	//}}AFX_MSG
	afx_msg LRESULT OnLTypeSelChanged(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnLayerSelChanged(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_OFFSET2SIDEDLG_H__21791B8C_13A7_434B_A06D_F3FFE542CD7D__INCLUDED_)
