#include "stdafx.h"
#include "adslib.h"
#include "geassign.h"

#include "sd.h"
#include "DimMainDlg.h"


/*	- blocked by iknow
#include "dbdim.h"
#include "geassign.h"
#include "extdxflib.h"
#include "dimmake.h"
#include "cvar.h"
#include "dimplist.h"
#include "dbents.h"
*/


extern CDimMainDlg _DimMainDlg;	//-- by iknow... 2003.05.15 --//


int SD(void)
{
    TCHAR ans[9], ddpmt[80];	
    _tcscpy(ans, _T("D"));	
	_tcscpy(ddpmt,_T("\n위쪽(U)/<아래쪽(D)>: "));	

    ads_printf(_T("\n>> 상위, 하위 치수 그리기..."));	
    ads_initget(RSG_OTHER, _T("U D"));	
    int success = ads_getkword(ddpmt, ans);
    switch(success) {
        case RTCAN  : return 0;
        case RTNORM : break;
        default     : _tcscpy(ans, _T("D")); break;	
    }
    if (_tcsicmp(ans,_T("U")) == 0)	
		SD_Up();
	else
		SD_Dn();
	return 1;
}


int SD_Up(void) // SD 모듈 분리....
{
    int success;
    ads_point pt1, pt2, pt3, lastpt;
    ads_real ang, dli, dimang;
    ads_name sel;
    struct resbuf *Name=NULL;
	//	struct resbuf cu_dsc, cu_dli;	//-- by iknow... 2003.05.15 --//

//-- by iknow... 2003.05.15 --//	치수환경변수를 대화상자 설정값으로 대체.
//	//ads_getvar("LTSCALE",  &cu_dsc);
//	ads_getvar("DIMSCALE",  &cu_dsc); // modified by lado
//  ads_getvar("DIMDLI",  &cu_dli);

	ads_printf(_T("\n>> 상위 치수선 그리기..."));	
//	VarSetShort("OSMODE", OS_END); // blocked by lado
	success  = GetPoint(NULL, _T("\n첫점: ") , pt1);	

    switch(success) {
    case RTCAN  : return 0;
    case RTNORM : break;
    default     : return 1;
    }
//	VarSetShort("OSMODE", OS_END); // blocked by lado
	success  = GetPoint(pt1, _T("\n다음점: "), pt2);	
    switch(success) {
    case RTCAN  : return 0;
    case RTNORM : break;
    default     : return 1;
    }
//  VarSetShort("OSMODE", 0); // blocked by lado
	AcDbObjectId objId;
	AcDbEntity *pObj;
	AcDbAlignedDimension *pDim;
	AcGePoint3d spt, ept, dimpt, tmppt;

	while (1)
	{
		success  = EntSel(_T("\n기준 치수선 선택: "), sel, pt3);	

		switch(success) {
		case RTCAN  : if (!ads_name_nil(sel)) ads_ssfree(sel);
					  return 0;
		case RTNORM : break;
		default     : if (!ads_name_nil(sel)) ads_ssfree(sel);
					  return 1;
		}
		if (acdbGetObjectId(objId, sel) != Acad::eOk) {
			ads_printf(_T("\n<*ERROR*> 개체 ID를 획득하지 못했습니다."));	
			return 0;
		}
		if (acdbOpenObject(pObj, objId, AcDb::kForWrite) != Acad::eOk) {
			ads_printf(_T("\n<*ERROR*> 개체를 열지 못했습니다."));	
			return 0;
		}
		if (pObj->isKindOf(AcDbRotatedDimension::desc())) break;
		if (pObj->isKindOf(AcDbAlignedDimension::desc())) break;
		ads_printf(_T("\n<*ERROR*> 치수선을 선택해야 합니다."));	
		pObj->close();
		ads_ssfree(sel);
	} 
	pDim = (AcDbAlignedDimension *)AcDbEntity::cast(pObj);
	spt = pDim->xLine1Point();
	ept = pDim->xLine2Point();
	dimpt = pDim->dimLinePoint();
	pDim->close();

	AcDbObjectId idTmp;	//-- by iknow... 2003.06.23 --//

	ang = RTD(ads_angle(asDblArray(ept), asDblArray(dimpt)));
	dimang =  ang - 90;
	if (dimang > 360) dimang -= 360;

//-- by iknow... 2003.06.11 --//
	dli = _DimMainDlg.m_dDimdli;
	dli *= (_DimMainDlg.m_bByCpScale)?_DimMainDlg.m_dCpScale:_DimMainDlg.m_dDimscale;
//	dli = cu_dsc.resval.rreal * cu_dli.resval.rreal;  // 간격을 설정하는 부분..

    ads_polar(asDblArray(dimpt), DTR(ang), dli, pt3);
//-- by iknow... 2003.06.11 --//
	idTmp = DimensionMake(asPnt3d(pt1), asPnt3d(pt2), asPnt3d(pt3), DTR(dimang));
	copyDimensionVar(idTmp, objId);
//	DimensionMake(asPnt3d(pt1), asPnt3d(pt2), asPnt3d(pt3), DTR(dimang));

    ads_point_set(pt2, lastpt);
	while (GetPoint(pt2, _T("\n다음점: "), pt2) == RTNORM)	
	{
//-- by iknow... 2003.06.11 --//
		idTmp = DimensionMake(asPnt3d(lastpt), asPnt3d(pt2), asPnt3d(pt3), DTR(dimang));
		copyDimensionVar(idTmp, objId);				
//		DimensionMake(asPnt3d(lastpt), asPnt3d(pt2), asPnt3d(pt3), DTR(dimang));
		ads_point_set(pt2, lastpt);
    }

    if (!ads_name_nil(sel)) ads_ssfree(sel);
    return 1;
}

