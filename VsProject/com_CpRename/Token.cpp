
#include "StdAfx.h"
#include "Token.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CToken::CToken(LPCTSTR lpszText, LPCTSTR lpszDelim):
	m_szText(lpszText),
	m_nCurPos(0)
{
	SetDelimiters(lpszDelim);
}

void CToken::SetDelimiters(LPCTSTR lpszDelim)
{
	for(int i = 0; i < _tcslen(lpszDelim); ++i)
		m_szDelim.set(static_cast<BYTE>(lpszDelim[i]));
}

bool CToken::Next(TSTDSTRING& cs)
{
	cs.empty();

	if(m_nCurPos==0){
		while(m_nCurPos < m_szText.length() && m_szDelim[static_cast<BYTE>(m_szText[m_nCurPos])])
			++m_nCurPos;

	}
	if(m_nCurPos >= m_szText.length())
		return false;

	int nStartPos = m_nCurPos;
	while(m_nCurPos < m_szText.length() && !m_szDelim[static_cast<BYTE>(m_szText[m_nCurPos])])
		++m_nCurPos;
	
	cs = m_szText.substr(nStartPos, m_nCurPos - nStartPos);
	m_nCurPos++;

	return true;
}

TSTDSTRING	CToken::Tail() const
{
	int nCurPos = m_nCurPos;

	while(nCurPos < m_szText.length() && m_szDelim[static_cast<BYTE>(m_szText[nCurPos])])
		++nCurPos;

	TSTDSTRING csResult;

	if(nCurPos < m_szText.length())
		csResult = m_szText.substr(nCurPos);

	return csResult;
}
