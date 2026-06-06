#include "stdafx.h"
#include "adslib.h"
#include "geassign.h"

#include "wd.h"
#include "dimplist.h"
#include "dlayerseldlg.h"


/*
#include "stdafx.h"
#include "extdxflib.h"
#include "cvar.h"
#include "wd.h"
#include "dimplist.h"
#include "dimdlg.h"
#include "cp8layer.h"
#include "dlayerseldlg.h"
#include <afxcoll.h>
#include "dimmake.h"


int wdd_DIM_draw(long sn, char ans[4], ads_real ang);
void ReSetPoints(ads_real radian, ads_point pt);
bool LayerDlg(ads_name& sname, long& count);
bool arrayPointWD(ads_point& pt1, ads_name& sname, long& count, double& angle, char ans[]);
bool extractfuncWD(ads_name& sname, long& count, char ans[]);

*/

extern CDimMainDlg _DimMainDlg;
extern void perpendicular(ads_point spt, ads_point ept, ads_point& rpt);	//added by iknow


int _wdVar(TCHAR input[4])	
{
    TCHAR ans[4];	
	static TCHAR ansOld[4]; // added by lado	
    ads_point pt1, pt2;
    struct resbuf *f_list;
    ads_real ang = 0.0;
	CString sAng;
	long i = 0, l = 0;
    int success;
    ads_name wdss;

	struct resbuf *filter;

    if (_tcsicmp(input, _T("H")) == 0) _tcscpy(ans, _T("Hor"));	
	else if (_tcsicmp(input, _T("V")) == 0) _tcscpy(ans, _T("Ver"));	
	else _tcscpy(ans, _T("Ali"));	
	filter = ads_buildlist(RTDXF0, _T("LINE"), NULL);	
	if (!filter) {
		ads_fail(_T(" Create to filter.\n"));	
		return 0;
	}
    if ((_tcsicmp(ans,_T("Hor")) == 0) || (_tcsicmp(ans,_T("Ver")) == 0)) {	
		success = GetPoint(NULL, _T("\n영역 첫번째점: "), pt1);		 
		if (success != RTNORM) {
			ads_relrb(filter);
			return 0;
		}
        VarSetShort(_T("ORTHOMODE"), 1);	
		success = GetCorner(pt1, _T("\n영역 두번째점: "), pt2);	
		if (success != RTNORM) {
			ads_relrb(filter);
			return 0;
		}
        if(ads_ssget(_T("C"), pt1, pt2, filter, wdss) != RTNORM) {	
			ads_relrb(filter);
			return 0;
		}
    } else { // Ali Process Routine
		success = GetPoint(NULL, _T("\n첫번째점: "), pt1);	
		if (success != RTNORM) {
			ads_relrb(filter);
			return 0;
		}
		success = GetPoint(pt1, _T("\n두번째점: "), pt2);	
		if (success != RTNORM) {
			ads_relrb(filter);
			return 0;
		}

        f_list = ads_buildlist(RTPOINT, pt1, RTPOINT, pt2, 0);
        if(ads_ssget(_T("F"), f_list, NULL, filter, wdss) != RTNORM) {	
			ads_relrb(filter);
			ads_relrb(f_list);
			return 0;
		}
        ads_relrb(f_list);
    }
	ads_relrb(filter);

    if (ads_sslength(wdss, (Adesk::Int32*)&l) != RTNORM) {
		ads_ssfree(wdss);
		return 1;
	}
	if (l < 2) {
		ads_printf(_T("\n<*WARNING*> 생성할 치수선이 없습니다 !! <Option : %s>"), ans);	
		ads_ssfree(wdss);
		return 1;
	}
	//옵션에 맞게 각도가 안맞는 것들은 제외한다.
	if (!extractfuncWD(wdss, l, ans)) {
		ads_ssfree(wdss);
		return 0;
	}
	if (l < 2) {
		ads_printf(_T("\n<*WARNING*> 생성할 치수선이 없습니다 !! <Option : %s>"), ans);	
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
		ads_printf(_T("\n<*WARNING*> 생성할 치수선이 없습니다 !! <Option : %s>"), ans);	
		ads_ssfree(wdss);
		return 1;
	}

	if (!arrayPointWD(pt1, wdss, l, ang, ans)) {
		ads_ssfree(wdss);
		return 0;
	}
	success = wdd_DIM_draw(l, ans, ang);

    ads_ssfree(wdss); 
    return 1;
}



