// ComboEdit.cpp : implementation file
//

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "..\stdafx.h"
#include "stdafx.h"

#include "ComboEdit.h"

/*#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif*/


/////////////////////////////////////////////////////////////////////////////
// CComboEdit

CComboEdit::CComboEdit()
{
}

CComboEdit::~CComboEdit()
{
}


BEGIN_MESSAGE_MAP(CComboEdit, CEdit)
	//{{AFX_MSG_MAP(CComboEdit)
	ON_WM_CHAR()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CComboEdit message handlers

void CComboEdit::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	if((nChar >= _T('0') && nChar <= _T('9')) || (nChar == VK_BACK) || (nChar == _T('+')) || (nChar == _T('-'))) 
		CEdit::OnChar(nChar, nRepCnt, nFlags);
	else
		MessageBeep(MB_ICONASTERISK);
}