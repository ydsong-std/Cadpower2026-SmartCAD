/*////////////////////////////////////////////////////////////////////////////////////
99/04/13 안창근

1.Step 안목치수를 위한 영역 선택
2.Step 각 체크를 통한 개체들의 정리
3.Step 작업할 레이어만 남기고 나머지 정리
4.Step 안목 치수가 그려질 곳의 방을 선택
		찍은 점을 기준으로 방향성을 가지고 가까운 두 선을 결정
		두선이 안나타나면 찍은 점 오류.
5.Step 계산된 값을 대화상자를 통해 보여주고 수정가능케 함.
		--> 공차 조정이 유저가 원하는 대로 나오게 하기가 힘들다
		    해서 이를 자동 계산에 의해 나온 값들로 바로 작도한다.
			이 단계에서는 단지 보조선 설정만 한다.
6.Step 보조선 생성
7.Step 치수선 생성
		생성시 
		안목치수 경우 100으로 나누어 떨어지면 TICK로, 그렇지 않다면 DOT로
		벽+공치의 경우 10으로 나누어 떨어지면 TICK로, 그렇지 않다면 DOT로
		생성된 치수선을 모아 둔다.
8.Step 모듈 기호 생성
		모여진 치수선을 대상으로 모듈기호 생성
/////////////////////////////////////////////////////////////////////////////////////*/
#include "stdafx.h"
#include <afxcoll.h>
#include <math.h>
#include "adslib.h"
#include "geassign.h"
//#include "CpMacro.h"

#include "imd.h"
#include "IMDDLG.h"

#include "DimMainDlg.h"
#include "modulesetupdlg.h"


/*	- blocked by iknow
#include "cvar.h"
#include "imd.h"
#include "dimplist.h"
//#include "dimdlg.h"
#include "cp8layer.h"
#include "postToDb.h"
#include "dimmake.h"
#include "modulesetupdlg.h"
#include "AcExtensionModule.h"
*/


extern CDimMainDlg _DimMainDlg;	// added by iknow
extern _TCHAR* BLOCKNAME[4];
extern void perpendicular(ads_point spt, ads_point ept, ads_point& rpt);	//added by iknow

////////wd.cpp의 함수들을 불러다 쓴다.//////////////////////
extern void ReSetPoints(ads_real radian, ads_point pt); 
extern bool LayerDlg(ads_name& sname, long& count); 
extern bool arrayPointWD(ads_point& pt1, ads_name& sname, 
						 long& count, double& angle, TCHAR ans[]);	
extern bool extractfuncWD(ads_name& sname, long& count, TCHAR ans[]);	
////////CallMdd.cpp의 함수///////////////////////////////////////////
extern void StartModuleMake(ads_name& ssname, double diameter, double length, 
					 bool First, double D);
//////////////////////////////////////////////////////////////////////

//보조선 그릴때 보조선의 위치를 설정하기 위해서 ipt와 ppt가 필요
struct IMD_LIST {
	ads_point rpt1, rpt2; //실제 개체의 점
	ads_point ppt1, ppt2; //공간 설정점과 개체와의 직교점
	ads_point ipt; //공간 설정 점

	double dist;//안목치수 계산시에 이용된다.(IMDList)
	BOOL room; //안목치수 계산시에 이용된다.(IMDList)
	int space1, space2; //안목치수 계산시에 이용된다.(IMDList)
};
CList<struct IMD_LIST*, struct IMD_LIST*> iList, IMDList;

/////////////////////////////Local Function///////////////////////////////
BOOL existPtinPDEList(ads_point&pt);
POSITION MoveList(int index, CList<struct IMD_LIST*, struct IMD_LIST*>& list);
IMD_LIST *ExistRoom(ads_point& rpt1, ads_point& rpt2);
void makeIMDPoint(double radian);
void makePTLPoint(double radian);
BOOL NotInIMD(ads_point& pt);
bool getAreaPoint(double radian);
bool isPointEqual(ads_point pt1, ads_point pt2);
int Imd_Dim_Draw(double radian, ads_name& sname);
bool SetupDlg(double radian);
bool IsRestZero(ads_point& spt, ads_point& ept, double radian, int divide);
void ModuleMakeDlg(ads_name& sname);
///////////////////////////////////////////////////////////////////////////

