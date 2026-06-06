#if !defined(AFX_CHTDIALOG_H__68514B2D_1150_4F54_B3A1_690E79D622A8__INCLUDED_)
#define AFX_CHTDIALOG_H__68514B2D_1150_4F54_B3A1_690E79D622A8__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CHTDialog.h : header file
//

#define	MAX_RECENT_TEXT_NUM		20

/////////////////////////////////////////////////////////////////////////////
// CHTDialog dialog


#ifndef WM_ACAD_KEEPFOCUS
#define WM_ACAD_KEEPFOCUS	(WM_ACAD_MFC_BASE + 1)
#endif



class CHTDialog : public CDialog
{
// Construction
public:
	CHTDialog(CWnd* pParent = NULL);   // standard constructor

	static BOOL StartDlg(AcApDocument* pDoc, AcDbObjectIdArray& idArray);
	static BOOL StartDlg();
	static BOOL EndDlg();
	static CHTDialog* GetPtr()	{ return m_pDlg; }

	static LRESULT CALLBACK MouseProc(int nCode, WPARAM wParam, LPARAM lParam);
	static BOOL StartWatchingMouse(HWND hWnd);
	static void StopWatchingMouse();

	void UpdateProfile(BOOL bGet);
	void SetDlgByCurrentId();
	void ChangeText(AcDbObjectId idTarget, ads_name ename);
	void ChangeText(AcDbObjectId idTarget, CString& strText);
	BOOL GetText(AcDbObjectId idSource, CString& rStr);
	void DrawPline(AcDbObjectId objId);

// Dialog Data
	//{{AFX_DATA(CHTDialog)
	enum { IDD = IDD_DIALOG_CHT };
	CString	m_strComboText;
	//}}AFX_DATA

private:
	static CHTDialog* m_pDlg;
	static HHOOK m_hHook;
	static BOOL m_bMouseWithIn;
	static HWND m_hWindow;
	static CRect m_Rect;

	AcApDocument* m_pDoc;
	long m_lPos;
	AcDbObjectIdArray m_idArray;
	CStringArray m_strArray;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CHTDialog)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CHTDialog)
	virtual void OnOK();
	afx_msg LONG onAcadKeepFocus(UINT, LONG);
	afx_msg void OnSetFocus(CWnd* pOldWnd);
	afx_msg void OnButtonSelect();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	virtual void OnCancel();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CHTDIALOG_H__68514B2D_1150_4F54_B3A1_690E79D622A8__INCLUDED_)
