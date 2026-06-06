// maWorkPanelBar.cpp : implementation file
//

#include "StdAfx.h"
#include "resource.h"
#include "maWorkPanelBar.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// maWorkPanelBar

maWorkPanelBar::maWorkPanelBar()
{
}

maWorkPanelBar::~maWorkPanelBar()
{
}


BEGIN_MESSAGE_MAP(maWorkPanelBar, CControlBar)
	//{{AFX_MSG_MAP(CMyBar)
	ON_WM_SIZE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// maWorkPanelBar message handlers

void maWorkPanelBar::OnSize(UINT nType, int cx, int cy) 
{
	CControlBar::OnSize(nType, cx, cy);
	
	// TODO: Add your message handler code here
	
}