void _IMD()
{
    TCHAR ans[4], ddpmt[50]=_T("\0");	
	static TCHAR ansOld[4]; // added by lado	
    ads_point pt1, pt2;
    struct resbuf *f_list;
    ads_real ang = 0.0;
	CString sAng;
    long i=0, l=0;
    int success;
    ads_name sname;

	struct resbuf *filter;

    //strcpy(ans, "H"); // blocked by lado
    VarSetShort(_T("OSMODE"), 0);	
    VarSetShort(_T("ORTHOMODE"), 0);	

//1.Step 기본 정보 설정
/*	strcpy(ddpmt,"\n수평(H)/수직(V)/<경사(A)>: ");
	ads_initget(0, "H V A");
	status = ads_getkword(ddpmt, ans);
	switch (status) {
	case RTCAN  : return;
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
	case RTCAN  : return;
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
		return;
	}
    if ((_tcsicmp(ans,_T("Hor")) == 0) || (_tcsicmp(ans,_T("Ver")) == 0)) {	
		success = GetPoint(NULL, _T("\n영역 첫번째점: "), pt1);		
		if (success != RTNORM) {
			ads_relrb(filter);
			return;
		}
        VarSetShort(_T("ORTHOMODE"), 1);	
		success = GetCorner(pt1, _T("\n영역 두번째점: "), pt2);	
		if (success != RTNORM) {
			ads_relrb(filter);
			return;
		}
        if(ads_ssget(_T("C"), pt1, pt2, filter, sname) != RTNORM) {	
			ads_relrb(filter);
			return;
		}
    } else { // Ali Process Routine
		success = GetPoint(NULL, _T("\n첫번째점: "), pt1);	
		if (success != RTNORM) {
			ads_relrb(filter);
			return;
		}
		success = GetPoint(pt1, _T("\n두번째점: "), pt2);	
		if (success != RTNORM) {
			ads_relrb(filter);
			return;
		}

        f_list = ads_buildlist(RTPOINT, pt1, RTPOINT, pt2, 0);
        if(ads_ssget(_T("F"), f_list, NULL, filter, sname) != RTNORM) {	
			ads_relrb(filter);
			ads_relrb(f_list);
			return;
		}
        ads_relrb(f_list);
    }
	ads_relrb(filter);

    if (ads_sslength(sname, (Adesk::Int32*)&l) != RTNORM) {
		ads_ssfree(sname);
		return;
	}
	if (l < 2) {
		ads_printf(_T("\n<*WARNING*> 생성할 치수선이 없습니다 !! <Option : %s>"), ans);	
		ads_ssfree(sname);
		return;
	}
//2.Step 옵션에 맞게 각도가 안맞는 것들은 제외한다.
	if (!extractfuncWD(sname, l, ans)) {
		ads_ssfree(sname);
		return;
	}
	if (l < 2) {
		ads_printf(_T("\n<*WARNING*> 생성할 치수선이 없습니다 !! <Option : %s>"), ans);	
		ads_ssfree(sname);
		return;
	}

//3.Step 원하는 레이어를 선택한다.
	if (!LayerDlg(sname, l)) {
		ads_ssfree(sname);
		return;
	}
	////////////////////////////////////////////////////////////////////
	if (l < 2) {
		ads_printf(_T("\n<*WARNING*> 생성할 치수선이 없습니다 !! <Option : %s>"), ans);	
		ads_ssfree(sname);
		return;
	}

	//점들을 추출해서 정렬한다.
	if (!arrayPointWD(pt1, sname, l, ang, ans)) {
		ads_ssfree(sname);
		return;
	}

	//선택된 선이 2개라면 방의 점을 가져올 필요가 없음
//4.Step 안목 치수가 그려질 곳의 방을 선택
	//찍은점을 기준으로 현재 선택된 개체들을 기준으로 두개의 선이 추출되는지 확인
	//확인 되면 그 점을 선택하게 
	if (l > 2) {
		if (!getAreaPoint(ang)) {
			//방 설정을 하나도 하지 않는다면 의미가 없다.
			ads_ssfree(sname);
			return;
		}
	} else {
		//자동적으로 방이 하나 들어가게 만들어 준다.
		//실제점 두점과 각을 정보로 가장 짧게 이어주는 가운데 선을 찾아
		//중간점(ipt)과 양끝점(ppt1, ppt2)을 등록한다.
		POSITION POS = PTL.GetHeadPosition();
		PDE_LIST *PDEL=NULL;
		ads_point tmp1, tmp2, tmp3, tmp4, ipt;
		PDEL = PTL.GetNext(POS);
		ads_point_set(PDEL->pt, tmp1);//실제점
		PDEL = PTL.GetNext(POS);
		ads_point_set(PDEL->pt, tmp3);//실제점
		ads_polar(tmp1, ang, 1000, tmp2);
		ads_point_set(tmp3, tmp4);
		perpendicular(tmp1, tmp2, tmp4);
		double rad = ads_angle(tmp3, tmp4);
		ads_polar(tmp3, rad, ads_distance(tmp3,tmp4)/2, ipt);
		iList.RemoveAll();
		IMD_LIST* IMD = new IMD_LIST;
		ads_point_set(tmp1, IMD->rpt1);
		ads_point_set(tmp3, IMD->rpt2);
		ads_point_set(ipt, IMD->ipt);
		ads_point_set(tmp4, IMD->ppt1);//tmp1쪽의 직교점
		ads_point_set(tmp3, IMD->ppt2);//자신이 직교점
		iList.AddTail(IMD);
	}

//5.Step 방과 공차를 구분하여 보조선의 위치를 계산한다.
	makeIMDPoint(ang);//PTL,iList -> IMDList
	//IMDList를 기준으로 다시 점들을 잡는다.
	makePTLPoint(ang);//IMDList -> PTL
//6.Step 보조선 설정 대화상자를 통해서 새로이 PTL을 구성한다.
	//보조선 길이만큼 점들이 올라가게 된다.
	if (!SetupDlg(ang)) {//->PTL 재구성
		ads_ssfree(sname);
		return;
	}
	ads_ssfree(sname); 
	success = Imd_Dim_Draw(ang, sname); //만들어 지는 치수선들이 담겨져 온다.
//7.Step 모듈을 생성한다.
	if (success == RTNORM) 
		ModuleMakeDlg(sname);
	ads_ssfree(sname);
}

int Imd_Dim_Draw(double radian, ads_name& sname)
{
//	struct resbuf cu_dsc, cu_dli;
	POSITION POS;
	PDE_LIST *PDEL=NULL; //Temp List *PDEL1=NULL, *PDEL2=NULL, 
	ads_point pt1,pt2,pt3;
	int success, count;
	long i;
	TCHAR kwd[3];//, ans_yn[3];	
//	ads_real dli;

	ads_ssadd(NULL, NULL, sname);
//	ads_getvar("LTSCALE",  &cu_dsc);
//	ads_getvar("DIMDLI",  &cu_dli);
	
	POS = PTL.GetHeadPosition();
	PDEL = PTL.GetNext(POS);
    ads_point_set(PDEL->pt, pt1);

	AcDbAlignedDimension *pDim=NULL;
	AcDbObjectId objId;
	AcDbEntity *pEnt=NULL;
	ads_name ename;
	ads_initget(RSG_OTHER, _T("R"));	
	do {
		success = GetPoint(pt1, _T("\n치수선 참조(R)/<위치>: "), pt3);   // Location point	
		switch(success) {
		   case RTCAN  : 
		   case RTNONE : return RTCAN;
		   case RTNORM : break;
		   case RTKWORD : success = ads_getinput(kwd);
			   if (success == RTNORM) {
				   while (1) {
					   success = EntSel(_T("\n참조 치수선 선택: "), ename, pt3);	
					   if (success == RTCAN) return RTCAN;
					   if (success != RTNORM) continue;
					   if (acdbGetObjectId(objId, ename) != Acad::eOk) {
							ads_printf(_T("\n<*ERROR*> Object ID를 획득하지 못했습니다."));	
							return RTCAN;
					   }
					   if (acdbOpenObject(pEnt, objId, AcDb::kForRead) != Acad::eOk) {
							ads_printf(_T("\n<*ERROR*> 개체 정보를 획득하지 못했습니다."));	
							return RTCAN;
					   }
					   if (!pEnt->isKindOf(AcDbAlignedDimension::desc()) &&
						   !pEnt->isKindOf(AcDbRotatedDimension::desc())) {
						   pEnt->close();
						   ads_printf(_T("\n<*WARNING*> 선형 치수선을 선택하십시요."));	
						   continue;
					   }
					   pDim = (AcDbAlignedDimension *)AcDbEntity::cast(pEnt);
					   if (pDim == NULL) {
						   pEnt->close();
						   ads_printf(_T("\n<*ERROR*> 치수선의 정보를 열지 못했습니다."));	
						   return RTCAN;
					   }
					   ads_point_set(asDblArray(pDim->dimLinePoint()), pt3);
					   pEnt->close();
					   break;
				   }
				   success = RTNORM;
			   }
			   break;
		}
	} while (success != RTNORM);
	VarSetShort(_T("OSMODE"), 0);	

	perpendicular(pt1, pt3, radian, 2); //pt1과 직교하는 위치에 pt3를 생성한다.

//	modified by iknow... _DimDlg -> _DimMainDlg
	//길이가 일정하게 셋팅된후 사용자가 location을 가깝게 찍어도 무관하게.
	if (_DimMainDlg.m_bFixMode)
		ads_polar(pt1, radian, _DimMainDlg.m_dFixLength, pt3);
	//기준 점을 사용한다면........... 점들의 길이를 일정하게 재 조정한다.
	if (_DimMainDlg.m_bBaseDraw) {
		ReSetPoints(radian, pt3);
		ads_point_set(PDEL->pt, pt1);
		if (_DimMainDlg.m_bFixMode)
			ads_polar(pt1, radian, _DimMainDlg.m_dFixLength, pt3);
	}
// end of iknow
	/////////////////////////////////////////////////////////////
	count = PTL.GetCount();
	ads_point lpt;
	ads_point_set(pt1, lpt);
	for(i = 1;i < count;i++) {
		POS = MoveList(i);
		PDEL = PTL.GetNext(POS);
		ads_point_set(PDEL->pt, pt2);

		MakeDimBlock();	// added by iknow ... IMD는 기존 화살을 사용하도록 한다.
		// 10이나 100으로 나누어 떨어지는지 확인한다.
		if (IsRestZero(lpt, pt2, radian, 10) || IsRestZero(lpt, pt2, radian, 100)) {
			VarSetString(_T("DIMBLK1"), BLOCKNAME[2]); //tick //1 dot	
			VarSetString(_T("DIMBLK2"), BLOCKNAME[2]);	
		} else {
			VarSetString(_T("DIMBLK1"), BLOCKNAME[1]); //dot	
			VarSetString(_T("DIMBLK2"), BLOCKNAME[1]);	
		}
//-- by iknow... 2003.06.11 --//
		objId = DimensionMake(asPnt3d(lpt), asPnt3d(pt2), asPnt3d(pt3), radian+PI/2);
		double dScale = (_DimMainDlg.m_bByCpScale)?_DimMainDlg.m_dCpScale:_DimMainDlg.m_dDimscale;
		setDimensionVar(objId, _DimMainDlg.GetSelDimstyleId(), dScale);
//		objId = DimensionMake(asPnt3d(lpt), asPnt3d(pt2), asPnt3d(pt3), radian+PI/2);
		acdbGetAdsName(ename, objId);
		ads_ssadd(ename, sname, sname);
		ads_point_set(pt2, lpt);
	}

//	modified by iknow ... 
/*
	if (count<3) return 1;
    ads_initget(RSG_OTHER, "Yes No");
	success = ads_getkword("\n합산을 하시겠습니까 ? <예(Y)>/아니오(N): ", ans_yn);
    switch(success) {
        case RTCAN  : return RTCAN;
        case RTNORM : break;
        default     : strcpy(ans_yn, "Yes"); break;
    }

    if (strcmpi(ans_yn,"Yes") == 0) {
		dli = cu_dsc.resval.rreal * cu_dli.resval.rreal;
		ads_polar(pt3, radian, dli, pt3); 
		if (IsRestZero(pt1, pt2, radian, 10) || IsRestZero(pt1, pt2, radian, 100)) {
			VarSetString("DIMBLK1", BLOCKNAME[2]); //tick //1 dot
			VarSetString("DIMBLK2", BLOCKNAME[2]);
		} else {
			VarSetString("DIMBLK1", BLOCKNAME[1]); //dot
			VarSetString("DIMBLK2", BLOCKNAME[1]);
		}
		DimensionMake(asPnt3d(pt1), asPnt3d(pt2), asPnt3d(pt3), radian+PI/2);
    }
*/
    return RTNORM;
}

