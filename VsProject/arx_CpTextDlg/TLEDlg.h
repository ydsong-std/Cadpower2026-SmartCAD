#if !defined(AFX_TLEDLG_H__2C5E5969_B226_4197_8B45_AAA1F147272F__INCLUDED_)
#define AFX_TLEDLG_H__2C5E5969_B226_4197_8B45_AAA1F147272F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// TLEDlg.h : header file
//

//#include "cbbutton.h"
#include "listboxex.h"

/////////////////////////////////////////////////////////////////////////////
// CTLEDlg dialog

class CTLEDlg : public CDialog
{
// Construction
public:
	CTLEDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CTLEDlg();

	BOOL GetDwgText(CString& text);
	HTREEITEM FindPath(HTREEITEM hti, CString path);
	void ExpandPath(CString path);
	void LoadProfile();
	void SaveProfile();
	void InitTextStyle();
	void LoadList(HTREEITEM hItem);
	void SaveList(HTREEITEM hItem);
	void DeleteTreeItem(HTREEITEM hItem);
	BOOL DeleteFolder(CString path);
	CString GetFullPath(HTREEITEM htreeitem, bool full);
	void FindDirectory(CString dir, HTREEITEM htreeitem);
	void InitImageBtn();

// Dialog Data
	//{{AFX_DATA(CTLEDlg)
	enum { IDD = IDD_TLE_DIALOG };
	CComboBox	m_stylecombo;
	CListBoxEx	m_listctrl;
	CTreeCtrl	m_kindctrl;
	BOOL	m_boxchk;
	double	m_height;
	int		m_halign;
	double	m_HMAR;
	double	m_VMAR;
	int		m_valign;
	//}}AFX_DATA

	TV_ITEM m_item;
	TV_INSERTSTRUCT m_insertstruct;
	CCBButton m_image[14];
	CImageList m_treeimg;
	typedef enum {_NONE, _NEW, _MODIFY} TSTATUS;
	TSTATUS _TREESTATUS;
	CString m_initPath;
	CString m_textstyle;
	CString m_text;
	CString m_lastPath;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTLEDlg)
	public:
	virtual BOOL DestroyWindow();
	virtual BOOL PreTranslateMessage(MSG* pMsg);	//-- by iknow... 2003.09.04 --//
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CTLEDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnBeginlabeleditKind(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnEndlabeleditKind(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnItemexpandedKind(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSelchangedKind(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnKindnew();
	afx_msg void OnKindmod();
	afx_msg void OnKinddel();
	afx_msg void OnListnew();
	afx_msg void OnListmod();
	afx_msg void OnListdel();
	afx_msg void OnListclear();
	afx_msg void OnListadddwgtext();
	virtual void OnOK();
	virtual void OnCancel();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TLEDLG_H__2C5E5969_B226_4197_8B45_AAA1F147272F__INCLUDED_)
