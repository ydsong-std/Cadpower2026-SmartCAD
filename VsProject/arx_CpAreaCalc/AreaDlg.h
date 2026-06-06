#if !defined(AFX_AREADLG_H__0329710D_C906_11D2_9E1C_F86983D71627__INCLUDED_)
#define AFX_AREADLG_H__0329710D_C906_11D2_9E1C_F86983D71627__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// AreaDlg.h : header file
//

#include "GfxListCtrl.h"
//#include "ButtonEx.h"

/////////////////////////////////////////////////////////////////////////////
// CAreaDlg dialog

class CAreaDlg : public CDialog
{
// Construction
public:
	CAreaDlg(CWnd* pParent = NULL);   // standard constructor
	BOOL Create(CWnd* pParent = NULL);

	void HideDialog();
	void GetTextCallback(int iIndex, int iSubItem, long lCode, CString& cs);

// Dialog Data
	//{{AFX_DATA(CAreaDlg)
	//}}AFX_DATA
	enum { IDD = IDD_AREA_DLG };
	CCBButton		m_ButtonDelete;	//-- by iknow... 2006.5.22 --// CButtonEx->CCBButton
	CGfxListCtrl	m_ListCtrl;
	int  m_DialogMinimumWidth;
	BOOL _FIRST;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAreaDlg)
	public:
	virtual BOOL DestroyWindow();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CAreaDlg)
	afx_msg void OnClose();
	virtual void OnCancel();
	afx_msg void OnButtonConfig();
	afx_msg void OnButtonSelect();
	virtual BOOL OnInitDialog();
	afx_msg void OnGetdispinfoList1(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	afx_msg void OnButtonDraw();
	afx_msg void OnButtonDelete();
	//}}AFX_MSG
	afx_msg inline LRESULT onAcadKeepFocus(UINT_PTR, LONG_PTR) { return TRUE; } 	//-- by iknow... 2007.5.3 --//	x64 Migration
	afx_msg LRESULT OnListExNotify(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnEndLabelEdited(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnLvnItemchangedList1(NMHDR *pNMHDR, LRESULT *pResult);
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_AREADLG_H__0329710D_C906_11D2_9E1C_F86983D71627__INCLUDED_)
