//-----------------------------------------------------------------------------
#if !defined(ARX__PAOWORKPANELBAR_H__20020904_182832)
#define ARX__PAOWORKPANELBAR_H__20020904_182832

//-----------------------------------------------------------------------------
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#include "resource.h"

static CLSID clsCpAoWorkPanelBar ={ 0xee3e9a9b, 0x39c5, 0x495b, { 0x8f, 0xc0, 0x2e, 0x2a, 0xa5, 0x1b, 0x3d, 0x4b } } ;

//-----------------------------------------------------------------------------

class CpAoWorkPanelBar : public CAdUiDockControlBar {
	DECLARE_DYNAMIC(CpAoWorkPanelBar)

public:
	CpAoWorkPanelBar () ;

	//{{AFX_VIRTUAL(CpAoWorkPanelBar)
	public:
	virtual BOOL Create(CWnd*pParent, LPCTSTR lpszTitle);   
	//}}AFX_VIRTUAL

protected:
	//{{AFX_MSG(CpAoWorkPanelBar)
	afx_msg int OnCreate (LPCREATESTRUCT lpCreateStruct);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

	virtual void SizeChanged (CRect *lpRect, BOOL bFloating, int flags);
} ;

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif //----- !defined(ARX__PAOWORKPANELBAR_H__20020904_182832)
