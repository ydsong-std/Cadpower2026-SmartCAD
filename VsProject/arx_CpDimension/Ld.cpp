#include "stdafx.h"
#include "adslib.h"
#include "geassign.h"

#include "dimplist.h"
#include "ld.h"


/*	-blocked by iknow
#include "stdafx.h"
#include "extdxflib.h"
#include "cvar.h"
#include "ld.h"
#include "dimplist.h"
#include "cp8layer.h"
#include "dimmake.h"

int ld_draw(long sn);
void LD_Manual();

extern bool LayerDlg(ads_name& sname, long& count); //wd.cpp

*/


#define  OS_NONE     0
#define  OS_END      1
#define  OS_MID      2
#define  OS_CEN      4
#define  OS_NODE     8
#define  OS_QUA     16
#define  OS_INT     32
#define  OS_INS     64
#define  OS_PER    128
#define  OS_TAN    256
#define  OS_NEA    512
#define  OS_QUICK 1024



extern CDimMainDlg _DimMainDlg;		//-- by iknow... 2003.05.15 --//
extern bool LayerDlg(ads_name& sname, long& count); //wd.cpp


bool setLineDimension(AcDbObjectId& idTarget)
{
	AcDbEntity* pEnt;
	if(acdbOpenObject(pEnt, idTarget, AcDb::kForWrite)!=Acad::eOk)	return false;
//-- by iknow... 2004.12.13 --//	refactoring...
#ifdef _ACR14
//#if _R14_
	setDimvar(pEnt, 75, 1, 0.0, NULL);
	setDimvar(pEnt, 76, 1, 0.0, NULL);
//-- by iknow... 2004.12.13 --//	refactoring...
#else
//#elif _R15_
	AcDbDimension* pDim = AcDbDimension::cast(pEnt);
	pDim->setDimse1(true);
	pDim->setDimse2(true);
#endif
	pEnt->close();
	return true;
}

int ld_draw(long sn)
{
    int i, j, s, success;
    ads_real min, ang, dli;
    TCHAR ans[4] = _T("ali"), ans_yn[5];	
    ads_point pt1, pt2, lpt;

//-- by iknow... 2003.05.15 --// 치수 환경변수 대신 대화상자값 사용.
//	double dimscale, dimdli;
//	VarGetReal("DIMSCALE", dimscale);
//  VarGetReal("DIMDLI",  dimdli);
//	VarSetShort("ORTHOMODE",1);
//	VarSetShort("DIMSE1", 1);
//	VarSetShort("DIMSE2", 1); 

	//////////////////////////////////////////
	PDE_LIST *PDEL1=NULL, *PDEL2=NULL, *PDEL=NULL; //Temp List
	POSITION POS1, POS2, POS;
	/////////////////////////////////////////
    for(i = 0;i < sn-1;i++) {
		POS1 = MoveList(i);
		if (!POS1) return 0; //Error
		s = i;
		PDEL1 = PTL.GetNext(POS1);
		min = PDEL1->dist;
		for(j = i+1;j < sn;j++) {
			POS2 = MoveList(j);
			PDEL2 = PTL.GetNext(POS2);
			if(min > PDEL2->dist){
				min = PDEL2->dist;
				s = j;
			}
		}
		SwapList(i, s);
    }

    POS = PTL.GetHeadPosition();
	PDEL = PTL.GetNext(POS);
    ads_point_set(PDEL->pt, pt1);

    //ads_command(RTSTR,"dim",RTSTR,ans,0);
	ads_point_set(pt1, lpt);
    for(i = 1;i < sn;i++) {
		POS = MoveList(i);
		PDEL = PTL.GetNext(POS);
		ads_point_set(PDEL->pt, pt2);
//-- by iknow... 2003.06.11 --//
		AcDbObjectId idTmp = DimensionMake(asPnt3d(lpt), asPnt3d(pt2), asPnt3d(pt2));
		double dScale = (_DimMainDlg.m_bByCpScale)?_DimMainDlg.m_dCpScale:_DimMainDlg.m_dDimscale;
		setDimensionVar(idTmp, _DimMainDlg.GetSelDimstyleId(), dScale);
		setLineDimension(idTmp);
//		DimensionMake(asPnt3d(lpt), asPnt3d(pt2), asPnt3d(pt2));
		ads_point_set(pt2, lpt);
    }

	if (PTL.GetCount() <= 2) return 1;

    ads_initget(RSG_OTHER,_T("Yes No"));	
	success = ads_getkword(_T("\n합산을 하시겠습니까 ? <예(Y)>/아니오(N): "), ans_yn);	
    switch(success) {
        case RTCAN  : return 0;
        case RTNORM : break;
        default     : _tcscpy(ans_yn, _T("Yes")); break;	
    }
    if (_tcsicmp(ans_yn,_T("No")) == 0) return 0;	

    if (_tcsicmp(ans_yn,_T("Yes")) == 0) {	
	  VarSetShort(_T("OSMODE"), 0);	
	  success = GetPoint(pt1, _T("생성방향: "),  lpt);			
	  if (success == RTCAN) return 1;
	  ang = ads_angle(pt1,pt2) + DTR(90);
	  if (success == RTNORM) {
		  perpendicular(pt1, lpt, ang, 2);
		  ang = ads_angle(pt1, lpt);
	  }

//-- by iknow... 2003.06.11 --//	  
	  dli = _DimMainDlg.m_dDimdli;
	  dli *= (_DimMainDlg.m_bByCpScale)?_DimMainDlg.m_dCpScale:_DimMainDlg.m_dDimscale;
//	  dli = dimscale * dimdli;

      ads_polar(pt1, ang, dli, pt1);
      ads_polar(pt2, ang, dli, pt2);

//-- by iknow... 2003.06.11 --//
	  AcDbObjectId idTmp = DimensionMake(asPnt3d(pt1), asPnt3d(pt2), asPnt3d(pt2));
	  double dScale = (_DimMainDlg.m_bByCpScale)?_DimMainDlg.m_dCpScale:_DimMainDlg.m_dDimscale;
	  setDimensionVar(idTmp, _DimMainDlg.GetSelDimstyleId(), dScale);
	  setLineDimension(idTmp);
//	  DimensionMake(asPnt3d(pt1), asPnt3d(pt2), asPnt3d(pt2));
	  
    }
    return 1;
}

