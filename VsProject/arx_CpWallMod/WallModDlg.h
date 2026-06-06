#if !defined(AFX_WALLMODDLG_H__26EE33D0_723F_4F39_80BC_0BB5E9E6BF2A__INCLUDED_)
#define AFX_WALLMODDLG_H__26EE33D0_723F_4F39_80BC_0BB5E9E6BF2A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// WallModDlg.h : header file
//

//#include "CBButton.h"

/////////////////////////////////////////////////////////////////////////////
// CWallModDlg dialog

class CWallModDlg : public CDialog
{
// Construction
public:
	CWallModDlg(int dType, CString title, CWnd* pParent = NULL);   // standard constructor

	void SaveProfile();
	void LoadProfile();
	int GetType();

// Dialog Data
	//{{AFX_DATA(CWallModDlg)
	enum { IDD = IDD_WALL_MOD_DLG };
	int		m_type;
	//}}AFX_DATA

	CCBButton m_bmp[4];
	int m_dlgType;
	CString m_title;
	int m_modType;
	int m_endType;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CWallModDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CWallModDlg)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_WALLMODDLG_H__26EE33D0_723F_4F39_80BC_0BB5E9E6BF2A__INCLUDED_)
