//===========================================================================================
//
//  FILE:       TCS.H
//
//  PROJECT:    Cp90Draw1
//
//  COMPONENT:  -
//
//  AUTHOR:     iknow
//
//  DATE:       2004.10.12
//
//  COMMENTS:   TRANS CORDINATE SYSTEM
//              사용자 오토캐드 좌표계 변환..
//
//
//===========================================================================================


#ifndef _TCS_H_
#define _TCS_H_


int transU2W(ads_point p1, ads_point p2);
int transW2U(ads_point p1, ads_point p2);

// ads_getpoint, acedGetPoint
int GetPoint(const ads_point pt, const TCHAR* prompt, ads_point result);  // Unicode 2006.05

// ads_getcorner, acedGetCorner
int GetCorner(const ads_point pt, const TCHAR* prompt, ads_point result);  // Unicode 2006.05

// ads_getangle, acedGetAngle
int GetAngle(const ads_point pt, const TCHAR* prompt, ads_real* result);  // Unicode 2006.05

// ads_getdist, acedGetDist 
int GetDist(const ads_point pt, const TCHAR* prompt, ads_real* result);  // Unicode 2006.05

// ads_getorient, acedGetOrient
int GetOrient(const ads_point pt, const TCHAR* prompt, ads_real* result);  // Unicode 2006.05

// ads_entsel, acedEntSel
int EntSel(const TCHAR * str, ads_name entres, ads_point ptres);  // Unicode 2006.05

// ads_nentsel, acedNEntSel 
int NEntSel(const TCHAR* str, ads_name entres, ads_point ptres, ads_point xformres[4], struct resbuf** refstkres);  // Unicode 2006.05

// ads_nentselp, acedNEntSelP
int NEntSelP(const TCHAR* str, ads_name entres, ads_point ptres, ads_point xformres[4], struct resbuf** refstkres);  // Unicode 2006.05

// ads_draggen, acedDragGen
int DragGen(const ads_name ss, const TCHAR* pmt, int cursor, int(*scnf)(ads_point pt, ads_matrix mt), ads_point p);  // Unicode 2006.05


#endif//_TCS_H_