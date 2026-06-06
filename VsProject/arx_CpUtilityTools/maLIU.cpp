// maLIU.cpp: implementation of the maLIU class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "maLIU.h"
#include "Dlg_LIU.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

int xacGetPoint(TCHAR* pMessage, AcGePoint3d& pT);  
int xacGetCorner(AcGePoint3d& pF, TCHAR* pMessage, AcGePoint3d& pT);  


//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

maLIU::maLIU()
{

}

maLIU::~maLIU()
{

}

void maLIU::Run()
{
	CAcModuleResourceOverride temporaryResourceOverride; // added by lado

	Dlg_LIU dlg;
	//struct resbuf *pRbmin, *pRbMax;
	/*ads_getvar("LIMMIN", pRbMin);
	ads_getvar("LIMMAX", pRbMax);*/
	AcDbDatabase *pDb = acdbCurDwg();
	AcGePoint2d ptMin = pDb->limmin();
	AcGePoint2d ptMax = pDb->limmax();


//-- by iknow... 2004.10.08 --//  초기값을 주지 않아... 사용자 불만...
	TCHAR bufX[64] = _T("\0"), bufY[64] = _T("\0");  
	ads_rtos(ptMin.x, -1, -1, bufX);
	ads_rtos(ptMin.y, -1, -1, bufY);
	dlg.m_NewLeft = dlg.m_Left = bufX;	
	dlg.m_NewLow = dlg.m_Low = bufY;

	ads_rtos(ptMax.x, -1, -1, bufX);
	ads_rtos(ptMax.y, -1, -1, bufY);
	dlg.m_NewRight = dlg.m_Right = bufX;
	dlg.m_NewHigh = dlg.m_High = bufY;

//	dlg.m_dLeft = ptMin.x;	
//	dlg.m_dLow = ptMin.y;
//	dlg.m_dRight = ptMax.x;
//	dlg.m_dHigh = ptMax.y;

//-- by iknow... 2004.10.08 --//  직접 지정의 경우 추가..
	int nRet = dlg.DoModal();		
	if (nRet == IDOK)
	{
		ptMin.x = _tstof(dlg.m_NewLeft);  
		ptMin.y = _tstof(dlg.m_NewLow);  
		ptMax.x = _tstof(dlg.m_NewRight);  
		ptMax.y = _tstof(dlg.m_NewHigh);  
		pDb->setLimmin(ptMin);
		pDb->setLimmax(ptMax);
	}
	else if (nRet == IDC_BUTTON_PICK)
	{				
		int ret;
		AcGePoint3d pt1, pt2;

		ret = xacGetPoint(_T("\n좌측 하단점 지정"), pt1);  
		if (ret==RTNORM) {
			ret = xacGetCorner(pt1, _T("\n우측 상단점 지정"), pt2);  
			if (ret==RTNORM) {
				ptMin.x = pt1.x;
				ptMin.y = pt1.y;
				ptMax.x = pt2.x;
				ptMax.y = pt2.y;
				pDb->setLimmin(ptMin);
				pDb->setLimmax(ptMax);
			}
		}

		ads_rtos(ptMin.x, -1, -1, bufX);
		ads_rtos(ptMin.y, -1, -1, bufY);
		dlg.m_NewLeft = bufX;	
		dlg.m_NewLow = bufY;
		
		ads_rtos(ptMax.x, -1, -1, bufX);
		ads_rtos(ptMax.y, -1, -1, bufY);
		dlg.m_NewRight = bufX;
		dlg.m_NewHigh = bufY;
	}
	else
	{
		return;
	}
	
	maarx::set_var_int(_T("CMDECHO"), 0);  
	ads_command(RTSTR, _T("_ZOOM"), RTSTR, _T("ALL"), RTNONE);  
	maarx::set_var_int(_T("CMDECHO"), 1);  	

	ads_printf(_T("\nMin<%s,%s> - Max<%s,%s> 로 설정됨."), dlg.m_NewLeft, dlg.m_NewLow, dlg.m_NewRight, dlg.m_NewHigh);  
}


/////////////////////////////////////////////////////////////////////////////////

//
//int sa_u2w(ads_point p1, ads_point p2)
//{
//    struct resbuf wcs,ucs;
//
//    wcs.restype     = RTSHORT;
//    wcs.resval.rint = 0;
//    ucs.restype     = RTSHORT;
//    ucs.resval.rint = 1;
//
//    return ads_trans(p1, &ucs, &wcs, 0, p2);
//}
//
//int sa_w2u(ads_point p1, ads_point p2)
//{
//    struct resbuf wcs,ucs;
//
//    wcs.restype     = RTSHORT;
//    wcs.resval.rint = 0;
//    ucs.restype     = RTSHORT;
//    ucs.resval.rint = 1;
//
//    return ads_trans(p1, &wcs, &ucs, 0, p2);
//}
//
//int xacGetPoint(char* pMessage, AcGePoint3d& pT)
//{
//    int rc;
//    ads_point pTo;
//
//    if ((rc = ads_getpoint(NULL, pMessage, pTo)) == RTNORM) {
//        rc = sa_u2w(pTo, pTo);
//        pT[X] = pTo[X];
//        pT[Y] = pTo[Y];
//        pT[Z] = pTo[Z];
//    }
//    return rc;
//}
//
//int xacGetCorner(AcGePoint3d& pF, char* pMessage, AcGePoint3d& pT)
//{
//    int rc;
//    ads_point pFrom = {pF.x, pF.y, pF.z},pTo;
//
//    if ((rc = sa_w2u(pFrom, pFrom)) == RTNORM
//        && (rc = ads_getcorner(pFrom, pMessage, pTo)) == RTNORM) 
//    {
//        rc = sa_u2w(pTo, pTo);
//        pT.x = pTo[X];
//        pT.y = pTo[Y];
//        pT.z = pTo[Z];
//    }
//    return rc;
//}
//
