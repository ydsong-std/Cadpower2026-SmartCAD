/////////////////////////////////////////////////////////////////////////////
// Tokenizer.h
//
// Date:        Monday, October 22, 2001
// Autor:       Eduardo Velasquez
// Description: Tokenizer class for CStrings. Works like strtok.
///////////////


//-- by iknow... 2006.5.13 --//
#pragma once
//#if !defined(__TOKENIZER_H__)
//#define __TOKENIZER_H__


#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

#pragma warning (disable : 4786)

#include <string>
#include <bitset>
#include <map>

class CpToken
{
public:
	CpToken(LPCTSTR lpszText, LPCTSTR lpszDelim);
	void SetDelimiters(LPCTSTR lpszDelim);

	bool Next(std::string& cs); // Unicode 2006.05
	std::string	Tail() const; // Unicode 2006.05

private:
	std::string		 m_szText; // Unicode 2006.05
	std::bitset<256> m_szDelim;
	int				 m_nCurPos;
};


//-- by iknow... 2006.5.13 --//
//#endif  // !defined(__TOKENIZER_H__)