int WD(void)
{
    TCHAR ans[4], ddpmt[50]=_T("\0");	
	static TCHAR ansOld[4]; // added by lado	

//  ads_real ang = 0.0;
//	CString sAng;
//  long i=0, l=0;
    int success;
	

    ads_printf(_T("\n>> Window Dimension Draw..."));	

    VarSetShort(_T("OSMODE"), 0);	
    VarSetShort(_T("ORTHOMODE"), 0);	

	// begin-lado
	if (_tcsicmp(ansOld, _T("H"))==0) _tcscpy(ddpmt, _T("\n<수평(H)>/수직(V)/경사(A): "));	
	else if (_tcsicmp(ansOld, _T("V"))==0) _tcscpy(ddpmt, _T("\n수평(H)/<수직(V)>/경사(A): "));	
	else if (_tcsicmp(ansOld, _T("A"))==0) _tcscpy(ddpmt, _T("\n수평(H)/수직(V)/<경사(A)>: "));	
	else { _tcscpy(ansOld, _T("A")); _tcscpy(ddpmt, _T("\n수평(H)/수직(V)/<경사(A)>: ")); }	

    ads_initget(RSG_OTHER,_T("H V A"));	
    success = ads_getkword(ddpmt, ans);
    switch(success) {
	case RTERROR :
	case RTCAN  : return 0;
	case RTNORM : _tcscpy(ansOld, ans); break;	
	default     : _tcscpy(ans, ansOld); break;	
    }
	// end-lado - modified by lado

	return _wdVar(ans);
}








