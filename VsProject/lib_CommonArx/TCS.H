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


int transU2W(const ads_point p1, ads_point p2);
int transW2U(const ads_point p1, ads_point p2);

// ads_getpoint, acedGetPoint
int GetPoint(const ads_point pt, const TCHAR* prompt, ads_point result);
int GetPoint(const AcGePoint3d& pt, const TCHAR* prompt, AcGePoint3d& result);
int GetPoint(const TCHAR* prompt, AcGePoint3d& result);		// NULL 파라미터를 위해..

// ads_getcorner, acedGetCorner
int GetCorner(const ads_point pt, const TCHAR* prompt, ads_point result);
int GetCorner(const AcGePoint3d& pt, const TCHAR* prompt, AcGePoint3d& result);

// ads_getangle, acedGetAngle
int GetAngle(const ads_point pt, const TCHAR* prompt, ads_real* result);
int GetAngle(const AcGePoint3d& pt, const TCHAR* prompt, double& result);

// ads_getdist, acedGetDist
int GetDist(const ads_point pt, const TCHAR* prompt, ads_real* result);
int GetDist(const AcGePoint3d& pt, const TCHAR* prompt, double& result);

// ads_getorient, acedGetOrient
int GetOrient(const ads_point pt, const TCHAR* prompt, ads_real* result);
int GetOrient(const AcGePoint3d& pt, const TCHAR* prompt, double& result);

// ads_entsel, acedEntSel
int EntSel(const TCHAR * str, ads_name entres, ads_point ptres);
int EntSel(const TCHAR* str, AcDbObjectId& entres, AcGePoint3d& ptres);
int EntSel(const TCHAR* str, AcDbObjectId& entres);

// ads_nentsel, acedNEntSel
int NEntSel(const TCHAR* str, ads_name entres, ads_point ptres, ads_point xformres[4], struct resbuf** refstkres);
int NEntSel(const TCHAR* str, AcDbObjectId& entres, AcGePoint3d& ptres, ads_point xformres[4], struct resbuf ** refstkres);

// ads_nentselp, acedNEntSelP
int NEntSelP(const TCHAR* str, ads_name entres, ads_point ptres, int pickflag, ads_matrix xformres, struct resbuf ** refstkres);
int NEntSelP(const TCHAR* str, AcDbObjectId& entres, AcGePoint3d& ptres, int pickflag, ads_matrix xformres, struct resbuf ** refstkres);

// ads_draggen, acedDragGen
int DragGen(const ads_name ss, const TCHAR* pmt, int cursor, int(*scnf)(ads_point pt, ads_matrix mt), ads_point p);


#endif//_TCS_H_