bool getAreaPoint(double radian)
{
	ads_point ipt, ppt; 
	double dist;
	struct IMD_LIST* sIMD=NULL;
	int status;

	iList.RemoveAll();
	while (1) {
		status = GetPoint(NULL, _T("\n안목치수 공간 선택: "), ipt);	
		if (status == RTCAN) return false;
		if (status != RTNORM) break;
		//찍은점을 기준으로 양쪽 두 선분을 추출하고
		//해당 개체들이 선택이 안되었다면 OK
		//임시 저장 공간 : 두개의 개체를 추출해서 해당 정보를 보관
		ads_point rpt1, rpt2; 
		ads_point ppt1, ppt2;
		double dist1=0, dist2=0;
		ads_point spt, ept;
		/////////////////////////////////////////////////////////
		POSITION POS = PTL.GetHeadPosition();
		PDE_LIST* PDEL=NULL;
		bool first=false, second=false;
		while (POS) {
			PDEL = PTL.GetNext(POS);
			ads_point_set(PDEL->pt, spt);
			ads_polar(spt, radian, 1000, ept);//가상의 선(실제 개체각으로 구한)
			ads_point_set(ipt, ppt);
			perpendicular(spt, ept, ppt);//선상의 점을 구함
			//두개의 개체를 선택하기 위해서 다음의 작업을 한다.
			if (!first) { 
				//정보1 초기화
				ads_point_set(spt, rpt1);
				dist1 = ads_distance(ipt, ppt);
				ads_point_set(ppt, ppt1);
				first = true;
			} else {
				CString ang1, ang2;
				ang1.Format(_T("%.0lf"), RTD(ads_angle(ipt, ppt1)));	
				ang2.Format(_T("%.0lf"), RTD(ads_angle(ipt, ppt)));	
				dist = ads_distance(ipt, ppt);
				if (ang1.Compare(ang2) == 0) {//각이 일치한다면 id1과 재검토
					if (dist < dist1) {
						//정보1 재설정
						ads_point_set(spt, rpt1);
						dist1 = dist;
						ads_point_set(ppt, ppt1);
					}
				} else { //각이 틀리면 id2를 검토
					if (!second) {
						//정보2 초기화
						ads_point_set(spt, rpt2);
						dist2 = dist;
						ads_point_set(ppt, ppt2);
						second = true;
					} else {
						if (dist < dist2) {
							//정보2 재설정
							ads_point_set(spt, rpt2);
							dist2 = dist;
							ads_point_set(ppt, ppt2);
						} //end if
					} //end else
				} //end else
			} //end else
			//////////////////////////////////////////////////////////////////
		}
		if (first && second && !isPointEqual(rpt1, rpt2)) {//두개의 개체가 추출되었다면...
			//이미 등록된 공간인지 검색한다.
			if (ExistRoom(rpt1, rpt2)) {
				ads_printf(_T("\n<*WARNING*> 이미 등록된 공간입니다."));	
			} else {
				sIMD = new struct IMD_LIST;
				ads_point_set(rpt1, sIMD->rpt1);
				ads_point_set(rpt2, sIMD->rpt2);
				ads_point_set(ipt, sIMD->ipt);
				ads_point_set(ppt1, sIMD->ppt1);
				ads_point_set(ppt2, sIMD->ppt2);
				iList.AddTail(sIMD);
				ads_printf(_T("--- 설정된 안목치수 공간 %d"), iList.GetCount());	
			}
		} else 
			ads_printf(_T("\n<*WARNING*> 선택 개체 사이의 공간이 아닙니다."));	
	}
	if (!iList.GetCount()) {
		ads_printf(_T("\n<*WARNING*> 안목치수 공간이 설정되지 않았습니다."));	
		return false;
	}
	return true;
}

