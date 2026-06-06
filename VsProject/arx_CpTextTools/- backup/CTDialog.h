#if !defined(AFX_CTDIALOG_H__54CE81D0_14E6_4829_B024_A64AAA508028__INCLUDED_)
#define AFX_CTDIALOG_H__54CE81D0_14E6_4829_B024_A64AAA508028__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CTDialog.h : header file
//

#define	MAX_RECENT_TEXT_NUM		20

/////////////////////////////////////////////////////////////////////////////
// CTDialog dialog

class CTDialog : public CDialog
{
// Construction
public:
	CTDialog(CWnd* pParent = NULL);   // standard constructor

	static BOOL StartDlg();
	static BOOL EndDlg();
	static CTDialog* GetPtr()	{ return m_pDlg; }

	void ChangeProc();
	void UpdateProfile(BOOL bGet);
	void ChangeText(AcDbObjectId idTarget, ads_name ename);
	void ChangeText(AcDbObjectId idTarget, CString& strText);
	BOOL GetText(AcDbObjectId idSource, CString& rStr);

// Dialog Data
	//{{AFX_DATA(CTDialog)
	enum { IDD = IDD_DIALOG_CT };
	CString	m_strComboOld;
	CString	m_strComboNew;
	//}}AFX_DATA

private:
	static CTDialog* m_pDlg;

	//AcApDocument* m_pDoc;
	AcDbObjectIdArray m_idArray;
	CStringArray m_strArrayOld, m_strArrayNew;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTDialog)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CTDialog)
	afx_msg LONG onAcadKeepFocus(UINT, LONG);
	afx_msg void OnButtonSelect();
	virtual void OnCancel();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:	
	virtual BOOL OnInitDialog();
	virtual BOOL DestroyWindow();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CTDIALOG_H__54CE81D0_14E6_4829_B024_A64AAA508028__INCLUDED_)
