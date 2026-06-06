#if !defined(AFX_TCDIALOG_H__42ED2A07_17F7_4893_A104_A1FF0B74A883__INCLUDED_)
#define AFX_TCDIALOG_H__42ED2A07_17F7_4893_A104_A1FF0B74A883__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// TCDialog.h : header file
//

#define	MAX_RECENT_TEXT_NUM		20


/////////////////////////////////////////////////////////////////////////////
// TCDialog dialog

class TCDialog : public CDialog
{
// Construction
public:
	TCDialog(CWnd* pParent = NULL);   // standard constructor
	void UpdateProfile(BOOL bGet);
	static CRect m_Rect;

// Dialog Data
	//{{AFX_DATA(TCDialog)
	enum { IDD = IDD_DIALOG_TC };
	CString	m_strComboText;
	//}}AFX_DATA

	CStringArray m_strArray;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(TCDialog)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(TCDialog)
	virtual void OnOK();
	virtual BOOL OnInitDialog();
	virtual void OnCancel();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TCDIALOG_H__42ED2A07_17F7_4893_A104_A1FF0B74A883__INCLUDED_)