bool isPointEqual(ads_point pt1, ads_point pt2)
{
	CString spt1[3], spt2[3];

	int i;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
	for (i=0; i<3; i++)
		spt1[i].Format(_T("%.2lf"), pt1[i]);
	for (i=0; i<3; i++)
		spt2[i].Format(_T("%.2lf"), pt2[i]);
	bool equal = true;
	for (i=0; i<3; i++) {
		if (spt1[i].Compare(spt2[i])) {
			equal = false;
			break;
		}
	}
	return equal;
}

//방과 공차를 구분하여 보조선의 위치를 계산 한다.
//PTL에는 현재 선택된 개체들의 한점들이 정렬되어 있다.
//iList에는 사용자가 설정한 방에대한 정보가 들어 있다.
//입력 데이타 : PTL, iList
//출력 데이타 : IMDList
void makeIMDPoint(double radian)
{
//1.Step IMD에는 없는 불필요한 점들을 걸러낸다.
	//단, 첫점과 마지막점은 IMD와는 무관하게 남긴다.
	POSITION POS = PTL.GetHeadPosition();
	POSITION cPOS;
	int count = PTL.GetCount();
	PDE_LIST* PDEL=NULL;

	int i;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
	for (i=0; i<count; i++) {
		cPOS = POS;
		PDEL = PTL.GetNext(POS);
		if (i==0 || i==count-1) continue;
		if (NotInIMD(PDEL->pt)) {//안목치수와 관계가 없는 점들은 삭제
			PTL.RemoveAt(cPOS);
			delete PDEL;
			count--;
			i--;
		}
	}
//2.Step 새롭게 안목치수 정보를 구축한다.
	//이때 만들어 지는 정보들은 정렬된 공차와 방의 구조를 가지게 된다.
	//이를 기준으로 안목치수를 계산한다.
	IMDList.RemoveAll();
	IMD_LIST* IMD=NULL, *sIMD=NULL;
	count = PTL.GetCount();
	ads_point pt1, pt2, bpt, ppt;
	POS = PTL.GetHeadPosition();
	double sparegab;
	int share;
	for (i=0; i<count-1; i++) {
		PDEL = PTL.GetNext(POS);
		cPOS = POS;
		ads_point_set(PDEL->pt, pt1);
		PDEL = PTL.GetNext(cPOS); //다음점 가져오기
		ads_point_set(PDEL->pt, pt2);
		sIMD = ExistRoom(pt1, pt2); //방이 존재 유무 확인
		IMD = new IMD_LIST;
		ads_point_set(pt1, IMD->rpt1);
		ads_point_set(pt2, IMD->rpt2);
		IMD->room = sIMD ? TRUE : FALSE;
		ads_polar(pt1, radian, 1000, bpt);
		ads_point_set(pt2, ppt);
		perpendicular(pt1, bpt, ppt); //직교점을 구한다.
		IMD->dist = ads_distance(pt2, ppt);
		share = (int)(IMD->dist / 100.0);
		TCHAR d1[100], d2[100];	
		_stprintf(d1, _T("%.4lf"), IMD->dist);	
		_stprintf(d2, _T("%.4lf"), share*100.0);	
		//경사 옵션에서 다음 계산에서 같은 값임에도 불구하고 0.0이 안나온다.
		//sparegab = IMD->dist - ((double)share*100.0);
		sparegab = _tstof(d1)-_tstof(d2);
		IMD->space1 = (int)ceil(sparegab/2);//정수값으로 한다.
		IMD->space2 = (int)floor(sparegab/2);//정수값으로 한다.
		if (IMD->room && IMD->dist < 100) {  //방의 크기가 100보다 작다면..
			IMD->space1 = 0;
			IMD->space2 = 0;
		}
		IMDList.AddTail(IMD);
	}
//3.Step 보조선 간격을 조정하도록 한다.
	//방법론
	//1.처음부터 끝으로 정리 2.끝에서 처음으로 정리 3.중앙에서 정리
	//이 세가지 방법을 다 시도해서 최대한 조건을 만족하는 경우를 
	//다시 IMDList에 등록한다.
	//1이나 2의 방법은 한쪽으로 치우칠 경우가 생긴다.
	//현재는 중앙정리 하나만 사용해서 구현한다.
	//확장 가능하게 복사해서 쓰도록 한다.
	
	//중앙 지점에서부터 양쪽으로 밀어서 정리한다.
	CList<struct IMD_LIST*, struct IMD_LIST*> tList;
	POS = IMDList.GetHeadPosition();
	
	while (POS) {
		IMD = IMDList.GetNext(POS);
		sIMD = new IMD_LIST;
		ads_point_set(IMD->rpt1, sIMD->rpt1);
		ads_point_set(IMD->rpt2, sIMD->rpt2);
		sIMD->dist = IMD->dist;
		sIMD->room = IMD->room;
		sIMD->space1 = IMD->space1;
		sIMD->space2 = IMD->space2;
		tList.AddTail(sIMD);
	}
	count = IMDList.GetCount();
	int mid1 = count/2, mid2 = mid1+1;
	POSITION bPOS, nPOS;
	IMD_LIST* nIMD=NULL, *bIMD=NULL;
	double totaldist;
	int nspace;
	int RestartCount=0;
RESTART:
	RestartCount++;
	for (i=mid1; i>=0; i--) {
		POS = MoveList(i, tList);
		if (!POS) break;
		nPOS = POS;
		IMD = tList.GetPrev(POS);
		if (IMD->room) continue; //방은 계산할 필요 없음
		if (!POS) continue; //방으로 둘러싸인 공차가 아니라는 얘기가 됨
		//공차부분이라면..... 공차간격은 앞부분의 space2와 뒷부분의 space1과의 합이다.
		totaldist = IMD->dist;
		tList.GetNext(nPOS);
		if (!nPOS) //방으로 둘러싸인 공차가 아니라는 얘기가 됨
			continue;
		nIMD = tList.GetNext(nPOS);
		totaldist += nIMD->space1;
		bIMD = tList.GetPrev(POS);
		totaldist += bIMD->space2;
		share = (int)floor(totaldist / 10);
		TCHAR D1[100], D2[100];	
		_stprintf(D1, _T("%.4lf"), totaldist);	
		_stprintf(D2, _T("%.4lf"), share*10.0);	
		//sparegab = totaldist - share*10;
		sparegab = _tstof(D1) - _tstof(D2);
		if (sparegab > 0.0) { //10으로 나누어 떨어지지 않는다면..
			nspace = (int)ceil(sparegab);
			nspace = 10 - nspace;
			if (bIMD->space2+nspace <= bIMD->space1+bIMD->space2) {//앞쪽에서 가져오지 못한다면..
				bIMD->space1 -= nspace;
				bIMD->space2 += nspace;
			} else if (nIMD->space1+nspace <= nIMD->space1+nIMD->space2) {
				nIMD->space2 -= nspace;
				nIMD->space1 += nspace;
			} else if (nspace <= bIMD->space1+nIMD->space2) { //앞뒤쪽 모두에게서 끌어올때.
				bIMD->space2 += bIMD->space1;
				nIMD->space1 += (nspace - bIMD->space1);
				nIMD->space2 -= (nspace - bIMD->space1);
				bIMD->space1 = 0;
			}
		}
	}
	for (i=mid2; i<count; i++) {
		POS = MoveList(i, tList);
		if (!POS) break;
		bPOS = POS;
		IMD = tList.GetNext(POS);
		if (IMD->room) continue; //방은 계산할 필요 없음
		if (!POS) continue; //방으로 둘러싸인 공차가 아니라는 얘기가 됨
		//공차부분이라면..... 공차간격은 앞부분의 space2와 뒷부분의 space1과의 합이다.
		totaldist = IMD->dist;
		tList.GetPrev(bPOS);
		if (!bPOS) //방으로 둘러싸인 공차가 아니라는 얘기가 됨
			continue;
		bIMD = tList.GetPrev(bPOS);
		totaldist += bIMD->space2;
		nIMD = tList.GetNext(POS);
		totaldist += nIMD->space1;
		share = (int)floor(totaldist / 10);
		TCHAR D1[100], D2[100];	
		_stprintf(D1, _T("%.4lf"), totaldist);	
		_stprintf(D2, _T("%.4lf"), share*10.0);	
		//sparegab = totaldist - share*10;
		sparegab = _tstof(D1) - _tstof(D2);
		nspace = (int)ceil(sparegab);
		if (sparegab > 0.0) { //10으로 나누어 떨어지지 않는다면..
			nspace = (int)ceil(sparegab);
			nspace = 10 - nspace;
			if (nIMD->space1+nspace <= nIMD->space1+nIMD->space2) {
				nIMD->space2 -= nspace;
				nIMD->space1 += nspace;
			} else if (bIMD->space2+nspace <= bIMD->space1+bIMD->space2) {
				bIMD->space1 -= nspace;
				bIMD->space2 += nspace;
				if (i<mid2+2 && RestartCount<11) { //앞쪽에 영향을 끼칠수 있다면...
					//돌아가는 횟수는 최대 10회다.
					goto RESTART; //다시 시작한다.
				}
			} else if (nspace <= bIMD->space1+nIMD->space2) { //앞뒤쪽 모두에게서 끌어올때.
				nIMD->space1 += nIMD->space2;
				bIMD->space2 += (nspace - nIMD->space2);
				bIMD->space1 -= (nspace - nIMD->space2);
				nIMD->space2 = 0;
				if (i<mid2+2 && RestartCount<11) { //앞쪽에 영향을 끼칠수 있다면...
					//돌아가는 횟수는 최대 10회다.
					goto RESTART; //다시 시작한다.
				}
			}
		}
	}
	////////////////////중앙 정리 방법 끝/////////////////////////////////////

	//정리된 목록을 다시 IMDList로 옮긴다.
	IMDList.RemoveAll();
	POS = tList.GetHeadPosition();
	while (POS) {
		IMD = tList.GetNext(POS);
		IMDList.AddTail(IMD);
	}
}

