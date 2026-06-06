//////////////////////////////////////////////////////////////////////
// Utility.h
#ifndef __UTILITY_H__
#define __UTILITY_H__

#include "stdafx.h"

////////////////////////////////////////////////

double dtr (const double dgr);
double rtd (const double red);
double RoundUp(const double value, const int degitno);
double RoundDn(const double value, const int degitno);

//--------------------------------------------
Acad::ErrorStatus
CreateTextStyle(CString			szUniFont, 
				CString			szBigFont,
				double			height = 0.0, 
				double			widthFactor = 1.0,
				double			obliquingAngle = 0.0,
				Adesk::Boolean	bReverse = Adesk::kFalse,
				Adesk::Boolean	bUpDown = Adesk::kFalse, 
				Adesk::Boolean	bVertical = Adesk::kFalse);

//---------------------------------------------

CString GetStyleName(CString csUniFont, CString csBigFont);

BOOL IsExistStyleName(CString csStyleName, AcDbObjectId& recordId);

////////////////////////////////////////////////////////////////////////

#endif //__UTILITY_H__


