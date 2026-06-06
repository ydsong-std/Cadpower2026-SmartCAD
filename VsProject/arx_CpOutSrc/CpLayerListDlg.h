#if !defined(AFX_CPLAYERLISTDLG_H__BFEC2375_C294_4B53_98FF_A44BCFBD214E__INCLUDED_)
#define AFX_CPLAYERLISTDLG_H__BFEC2375_C294_4B53_98FF_A44BCFBD214E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CpLayerListDlg.h : header file
//

#include "resource.h"
/////////////////////////////////////////////////////////////////////////////
// CLayerListDlg dialog

class CLayerListDlg : public CDialog
{
// Construction
public:
	CLayerListDlg(CWnd* pParent = NULL);   // standard constructor

	void			AddLayerList(CStringArray& layerList);
	inline void		GetSelectedList(CStringArray& selList){ selList.Append(m_selLayer);};
	inline void		SetText(CString strText){m_strText=strText;};
// Dialog Data
	//{{AFX_DATA(CLayerListDlg)
	enum { IDD = IDD_LCC_LIST_DLG };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA

private:
	CString			m_strText;
	CListBox		m_listCtrl;
	CStringArray	m_layerList;
	CStringArray	m_selLayer;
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
	afx_msg void OnLccApply();
	afx_msg void OnDblclkLccLayerlist();
	afx_msg void OnCancel2();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CPLAYERLISTDLG_H__BFEC2375_C294_4B53_98FF_A44BCFBD214E__INCLUDED_)