//없으면 TRUE
BOOL NotInIMD(ads_point& pt)
{
	POSITION POS = iList.GetHeadPosition();
	IMD_LIST* IMD=NULL;
	while (POS) {
		IMD = iList.GetNext(POS);
		if (isPointEqual(pt, IMD->rpt1) || isPointEqual(pt, IMD->rpt2))
			return FALSE;
	}
	return TRUE;
}

//이미 등록된 공간인지 검색한다.
IMD_LIST *ExistRoom(ads_point& rpt1, ads_point& rpt2)
{
	POSITION POS;
	IMD_LIST *sIMD;
	POS = iList.GetHeadPosition();
	while (POS) {
		sIMD = iList.GetNext(POS);
		if ((isPointEqual(rpt1, sIMD->rpt1) || isPointEqual(rpt1, sIMD->rpt2)) &&
			(isPointEqual(rpt2, sIMD->rpt1) || isPointEqual(rpt2, sIMD->rpt2))) 
			return sIMD;
	}
	return NULL;
}

POSITION MoveList(int index, CList<struct IMD_LIST*, struct IMD_LIST*>& list)
{
	POSITION POS = list.GetHeadPosition();
	
	int count=0;
	while (POS) {
		if (count == index) return POS;
		list.GetNext(POS);
		count++;
	}
	return NULL;
}

