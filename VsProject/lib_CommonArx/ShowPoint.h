#ifndef _SHOW_POINT_H
#define _SHOW_POINT_H


//-- by iknow... 2007.2.5 --//  변수 자동표시 메시지 추가..
#define swpt(pnt, nClr) _swpt(pnt, nClr, true, #pnt" - (Color "#nClr")")
#define swln(IDorName, nClr) _swln(IDorName, nClr, true, #IDorName" - (Color "#nClr")")
#define swen(IDorName) _swen(IDorName, true, #IDorName)
#define swrc(pt1, pt3, nClr) _swrc(pt1, pt3, nClr, true, #pt1" x "#pt3" - (Color "#nClr")")
#define drpt(pnt) _drpt(pnt, true, #pnt)
#define drrc(pt1, pt3, nClr) _drrc(pt1, pt3, nClr, true, #pt1" x "#pt3" - (Color "#nClr")")
#define prva(val) _prva(val, #val)

//-- by iknow... 2007.2.5 --//  mbcs, unicode 동시 지원고려 할것..
//#define swpt(pnt, nClr) _swpt(pnt, nClr, true, CA2T(#pnt)" - (Color "CA2T(#nClr)")")
//#define swln(IDorName, nClr) _swln(IDorName, nClr, true, CA2T(#IDorName)" - (Color "CA2T(#nClr)")")
//#define swen(IDorName) _swen(IDorName, true, CA2T(#IDorName))
//#define swrc(pt1, pt3, nClr) _swrc(pt1, pt3, nClr, true, #pt1" x "CA2T(#pt3)" - (Color "CA2T(#nClr)")")
//#define drpt(pnt) _drpt(pnt, true, CA2T(#pnt))
//#define drrc(pt1, pt3, nClr) _drrc(pt1, pt3, nClr, true, #pt1" x "CA2T(#pt3)" - (Color "CA2T(#nClr)")")
//#define swva(val) _swva(val, CA2T(#val))
//#define prva(val) _prva(val, CA2T(#val))


//-- by iknow... 2006.8.11 --// 메시지 및 단순 정지 함수 추가..
void _swmsg(const bool bPause = false, LPCTSTR lpszMsg = NULL);

//-- by iknow... 2006.8.3 --// 디버깅을 위해.. 정지옵션을 모두 넣고, 표시할때 메시지 추가..
void _swpt(const ads_point pnt, const int nClr, const bool bPause = false, LPCTSTR lpszMsg = NULL);
void _swpt(const AcGePoint3d pnt, const int nClr, const bool bPause = false, LPCTSTR lpszMsg = NULL);

//-- by iknow... 2007.1.11 --//
void _swpt(const AcGePoint2d pnt, const int nClr, const bool bPause = false, LPCTSTR lpszMsg = NULL);	

void _swpt(const int nClr, LPCTSTR lpszMsg, int nNum, AcGePoint3d pt, ...); // 가변인수 용...
void _swpt(const AcGePoint2dArray& arr, const int nClr, const bool bPause = false, LPCTSTR lpszMsg = NULL);
void _swpt(const AcGePoint3dArray& arr, const int nClr, const bool bPause = false, LPCTSTR lpszMsg = NULL);

void _swln(const AcDbObjectId objId, const int nClr, const bool bPause = false, LPCTSTR lpszMsg = NULL);
void _swln(const ads_name ename, const int nClr, const bool bPause = false, LPCTSTR lpszMsg = NULL);

void _swen(const AcDbObjectId objId, const bool bPause = false, LPCTSTR lpszMsg = NULL);
void _swen(const ads_name ename, const bool bPause = false, LPCTSTR lpszMsg = NULL);

void _swrc(const ads_point pt1, const ads_point pt3, const int nClr, const bool bPause = false, LPCTSTR lpszMsg = NULL);
void _swrc(const AcGePoint3d pt1, const AcGePoint3d pt3, const int nClr, const bool bPause = false, LPCTSTR lpszMsg = NULL);

void _drpt(const ads_point pnt, const bool bPause = false, LPCTSTR lpszMsg = NULL);
void _drrc(const ads_point pt1, const ads_point pt3, const int nClr, const bool bPause = false, LPCTSTR lpszMsg = NULL);


inline void _prva(int Val, LPCTSTR lpszName)		{ acutPrintf(_T("\n%s : %d"), lpszName, Val); }
inline void _prva(long Val, LPCTSTR lpszName)		{ acutPrintf(_T("\n%s : %d"), lpszName, Val); }
inline void _prva(UINT Val, LPCTSTR lpszName)		{ acutPrintf(_T("\n%s : %d"), lpszName, Val); }
inline void _prva(DWORD Val, LPCTSTR lpszName)		{ acutPrintf(_T("\n%s : %d"), lpszName, Val); }
inline void _prva(float Val, LPCTSTR lpszName)		{ acutPrintf(_T("\n%s : %f"), lpszName, Val); }
inline void _prva(double Val, LPCTSTR lpszName)		{ acutPrintf(_T("\n%s : %f"), lpszName, Val); }
inline void _prva(LPCTSTR Val, LPCTSTR lpszName)	{ acutPrintf(_T("\n%s : %s"), lpszName, Val); }


#endif // _SHOW_POINT_H