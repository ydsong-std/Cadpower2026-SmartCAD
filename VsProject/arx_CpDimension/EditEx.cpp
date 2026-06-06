// EditEx.cpp : implementation file
//

#include "stdafx.h"
#include "EditEx.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CEditEx

CEditEx::CEditEx()
{
}

CEditEx::~CEditEx()
{
}


BEGIN_MESSAGE_MAP(CEditEx, CEdit)
	//{{AFX_MSG_MAP(CEditEx)
	ON_WM_CHAR()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CEditEx message handlers

void CEditEx::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	switch (nChar) {
	case _T('0') : case _T('1') : case _T('2') : case _T('3'): case _T('4') : case _T('5'):	
	case _T('6'): case _T('7'): case _T('8'): case _T('9'):		
	case _T('*') : case _T(',') : break;	
	case VK_BACK : break;
	case _T(' ') :	break;	
	default : return;
	}
	CEdit::OnChar(nChar, nRepCnt, nFlags);
}
