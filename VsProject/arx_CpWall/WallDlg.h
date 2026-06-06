#if !defined(AFX_WALLDLG_H__F2F5EAE3_E383_11D3_9FE2_004845807D0F__INCLUDED_)
#define AFX_WALLDLG_H__F2F5EAE3_E383_11D3_9FE2_004845807D0F__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// WallDlg.h : header file
#include "listctrlEx.h"
#include "walllistctrl.h"
#include "CusWall.h"
//#include "CBButton.h"
//

/////////////////////////////////////////////////////////////////////////////
// CWallDlg dialog

class CWallDlg : public CDialog
{
// Construction
public:
	void LoadWallInformation();
	void SaveWallInformation();
	void LoadProfile();
	void SaveProfile();
	double UserPos();
	double DownFin();
	double UpFin();
	int Alignment();
	BOOL IsFin();
	void UpdateBtnStatus();
	CWallTypeInfo *GetWallInfo();
	void UpdateTypeInformation();
	void InitBmpBtn();
	void DisplayWallInfo();
	void InitWallTypeInfo();
	CWallDlg(CWnd* pParent = NULL);   // standard constructor
	~CWallDlg();

	HBITMAP m_hBmpLogo;
	CCBButton m_bmp[10];
	CWallTypeInfo *m_WTI;
	CString m_selWall;
	CList<CWallTypeInfo*, CWallTypeInfo*> m_WallTypeList;
// Dialog Data
	//{{AFX_DATA(CWallDlg)
	enum { IDD = IDD_WALL_DLG };
	CWallListCtrl	m_infoList;
	CWallListCtrl	m_typeList;
	BOOL	m_bFin;
	int		m_alignment; 
	double	m_downfin;
	double	m_userpos;
	double	m_upfin;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CWallDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CWallDlg)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnTypeNew();
	afx_msg void OnTypeCopy();
	afx_msg void OnTypeDelete();
	afx_msg void OnTypeInfoCopy();
	afx_msg void OnTypeInfoDelete();
	afx_msg void OnTypeInfoNew();
	afx_msg void OnItemchangedTypeList(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSelchangeDrawAlign();
	afx_msg void OnFincheck();
	afx_msg void OnTypeInfoUp();
	afx_msg void OnTypeInfoDown();
	afx_msg void OnTypeInfoHome();
	afx_msg void OnTypeInfoEnd();
//	afx_msg BOOL OnCopyData(CWnd* pWnd, COPYDATASTRUCT* pCopyDataStruct);	//-- by iknow... 2003.08.20 --//
	afx_msg LRESULT OnItemUpdate(WPARAM wParam, LPARAM lParam);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_WALLDLG_H__F2F5EAE3_E383_11D3_9FE2_004845807D0F__INCLUDED_)
