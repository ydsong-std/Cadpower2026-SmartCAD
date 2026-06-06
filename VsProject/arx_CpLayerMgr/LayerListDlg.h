#if !defined(AFX_LAYERLISTDLG_H__E53BCACE_92F9_11D4_88EC_004845807D0F__INCLUDED_)
#define AFX_LAYERLISTDLG_H__E53BCACE_92F9_11D4_88EC_004845807D0F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// LayerListDlg.h : header file
//
//#include "bmpButton.h"
#include "listctrlex.h"
#include <afxcoll.h>

#define LAYER_CURRENT 10
#define LAYER_OFF 100
#define LAYER_ON  200
#define LAYER_THAW 300
#define LAYER_EXCEPT_FREEZE 400
#define LAYER_FREEZE 500
#define LAYER_LOCK 600
#define LAYER_UNLOCK 700
#define LAYER_EXCEPT_OFF 800
#define LAYER_ENTITY_ERASE 900 // added by lado
/////////////////////////////////////////////////////////////////////////////
// CLayerListDlg dialog

class CLayerListDlg : public CDialog
{
// Construction
public:
	void Set(CString title, int type);
	CLayerListDlg(CWnd* pParent = NULL);   // standard constructor
	~CLayerListDlg();

	CString getEntLayer();
	void SetStringList(CStringList& sList);
	void GetStringList(CStringList& sList);
	void InitLayer();
	void InitBmp();

	CBmpButton m_entselbtn[4];
	CImageList m_StateImageList;
	CStringList m_sList;
	CString m_title;
	int m_type;
// Dialog Data
	//{{AFX_DATA(CLayerListDlg)
	enum { IDD = IDD_LAYER_LIST };
	CListCtrlEx	m_list;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CLayerListDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CLayerListDlg)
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
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_LAYERLISTDLG_H__E53BCACE_92F9_11D4_88EC_004845807D0F__INCLUDED_)