int OldWD(void)
{
    TCHAR ans[4], ddpmt[50]=_T("\0");	
	static TCHAR ansOld[4]; // added by lado	
    ads_point pt1, pt2;
    struct resbuf *f_list;
    ads_real ang = 0.0;
	CString sAng;
	long i = 0, l = 0;
    int success;
    ads_name wdss;

	struct resbuf *filter;

    ads_printf(_T("\n>> Window Dimension Draw..."));	

    //strcpy(ans, "H"); // blocked by lado
//    VarSetShort("OSMODE", 0);
    VarSetShort(_T("ORTHOMODE"), 0);	

/*	strcpy(ddpmt,"\n수평(H)/수직(V)/<경사(A)>: ");
	ads_initget(0, "H V A");
	status = ads_getkword(ddpmt, ans);
	switch (status) {
	case RTCAN  : return 0;
	case RTNORM : break;
	default : strcpy(ans, "A"); break; 
	}
*/	
	// begin-lado
	if (_tcsicmp(ansOld, _T("H"))==0) _tcscpy(ddpmt, _T("\n<수평(H)>/수직(V)/경사(A): "));	
	else if (_tcsicmp(ansOld, _T("V"))==0) _tcscpy(ddpmt, _T("\n수평(H)/<수직(V)>/경사(A): "));	
	else if (_tcsicmp(ansOld, _T("A"))==0) _tcscpy(ddpmt, _T("\n수평(H)/수직(V)/<경사(A)>: "));	
	else { _tcscpy(ansOld, _T("A")); _tcscpy(ddpmt, _T("\n수평(H)/수직(V)/<경사(A)>: ")); }	

    ads_initget(RSG_OTHER,_T("H V A"));	
    success = ads_getkword(ddpmt, ans);
    switch(success) {
	case RTERROR :
	case RTCAN  : return 0;
	case RTNORM : _tcscpy(ansOld, ans); break;	
	default     : _tcscpy(ans, ansOld); break;	
    }
	// end-lado - modified by lado

    if (_tcsicmp(ans, _T("H")) == 0) _tcscpy(ans, _T("Hor"));	
	else if (_tcsicmp(ans, _T("V")) == 0) _tcscpy(ans, _T("Ver"));	
	else _tcscpy(ans, _T("Ali"));	
	filter = ads_buildlist(RTDXF0, _T("LINE"), NULL);	
	if (!filter) {
		ads_fail(_T(" Create to filter.\n"));	
		return 0;
	}
    if ((_tcsicmp(ans,_T("Hor")) == 0) || (_tcsicmp(ans,_T("Ver")) == 0)) {	
		success = GetPoint(NULL, _T("\n영역 첫번째점: "), pt1);		
		if (success != RTNORM) {
			ads_relrb(filter);
			return 0;
		}
        VarSetShort(_T("ORTHOMODE"), 1);	
		success = GetCorner(pt1, _T("\n영역 두번째점: "), pt2);	
		if (success != RTNORM) {
			ads_relrb(filter);
			return 0;
		}
        if(ads_ssget(_T("C"), pt1, pt2, filter, wdss) != RTNORM) {	
			ads_relrb(filter);
			return 0;
		}
    } else { // Ali Process Routine
		success = GetPoint(NULL, _T("\n첫번째점: "), pt1);	
		if (success != RTNORM) {
			ads_relrb(filter);
			return 0;
		}
		success = GetPoint(pt1, _T("\n두번째점: "), pt2);	
		if (success != RTNORM) {
			ads_relrb(filter);
			return 0;
		}

        f_list = ads_buildlist(RTPOINT, pt1, RTPOINT, pt2, 0);
        if(ads_ssget(_T("F"), f_list, NULL, filter, wdss) != RTNORM) {	
			ads_relrb(filter);
			ads_relrb(f_list);
			return 0;
		}
        ads_relrb(f_list);
    }
	ads_relrb(filter);

    if (ads_sslength(wdss, (Adesk::Int32*)&l) != RTNORM) {
		ads_ssfree(wdss);
		return 1;
	}
	if (l < 2) {
		ads_printf(_T("\n<*WARNING*> 생성할 치수선이 없습니다 !! <Option : %s>"), ans);	
		ads_ssfree(wdss);
		return 1;
	}
	//옵션에 맞게 각도가 안맞는 것들은 제외한다.
	if (!extractfuncWD(wdss, l, ans)) {
		ads_ssfree(wdss);
		return 0;
	}
	if (l < 2) {
		ads_printf(_T("\n<*WARNING*> 생성할 치수선이 없습니다 !! <Option : %s>"), ans);	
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
		ads_printf(_T("\n<*WARNING*> 생성할 치수선이 없습니다 !! <Option : %s>"), ans);	
		ads_ssfree(wdss);
		return 1;
	}

	if (!arrayPointWD(pt1, wdss, l, ang, ans)) {
		ads_ssfree(wdss);
		return 0;
	}
	//ang = RTD(ang);

    //if ((strcmpi(ans,"Hor") == 0) || (strcmpi(ans,"Ver") == 0)) {
    //      ads_command(RTSTR,"dim",RTSTR,ans,NULL);
    //} else  {
    //      ads_command(RTSTR,"dim",RTSTR,"ro",RTREAL,ang-90,NULL);	//ang
    //}

	success = wdd_DIM_draw(l, ans, ang);

	//ads_command(RTSTR,"exit",NULL);
    ads_ssfree(wdss); 
    return 1;
}

