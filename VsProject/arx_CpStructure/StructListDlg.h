#if !defined(AFX_STRUCTLISTDLG_H__932B6DFD_4546_4286_9D1E_20B34421E351__INCLUDED_)
#define AFX_STRUCTLISTDLG_H__932B6DFD_4546_4286_9D1E_20B34421E351__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// StructListDlg.h : header file
//

#include "ListCtrlEx.h"
#include "DwgStatic.h"
#include "ComboLayer.h"
//#include "ComboStyle.h"
#include "ComboDimStyle.h"

/////////////////////////////////////////////////////////////////////////////
// CStructListDlg dialog

class CStructListDlg : public CDialog
{
// Construction
public:
	CStructListDlg(CWnd* pParent = NULL);   // standard constructor

	void ChangeCtrlState();
	void InitList();
	BOOL InitListData();
	BOOL DataAppend(LPCTSTR data, int index);
	BOOL Save();

	CString GetCurSection();
	BOOL SetThumbnail(LPCTSTR lpszType, LPCTSTR lpszSize);

// Dialog Data
	//{{AFX_DATA(CStructListDlg)
	enum { IDD = IDD_DIALOG_STRUCTLIST };
	CDwgStatic	m_scThumb;
	CListCtrlEx	m_lcStructData;
	CComboStyle	m_cbTextStyle;
	CComboLayer	m_cbLayer;
	CComboDimStyle	m_cbDimStyle;
	UINT	m_nColumn;
	UINT	m_nRow;
	//}}AFX_DATA
	int		m_nTab;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CStructListDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	CString m_strDwgPath; // dwg file path - has trailing backslash
	CString m_strINIFile; // list data file
	long m_ListWidth1, m_ListWidth2;

	// Generated message map functions
	//{{AFX_MSG(CStructListDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSelchangeTabStructpart(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnItemchangedListStructdata(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnEndlabeleditListStructdata(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnButtonAdd();
	afx_msg void OnButtonDel();
	virtual void OnOK();
	afx_msg void OnButtonDraw();
	afx_msg void OnSelchangingTabStructpart(NMHDR* pNMHDR, LRESULT* pResult);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedButtonExport();
	afx_msg void OnBnClickedButtonImport();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_STRUCTLISTDLG_H__932B6DFD_4546_4286_9D1E_20B34421E351__INCLUDED_)
