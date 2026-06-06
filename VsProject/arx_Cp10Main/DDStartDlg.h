#if !defined(AFX_DDSTARTDLG_H__776787FF_99AA_468A_81D1_D758A6A58E74__INCLUDED_)
#define AFX_DDSTARTDLG_H__776787FF_99AA_468A_81D1_D758A6A58E74__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DDStartDlg.h : header file
//

//#include "BmpButton.h"	//-- by iknow... 2006.5.15 --//

/////////////////////////////////////////////////////////////////////////////
// CDDStartDlg dialog

class CDDStartDlg : public CDialog
{
// Construction
public:
	CDDStartDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CDDStartDlg();

	BOOL InitBmp();
	BOOL InitCombo(int nCtrlID, CString strExts);

// Dialog Data
	//{{AFX_DATA(CDDStartDlg)
	enum { IDD = IDD_DIALOG_DDSTART };
	BOOL    m_bAlwaysMode;
	CStatic	m_scBmpTop;
	CStatic	m_scBmpLeft;
	BOOL	m_bAutoSave;
	BOOL	m_bWorkPanel;
	int		m_nUnits;
	int		m_nPrecision;
	CString	m_strScale;
	CString	m_strFileName;
	BOOL	m_bForm;
	CString	m_strFormName;
	BOOL	m_bMenuCheck;
	CString	m_strWorkPath;
	CString	m_strPaperKinds;
	CString	m_strLineType;
	CString	m_strLayer;
	CString	m_strTextStyle;
	CString	m_strDimStyle;
	BOOL	m_bMDITab;
	//}}AFX_DATA

	CButtonST m_bcWorkEx;
	CButtonST m_bcFormEx;
	CButtonST m_bcAutoSave;

	HBITMAP m_hBmpLeft;
	HBITMAP m_hBmpTop;

	CString m_strImportedWorkPath; //외부에서 설정한 값
	CString m_strImportedScale; //외부에서 설정한 값
	BOOL m_bChangeWorkPath;
	BOOL m_bFixedPath; // for PM execution

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDDStartDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDDStartDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnFormExplorer();
	afx_msg void OnWorkExplorer();
	afx_msg void OnFormManager();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DDSTARTDLG_H__776787FF_99AA_468A_81D1_D758A6A58E74__INCLUDED_)
