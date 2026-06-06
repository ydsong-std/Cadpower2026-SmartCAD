#include "stdafx.h"
#include "showPoint.h"




void _swmsg(const bool bPause, LPCTSTR lpszMsg)
{
	if (lpszMsg)
		ads_printf(_T("\n>>%s"), lpszMsg);

	if (bPause)
	{
		TCHAR buf[4];
		ads_initget(RSG_NONULL, _T(""));
		ads_getkword(_T("\n Press [ESC] to continue ... \n"), buf);
	}
}

void _swpt(const ads_point pnt, const int nClr, const bool bPause, LPCTSTR lpszMsg)
{
	if (lpszMsg)
		ads_printf(_T("\n>>%s"), lpszMsg);
	ads_printf(_T("\n>> x=%f, y=%f, z=%f"), pnt[0], pnt[1], pnt[2]);

	ads_point pt1, pt2, pt3, pt4;
	double size;
	struct resbuf view;
	if(ads_getvar(_T("viewsize"), &view)!=RTNORM)
		view.resval.rreal = 297.0;
	size = view.resval.rreal / 80.0;

	pt1[0] = pnt[0] - size;
	pt1[1] = pnt[1] + size;
	pt2[0] = pnt[0] + size;
	pt2[1] = pnt[1] + size;
	pt3[0] = pnt[0] + size;
	pt3[1] = pnt[1] - size;
	pt4[0] = pnt[0] - size;
	pt4[1] = pnt[1] - size;

	ads_grdraw(pt1, pt3, nClr, 0);
	ads_grdraw(pt2, pt4, nClr, 0);

	if (bPause)
	{
		TCHAR buf[4];
		ads_initget(RSG_NONULL, _T(""));
		ads_getkword(_T("\n Press [ESC] to continue ... \n"), buf);
	}
}

void _swpt(const AcGePoint3d pnt, const int nClr, const bool bPause, LPCTSTR lpszMsg)
{
	_swpt(asDblArray(pnt), nClr, bPause, lpszMsg); 
}

//-- by iknow... 2007.1.11 --//
void _swpt(const AcGePoint2d pnt, const int nClr, const bool bPause, LPCTSTR lpszMsg)
{
	_swpt(asDblArray(pnt), nClr, bPause, lpszMsg); 
}

// 가변인수 용...
void _swpt(const int nClr, LPCTSTR lpszMsg, int nNum, AcGePoint3d pt, ...)
{
	va_list ap;
	va_start(ap, nNum);
	for(int i=0;i<nNum;i++)
	{
		TCHAR szBuf[_MAX_PATH] = {0};
		_stprintf(szBuf, _T("%s - %d/%d (Color %d)"), lpszMsg, i+1, nNum, nClr);
		_swpt(va_arg(ap, AcGePoint3d), nClr, true, szBuf);
	}
	va_end(ap);
}

//-- by iknow... 2006.11.16 --//
void _swpt(const AcGePoint2dArray& arr, const int nClr, const bool bPause, LPCTSTR lpszMsg)
{
	if (lpszMsg)
		ads_printf(_T("\n>>%s"), lpszMsg);

	int nLen = arr.length();
	for (int i=0;i<nLen;i++)
		_swpt(asDblArray(arr.at(i)), nClr, false, NULL); 

	if (bPause)
	{
		TCHAR buf[4];
		ads_initget(RSG_NONULL, _T(""));
		ads_getkword(_T("\n Press [ESC] to continue ... \n"), buf);
	}
}
void _swpt(const AcGePoint3dArray& arr, const int nClr, const bool bPause, LPCTSTR lpszMsg)
{
	if (lpszMsg)
		ads_printf(_T("\n>>%s"), lpszMsg);

	int nLen = arr.length();
	for (int i=0;i<nLen;i++)
		_swpt(asDblArray(arr.at(i)), nClr, false, NULL); 

	if (bPause)
	{
		TCHAR buf[4];
		ads_initget(RSG_NONULL, _T(""));
		ads_getkword(_T("\n Press [ESC] to continue ... \n"), buf);
	}
}


//////////////////////////////////////////////////////////////////////////

