//-----------------------------------------------------------------------------
#if !defined(ARX__PAOWORKPANEL_H__20020902_015620)
#define ARX__PAOWORKPANEL_H__20020902_015620

//-----------------------------------------------------------------------------
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#include "resource.h"

// maLib
/*#include "guiofficebar.h"
#include "GuiWorkPanel.h"
#include "GuiLabelButton.h"
#include "GuiImageLinkButton.h"
#include "GuiContainer.h"
#include "GuiOfficeBar.h"
#include "GuiControlBar.h"*/
#include "mainfrm.h"
static CLSID clsCpAoWorkPanel ={ 0x18c637ed, 0xccaf, 0x4bec, { 0xa9, 0x1f, 0xfb, 0xcb, 0x37, 0x65, 0x1c, 0x83 } } ;

//-----------------------------------------------------------------------------
class CpAoWorkPanel : public CAcUiDockControlBar//, CGuiOfficeBar
//class CpAoWorkPanel : public CGuiControlBar//CGuiOfficeBar
{
	DECLARE_DYNAMIC(CpAoWorkPanel)

public:
	CMainFrame *m_pMainFrm;
	//CGuiOfficeBar m_OfficeBar;
	//CGuiOfficeBar m_OfficeBar;
	//void UpdateChilds();


	CpAoWorkPanel () ;

	//{{AFX_VIRTUAL(CpAoWorkPanel)
	public:
	virtual BOOL Create(CWnd*pParent, LPCTSTR lpszTitle);   
	//}}AFX_VIRTUAL

protected:
	//{{AFX_MSG(CpAoWorkPanel)
	afx_msg int OnCreate (LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnDestroy();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
/*	afx_msg void OnWindowPosChanged(WINDOWPOS* lpwndpos);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnTimer(UINT nIDEvent);
*/
	virtual void SizeChanged (CRect *lpRect, BOOL bFloating, int flags);
} ;

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif //----- !defined(ARX__PAOWORKPANEL_H__20020902_015620)
