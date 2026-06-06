#pragma once

#include "resource.h"


/////////////////////////////////////////////////////////////////////////////
// CCmdSetDlg dialog

class CCmdSetDlg : public CDialog
{
// Construction
public:
	CCmdSetDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CCmdSetDlg();
// Dialog Data
	//{{AFX_DATA(CCmdSetDlg)
	enum { IDD = IDD_CMDSET_DLG };
	//}}AFX_DATA

	void GetCommandArray(CStringArray& rFnameArray, CStringArray& rCmdArray);
	void ReloadList();
	void LoadFileData();
	void SaveFileData();


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCmdSetDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CCmdSetDlg)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedPpSave();
	afx_msg void OnCbnSelchangePpCmdlist();
	afx_msg void OnBnClickedPpDel();
	CEdit		m_CmdEdit;
	CComboBox	m_CmdCombo;
	CString		m_strCmd;

	CMapStringToString m_MapCmd;


	afx_msg void OnClose();
	afx_msg void OnCbnCloseupPpCmdlist();
	afx_msg void OnCbnEditupdatePpCmdlist();
};
