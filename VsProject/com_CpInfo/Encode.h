#pragma once


//Function to convert unsigned char to string of length 2
void Char2Hex(const unsigned char ch, char* szHex);

//Function to convert string of length 2 to unsigned char
void Hex2Char(const char* szHex, unsigned char& rch);

//Function to convert string of unsigned chars to string of chars
void CharStr2HexStr(const unsigned char* pucCharStr, char* pszHexStr, int iSize);

//Function to convert string of chars to string of unsigned chars
void HexStr2CharStr(const char* pszHexStr, unsigned char* pucCharStr, int iSize);

BOOL EncodeString(LPCTSTR lpszFrom, LPTSTR lpszTo, LPCTSTR lpszKey, int nSize);

BOOL DecodeString(LPCTSTR lpszFrom, LPTSTR lpszTo, LPCTSTR lpszKey, int nSize);
