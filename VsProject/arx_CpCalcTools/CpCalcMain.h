//////////////////////////////////////////////////////////////
//
// 'Cp90Calc' Project
//
// 
//	2002/02/08  by iknow
//
//
// Release 1 :
// Release 2 :
// ...

#ifndef _ACR23
#include "acdbabb.h"
#include "dbmain.h"
#endif


#if !defined(AFX_CPCALCMAIN_H__CB55FB8B_100C_46D9_9443_3210C7B6BD94__INCLUDED_)
#define AFX_CPCALCMAIN_H__CB55FB8B_100C_46D9_9443_3210C7B6BD94__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

class CCpCalcMain  
{
public:

//-- by iknow... 2004.03.09 --//
	static bool remCharacter(CString& string, int nType);
//	static CString 
//		remUnknownChar(CString string);

	static CString
		addComma2Num(CString string);
	static CString
		remComma2Num(CString string);
	static int 
		CStringInsert(CString& string, int idx, TCHAR ch);
	static BOOL
		hasTxtStyle(CString txtstyle, AcDbObjectId &tId);
	static CString
		getContents();
	static bool 
		getTextAttributes();
	static CHRTYPE 
		charIs(TCHAR ch);
	static CHRTYPE
		LastCharIs(CString str);
	static int
		sendTextString(ads_name& ssname);
	static bool
		selectText(ads_name& ssname);
	static TCHAR*
		getTextString(AcDbObjectId& objId);
	static void
		startTextOut();
	static bool
		startTextSelect();
	static int
		getTextPoint(ads_point pt1);

//-- by iknow... 2004.01.15 --//
//	static Acad::ErrorStatus
//		Post2Db(AcDbEntity* newEnt, AcDbObjectId &oId);
//
//	static Acad::ErrorStatus
//		Post2Db(AcDbEntity* newEnt);
	CCpCalcMain();
	virtual ~CCpCalcMain();

};

#endif // !defined(AFX_CPCALCMAIN_H__CB55FB8B_100C_46D9_9443_3210C7B6BD94__INCLUDED_)
