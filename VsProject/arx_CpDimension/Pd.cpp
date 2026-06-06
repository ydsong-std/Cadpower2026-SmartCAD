#include "stdafx.h"
#include <afxtempl.h>
#include "adslib.h"
#include "geassign.h"

#include "DimMainDlg.h"



/*	-blocked by iknow
#include "extdxflib.h"
#include "DimMaindlg.h"
#include "pd.h"
#include "extdxflib.h"
#include "cvar.h"
#include "dimdlg.h"
#include "dimjig.h"
#include <afxtempl.h>
#include "dimmake.h"
#include "geassign.h"
#include "malloc.h"
*/


extern CDimMainDlg _DimMainDlg;

struct DIMBUF {
	ads_name ename;
	ads_point spt, ept;
};


//새로이 점들을 설정한다.
void PointPositionCheck(int mode, double oblique, ads_point npt, ads_point pt3, 
						CList<DIMBUF*, DIMBUF*>& LIST)
{
	POSITION pos;
	DIMBUF *DB=NULL;
	TCHAR M[10];	
	ads_point lpt;

	switch (mode) {
	case 0 : _tcscpy(M, _T("Hor")); break;	
	case 1 : _tcscpy(M, _T("Ver")); break;	
	case 2 : _tcscpy(M, _T("Ali")); break;	
	}
//	VarSetShort("osmode", 0);
	pos = LIST.GetHeadPosition();
	bool first = true;
	//리스트에 등록된 ename들을 죄다 삭제하고....
	//새로이 만들어서 리스트에 등록한다.
	while (pos) {
		DB = LIST.GetNext(pos);
		ads_entdel(DB->ename); //ename 삭제
		perpendicular(npt, DB->ept, oblique, mode);//Point Reset
		if (first) {
			perpendicular(npt, DB->spt, oblique, mode); //Point Reset
			ads_point_set(DB->spt, lpt);
			//ads_command(RTSTR, "dim", RTSTR, M, RTPOINT, DB->spt, RTPOINT, DB->ept, 
			//		RTPOINT, pt3, RTSTR, "", RTSTR, "exit", NULL);
		} //else {
		//	ads_command(RTSTR, "dim", RTSTR, "con", 
		//		RTPOINT, DB->ept, RTSTR, "", RTSTR, "exit", RTNONE);
		//}

//-- by iknow... 2003.06.11 --//
		AcDbObjectId idTmp = DimensionMake(asPnt3d(lpt), asPnt3d(DB->ept), asPnt3d(pt3), oblique);
		double dScale = (_DimMainDlg.m_bByCpScale)?_DimMainDlg.m_dCpScale:_DimMainDlg.m_dDimscale;
		setDimensionVar(idTmp, _DimMainDlg.GetSelDimstyleId(), dScale);
//		DimensionMake(asPnt3d(lpt), asPnt3d(DB->ept), asPnt3d(pt3), oblique);
		ads_point_set(DB->ept, lpt);
		ads_entlast(DB->ename); //ename 재 등록..
		first = false;
	}
}