//IMDList를 기준으로 새로이 PTL 목록을 생성한다.
//입력 데이타 : IMDList
//출력 데이타 : PTL
void makePTLPoint(double radian)
{
	POSITION POS = IMDList.GetHeadPosition();
	IMD_LIST* IMD=NULL;
	POSITION bPOS, nPOS;
	IMD_LIST* bIMD=NULL, *nIMD=NULL;
	int count = IMDList.GetCount();
	PTL.RemoveAll();
	PDE_LIST* PDEL=NULL;
	int share;
	double totaldist, _rad1, rest;
	ads_point tpt, ppt;
	for (int i=0; i<count; i++) {
		bPOS = POS;
		IMD = IMDList.GetNext(POS);
		nPOS = POS;
		if (i==0 && !IMD->room) { //첫번째 공간이 공차라면... 점하나 추가
			totaldist = IMD->dist;
			nIMD = IMDList.GetNext(nPOS);
			totaldist+=nIMD->space1;
			share = (int)floor(totaldist / 10);
			TCHAR D1[100], D2[100];	
			_stprintf(D1, _T("%.4lf"), totaldist);	
			_stprintf(D2, _T("%.4lf"), share*10.0);	
			rest = _tstof(D1) - _tstof(D2);
			PDEL = new PDE_LIST;
			if (rest > 0.0) {
				double dist;
				dist = 10-rest;
				ads_polar(IMD->rpt1, radian, 1000, tpt);
				ads_point_set(IMD->rpt2, ppt);
				perpendicular(IMD->rpt1, tpt, ppt);
				_rad1 = ads_angle(IMD->rpt2, ppt);
				ads_polar(IMD->rpt1, _rad1, dist, PDEL->pt);
				
			} else ads_point_set(IMD->rpt1, PDEL->pt);
			PTL.AddTail(PDEL);
			continue;
		} 
		if (i==count-1 && !IMD->room) { //마지막 공간이고 공차라면.. 점하나 추가
			totaldist = IMD->dist;
			IMDList.GetPrev(bPOS);
			bIMD = IMDList.GetPrev(bPOS);
			totaldist+=bIMD->space2;
			share = (int)floor(totaldist / 10);
			TCHAR D1[100], D2[100];	
			_stprintf(D1, _T("%.4lf"), totaldist);	
			_stprintf(D2, _T("%.4lf"), share*10.0);	
			rest = _tstof(D1) - _tstof(D2);
			PDEL = new PDE_LIST;
			if (rest > 0.0) {
				double dist = 10-rest;
				ads_polar(IMD->rpt2, radian, 1000, tpt);
				ads_point_set(IMD->rpt1, ppt);
				perpendicular(IMD->rpt2, tpt, ppt);
				_rad1 = ads_angle(IMD->rpt1, ppt);
				ads_polar(IMD->rpt2, _rad1, dist, PDEL->pt);
			} else ads_point_set(IMD->rpt2, PDEL->pt);
			PTL.AddTail(PDEL);
			continue;
		}
		//중간의 공간이라면.. 방에 대해서만 점을 추가한다.
		if (!IMD->room) continue;
		ads_polar(IMD->rpt1, radian, 1000, tpt);
		ads_point_set(IMD->rpt2, ppt);
		perpendicular(IMD->rpt1, tpt, ppt);
		_rad1 = ads_angle(ppt, IMD->rpt2);
		ads_polar(IMD->rpt1, _rad1, IMD->space1, ppt);
		if (!existPtinPDEList(ppt)) {
			PDEL = new PDE_LIST;
			ads_point_set(ppt, PDEL->pt);
			PTL.AddTail(PDEL);
		}
		ads_polar(IMD->rpt2, radian, 1000, tpt);
		ads_point_set(IMD->rpt1, ppt);
		perpendicular(IMD->rpt2, tpt, ppt);
		_rad1 = ads_angle(ppt, IMD->rpt1);
		ads_polar(IMD->rpt2, _rad1, IMD->space2, ppt);
		if (!existPtinPDEList(ppt)) {
			PDEL = new PDE_LIST;
			ads_point_set(ppt, PDEL->pt);
			PTL.AddTail(PDEL);
		}
	}
}

