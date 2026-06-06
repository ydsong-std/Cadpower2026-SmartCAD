// DefaultExePrj.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"
#include "Encode.h"
#include "Blowfish.h"

using namespace std;

//Function to convert unsigned char to string of length 2
void Char2Hex(const unsigned char ch, char* szHex)
{
	unsigned char byte[2];
	byte[0] = ch/16;
	byte[1] = ch%16;
	for(int i=0; i<2; i++)
	{
		if(byte[i] >= 0 && byte[i] <= 9)
			szHex[i] = '0' + byte[i];
		else
			szHex[i] = 'A' + byte[i] - 10;
	}
	szHex[2] = 0;
}

//Function to convert string of length 2 to unsigned char
void Hex2Char(const char* szHex, unsigned char& rch)
{
	rch = 0;
	for(int i=0; i<2; i++)
	{
		if(*(szHex + i) >='0' && *(szHex + i) <= '9')
			rch = (rch << 4) + (*(szHex + i) - '0');
		else if(*(szHex + i) >='A' && *(szHex + i) <= 'F')
			rch = (rch << 4) + (*(szHex + i) - 'A' + 10);
		else
			break;
	}
}    

//Function to convert string of unsigned chars to string of chars
void CharStr2HexStr(const unsigned char* pucCharStr, char* pszHexStr, int iSize)
{
	int i;
	char szHex[3];
	pszHexStr[0] = 0;
	for(i=0; i<iSize; i++)
	{
		Char2Hex(pucCharStr[i], szHex);
		strcat(pszHexStr, szHex);
	}
}

//Function to convert string of chars to string of unsigned chars
void HexStr2CharStr(const char* pszHexStr, unsigned char* pucCharStr, int iSize)
{
	int i;
	unsigned char ch;
	for(i=0; i<iSize; i++)
	{
		Hex2Char(pszHexStr+2*i, ch);
		pucCharStr[i] = ch;
	}
}

//////////////////////////////////////////////////////////////////////////

BOOL EncodeString(LPCTSTR lpszFrom, LPTSTR lpszTo, LPCTSTR lpszKey, int nSize)
{
	// lpszTo은 Hexa string 으로 받으므로, nSize 의 두배정도로 할당...

	// 반드시 배수 체크...
	if((nSize==0)||(nSize%8!=0))		return FALSE;
	if(lpszFrom==NULL||lpszTo==NULL)	return FALSE;

	// 키 길이는 1~56...
	if(lpszKey==NULL)					return FALSE;
	int nKeyLen = _tcslen(lpszKey);
	if(nKeyLen<1)						return FALSE;

	LPSTR lpsz1 = new char [nSize*2+1];
	LPSTR lpsz2 = new char [nSize*2+1];
	strcpy(lpsz1, CT2A(lpszFrom));

	LPSTR lpKey = new char [nKeyLen+1];
	strcpy(lpKey, CT2A(lpszKey));

	BOOL bOk = TRUE;
	try 
	{
		CBlowFish oBlowFish((unsigned char *)lpKey, nKeyLen);
		oBlowFish.Encrypt((unsigned char *)lpsz1, nSize);
		CharStr2HexStr((unsigned char *)lpsz1, lpsz2, nSize);
	} 
	catch (...)
	{
		//AfxMessageBox(CA2T(e.what()));
		bOk = FALSE;
	}
	_tcscpy(lpszTo, CA2T(lpsz2));

	delete []lpsz1;
	delete []lpsz2;
	delete []lpKey;

	return bOk;
}

BOOL DecodeString(LPCTSTR lpszFrom, LPTSTR lpszTo, LPCTSTR lpszKey, int nSize)
{
	// 반드시 배수 체크...
	if((nSize==0)||(nSize%8!=0))		return FALSE;
	if(lpszFrom==NULL||lpszTo==NULL)	return FALSE;

	// 키 길이는 1~56...
	if(lpszKey==NULL)					return FALSE;
	int nKeyLen = _tcslen(lpszKey);
	if(nKeyLen<1)						return FALSE;

	LPSTR lpsz1 = new char [nSize*2+1];
	LPSTR lpsz2 = new char [nSize*2+1];
	strcpy(lpsz1, CT2A(lpszFrom));

	LPSTR lpKey = new char [nKeyLen+1];
	strcpy(lpKey, CT2A(lpszKey));

	BOOL bOk = TRUE;
	try 
	{
		CBlowFish oBlowFish((unsigned char *)lpKey, nKeyLen);
		HexStr2CharStr(lpsz1, (unsigned char *)lpsz2, nSize);
		oBlowFish.Decrypt((unsigned char *)lpsz2, nSize);
	}
	catch (...)
	{
		//AfxMessageBox(CA2T(e.what()));
		bOk = FALSE;
	}
	_tcscpy(lpszTo, CA2T(lpsz2));

	delete []lpsz1;
	delete []lpsz2;
	delete []lpKey;

	return bOk;
}
