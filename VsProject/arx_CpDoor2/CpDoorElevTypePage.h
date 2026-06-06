#if !defined(AFX_CPDOORELEVTYPEPAGE_H__788E25B9_1E17_40D0_90B6_1EA651DBDABB__INCLUDED_)
#define AFX_CPDOORELEVTYPEPAGE_H__788E25B9_1E17_40D0_90B6_1EA651DBDABB__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CpDoorElevTypePage.h : header file
//

#include "Resource.h"
/////////////////////////////////////////////////////////////////////////////
// CpDoorElevTypePage dialog

class CpDoorElevTypePage : public CTabPageSSL
{
// Construction
public:
	CpDoorElevTypePage(CWnd* pParent = NULL);   // standard constructor

	int		m_nType;	
	void	SetDoorType(BOOL mode);
// Dialog Data
	//{{AFX_DATA(CpDoorElevTypePage)
	enum { IDD = IDD_DOD_TYPE_PAGE };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CpDoorElevTypePage)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL
private:
	CSlideButton	m_btnType[8];	
	CString			m_strSlidePath;

	void SetDoorType();

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CpDoorElevTypePage)
	virtual BOOL OnInitDialog();
	afx_msg void OnSelType(UINT nID);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CPDOORELEVTYPEPAGE_H__788E25B9_1E17_40D0_90B6_1EA651DBDABB__INCLUDED_)