int SD_Dn(void)  // SD 모듈 분리....
{
    int success;
    ads_point pt1, pt2, pt3, lastpt;
    ads_real ang, dli, dimang;
    ads_name sel;
    struct resbuf *Name=NULL;
//	struct resbuf cu_dsc, cu_dli;	//-- by iknow... 2003.05.15 --//

//-- by iknow... 2003.05.15 --//		치수 환경변수를 대화상자의 설정값으로 대체.
//	ads_getvar("DIMSCALE",  &cu_dsc); // modified by lado
//  ads_getvar("DIMDLI",  &cu_dli);


	ads_printf(_T("\n>> 하위 치수선 그리기 ..."));	
//	VarSetShort("OSMODE", OS_END); // blocked by lado
	success  = GetPoint(NULL, _T("\n첫점: ") , pt1);	

    switch(success)	{
    case RTCAN  : return 0;
    case RTNORM : break;
    default     : return 1;
    }
//	VarSetShort("OSMODE", OS_END); // blocked by lado
	success  = GetPoint(pt1, _T("\n다음점: "), pt2);	
    switch(success) {
    case RTCAN  : return 0;
    case RTNORM : break;
    default     : return 1;
    }
//    VarSetShort("OSMODE", 0); // blocked by lado
	AcDbObjectId objId;
	AcDbEntity *pObj;
	AcDbAlignedDimension *pDim;
	AcGePoint3d spt, ept, dimpt, tmppt;

	while (1)
	{
		success  = EntSel(_T("\n기준 치수선 선택: "), sel, pt3);	
		
		switch(success) {
		case RTCAN  : if (!ads_name_nil(sel)) ads_ssfree(sel);
			return 0;
		case RTNORM : break;
		default     : if (!ads_name_nil(sel)) ads_ssfree(sel);
			return 1;
		}
		if (acdbGetObjectId(objId, sel) != Acad::eOk) {
			ads_printf(_T("\n<*ERROR*> 개체 ID를 획득하지 못했습니다."));	
			return 0;
		}
		if (acdbOpenObject(pObj, objId, AcDb::kForWrite) != Acad::eOk) {
			ads_printf(_T("\n<*ERROR*> 개체를 열지 못했습니다."));	
			return 0;
		}
		if (pObj->isKindOf(AcDbRotatedDimension::desc())) break;
		if (pObj->isKindOf(AcDbAlignedDimension::desc())) break;
		ads_printf(_T("\n<*ERROR*> 치수선을 선택해야 합니다."));	
		pObj->close();
		ads_ssfree(sel);
	} 

	pDim = (AcDbAlignedDimension *)AcDbEntity::cast(pObj);
	spt = pDim->xLine1Point();
	ept = pDim->xLine2Point();
	dimpt = pDim->dimLinePoint();
	pDim->close();

	AcDbObjectId idTmp;		//-- by iknow... 2003.06.23 --//
	ang = RTD(ads_angle(asDblArray(ept), asDblArray(dimpt)));
	dimang =  ang - 90;
	if (dimang > 360) dimang -= 360;

//-- by iknow... 2003.06.11 --//
	dli = _DimMainDlg.m_dDimdli;
	dli *= (_DimMainDlg.m_bByCpScale)?_DimMainDlg.m_dCpScale:_DimMainDlg.m_dDimscale;
//	dli = cu_dsc.resval.rreal * cu_dli.resval.rreal;  // 간격을 설정하는 부분..

	ang = ang - 180;
	if (ang < 0) ang += 360;
	ads_polar(asDblArray(dimpt), DTR(ang), dli, pt3);
//-- by iknow... 2003.06.17 --//
	idTmp = DimensionMake(asPnt3d(pt1), asPnt3d(pt2), asPnt3d(pt3), DTR(dimang));
	copyDimensionVar(idTmp, objId);
//	DimensionMake(asPnt3d(pt1), asPnt3d(pt2), asPnt3d(pt3), DTR(dimang));
    ads_point_set(pt2, lastpt);
	while (GetPoint(pt2, _T("\n다음점: "), pt2) == RTNORM)	
	{
//-- by iknow... 2003.06.17 --//
		idTmp = DimensionMake(asPnt3d(lastpt), asPnt3d(pt2), asPnt3d(pt3), DTR(dimang));
		copyDimensionVar(idTmp, objId);		
//		DimensionMake(asPnt3d(lastpt), asPnt3d(pt2), asPnt3d(pt3), DTR(dimang));
		ads_point_set(pt2, lastpt);
    }

    if (!ads_name_nil(sel)) ads_ssfree(sel);
    return 1;
}