int wdd_DIM_draw(long sn, TCHAR ans[4], ads_real rad)	
{
    TCHAR ans_yn[3], MSG[50]=_T("\0");	
    TCHAR str[12]=_T("\0");	
    int success;
    //struct resbuf *cmdlist;
    ads_real dli, p_ang = 0.0;  //, ang
    ads_point pt1,pt2,pt3;
    long s=0, i=0, j=0;
//	struct resbuf cu_dsc, cu_dli;  //-- by iknow... 2003.05.15 --//
	PDE_LIST *PDEL1=NULL, *PDEL2=NULL, *PDEL=NULL; //Temp List
	POSITION POS;

//-- by iknow... 2003.05.15 --//	환경변수를 대화상자 설정값으로 대체.
//	//ads_getvar("LTSCALE",  &cu_dsc);
//	ads_getvar("DIMSCALE",  &cu_dsc); // modified by lado
//    ads_getvar("DIMDLI",  &cu_dli);
	
	POS = PTL.GetHeadPosition();
	PDEL = PTL.GetNext(POS);
    ads_point_set(PDEL->pt, pt1);

	success = GetPoint(pt1, _T("\n위치: "), pt3);   // Location point	
    switch(success) {
       case RTCAN  : 
       case RTNONE : return RTCAN;
	   case RTNORM : break;
    }
	VarSetShort(_T("OSMODE"), 0);	

	perpendicular(pt1, pt3, rad, 2); //pt1과 직교하는 위치에 pt3를 생성한다.

	//ads_polar(pt1, rad, dist, pt3); 
	//길이가 일정하게 셋팅된후 사용자가 location을 가깝게 찍어도 무관하게.
	if (_DimMainDlg.m_bFixMode)
		ads_polar(pt1, rad, _DimMainDlg.m_dFixLength, pt3);
	//기준 점을 사용한다면........... 점들의 길이를 일정하게 재 조정한다.
	if (_DimMainDlg.m_bBaseDraw) { 
		ReSetPoints(rad, pt3);
		ads_point_set(PDEL->pt, pt1);
		if (_DimMainDlg.m_bFixMode) 
			ads_polar(pt1, rad, _DimMainDlg.m_dFixLength, pt3); 
	}
	/////////////////////////////////////////////////////////////
	ads_point lpt;
	ads_point_set(pt1, lpt);
	for(i = 1;i < sn;i++) {
		POS = MoveList(i);
		PDEL = PTL.GetNext(POS);
		ads_point_set(PDEL->pt, pt2);

//-- by iknow... 2003.06.11 --//
		AcDbObjectId idTmp = DimensionMake(asPnt3d(lpt), asPnt3d(pt2), asPnt3d(pt3), rad+PI/2);
		double dScale = (_DimMainDlg.m_bByCpScale)?_DimMainDlg.m_dCpScale:_DimMainDlg.m_dDimscale;
		setDimensionVar(idTmp, _DimMainDlg.GetSelDimstyleId(), dScale);
//		DimensionMake(asPnt3d(lpt), asPnt3d(pt2), asPnt3d(pt3), rad+PI/2);
		ads_point_set(pt2, lpt);
	}
	if (sn<3) return 1;
    ads_initget(RSG_OTHER, _T("Yes No"));	
	success = ads_getkword(_T("\n합산을 하시겠습니까 ? <예(Y)>/아니오(N): "), ans_yn);	
    switch(success) {
        case RTCAN  : return RTCAN;
        case RTNORM : break;
        default     : _tcscpy(ans_yn, _T("Yes")); break;	
    }

    if (_tcsicmp(ans_yn,_T("Yes")) == 0) {	

//-- by iknow... 2003.06.11 --//
		dli = _DimMainDlg.m_dDimdli;
		dli *= (_DimMainDlg.m_bByCpScale)?_DimMainDlg.m_dCpScale:_DimMainDlg.m_dDimscale;
//		dli = cu_dsc.resval.rreal * cu_dli.resval.rreal;

      ads_polar(pt3, rad, dli, pt3); 
	  /*if (strcmpi(ans, "Ali")) {
		cmdlist = ads_buildlist(RTSTR, ans, RTPOINT, pt1, RTPOINT, pt2,
						RTPOINT, pt3, RTSTR,"", NULL);
	  } else {
		  cmdlist = ads_buildlist(RTSTR, "ro", RTREAL, ang-90, 
						RTPOINT, pt1, RTPOINT, pt2,
						RTPOINT, pt3, RTSTR,"", NULL);
	  }
      ads_cmd(cmdlist);
      ads_relrb(cmdlist);*/

//-- by iknow... 2003.06.11 --//
	  AcDbObjectId idTmp = DimensionMake(asPnt3d(pt1), asPnt3d(pt2), asPnt3d(pt3), rad+PI/2);
	  double dScale = (_DimMainDlg.m_bByCpScale)?_DimMainDlg.m_dCpScale:_DimMainDlg.m_dDimscale;
	  setDimensionVar(idTmp, _DimMainDlg.GetSelDimstyleId(), dScale);
//	  DimensionMake(asPnt3d(pt1), asPnt3d(pt2), asPnt3d(pt3), rad+PI/2);
    }
    return RTNORM;
}

