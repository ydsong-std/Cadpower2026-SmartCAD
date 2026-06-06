#if !defined(AFX_SELLAYERDLG_H__49B7A170_E489_11D3_9FE2_004845807D0F__INCLUDED_)
#define AFX_SELLAYERDLG_H__49B7A170_E489_11D3_9FE2_004845807D0F__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// SelLayerDlg.h : header file
#include "DBMAIN.H"
//

/////////////////////////////////////////////////////////////////////////////
// CSelLayerDlg dialog

class CSelLayerDlg : public CDialog
{
// Construction
public:
	int GetLayerList(TCHAR *lstList); 
	int GetLayerList(CStringList &lstList);
	void setLayer(const TCHAR *layer); 
	void InitLayerList();
	CString layer();
	CSelLayerDlg(AcDbDatabase* pDB, CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CSelLayerDlg)
	enum { IDD = IDD_SEL_LAYER_DLG };
	CListBox	m_List;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSelLayerDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	AcDbDatabase* m_pDB;
	CString m_Layer;
	CString m_curLayer;
	CStringList m_lstLayer;
	// Generated message map functions
	//{{AFX_MSG(CSelLayerDlg)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnDblclkList();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SELLAYERDLG_H__49B7A170_E489_11D3_9FE2_004845807D0F__INCLUDED_)
