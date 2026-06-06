#if !defined(AFX_SYSTEMINFODLG_H__77CAA6FF_4209_4313_AEB6_C0899169E68C__INCLUDED_)
#define AFX_SYSTEMINFODLG_H__77CAA6FF_4209_4313_AEB6_C0899169E68C__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// SystemInfoDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CSystemInfoDlg dialog

class CSystemInfoDlg : public CDialog
{
// Construction
public:
	CSystemInfoDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CSystemInfoDlg)
	enum { IDD = IDD_SYSTEMINFO_DLG };
	CString	m_brand;
	CString	m_cpu;
	CString	m_email;
	CString	m_graphic_card;
	CString	m_hangul;
	int		m_internet;
	int		m_server;
	CString	m_os;
	CString	m_plotter;
	CString	m_printer;
	CString	m_ram;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSystemInfoDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CSystemInfoDlg)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SYSTEMINFODLG_H__77CAA6FF_4209_4313_AEB6_C0899169E68C__INCLUDED_)
