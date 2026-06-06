//-----------------------------------------------------------------------------
#if !defined(ARX__PAOMDITAB_H__20020515_115933)
#define ARX__PAOMDITAB_H__20020515_115933

//-----------------------------------------------------------------------------
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#include "resource.h"

#include "maMdiTabCtrl.h"

//-----------------------------------------------------------------------------
class CpAoMdiTab : public CAcUiDockControlBar 
{
	DECLARE_DYNAMIC(CpAoMdiTab)

public:
	CpAoMdiTab();	//-- by iknow... 2006.6.30 --// Ãß°¡..
	void SelectTab(int index);

	// Dialog Data
	//{{AFX_DATA(MyDialog)
	enum { IDD = IDD_DIALOG1 };

	maMdiTabCtrl	m_ctrlTab;
	// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA

	//{{AFX_VIRTUAL(CpAoMdiTab)
	public:
	virtual BOOL Create(CWnd*pParent, LPCTSTR lpszTitle);  
	//}}AFX_VIRTUAL

protected:
	CFont m_font;

	//{{AFX_MSG(CpAoMdiTab)
	afx_msg int OnCreate (LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	virtual void SizeChanged (CRect *lpRect, BOOL bFloating, int flags);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()

} ;

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif //----- !defined(ARX__PAOMDITAB_H__20020515_115933)
