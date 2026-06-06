#if !defined(AFX_CPNEWLAYERDLG_H__1FE81389_BB34_47B4_82EC_B6C091F6EB55__INCLUDED_)
#define AFX_CPNEWLAYERDLG_H__1FE81389_BB34_47B4_82EC_B6C091F6EB55__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CpNewLayerDlg.h : header file
//
#include "resource.h"
/////////////////////////////////////////////////////////////////////////////
// CNewLayerDlg dialog

class CNewLayerDlg : public CDialog
{
// Construction
public:
	CNewLayerDlg(CWnd* pParent = NULL);   // standard constructor

	void			AddLayerList(CStringArray& layerList);
	inline CString	GetLayer(){ return m_strLayer;};
	inline int		GetColor(){ return m_nColor;};
// Dialog Data
	//{{AFX_DATA(CNewLayerDlg)
	enum { IDD = IDD_LJD_NEW_DLG };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA

private:
	CStringArray		m_layerList;
	CString				m_strLayer;
	int					m_nColor;
	CAcadColorButton	m_bcColor;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CNewLayerDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CNewLayerDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnLjdColor();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CPNEWLAYERDLG_H__1FE81389_BB34_47B4_82EC_B6C091F6EB55__INCLUDED_)
