#if !defined(AFX_CPSELECTLAYERDLG_H__0A22A9C2_F3BD_47BE_839B_B65CA71EDE5B__INCLUDED_)
#define AFX_CPSELECTLAYERDLG_H__0A22A9C2_F3BD_47BE_839B_B65CA71EDE5B__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CpSelectLayerDlg.h : header file
//

#include "resource.h"
/////////////////////////////////////////////////////////////////////////////
// CSelectLayerDlg dialog

class CSelectLayerDlg : public CDialog
{
// Construction
public:
	CSelectLayerDlg(CWnd* pParent = NULL);   // standard constructor
	
	void			AddLayerList(CStringArray& layerList);
	inline void		SetCurLayer(CString strLayer){ m_strLayer=strLayer;};
	inline CString	GetCurLayer(){ return m_strLayer;};
// Dialog Data
	//{{AFX_DATA(CSelectLayerDlg)
	enum { IDD = IDD_LCC_DLG };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA

private:
	CListBox		m_listCtrl;
	CStringArray	m_layerList;
	CString			m_strLayer;
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSelectLayerDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CSelectLayerDlg)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnDblclkLccLayerlist();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CPSELECTLAYERDLG_H__0A22A9C2_F3BD_47BE_839B_B65CA71EDE5B__INCLUDED_)