void _swln(const AcDbObjectId objId, const int nClr, const bool bPause, LPCTSTR lpszMsg)
{
	if (lpszMsg)
		ads_printf(_T("\n>>%s"), lpszMsg);

	AcDbLine *pLine = NULL;
	AcGePoint3d spt, ept;
	if(acdbOpenObject(pLine, objId, AcDb::kForRead)==Acad::eOk)
	{
		spt = pLine->startPoint();
		ept = pLine->endPoint();
		pLine->close();

		_swpt(asDblArray(spt), nClr);
		_swpt(asDblArray(ept), nClr);
	}

	if (bPause)
	{
		TCHAR buf[4];
		ads_initget(RSG_NONULL, _T(""));
		ads_getkword(_T("\n Press [ESC] to continue ... \n"), buf);
	}
}



void _swln(const ads_name ename, const int nClr, const bool bPause, LPCTSTR lpszMsg)
{
	AcDbObjectId objId;
	if (acdbGetObjectId(objId, ename)==Acad::eOk)
		return _swln(objId, nClr, bPause, lpszMsg);
}

//////////////////////////////////////////////////////////////////////////

void _swen(const AcDbObjectId objId, const bool bPause, LPCTSTR lpszMsg)
{
	if (lpszMsg)
		ads_printf(_T("\n>>%s"), lpszMsg);

	AcDbEntity *pEnt = NULL;
	if(acdbOpenObject(pEnt, objId, AcDb::kForWrite)!=Acad::eOk)	return;
	pEnt->highlight();

	if (bPause)
	{
		TCHAR buf[4];
		ads_initget(RSG_NONULL, _T(""));
		ads_getkword(_T("\n Press [ESC] to continue ... \n"), buf);
	}

	pEnt->unhighlight();	
	pEnt->close();
}

void _swen(const ads_name ename, const bool bPause, LPCTSTR lpszMsg)
{
	AcDbObjectId objId;
	acdbGetObjectId(objId, ename);
	_swen(objId, bPause, lpszMsg);
}


//////////////////////////////////////////////////////////////////////////


void _swrc(const ads_point pt1, const ads_point pt3, const int nClr, const bool bPause, LPCTSTR lpszMsg)
{
	if (lpszMsg)
		ads_printf(_T("\n>>%s"), lpszMsg);

	ads_point pt2, pt4;
	pt2[0] = pt3[0];
	pt2[1] = pt1[1];
	pt4[0] = pt1[0];
	pt4[1] = pt3[1];
	ads_grdraw(pt1, pt2, nClr, 0);
	ads_grdraw(pt2, pt3, nClr, 0);
	ads_grdraw(pt3, pt4, nClr, 0);
	ads_grdraw(pt4, pt1, nClr, 0);

	if (bPause)
	{
		TCHAR buf[4];
		ads_initget(RSG_NONULL, _T(""));
		ads_getkword(_T("\n Press [ESC] to continue ... \n"), buf);
	}
}

void _swrc(const AcGePoint3d pt1, const AcGePoint3d pt3, const int nClr, const bool bPause, LPCTSTR lpszMsg)
{
	_swrc(asDblArray(pt1), asDblArray(pt3), nClr, bPause, lpszMsg);
}


//////////////////////////////////////////////////////////////////////////


void _drpt(const ads_point pnt, const bool bPause, LPCTSTR lpszMsg)
{
	if (lpszMsg)
		ads_printf(_T("\n>>%s"), lpszMsg);

	ads_command(RTSTR, _T("pdmode"), RTSHORT, 99, 0);
	ads_command(RTSTR, _T("point"), RTPOINT, pnt, 0);

	if (bPause)
	{
		TCHAR buf[4];
		ads_initget(RSG_NONULL, _T(""));
		ads_getkword(_T("\n Press [ESC] to continue ... \n"), buf);
	}
}


void _drrc(const ads_point pt1, const ads_point pt3, const int nClr, const bool bPause, LPCTSTR lpszMsg)
{
	if (lpszMsg)
		ads_printf(_T("\n>>%s"), lpszMsg);

	ads_point pt2;
	pt2[0] = pt3[0];
	pt2[1] = pt1[1];
	pt2[2] = 0.0;
	ads_command(RTSTR, _T("line"), RTPOINT, pt1, RTPOINT, pt2, RTPOINT, pt3, RTSTR, _T("c"), 0);

	if (bPause)
	{
		TCHAR buf[4];
		ads_initget(RSG_NONULL, _T(""));
		ads_getkword(_T("\n Press [ESC] to continue ... \n"), buf);
	}
}
