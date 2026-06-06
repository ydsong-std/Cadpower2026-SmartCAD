#if !defined(AFX_SELLTYPEDLG_H__7A3F213A_5C2E_4A85_A5F7_00310757C677__INCLUDED_)
#define AFX_SELLTYPEDLG_H__7A3F213A_5C2E_4A85_A5F7_00310757C677__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// SelLTypeDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CSelLTypeDlg dialog

class CSelLTypeDlg : public CDialog
{
// Construction
public:
	CSelLTypeDlg(AcDbDatabase* pDB, CWnd* pParent = NULL);   // standard constructor

	int GetLTypeList(TCHAR *lstLType); 
	int GetLTypeList(CStringList &lstLType);
	void SetLType(const TCHAR *LType); 
	void InitLTypeList();
	CString LType();

// Dialog Data
	//{{AFX_DATA(CSelLTypeDlg)
	enum { IDD = IDD_SEL_LTYPE_DLG };
	CListBox	m_List;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSelLTypeDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	AcDbDatabase* m_pDB;
	CString m_LType;
	CString m_curLType;
	CStringList m_lstLType;

	// Generated message map functions
	//{{AFX_MSG(CSelLTypeDlg)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnDblclkList();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SELLTYPEDLG_H__7A3F213A_5C2E_4A85_A5F7_00310757C677__INCLUDED_)
