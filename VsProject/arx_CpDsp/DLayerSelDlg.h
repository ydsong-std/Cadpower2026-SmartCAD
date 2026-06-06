#if !defined(AFX_DLayerSELDLG_H__066D25E7_F0BC_11D2_BD6D_004845807D0F__INCLUDED_)
#define AFX_DLayerSELDLG_H__066D25E7_F0BC_11D2_BD6D_004845807D0F__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// DLayerSelDlg.h : header file
//#include "cbbutton.h"
#include "listctrlex.h"
#include <afxcoll.h>
//

#include "Resource.h"

/////////////////////////////////////////////////////////////////////////////
// CDLayerSelDlg dialog

class CDLayerSelDlg : public CDialog
{
// Construction
public:
	CString getEntLayer();
	void SetStringList(CStringList& sList);
	void GetStringList(CStringList& sList);
	void InitLayer();
	void InitBmp();
	CDLayerSelDlg(CWnd* pParent = NULL);   // standard constructor
	~CDLayerSelDlg();

	CCBButton m_entselbtn[4];
	CImageList m_StateImageList;
	CStringList m_sList;
// Dialog Data
	//{{AFX_DATA(CDLayerSelDlg)
	enum { IDD = IDD_D_LAYER_SELECT };
	CListCtrlEx	m_list;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDLayerSelDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDLayerSelDlg)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnEntitySel();
	afx_msg void OnEntitySelAll();
	afx_msg void OnEntityUnselAll();
	afx_msg void OnEntityUnsel();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLayerSELDLG_H__066D25E7_F0BC_11D2_BD6D_004845807D0F__INCLUDED_)
