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
	m_dwType = 0;
	m_lpszFilter = NULL;
}

CEditEx::~CEditEx()
{
	if (m_lpszFilter) free(m_lpszFilter);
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
/*	switch (nChar) {
	case '0' : case '1' : case '2' : case '3': case '4' : case '5':
	case '6': case '7': case '8': case '9': 
	case '*' : case ',' : break;
	case VK_BACK : break;
	case ' ' :	break;
	default : return;
	}
	CEdit::OnChar(nChar, nRepCnt, nFlags);
*/
	// begin-lado
	BOOL bOK = FALSE;
	if (!bOK && nChar == VK_BACK) bOK = TRUE;
	if (!bOK && (m_dwType & FT_DIGIT) && _istdigit(nChar)) bOK = TRUE;
	if (!bOK && (m_dwType & FT_ALPHA) && _istalpha(nChar)) bOK = TRUE;
	if (!bOK && (m_dwType & FT_UNDER) && (nChar == _T('_'))) bOK = TRUE;
	if (!bOK && (m_dwType & FT_PUNCT) && _istpunct(nChar)) bOK = TRUE;
	if (!bOK && (m_dwType & FT_SPACE) && _istspace(nChar)) bOK = TRUE;
//-- by iknow... 2007.3.22 --// * 입력 안돼는 버그 수정..
	if (!bOK && (m_dwType & FT_OTHER) && m_lpszFilter && _tcschr(m_lpszFilter, nChar)) bOK = TRUE;
	//if (!bOK && (m_dwType & FT_OTHER) && !m_lpszFilter && _tcschr(m_lpszFilter, nChar)) bOK = TRUE;
//
	if (bOK) CEdit::OnChar(nChar, nRepCnt, nFlags);
	// end-lado

}

void CEditEx::SetOtherFilter(LPCTSTR lpszFilter)
{
	 if (m_lpszFilter) free(m_lpszFilter);
	 m_lpszFilter = _tcsdup(lpszFilter); 
}
