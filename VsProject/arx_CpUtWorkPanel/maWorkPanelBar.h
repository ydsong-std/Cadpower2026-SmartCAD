#if !defined(AFX_MAWORKPANELBAR_H__2C40B1E7_6779_4261_A609_391083B0D33D__INCLUDED_)
#define AFX_MAWORKPANELBAR_H__2C40B1E7_6779_4261_A609_391083B0D33D__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// maWorkPanelBar.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// maWorkPanelBar window
//#include "GuiOfficeBar.h"
//class maWorkPanelBar : public CControlBar
class maWorkPanelBar : public CGuiOfficeBar
{
// Construction
public:
	maWorkPanelBar();

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(maWorkPanelBar)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~maWorkPanelBar();

	// Generated message map functions
protected:
	//{{AFX_MSG(maWorkPanelBar)
	afx_msg void OnSize(UINT nType, int cx, int cy);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MAWORKPANELBAR_H__2C40B1E7_6779_4261_A609_391083B0D33D__INCLUDED_)
