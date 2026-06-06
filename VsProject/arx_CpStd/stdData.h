// stdData.h: interface for the stdData class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_STDDATA_H__8369C498_6521_46DE_8DE8_1D3EF2E9BCBD__INCLUDED_)
#define AFX_STDDATA_H__8369C498_6521_46DE_8DE8_1D3EF2E9BCBD__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#include "AfxTempl.h"
class stdData  
{
public:
	CString sClass1;		// 분류1
	CString sClass2;		// 분류2
	CString sCompanyName;	// 회사명
	CString sProductName;	// 제품명
	CString sStandard;		// 규격
	CString sDescription;	// 설명
	CString sNote;			// 비고

	stdData();
	virtual ~stdData();

};

typedef class CList<stdData, stdData> stdList;
#endif // !defined(AFX_STDDATA_H__8369C498_6521_46DE_8DE8_1D3EF2E9BCBD__INCLUDED_)
