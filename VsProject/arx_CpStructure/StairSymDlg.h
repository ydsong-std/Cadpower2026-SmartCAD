#if !defined(AFX_STAIRSYMDLG_H__097338DC_43E7_4FBC_9B05_249CE93F2E05__INCLUDED_)
#define AFX_STAIRSYMDLG_H__097338DC_43E7_4FBC_9B05_249CE93F2E05__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// StairSymDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CStairSymDlg dialog

class CStairSymDlg : public CDialog
{
// Construction
public:
	CStairSymDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CStairSymDlg)
	enum { IDD = IDD_DIALOG_STAIRSYM };
	CString	m_strShape;
	CString	m_strSymName;
	double	m_dFontSize;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CStairSymDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CStairSymDlg)
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_STAIRSYMDLG_H__097338DC_43E7_4FBC_9B05_249CE93F2E05__INCLUDED_)
