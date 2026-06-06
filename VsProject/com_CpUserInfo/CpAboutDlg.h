#if !defined(AFX_CPABOUTDLG_H__11235091_E956_4837_BC62_A36876266F36__INCLUDED_)
#define AFX_CPABOUTDLG_H__11235091_E956_4837_BC62_A36876266F36__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CpAboutDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CpAboutDlg dialog

class CpAboutDlg : public CDialog
{
// Construction
public:
	CpAboutDlg(CWnd* pParent = NULL);   // standard constructor
	~CpAboutDlg();

	BOOL InitBmp();
	void CleanUpBmp();
// Dialog Data
	//{{AFX_DATA(CpAboutDlg)
	enum { IDD = IDD_CPABOUT_DIALOG };
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CpAboutDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CpAboutDlg)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

private:
	void	getAppInfo();

	CString m_strProductName;
	CString m_strRevision;
	CString m_strPatch;
	CString m_strSerialNumber;
	CString m_strAppCode1;
	CString m_strAppCode2;
	CString m_strAuthoCode;

	HBITMAP m_hBmpTop;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CPABOUTDLG_H__11235091_E956_4837_BC62_A36876266F36__INCLUDED_)
