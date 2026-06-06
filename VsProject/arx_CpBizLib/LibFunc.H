#ifndef _LIB_FUNC_H_
#define _LIB_FUNC_H_

#pragma once

//-- by iknow... 2003.09.01 --//
void SingleInsert(TCHAR FN[_MAX_PATH], TCHAR BN[64], TCHAR ToName[64], TCHAR LN[256], int LC, 
				  BOOL bDirect, double scalex, double scaley, double angle, const TCHAR* RelPoint, ads_point pt); 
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

#endif // _LIB_FUNC_H_