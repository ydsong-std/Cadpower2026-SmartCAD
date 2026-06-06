#if !defined(AFX_GETLAYERNAMEDLG_H__38BAFF45_6047_11D3_BD6D_004845807D0F__INCLUDED_)
#define AFX_GETLAYERNAMEDLG_H__38BAFF45_6047_11D3_BD6D_004845807D0F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// GetLayerNameDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CGetLayerNameDlg dialog

class CGetLayerNameDlg : public CDialog
{
// Construction
public:
	CGetLayerNameDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CGetLayerNameDlg)
	enum { IDD = IDD_GET_LAYERNAME };
	CString	m_name;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CGetLayerNameDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CGetLayerNameDlg)
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_GETLAYERNAMEDLG_H__38BAFF45_6047_11D3_BD6D_004845807D0F__INCLUDED_)
