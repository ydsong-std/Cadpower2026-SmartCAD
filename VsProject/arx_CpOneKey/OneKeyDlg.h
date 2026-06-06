#if !defined(AFX_ONEKEYDLG_H__473D030C_BDA5_11D2_8A3E_0000C0B28FD8__INCLUDED_)
#define AFX_ONEKEYDLG_H__473D030C_BDA5_11D2_8A3E_0000C0B28FD8__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// OneKeyDlg.h : header file
//

#include "GfxListCtrl.h"
//#include "DoubleLinkList.hpp"	//-- by iknow... 2006.5.22 --//
//#include "ButtonEx.h"
#include "resizingdialog.h"

typedef struct t_onekey {
	CString name;
	CString func;
	CString remark;
	CString type;
} tONEKEY;

typedef struct t_type {
	CString name;
} tTYPE;


/////////////////////////////////////////////////////////////////////////////
// COneKeyDlg dialog

class COneKeyDlg : public CResizingDialog
{
// Construction
public:
	COneKeyDlg(CWnd* pParent = NULL);   // standard constructor
	~COneKeyDlg();
	//DECLARE_LAYOUT();

	void InitComboPgpFile();
	void MakeOneKeyList();
	void GetTextCallback(int iIndex, int iSubItem, long lCode, CString& cs);
	void CategoryCallBack(CGfxCategoryManager* pCatMan, long& lData);

// Dialog Data
	//{{AFX_DATA(COneKeyDlg)
	//}}AFX_DATA
	enum { IDD = IDD_DIALOG1 };
	CComboBox		m_ComboTitle;
//-- by iknow... 2006.5.22 --// CButtonEx->CCBButton
	CCBButton		m_BtnSave;			
	CCBButton		m_BtnInsert;	
	CCBButton		m_BtnDelete;	
	CCBButton		m_BtnCategory;	
//
	CGfxListCtrl	m_ListCtrl;

	tDoubleLinkList<tONEKEY> m_OneKeyList;
	tDoubleLinkList<tTYPE> m_TypeList;
	bool m_KeySaved;
	bool m_KeyEdited;
	int  m_Inserted;
	int  m_Deleted;
	tONEKEY *pDeletedKey;
	int m_DeletedKeyId;
	CString m_CurrentPgp;
	CString m_Key;
	CString m_Command;

	CString m_DefaultPgp;	//-- by iknow... 2005.5.17 --// refactoring...

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(COneKeyDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(COneKeyDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnGetdispinfoList1(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDestroy();
	afx_msg void OnButtonCategory();
	afx_msg void OnButtonInsert();
	afx_msg void OnButtonDelete();
	afx_msg void OnButtonSave();
	afx_msg void OnSelChangeCombo1();
	virtual void OnOK();
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnCurpgp();
	//}}AFX_MSG
	afx_msg LRESULT OnListExNotify(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnEndlabeleditList1(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_ONEKEYDLG_H__473D030C_BDA5_11D2_8A3E_0000C0B28FD8__INCLUDED_)
