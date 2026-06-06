#if !defined(AFX_CPLAYERDIVIDE_H__3392614F_8501_4C61_98B7_CE03E29B35F9__INCLUDED_)
#define AFX_CPLAYERDIVIDE_H__3392614F_8501_4C61_98B7_CE03E29B35F9__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CpLayerDivide.h : header file
//

#include "resource.h"

/////////////////////////////////////////////////////////////////////////////
// CLayerDivideDlg dialog

class CLayerDivideDlg : public CDialog
{
// Construction
public:
	CLayerDivideDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CLayerDivideDlg)
	enum { IDD = IDD_LJD_DLG2 };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA

	void			AddLayerList(CStringArray& layerList);	
	inline CString	GetMoveToLayer(){ return m_strLayer;};
	
private:
	CListBox		m_listBox;	
	CStringArray    m_layerList;
	CString			m_strLayer;
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CLayerDivideDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CLayerDivideDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnDblclkLjdLayer();
	afx_msg void OnLjdNew();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CPLAYERDIVIDE_H__3392614F_8501_4C61_98B7_CE03E29B35F9__INCLUDED_)
