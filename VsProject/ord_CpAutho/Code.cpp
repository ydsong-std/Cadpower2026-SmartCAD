#include "stdafx.h"
#include "code.h"

/////////////////////////////////////////////////////////////////////////////////////

int EncodingTable(TCHAR* pc1, TCHAR* pc2)
{
	if (!pc1 || !pc2)	return 0;
//-- by iknow... 2006.6.23 --// 유니코드 지원..
	//int index1 = (*pc1 & 0xFF) - '0';
	//int index2 = (*pc2 & 0xFF) - '0';
	int index1 = *pc1 - _T('0');
	int index2 = *pc2 - _T('0');
//
	index2 = index2 * 2;
	if (10 <= index1 || 21 <= index2)	return 0;

	TCHAR TABLE[10][21] =
	{
		_T("26939850892466955690"),
		_T("05913394994487096725"),
		_T("74164527792051360684"),
		_T("96885914397601322348"),
		_T("55600386462171157734"),
		_T("92196849085228723813"),
		_T("80107835611763025483"),
		_T("40812900378257644318"),
		_T("07732265624104421270"),
		_T("85309769115331755847")
	};
	*pc1 = TABLE[index1][index2];
	*pc2 = TABLE[index1][index2+1];
	return 1;
}

int DecodingTable(TCHAR* pc1, TCHAR* pc2)
{
	if (!pc1 || !pc2)	return 0;

//-- by iknow... 2006.6.23 --// 유니코드 지원..
	//int index1 = (*pc1 & 0xFF) - '0';
	//int index2 = (*pc2 & 0xFF) - '0';
	int index1 = *pc1 - _T('0');
	int index2 = *pc2 - _T('0');
//
	index2 = index2 * 2;
	if (10 <= index1 || 21 <= index2)	return 0;

	TCHAR TABLE[10][21] =
	{
		_T("73366742861028805417"),
		_T("61948859334721657951"),
		_T("25458238051900235672"),
		_T("91963712496327745834"),
		_T("70858778152244993953"),
		_T("03265595684008769832"),
		_T("41648466778306185293"),
		_T("89465781209735486224"),
		_T("60717569299043163104"),
		_T("09115001130730920214")
	};
	*pc1 = TABLE[index1][index2];
	*pc2 = TABLE[index1][index2+1];
	return 1;
}

int Encoding(TCHAR* szNumber)
{
	if (szNumber==NULL)			return 0;
	if (_tcslen(szNumber)!=11)	return 0;

	int index = 10;
	for (int i=0; i<5; i++) {
		if (!EncodingTable(&szNumber[i], &szNumber[index]))		return 0;
		index--;
		if (!EncodingTable(&szNumber[i], &szNumber[index]))		return 0;
	}
	return 1;
}


int Decoding(TCHAR* szNumber)
{
	if (szNumber==NULL)			return 0;
	if (_tcslen(szNumber)!=11)	return 0;

	int index = 5;
	for (int i=4; i>=0; i--) {
		if (!DecodingTable(&szNumber[i], &szNumber[index]))		return 0;
		index++;
		if (!DecodingTable(&szNumber[i], &szNumber[index]))		return 0;
	}
	return 1;
}



//CString EncodingTable(TCHAR c1, TCHAR c2)
//{
//	int index1 = c1 - _T('0');
//	int index2 = c2 - _T('0');
//	index2 = index2 * 2;
//	TCHAR TABLE[10][21] =
//	{
//		_T("26939850892466955690"),
//		_T("05913394994487096725"),
//		_T("74164527792051360684"),
//		_T("96885914397601322348"),
//		_T("55600386462171157734"),
//		_T("92196849085228723813"),
//		_T("80107835611763025483"),
//		_T("40812900378257644318"),
//		_T("07732265624104421270"),
//		_T("85309769115331755847")
//	};
//	CString Code;
//	Code.Format(_T("%c%c"), TABLE[index1][index2], TABLE[index1][index2+1]);
//	return Code;
//}
//
//CString DecodingTable(TCHAR c1, TCHAR c2)
//{
//	int index1 = c1 - _T('0');
//	int index2 = c2 - _T('0');
//	index2 = index2 * 2;
//	TCHAR TABLE[10][21] =
//	{
//		_T("73366742861028805417"),
//		_T("61948859334721657951"),
//		_T("25458238051900235672"),
//		_T("91963712496327745834"),
//		_T("70858778152244993953"),
//		_T("03265595684008769832"),
//		_T("41648466778306185293"),
//		_T("89465781209735486224"),
//		_T("60717569299043163104"),
//		_T("09115001130730920214")
//	};
//	CString Code;
//	Code.Format(_T("%c%c"), TABLE[index1][index2], TABLE[index1][index2+1]);
//	return Code;
//}
//
//AutoCAD Serail Number Encoding
//int Encoding(CString& Number)
//{
//	if (Number.GetLength() != 11) return 0;
//
//	int index = 10;
//	CString Code;
//	for (int i=0; i<5; i++) {
//		Code = EncodingTable(Number.GetAt(i), Number.GetAt(index));
//		Number.SetAt(i, Code.GetAt(0));
//		Number.SetAt(index, Code.GetAt(1));
//		index--;
//		Code = EncodingTable(Number.GetAt(i), Number.GetAt(index));
//		Number.SetAt(i, Code[0]);
//		Number.SetAt(index, Code[1]);
//	}
//
//	return 1;
//}
//
//AutoCAD Serail Number Decoding
//int Decoding(CString& Number)
//{
//	if (Number.GetLength() != 11) return 0;
//
//	int index = 5;
//	CString Code;
//	for (int i=4; i>=0; i--) {
//		Code = DecodingTable(Number.GetAt(i), Number.GetAt(index));
//		Number.SetAt(i, Code.GetAt(0));
//		Number.SetAt(index, Code.GetAt(1));
//
//		index++;
//		Code = DecodingTable(Number.GetAt(i), Number.GetAt(index));
//		Number.SetAt(i, Code[0]);
//		Number.SetAt(index, Code[1]);
//	}
//	return 1;
//}
