#if !defined(AFX_ATTRIBUTEDLG_H__C8F64FA7_97F1_4498_9520_71A268D242CC__INCLUDED_)
#define AFX_ATTRIBUTEDLG_H__C8F64FA7_97F1_4498_9520_71A268D242CC__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// AttributeDlg.h : header file
//

#include "AttrData.h"
#include "ComboLayer.h"
#include "EditList.h"
#include "INI.h"

#include "resource.h"

/////////////////////////////////////////////////////////////////////////////
// CAttributeDlg dialog

class CAttributeDlg : public CDialog
{
// Construction
public:
	CAttributeDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CAttributeDlg();

	void GetAttribute(CMapStringToAttrData& map);
	void SetAttribute(const CMapStringToAttrData& map);
	BOOL InitListAttr();
	BOOL SaveListAttr();
	void SetColor(int nColor = 256);

// Dialog Data
	//{{AFX_DATA(CAttributeDlg)
	enum { IDD = IDD_DIALOG_ATTRIBUTE };
	CAcadColorButton	m_bcColor;
	CComboLayer	m_cbLayer;
	CComboStyle	m_cbStyle;
	double	m_dHeight;
	//}}AFX_DATA

//-- by iknow... 2003.10.28 --//	
	void			GetItemList(const TCHAR* szSection);  
	CStringList		m_StrList;
	CEditList		m_lcAttribute;	//	CListCtrlEx	m_lcAttribute;
	CIniReader		m_IniReader;

	CString m_strBlockName;
	int		m_nBlockColor;
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAttributeDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	CMapStringToAttrData m_mapAttribute;

	// Generated message map functions
	//{{AFX_MSG(CAttributeDlg)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnItemchangedListAttribute(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnButtonColor();
	afx_msg void OnClickListAttribute(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnButtonAdd();
	afx_msg void OnButtonDel();
	//}}AFX_MSG
	afx_msg LRESULT OnStyleSelChanged(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnLayerSelChanged(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_ATTRIBUTEDLG_H__C8F64FA7_97F1_4498_9520_71A268D242CC__INCLUDED_)
