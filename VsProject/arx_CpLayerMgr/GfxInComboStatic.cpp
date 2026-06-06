// GfxInComboStatic.cpp : implementation file
//

#include "stdafx.h"
#include "GfxInComboStatic.h"
#include "GfxInCombo.h"


/////////////////////////////////////////////////////////////////////////////
// CGfxInComboStatic

CGfxInComboStatic::CGfxInComboStatic()
{
	pCombo = NULL;
	crColor = GetSysColor(COLOR_WINDOWTEXT);
}

CGfxInComboStatic::~CGfxInComboStatic()
{
}


BEGIN_MESSAGE_MAP(CGfxInComboStatic, CStatic)
	//{{AFX_MSG_MAP(CGfxInComboStatic)
	ON_WM_KILLFOCUS()
	ON_WM_ERASEBKGND()
	ON_WM_PAINT()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CGfxInComboStatic message handlers

void CGfxInComboStatic::OnKillFocus(CWnd* pNewWnd) 
{
	CStatic::OnKillFocus(pNewWnd);
	if (pNewWnd != GetParent() && !(GetParent()->IsChild(pNewWnd))) 
		GetParent()->DestroyWindow();
}

BOOL CGfxInComboStatic::OnEraseBkgnd(CDC* pDC) 
{
	CRect rc;
	GetClientRect(rc);
	pDC->FillSolidRect(rc, GetSysColor(COLOR_WINDOW));
	return true;	
}

void CGfxInComboStatic::OnPaint() 
{
	CPaintDC dc(this);

	CFont * pf = GetFont();
	CFont  * of = dc.SelectObject(pf);
	CRect rc;
	GetClientRect(rc);
	dc.FillSolidRect(rc, GetSysColor(COLOR_WINDOW));
	int obk = dc.SetBkMode(TRANSPARENT);
	CString cs;
	GetWindowText(cs);
	dc.TextOut(0,0,cs);
	dc.SetBkMode(obk);
	dc.SelectObject(of);
}

BOOL CGfxInComboStatic::PreTranslateMessage(MSG* pMsg) 
{
	if (pMsg->message == WM_KEYDOWN || pMsg->message == WM_CHAR)
	{
		if (pMsg->wParam == VK_UP)   pCombo->SetCurSel(pCombo->iCurSel - 1);
		if (pMsg->wParam == VK_DOWN) pCombo->SetCurSel(pCombo->iCurSel + 1);
		if (((TCHAR) pMsg->wParam >= _T('a') && (TCHAR) pMsg->wParam >= _T('z')) ||	
			((TCHAR) pMsg->wParam >= _T('A') && (TCHAR) pMsg->wParam >= _T('Z')) ||	
			((TCHAR) pMsg->wParam >= _T('0') && (TCHAR) pMsg->wParam >= _T('9')))	
		{
			CString cs = pCombo->FindFromCharPressed((TCHAR) pMsg->wParam);	
			if (cs != _T("")) SetWindowText(cs);	
		}
				
		::TranslateMessage(pMsg);
		::DispatchMessage(pMsg);
		return TRUE;
	}
	
	return CStatic::PreTranslateMessage(pMsg);
}