int LD(void)
{
    TCHAR method[7] = _T("A");	
    ads_printf(_T("\n>> 선 치수 그리기..."));	

	ads_initget(RSG_OTHER,_T("A M"));	
	int success = ads_getkword(_T("\n수동(M)/<자동(A)>: "), method);	
	if (success == RTCAN)
		return 0;
	if (_tcsicmp(method, _T("M")) == 0 )	
		LD_Manual();
	else
		LD_Auto();
	return 1;
}

void LD_Manual(void)
{
	int k = 0, rc,success;
	TCHAR answer_yn[4], str[4] = _T("ali");		
	ads_point point1, point2, lastpt;
	ads_real ang, dli;

//	double dimscale, dimdli;
//	VarGetReal("DIMSCALE", dimscale);
//  VarGetReal("DIMDLI",  dimdli);
//	VarSetShort("ORTHOMODE",1);
//	VarSetShort("DIMSE1", 1);
//	VarSetShort("DIMSE2", 1); 

	ads_printf(_T("\n>> 선 치수 수동으로 그리기 ..."));	

	while (1) {
		if ( k == 0 ) {
			VarSetShort(_T("OSMODE"), OS_NEA);	
			if ( GetPoint(NULL, _T("\n시작점:"), point1) != RTNORM ) return;	
			ads_point_set(point1, lastpt);
		}

		VarSetShort(_T("OSMODE"), OS_PER);	
		VarSetShort(_T("ORTHOMODE"), 0);	
		rc = GetPoint(point1, _T("\n다음점:"), point2);	
		if ( rc == RTNONE ) {
			ads_initget(RSG_OTHER, _T("Yes No"));	
			success = ads_getkword(_T("\n합산을 하시겠습니까 ? <예(Y)>/아니오(N): "), answer_yn);	
			switch(success)	{
				case RTCAN  : return;
				case RTNORM : break;
				default     : _tcscpy(answer_yn, _T("Yes")); break;	
			}
			if ( _tcsicmp(answer_yn, _T("Yes")) == 0 ) {	
				VarSetShort(_T("OSMODE"), 0);	
				success = GetPoint(point1, _T("생성방향: "),  lastpt);      
				  if (success == RTCAN) return;
				  ang = ads_angle(point1,point2) + DTR(90);
				  if (success == RTNORM) {
					  perpendicular(point1, lastpt, ang, 2);
					  ang = ads_angle(point1, lastpt);
				  }
//-- by iknow... 2003.06.11 --//
				dli = _DimMainDlg.m_dDimdli;
				dli *= (_DimMainDlg.m_bByCpScale)?_DimMainDlg.m_dCpScale:_DimMainDlg.m_dDimscale;
//				dli = dimscale * dimdli;

				ads_polar(point1, ang, dli, point1);
				ads_polar(point2, ang, dli, point2);

//-- by iknow... 2003.06.11 --//
			AcDbObjectId idTmp = DimensionMake(asPnt3d(point1), asPnt3d(point2), asPnt3d(point2));
			double dScale = (_DimMainDlg.m_bByCpScale)?_DimMainDlg.m_dCpScale:_DimMainDlg.m_dDimscale;
			setDimensionVar(idTmp, _DimMainDlg.GetSelDimstyleId(), dScale);
			setLineDimension(idTmp);
//			DimensionMake(asPnt3d(point1), asPnt3d(point2), asPnt3d(point2));			
			}
			return;
		} else if ( rc == RTCAN || rc == RTERROR ) return;

		VarSetShort(_T("OSMODE"), 0);	
//-- by iknow... 2003.06.11 --//
		AcDbObjectId idTmp = DimensionMake(asPnt3d(lastpt), asPnt3d(point2), asPnt3d(point2));
		double dScale = (_DimMainDlg.m_bByCpScale)?_DimMainDlg.m_dCpScale:_DimMainDlg.m_dDimscale;
		setDimensionVar(idTmp, _DimMainDlg.GetSelDimstyleId(), dScale);
		setLineDimension(idTmp);
//		DimensionMake(asPnt3d(lastpt), asPnt3d(point2), asPnt3d(point2));
		ads_point_set(point2, lastpt);
		k++;
	}


}

