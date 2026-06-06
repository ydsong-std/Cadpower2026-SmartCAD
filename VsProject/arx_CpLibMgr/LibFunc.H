#ifndef _LIB_FUNC_H_
#define _LIB_FUNC_H_

#pragma once

//-- by iknow... 2003.09.01 --//
void SingleInsert(TCHAR FN[_MAX_PATH], TCHAR BN[64], TCHAR ToName[64], TCHAR LN[256], int LC,
				  BOOL bDirect, double scalex, double scaley, double angle, const TCHAR* RelPoint, ads_point pt, BOOL bScreenScale, BOOL bSingleScale);
void OnePointInsert(TCHAR FN[_MAX_PATH], TCHAR BN[64], TCHAR ToName[64], TCHAR LN[256], int LC,
					 BOOL bDirect, double scalex, double scaley, double angle, const TCHAR* RelPoint);
void TwoPointInsert(TCHAR FN[_MAX_PATH], TCHAR BN[64], TCHAR ToName[64], TCHAR LN[256], int LC,
					 BOOL bDirect, double scalex, double scaley, double angle, const TCHAR* RelPoint);
void WindowInsert(TCHAR FN[_MAX_PATH], TCHAR BN[64], TCHAR ToName[64], TCHAR LN[256], int LC,
					 BOOL bDirect, double scalex, double scaley, double angle, const TCHAR* RelPoint);
void ArrayInsert(TCHAR FN[_MAX_PATH], TCHAR BN[64], TCHAR ToName[64], TCHAR LN[256], int LC,
					 BOOL bDirect, double scalex, double scaley, double angle, const TCHAR* RelPoint);
void InsertIntoWall(TCHAR FN[_MAX_PATH], TCHAR BN[64], TCHAR ToName[64], TCHAR LN[256], int LC,
					 BOOL bDirect, double scalex, double scaley, double angle, WALLOPENDATA data);
void InsertForm(TCHAR FN[_MAX_PATH], TCHAR BN[64], TCHAR ToName[64], TCHAR LN[256], int LC,
				BOOL bDirect, double scalex, double scaley, double angle, const TCHAR* RelPoint);

void LastEntityUpdate(TCHAR LN[256], int LC);

//-- by iknow... 2007.5.2 --// CpMacro.h »ç¿ë..
//#define PI 3.14159265358979323846
//#define RTD(x) (((x) * 180.0) / 3.14159265358979323846)
//#define DTR(x) (3.14159265358979323846 * ((x) / 180.0))

void DrawLightSymbolLegend(int& Language, BOOL& Comment, 
		TCHAR TextStyle[256], TCHAR TextLayer[256], double& TextHeight, int& TextColor,
		TCHAR TitleStyle[256], TCHAR TitleLayer[256], double& TitleHeight, int& TitleColor,
		TCHAR WorkPath[_MAX_PATH]);

#endif // _LIB_FUNC_H_