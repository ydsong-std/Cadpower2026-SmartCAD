#if !defined(AFX_CpSectTypePage_H__788E25B9_1E17_40D0_90B6_1EA651DBDABB__INCLUDED_)
#define AFX_CpSectTypePage_H__788E25B9_1E17_40D0_90B6_1EA651DBDABB__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CpSectTypePage.h : header file
//

#include "Resource.h"
/////////////////////////////////////////////////////////////////////////////
// CpSectTypePage dialog

class CpSectTypePage : public CTabPageSSL
{
// Construction
public:
	CpSectTypePage(CWnd* pParent = NULL);   // standard constructor

	int		m_nType;	
	void	SetWindowType(BOOL mode);
// Dialog Data
	//{{AFX_DATA(CpSectTypePage)
	enum { IDD = IDD_DSW_TYPE_PAGE };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CpSectTypePage)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL
private:
	CSlideButton	m_btnType[6];	
	CString			m_strSlidePath;	

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CpSectTypePage)
	virtual BOOL OnInitDialog();
	afx_msg void OnSelType(UINT nID);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CpSectTypePage_H__788E25B9_1E17_40D0_90B6_1EA651DBDABB__INCLUDED_)