//PTL에 점들의 정보가 들어 있다. 이를 주어진 각도와 점을 이용하여
//직교하는 선분을 생성하고, 각각의 직교점과 해당 점과의 거리를 측정하여
//가장 가까운 거리를 구하고, 이를 기준으로 각각의 직교점으로부터 해당점들을
//다시 구한다.
void ReSetPoints(ads_real radian, ads_point pt)
{
	POSITION pos = PTL.GetHeadPosition();
	PDE_LIST *PDEL=NULL;
	double dist, mindist;
	ads_real lineang = radian+PI/2, deang;
	ads_point linept, ap, intpt;
	bool first = true;

	ads_polar(pt, lineang, 1000, linept); //DimLine Virtual Point
	while (pos) { //최소 거리를 측정한다.
		PDEL = PTL.GetNext(pos);
		ads_polar(PDEL->pt, radian, 1000, ap);
		ads_inters(pt, linept, PDEL->pt, ap, 0, intpt);
		dist = ads_distance(PDEL->pt, intpt);
		if (first) {
			first = false;
			mindist = dist;
		} else {
			if (mindist > dist) mindist = dist;
		}
	}
	//최소 거리에 따라 해당 점들을 재 조정한다.
	pos = PTL.GetHeadPosition();
	while (pos) {
		PDEL = PTL.GetNext(pos);
		ads_polar(PDEL->pt, radian, 1000, ap);
		ads_inters(pt, linept, PDEL->pt, ap, 0, intpt);
		deang = ads_angle(intpt, PDEL->pt);
		ads_polar(intpt, deang, mindist, PDEL->pt);
	}
}

//옵션에 맞는 각들만 남게 조절한다.
bool extractfuncWD(ads_name& sname, long& count, TCHAR ans[])	
{
	if (_tcsicmp(ans, _T("Hor")) && _tcsicmp(ans, _T("Ver"))) return true;	

	AcDbObjectId objId;
	AcDbEntity *pEnt=NULL;
	AcDbLine *pLine=NULL;
	ads_name ename;
	AcGePoint3d spt, ept;
	CString sAng;
	bool Hor;

	if (!_tcsicmp(ans, _T("Hor"))) Hor = true;	
	else Hor = false;

	for (int i=0; i<count; i++) {
		ads_ssname(sname, i, ename);
		if (acdbGetObjectId(objId, ename) != Acad::eOk) {
			ads_printf(_T("\n<*ERROR*> 해당 개체에 대한 Object ID를 얻지 못했습니다."));	
			return false;
		}
		if (acdbOpenObject(pEnt, objId, AcDb::kForRead) != Acad::eOk) {
			ads_printf(_T("\n<*ERROR*> 해당 개체 정보를 열지 못했습니다."));	
			return false;
		}
		pLine = (AcDbLine *)AcDbEntity::cast(pEnt);
		if (!pLine) {
			ads_printf(_T("\n<*ERROR*> fail to cast."));	
			pEnt->close();
			return false;
		}
		spt = pLine->startPoint();
		ept = pLine->endPoint();
		sAng.Format(_T("%.0lf"), RTD(ads_angle(asDblArray(spt), asDblArray(ept))));	
		pEnt->close();
		if (Hor) {
			if(sAng.Compare(_T("90")) && sAng.Compare(_T("270"))) {	
				ads_ssdel(ename, sname);
				i--;
				count--;
			} 
		} else {//Ver
			if(sAng.Compare(_T("0")) && sAng.Compare(_T("180")) && sAng.Compare(_T("360"))) {	
				ads_ssdel(ename, sname);
				i--;
				count--;
			} 
		}
	}
	return true;
}

