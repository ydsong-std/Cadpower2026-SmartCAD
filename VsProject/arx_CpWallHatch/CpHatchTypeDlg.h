#if !defined(AFX_CHatchTypeDlg_H__6DC09381_7CAD_11D3_B7AE_52544C0A88B5__INCLUDED_)
#define AFX_CHatchTypeDlg_H__6DC09381_7CAD_11D3_B7AE_52544C0A88B5__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CHatchTypeDlg.h : header file
//

#include "resource.h"

/////////////////////////////////////////////////////////////////////////////
// CHatchTypeDlg dialog

class CHatchTypeDlg : public CDialog
{
// Construction
public:
	CHatchTypeDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CHatchTypeDlg();	

	CStringList		m_hpatList;
	CString			m_strHatchName;
	CString			m_szLayer;
	int				m_nColor;
	double			m_dScale;
	
private:
	CListBox		m_hlistCtrl;
	CSlideButton	m_hImage;
	CString			m_strRegPath;	
	

	CComboLayer			m_cbLayer;
	CAcadColorButton	m_bcColor;

	void	RegRead();
	void	RegWrite();
	void	InitHatchPattern();
	void	InitImage(CString strName);
	void	SetColor(CComboLayer& cbLayer,CAcadColorButton& bcColor,int nColor);
// Dialog Data
	//{{AFX_DATA(CHatchTypeDlg)
	enum { IDD = IDD_WHD_HSTYLE_DLG };
	
	//}}AFX_DATA

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CHatchTypeDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

	

// Implementation
protected:	
	
	// Generated message map functions
	//{{AFX_MSG(CHatchTypeDlg)
	virtual BOOL OnInitDialog();	
	virtual void OnOK();		
	afx_msg void OnSelchangeWhdHlist2();
	afx_msg void OnButtonColor();
	//}}AFX_MSG
	afx_msg LRESULT OnLayerSelChanged(WPARAM wParam, LPARAM lParam);

	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CHatchTypeDlg_H__6DC09381_7CAD_11D3_B7AE_52544C0A88B5__INCLUDED_)