int _pdVar(TCHAR input[10])	
{
	TCHAR kwd[10];	
	int status;
	bool loop = true;
	double ang;
//-- by iknow... 2003.06.30 --// 
//	PD 구현상.. "직교" 는 꺼주는게 바람직 한걸로 생각됨. 각 점지정시. 높이값이 고정됨.
	VarSetShort(_T("ORTHOMODE"), 0);	
	//////Get Base 2 Point///////////////////////
	ads_point pt1, pt2;
//	VarSetShort("osmode", 1);	// end point - blocked by lado
	int osmode; // added by lado
	VarGetShort(_T("osmode"), osmode); // added by lado	

	status = GetPoint(NULL, _T("\n시작점: "), pt1);	
	if (status != RTNORM) return 0;	
//	input[0] = toupper(input[0]);//?
	//현재 드로잉 모드와 맞지 않으면 에러 메세지를 보내
	//프로그램의 오류를 막는다.
	do {
	//	VarSetShort("osmode", 1);	// end point - blocked by lado
		status = GetPoint(pt1, _T("\n다음점: "), pt2);	
		if (status != RTNORM) return 0;
		if (!memcmp(pt1, pt2, sizeof(ads_point))) 
			ads_printf(_T("\n<*WARNING*> 찍은점이 일치합니다."));	
		else {
			ang = RTD(ads_angle(pt1, pt2));
			switch (input[0]) {
			case _T('H') : //Hor	
				if (ang == 90 || ang == 270) {
					ads_printf(_T("\n<*WARNING*> 두점의 각도가 수직입니다. 현재 모드는 [수평 치수선]입니다."));
					continue;
				}
				break;
			case _T('V') : //Ver	
				if (ang == 0 || ang == 180 || ang == 360) {
					ads_printf(_T("\n<*WARNING*> 두점의 각도가 수평입니다. 현재 모드는 [수직 치수선]입니다."));
					continue;
				}
				break;
			}
			loop = false;
		}
	} while (loop);
	/////////////////////////////////////////////////
//	VarSetShort("osmode", 0);
	ads_point pt3;
	status = GetPoint(pt1, _T("\n위치: "), pt3);	
	if (status != RTNORM) return 0; //cancel or fail to create jig...

	//만들어진 개체와 찍은 점들의 정보들을 리스트에 쌓는다.
	CList <DIMBUF *, DIMBUF *> IDLIST;
	DIMBUF *DB=NULL;

	int mode;
	if (_tcsicmp(input, _T("H"))==0) {	
		_tcscpy(kwd, _T("Hor"));	
		mode = 0;
	} else if (_tcsicmp(input, _T("V")) == 0) {	
		_tcscpy(kwd, _T("Ver"));	
		mode = 1;
	} else {
		_tcscpy(kwd, _T("Ali"));	
		mode = 2;
	}
	double angle;
	angle = alpha90(pt1, pt2, pt3, mode); //위치 방향을 설정 - 치수보조선의 각도..
	double oblique;//Dim Line Angle (치수선이 이루는 각도...)
	oblique = RTD(angle)-90; 
	if (oblique < 0) oblique += 360;
	oblique = DTR(oblique);
	double dist, mindist;
	ads_point dimpt, tmppt, basept;

	//Mode가 2일때 pt1이 angle을 따라간다.
	perpendicular(pt1, pt3, angle, 2); //pt1과 직교하는 위치에 pt3를 생성한다.

	mindist = ads_distance(pt1, pt3); //Dim Line에서부터의 거리.. 초기화..
	
	if (_DimMainDlg.m_bBaseDraw) {	//기준점 설정이 되어 있다면...
		ads_point_set(pt3, tmppt);
		perpendicular(pt2, tmppt, angle, 2); //2번에 대한 치수선의 직교점을 구한다.
		dist = ads_distance(pt2, tmppt); 
		if (dist < mindist) { //두번째 점이 첫점보다 위치점에 가깝다면...
			mindist = dist; //최소값을 리셋팅....
			perpendicular(pt2, pt1, oblique, 2); //2번을 기준으로 1번을 재설정.
		} else perpendicular(pt1, pt2, oblique, 2); //1번을 기준으로 2번을 재설정.
	}

	if (_DimMainDlg.m_bFixMode) {		//일정 길이라면 다시 셋팅.
		ads_polar(pt1, angle, _DimMainDlg.m_dFixLength, pt3); 
		mindist = ads_distance(pt1, pt3); //치수선의 위치가 바꼍으므로 거리 재조정.
		//2번을 기준으로 하면 오류 발생하니 주의...기준점 설정이 안되어 있을 경우임..
	}

	//Ali로 그리지는 않는다. 
	//Ali로 처음 만들어지는 경우는 AcDbAlignedDimension으로 생성이 되고
	//con으로 만들어지는 다음 개체들은 AcDbRotatedDimension까지 내려가게 된다.
	//그러므로 모든 개체를 일률적으로 맞추기 위해서 Rotate해서 그린다.
	/*if (strcmpi(kwd, "Ali") == 0) {
		ads_command(RTSTR, "DIM", RTSTR, "ro", RTREAL, RTD(oblique), 
						RTPOINT, pt1, RTPOINT, pt2,
						RTPOINT, pt3, RTSTR,"", RTSTR, "EXIT", NULL);
	} else {
		ads_command(RTSTR, "dim", RTSTR, kwd, RTPOINT, pt1, RTPOINT, pt2, 
			RTPOINT, pt3, RTSTR, "", RTSTR, "exit", NULL); //치수선 생성...
	}*/

//-- by iknow... 2003.06.11 --//
	AcDbObjectId idTmp = DimensionMake(asPnt3d(pt1), asPnt3d(pt2), asPnt3d(pt3), oblique);
	double dScale = (_DimMainDlg.m_bByCpScale)?_DimMainDlg.m_dCpScale:_DimMainDlg.m_dDimscale;
	setDimensionVar(idTmp, _DimMainDlg.GetSelDimstyleId(), dScale);
//	DimensionMake(asPnt3d(pt1), asPnt3d(pt2), asPnt3d(pt3), oblique);
	//리스트의 헤더에만 시작점이 들어간다....
	if (_DimMainDlg.m_bBaseDraw) {	//정보를 리스트에 담아 둔다.
		DB = new DIMBUF;
		ads_entlast(DB->ename);
		ads_point_set(pt1, DB->spt); //시작점...
		ads_point_set(pt2, DB->ept); //끝점....
		IDLIST.AddTail(DB);
	}
	
	int PDCOUNT = 0;
	ads_point npt, lpt;
	
	ads_point_set(pt3, dimpt); //기준선에 대한 임시 점
	ads_point_set(pt1, basept); //점들에 대한 기준 점.
	ads_point_set(pt2, lpt);
	do {
		//현재 드로잉 모드와 맞지 않으면 에러 메세지를 보내
		//프로그램의 오류를 막는다.
		loop = true;
		do {
		//	VarSetShort("osmode", 1);
//			VarSetShort("osmode", osmode); // modified by lado
			status = GetPoint(lpt, _T("\n다음점: "), npt);	
			if (status != RTNORM) break;
			if (!memcmp(lpt, npt, sizeof(ads_point))) 
				ads_printf(_T("\n<*WARNING*> 찍은점이 일치합니다."));	
			else {
				ang = RTD(ads_angle(lpt, npt));
				switch (input[0]) {
				case _T('H') : //Hor	
					if (ang == 90 || ang == 270) {
						ads_printf(_T("\n<*WARNING*> 두점의 각도가 수직입니다. 현재 모드는 [수평 치수선]입니다."));
						continue;
					}
					break;
				case _T('V') : //Ver	
					if (ang == 0 || ang == 180) {
						ads_printf(_T("\n<*WARNING*> 두점의 각도가 수평입니다. 현재 모드는 [수직 치수선]입니다."));
						continue;
					}
					break;
				}
				loop = false;
			}
		} while (loop);
		if (status == RTCAN) {
			IDLIST.RemoveAll();
			return 0;
		}
		if (status != RTNORM) break;
		////////////////////////////////////////////////////////////////////////////
		PDCOUNT++;
		//같은 선상의 점으로 만든다. (최소 거리로)
		if (_DimMainDlg.m_bBaseDraw) {	
			ads_point_set(npt, tmppt);
			perpendicular(dimpt, tmppt, oblique, 2);
			dist = ads_distance(npt, tmppt); //Dim Line에서부터의 거리
			if (dist < mindist) { //치수선의 위치와 간격이 좁아진다면.....
				mindist = dist;
				//////////길이가 일정하게 고정되어 있다면..
				//        DimLinePoint 위치를 다시 구한다...//////////////
				if (_DimMainDlg.m_bFixMode) {
					ads_polar(npt, angle, _DimMainDlg.m_dFixLength, pt3);
					mindist = ads_distance(npt, pt3);
					ads_point_set(pt3, dimpt);
				}
				//////////////////////////////////////////////////////////
				PointPositionCheck(mode, oblique, npt, pt3, IDLIST); //새로이 교정
				ads_point_set(npt, basept); //교정 과정에서 npt가 기준이므로.. 재설정.
			} else perpendicular(basept, npt, oblique, 2);
			perpendicular(basept, lpt, oblique, 2);
		}
//-- by iknow... 2003.06.11 --//
		AcDbObjectId idTmp = DimensionMake(asPnt3d(lpt), asPnt3d(npt), asPnt3d(pt3), oblique);
		double dScale = (_DimMainDlg.m_bByCpScale)?_DimMainDlg.m_dCpScale:_DimMainDlg.m_dDimscale;
		setDimensionVar(idTmp, _DimMainDlg.GetSelDimstyleId(), dScale);
//		DimensionMake(asPnt3d(lpt), asPnt3d(npt), asPnt3d(pt3), oblique);
		//ads_command(RTSTR, "dim", RTSTR, "con", 
		//	RTPOINT, npt, RTSTR, "", RTSTR, "exit", RTNONE);
		ads_point_set(npt, lpt);
		if (_DimMainDlg.m_bBaseDraw) {
			DB = new DIMBUF;
			ads_entlast(DB->ename);
			ads_point_set(npt, DB->ept);
			IDLIST.AddTail(DB);
		}
	} while (status == RTNORM);
	if (_DimMainDlg.m_bBaseDraw) {
		DB = IDLIST.GetHead();
		ads_point_set(DB->spt, pt1);
	}
	IDLIST.RemoveAll();

	VarSetShort(_T("osmode"), 0);	
	//Dimension이 하나밖에 안그려졌다면, 합산은 하지 않고 빠져나간다.
	if (!PDCOUNT) return 1; //One Dimension Drawed.......

	ads_initget(0, _T("Yes No"));	
	TCHAR answer[10];	
	int success = ads_getkword(_T("\n합산을 하시겠습니까 ? <예(Y)>/아니오(N): "), answer);	
	if(success == RTCAN) return 0;
	if(success != RTNORM) _tcscpy(answer, _T("Yes"));	
	
	if(_tcsicmp(answer, _T("Yes")) == 0) {	
//-- by iknow... 2003.05.15 --//		환경변수를 대화상자 설정값으로 변경.
//		struct resbuf cu_dsc, cu_dli;
//		ads_getvar("DIMSCALE",  &cu_dsc);
//		ads_getvar("DIMDLI",  &cu_dli);

//-- by iknow... 2003.06.11 --//
		double dli = _DimMainDlg.m_dDimdli;
		dli *= (_DimMainDlg.m_bByCpScale)?_DimMainDlg.m_dCpScale:_DimMainDlg.m_dDimscale;
//		double dli = cu_dsc.resval.rreal * cu_dli.resval.rreal;
		ads_polar(pt3, angle, dli, pt3); //설정된 치수 간격만큼 위치 이동...

		// 누적 치수 기입 부분..
		/*if (strcmpi(kwd, "Ali")) {
			ads_command(RTSTR, "DIM", RTSTR, kwd, RTPOINT, pt1, RTPOINT, npt,
						RTPOINT, pt3, RTSTR, "", RTSTR, "EXIT", RTNONE);
		} else { //"ro" ==> rotate
			ads_command(RTSTR, "DIM", RTSTR, "ro", RTREAL, RTD(oblique), 
						RTPOINT, pt1, RTPOINT, npt,
						RTPOINT, pt3, RTSTR,"", RTSTR, "EXIT", NULL);
		}*/
//-- by iknow... 2003.06.11 --//
		AcDbObjectId idTmp = DimensionMake(asPnt3d(pt1), asPnt3d(npt), asPnt3d(pt3), oblique);
		double dScale = (_DimMainDlg.m_bByCpScale)?_DimMainDlg.m_dCpScale:_DimMainDlg.m_dDimscale;
		setDimensionVar(idTmp, _DimMainDlg.GetSelDimstyleId(), dScale);
//		DimensionMake(asPnt3d(pt1), asPnt3d(npt), asPnt3d(pt3), oblique);
	}
	return 1;
}