bool arrayPointWD(ads_point& pt1, ads_name& sname, long& count, double& angle, TCHAR ans[])	
{
	ads_name ename;
	PDE_LIST *PDEL=NULL;
	AcDbObjectId objId;
	AcDbEntity *pEnt=NULL;
	AcDbLine *pLine=NULL;
	PTL.RemoveAll(); //Initialize
	double dimdist, dist1, dist2;
	ads_point lpt, ppt;
	AcGePoint3d spt, ept;

	if (count < 1) return true;
	for(int i = 0; i < count ; i++) {
		ads_ssname(sname, i, ename);
		if (acdbGetObjectId(objId, ename) != Acad::eOk) {
			ads_printf(_T("\n<*ERROR*> 해당 개체에 대한 Object ID를 얻지 못했습니다."));	
			return false;
		}
		if (acdbOpenObject(pEnt, objId, AcDb::kForRead) != Acad::eOk) {
			ads_printf(_T("\n<*ERROR*> 해당 개체 정보를 열지 못했습니다."));	
			return false;
		}
		pLine = (AcDbLine *)AcDbEntity::cast(pEnt);
		if (!pLine) {
			pEnt->close();
			ads_printf(_T("\n<*ERROR*> AcDbLine으로 변환하지 못했습니다."));	
			return false;
		}
		spt = pLine->startPoint();
		ept = pLine->endPoint();
		pEnt->close();

		dist1 = ads_distance(pt1, asDblArray(spt));
		dist2 = ads_distance(pt1, asDblArray(ept));
		
		if (dist1 < dist2) {
		   ads_point_set(asDblArray(spt), lpt);
		   if (i==0) //위치를 잡기 위한 초기 각도를 설정한다.
			angle = ads_angle(asDblArray(ept), asDblArray(spt));
		} else {
		   ads_point_set(asDblArray(ept), lpt);
		   if (i==0) //위치를 잡기 위한 초기 각도를 설정한다.
			angle = ads_angle(asDblArray(spt), asDblArray(ept));
		}
		
		//정확한 거리를 재기 위하여 같은 위치로 점을 옮긴다음
		//dimdist값을 설정한다.
		ads_point_set(pt1, ppt);
		perpendicular(asDblArray(spt), asDblArray(ept), ppt);
		dimdist = ads_distance(pt1, ppt);
		//Add List Information///////////////////////
		PDEL = new(PDE_LIST);
		ads_point_set(lpt, PDEL->pt);
		PDEL->dist = dimdist;
		PTL.AddTail(PDEL);
		////////////////////////////////////////////
	}
	if (count>0) SortList();//점들을 정렬
	return true;
}

bool LayerDlg(ads_name& sname, long& count)
{
	//1.Step Layer가 두개 이상 존재하는지 검색한다.
	//하나의 레이어만 존재한다면 대화상자는 올라오지 않는다.
	ads_name ename;
	AcDbObjectId objId;
	AcDbEntity *pEnt=NULL;
	CString sLayer;
	CStringList sList;
	bool OneLayer=true;

	if (count < 1) return true;
	sList.RemoveAll();
	int i;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
	for(i = 0; i < count ; i++) {
		ads_ssname(sname, i, ename);
		if (acdbGetObjectId(objId, ename) != Acad::eOk) {
			ads_printf(_T("\n<*ERROR*> 해당 개체에 대한 Object ID를 얻지 못했습니다."));	
			return false;
		}
		if (acdbOpenObject(pEnt, objId, AcDb::kForRead) != Acad::eOk) {
			ads_printf(_T("\n<*ERROR*> 해당 개체 정보를 열지 못했습니다."));	
			return false;
		}
		if (i==0) {//First 레이어 저장
			sLayer =  pEnt->layer();		// x64...
		} else {
			if (sLayer.CompareNoCase(pEnt->layer())) 
				OneLayer = false;
		}
		if (sList.Find(pEnt->layer()) == NULL)
			sList.AddTail(pEnt->layer());
		pEnt->close();
	}
	if (OneLayer) return true; //Layer 한개

	//2.Step 대화상자를 이용해 표현할 레이어 목록을 가져온다.
	CTemporaryResourceOverride thisResource;

	CDLayerSelDlg LSD(CWnd::FromHandle(adsw_acadMainWnd()));

	LSD.SetStringList(sList);
	if (LSD.DoModal()==IDCANCEL) return false;
	//IDOK 순간에 선택된 레이어 리스트가 형성이 된다.
	sList.RemoveAll();
	LSD.GetStringList(sList);//형성된 리스트를 가져온다.
	if (!sList.GetCount()) return false;

	//3.Step 목록에 없는 레이어는 삭제한다.
	for(i = 0; i < count ; i++) {
		ads_ssname(sname, i, ename);
		if (acdbGetObjectId(objId, ename) != Acad::eOk) {
			ads_printf(_T("\n<*ERROR*> 해당 개체에 대한 Object ID를 얻지 못했습니다."));	
			return false;
		}
		if (acdbOpenObject(pEnt, objId, AcDb::kForRead) != Acad::eOk) {
			ads_printf(_T("\n<*ERROR*> 해당 개체 정보를 열지 못했습니다."));	
			return false;
		}
		if (sList.Find(pEnt->layer()) == NULL) {
			pEnt->close();
			ads_ssdel(ename, sname);
			i--;
			count--;
		} else pEnt->close();
	}

	return true;
}


