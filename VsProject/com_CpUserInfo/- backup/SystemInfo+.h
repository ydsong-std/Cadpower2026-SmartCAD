#if !defined(AFX_SYSTEMINFO_H__1E2F20E1_469A_11D4_BD75_004845807D0F__INCLUDED_)
#define AFX_SYSTEMINFO_H__1E2F20E1_469A_11D4_BD75_004845807D0F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// SystemInfo.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CSystemInfo dialog

class CSystemInfo : public CDialog
{
// Construction
public:
	CSystemInfo(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CSystemInfo)
	enum { IDD = IDD_SYSTEM_INFO };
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
	CString	m_brand;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSystemInfo)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CSystemInfo)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SYSTEMINFO_H__1E2F20E1_469A_11D4_BD75_004845807D0F__INCLUDED_)