//ads_entlast로 개체를 가져와서 선택 변수에 쌓아서...
//이 ads_name을 가지고 ARX 함수를 이용하여 DIMENSION 개체를 만들고
//그 개체로 dimlinepoint와 oblique를 이용하여,
//wd에서 했던 방법으로 최소 거리를 구하고,
//새로운 xline1point와 xline2point를 설정한다.
//이때 일정 길이가 셋팅되어 있으면 이 또한 반영하여
//새로이 dimlinepoint를 구한다.
int PD()
{
	///////START//////////////////////////////////
	static TCHAR kwdOld[10]; // added by lado	
	TCHAR ddpmt[80], kwd[10];	
	int status;
	ads_printf(_T("\n>> Point Dimension Draw..."));	

/*	strcpy(ddpmt,"\n수평(H)/수직(V)/<경사(A)>: ");
	ads_initget(0, "H V A");
	status = ads_getkword(ddpmt, kwd);
	switch (status) {
	case RTCAN  : return 0;
	case RTNORM : break;
	default : strcpy(kwd, "A"); break; 
	}
*/	
	// begin-lado
	if (_tcsicmp(kwdOld, _T("H"))==0) _tcscpy(ddpmt, _T("\n<수평(H)>/수직(V)/경사(A): "));	
	else if (_tcsicmp(kwdOld, _T("V"))==0) _tcscpy(ddpmt, _T("\n수평(H)/<수직(V)>/경사(A): "));	
	else if (_tcsicmp(kwdOld, _T("A"))==0) _tcscpy(ddpmt, _T("\n수평(H)/수직(V)/<경사(A)>: "));	
	else { _tcscpy(kwdOld, _T("A")); _tcscpy(ddpmt, _T("\n수평(H)/수직(V)/<경사(A)>: ")); }	

	ads_initget(0, _T("H V A"));	
	status = ads_getkword(ddpmt, kwd);
	switch (status) {
	case RTERROR : 
	case RTCAN  : return 0;
	case RTNORM : _tcscpy(kwdOld, kwd); break;	
	default : _tcscpy(kwd, kwdOld); break;	
	}
	// end-lado - modified by lado

	return _pdVar(kwd);
}