BOOL existPtinPDEList(ads_point&pt)
{
	POSITION POS = PTL.GetHeadPosition();
	PDE_LIST *PDEL=NULL;
	while (POS) {
		PDEL = PTL.GetNext(POS);
		if (isPointEqual(pt, PDEL->pt)) return TRUE;
	}
	return FALSE;
}

bool SetupDlg(double radian)
{
	CTemporaryResourceOverride thisResource;

	CIMDDlg IMDD(CWnd::FromHandle(adsw_acadMainWnd()));

	if (IMDD.DoModal()==IDCANCEL) return false;
	double A=IMDD.m_A, B=IMDD.m_B;
	int color = IMDD.m_color;
	BOOL chk = IMDD.m_chk;
	//설정된 보조선의 길이만큼 새로이 점들을 조정한다.
	POSITION POS = PTL.GetHeadPosition();
	PDE_LIST* PDEL=NULL;
	AcDbLine* pLine=NULL;
	ads_point spt, ept;
	while (POS) {
		PDEL = PTL.GetNext(POS);
		ads_polar(PDEL->pt, radian, A, spt);
		ads_polar(PDEL->pt, radian+PI, B, ept);
		if (chk) {
			pLine = new AcDbLine(asPnt3d(spt), asPnt3d(ept));
			pLine->setColorIndex(color);
			postToDb(pLine);
		}
		ads_point_set(spt, PDEL->pt);
	}
	return true;
}

bool IsRestZero(ads_point& spt, ads_point& ept, double radian, int divide)
{
	ads_point tpt, ppt;
	double dist;
	ads_polar(spt, radian, 1000, tpt);
	ads_point_set(ept, ppt);
	perpendicular(spt, tpt, ppt);
	dist = ads_distance(ept, ppt);
	TCHAR D1[100], D2[100];	
	_stprintf(D1, _T("%.4lf"), dist);	
	int share = (int)(_tstof(D1) / (double)divide);
	_stprintf(D2, _T("%d"), share*divide);
	dist = _tstof(D1) - _tstof(D2);

	if (dist == 0.0) return true;
	return false;
}

void ModuleMakeDlg(ads_name& sname)
{
	CTemporaryResourceOverride thisResource;

	CModuleSetupDlg dlg(CWnd::FromHandle(adsw_acadMainWnd()));
	if (dlg.DoModal() != IDOK) return;
	dlg.MakeModuleBlock();
	bool First;
	if (dlg.m_fix) First = false;
	else First = true;

	StartModuleMake(sname, dlg.m_diameter, dlg.m_length, First, dlg.m_pos);
}