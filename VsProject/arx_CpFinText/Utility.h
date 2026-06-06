
#ifndef __UTILITY_H__
#define __UTILITY_H__

#include "stdafx.h"
#include "acestext.h"



///////////////////////////////////////////////////////////////////////////////

void	setSysVarInt(CString csName, int nValue);
void	setSysVarDouble(CString csName, int rValue);
void	setSysVarStr(CString csName, CString csValue);
int		getSysVarInt(CString csName);
double	getSysVarDouble(CString csName);
CString getSysVarString(CString csName);


double dtr (const double dgr);
double rtd (const double red);
double RoundUp(const double value, const int degitno);
double RoundDn(const double value, const int degitno);

double get_angle3point (const AcGePoint3d p1,
						const AcGePoint3d p2,
						const AcGePoint3d p3);

//******************************************************************************
// StyleName은 BigFont에서 ".shx" 문자를 뺀 나머지의 문자로 정한다.
// BigFont의 이름이 없으면 UniFont의 이름으로 StyleName을 정한다.
// UniFont의 이름에 ".shx" 확장자가 없으면 TrueType Font로 설정한다.
Acad::ErrorStatus
CreateTextStyle(CString			szUniFont, 
				CString			szBigFont,
				double			height = 0.0, 
				double			widthFactor = 1.0,
				double			obliquingAngle = 0.0,
				Adesk::Boolean	bReverse = Adesk::kFalse,
				Adesk::Boolean	bUpDown = Adesk::kFalse, 
				Adesk::Boolean	bVertical = Adesk::kFalse);

//*************************************************************************
// 기존에 있는 TextStyle의 UniFont와 BigFont의 이름을 얻는다.
BOOL GetTextStyleFont(const TCHAR* StyleName, TCHAR* UniFont, TCHAR* BigFont);	

////////////////////////////////////////////////////////////////////////
BOOL GetTextSize(CString csString,
				 const double TextHeight, 
				 const double TextWidth,
				 double& width,
				 double& height);

Acad::ErrorStatus
CreateLayer(CString sName, 
			Adesk::UInt16 nColor = 7, 
			TCHAR* szLinetype = _T("CONTINUOUS"));	


Acad::ErrorStatus
CreatePoint(const AcGePoint3d pt, const Adesk::UInt16 nColor = 256);


//----------------------------------------------------------------
// 임의의 두 점(spt1, ept1)이 이루는 선분과 또 다른 임의의 두 점
// (spt2, ept2)의 교차점을 구한다.
//----------------------------------------------------------------
BOOL
intersPt(const AcGePoint3d spt1, const AcGePoint3d ept1,
		 const AcGePoint3d spt2, const AcGePoint3d ept2, AcGePoint3d& ipt);


CString rg_ConvertcharToCString(const char* from, UINT codepage);

////////////////////////////////////////////////////////////////////////
#endif  //__UTILITY_H__