int LD_Auto(void)
{
    ads_point pt1, pt2;
    int success, i;
	long l=0;
    struct resbuf *rent, *rh, *rh1;
    ads_name wdss, wdsd;

	ads_printf(_T("\n>> 선 치수 자동으로 그리기 ...")); // added by iknow...	

    VarSetShort(_T("OSMODE"), OS_NEA);	
	success = GetPoint(NULL, _T("\n첫점: "), pt1);	
	if (success == RTCAN) return 0;
    if (success != RTNORM) return 1;

    VarSetShort(_T("OSMODE"), OS_PER);	
	VarSetShort(_T("ORTHOMODE"), 1);	
	success = GetPoint(pt1, _T("\n다음점: "), pt2);	
    if (success == RTCAN) return 0;
    if (success != RTNORM) return 1;

    VarSetShort(_T("OSMODE"), OS_NONE);	
	struct resbuf *filter = ads_buildlist(RTDXF0, _T("LINE"), NULL);	
	if (!filter) {
		ads_fail(_T(" Create to filter.\n"));	
		return 0;
	}
	success = ads_ssget(_T("C"), pt1, pt2, filter, wdss);	
	ads_relrb(filter);
    if(success != RTNORM) return 1;
	
	ads_sslength(wdss, (Adesk::Int32*)&l);

	if (l < 1) {
		ads_printf(_T("\n<*WARNING*> 생성할 치수선이 없습니다 !!"));	
		ads_ssfree(wdss);
		return 1;
	}

	//원하는 레이어를 선택한다.
	if (!LayerDlg(wdss, l)) {
		ads_ssfree(wdss);
		return 1;
	}
	////////////////////////////////////////////////////////////////////
	if (l < 2) {
		ads_printf(_T("\n<*WARNING*> 생성할 치수선이 없습니다 !!"));	
		ads_ssfree(wdss);
		return 1;
	}

	///////////////Point List//////////////////////////////////////
	PDE_LIST *PDEL=NULL;
	PTL.RemoveAll(); //Initialize
	/////////////////////////////////////////////////////////////
    for(i = 0; i < l ;i++) {
        ads_ssname(wdss, i,wdsd);
        rent = ads_entget(wdsd);
        rh = dxf(rent, 10);
        rh1 = dxf(rent, 11);
		//Add List Information///////////////////////
		PDEL = new(PDE_LIST);
        if (ads_inters(pt1, pt2, rh->resval.rpoint, rh1->resval.rpoint,
			1, PDEL->pt) != RTNORM) {
			ads_ssdel(wdsd, wdss);
			i--;
			l--;
			delete PDEL;
			ads_relrb(rent);
			continue;
		}
        PDEL->dist = ads_distance(pt1, PDEL->pt);
		PTL.AddTail(PDEL);
		ads_relrb(rent);
		////////////////////////////////////////////
    }

    VarSetShort(_T("OSMODE"), OS_NONE);	
 
    if (!ads_name_nil(wdss)) ads_ssfree(wdss);
    if(l > 1) ld_draw(l);	
    return RTNORM;
}