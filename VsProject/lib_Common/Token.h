/////////////////////////////////////////////////////////////////////////////
// Token.h
//
// Date:        Monday, October 22, 2001
// Autor:       Eduardo Velasquez
// Description: Tokenizer class for CStrings. Works like strtok.
///////////////

#if !defined(__TOKEN_H__)
#define __TOKEN_H__

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000


//-- by iknow... 2006.10.23 --//
// || 경우 공백 리턴하는 버전...	CpTokenizer 와 구분....


#ifdef _UNICODE
#define TSTDSTRING std::wstring
#else
#define TSTDSTRING std::string
#endif


#pragma warning (disable : 4786)

#include <string>
#include <bitset>
#include <map>

class CToken
{
public:
	CToken(LPCTSTR lpszText, LPCTSTR lpszDelim);
	void SetDelimiters(LPCTSTR lpszDelim);

	bool Next(TSTDSTRING& cs);
	TSTDSTRING	Tail() const;

private:
	TSTDSTRING		 m_szText;
	std::bitset<512> m_szDelim;
	int				 m_nCurPos;
};

#endif  // !defined(__TOKEN_H__)
