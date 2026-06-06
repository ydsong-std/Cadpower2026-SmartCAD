#include "stdafx.h"
#include "aced.h"
#include "wmod.h"

//#include "cvar.h"

//#include "cadMath.h"
#include "adsdlg.h"

//#include "common.h"

//#include "CpOsMode.h"



//Global Variable
double g_CapDist = 100.0;

void UnitDifferentWallProcess(AcDbObjectId L, AcDbObjectId BL1, 
			   AcDbObjectId BL2, ads_point pt1, ads_point pt2, 
			   BOOL BASEWALL, AcDbObjectId& objId)
{
	//Type 별로 작업을 하기 위한 구분 코드
	BOOL WALLIN;
	AcGePoint3d spt, ept;
	if (!getPointOfLine(spt, ept, L)) return;
	if (ptInArea(spt, asPnt3d(pt1), asPnt3d(pt2)) 
		|| ptInArea(ept, asPnt3d(pt1), asPnt3d(pt2))) WALLIN = TRUE;
	else WALLIN = FALSE;

	if (!WALLIN && BASEWALL) return; //기준 벽체 이고 포함되는 점이 없다면 되돌린다.

	int status;
	AcGePoint3d spt1, ept1, spt2, ept2, ipt1, ipt2, tpt;
	getPointOfLine(spt1, ept1, L);
	getPointOfLine(spt2, ept2, BL1);
	status = ads_inters(asDblArray(spt1), asDblArray(ept1), asDblArray(spt2),
		asDblArray(ept2), 0, asDblArray(ipt1));
	if (status != RTNORM) return;
	getPointOfLine(spt2, ept2, BL2);
	status = ads_inters(asDblArray(spt1), asDblArray(ept1), asDblArray(spt2),
		asDblArray(ept2), 0, asDblArray(ipt2));
	if (status != RTNORM) return;

	if (ptInArea(spt1, asPnt3d(pt1), asPnt3d(pt2)))
		spt = ept1;
	else if (ptInArea(ept1, asPnt3d(pt1), asPnt3d(pt2)))
		spt = spt1;
	
	//ipt1이 가까운 교점으로 인식되도록 바꾼다.
	double dist1, dist2;
	dist1 = spt.distanceTo(ipt1);
	dist2 = spt.distanceTo(ipt2);
	if (dist1 > dist2) {
		tpt = ipt1;
		ipt1 = ipt2;
		ipt2 = tpt;
	}

	//기준 벽체라면 먼거리의 교점을 취하고
	//아니라면 가까운 거리의 교점을 취한다.
	AcDbEntity *pEnt=NULL;
	acdbOpenObject(pEnt, L, AcDb::kForWrite);
	AcDbLine *pLine = AcDbLine::cast(pEnt);
	pLine->setStartPoint(spt);
	if (BASEWALL) pLine->setEndPoint(ipt2);
	else pLine->setEndPoint(ipt1);
	if (!WALLIN) { //벽체 선은 두선으로 분리가 된다.
		AcDbLine *nLine = new AcDbLine(ept, ipt2);
		nLine->setNormal(pLine->normal());
		nLine->setLayer(pLine->layer());
		nLine->setColorIndex(pLine->colorIndex());
		postToDb(nLine, objId);
	}
	pLine->close();

	return;
}

//선들을 줄인다.
//////////////NOTE/////////////////////////////////////////////////////
//선 정리시 간격만큼 줄이다 보면 영역상에서 벗어나는 경우가 생김.
//그 경우에도 영역에 가까운 점을 줄이도록 유도해야 함.
///////////////////////////////////////////////////////////////////////
void _NarrowWall(AcDbObjectId bID, LINELIST *Wall, 
				 ads_point pt1, ads_point pt2, double dist)
{
	AcGePoint3d spt, ept, spt1, ept1;
	AcGePoint3d bpt; //base Point
	AcDbObjectId objId;
	POSITION POS = Wall->GetHeadPosition();
	objId = Wall->GetHead();
	if (!objId) return;
	getPointOfLine(spt1, ept1, bID);
	BOOL NotIn = FALSE; //영역안에 점이 포함되지 않을 경우에 대한 처리
	double dist1, dist2;
	if (!ptInArea(spt1, asPnt3d(pt1), asPnt3d(pt2)) 
		&& !ptInArea(ept1, asPnt3d(pt1), asPnt3d(pt2))) {
		NotIn = TRUE;
		dist1 = spt1.distanceTo(asPnt3d(pt1));
		dist2 = ept1.distanceTo(asPnt3d(pt1));
	}
	//Fin* Layer에서 떨어지는 거리에 해당하는 부분에 가상의 선을 생성한다.
	double radian;
	if (ptInArea(spt1, asPnt3d(pt1), asPnt3d(pt2)) || 
		(NotIn && dist1 < dist2)) {
		radian = ads_angle(asDblArray(spt1), asDblArray(ept1));
		AcGePoint3d opt;//Offset Point
		ads_polar(asDblArray(spt1), radian, dist, asDblArray(opt));
		spt1 = opt;
	} else {
		radian = ads_angle(asDblArray(ept1), asDblArray(spt1));
		AcGePoint3d opt;
		ads_polar(asDblArray(ept1), radian, dist, asDblArray(opt));
		spt1 = opt;
	}
	radian += PI/2; //+90도
	ads_polar(asDblArray(spt1), radian, 1000, asDblArray(ept1));

	//위에서 생성된 가상의 선과 교점을 구해서 포함되는 점을 바꾼다.
	while (POS) {
		objId = Wall->GetNext(POS);
		if (!getPointOfLine(spt, ept, objId)) continue;
		AcGePoint3d ipt; //intersection point
		ads_inters(asDblArray(spt), asDblArray(ept), asDblArray(spt1), 
			asDblArray(ept1), 0, asDblArray(ipt));
		if (ptInArea(spt, asPnt3d(pt1), asPnt3d(pt2)) ||
			(NotIn && dist1 < dist2)) 
			setPointToLine(ipt, ept, objId);
		else setPointToLine(spt, ipt, objId);
	}
}

void _ConnectLine(AcDbObjectId id1, AcDbObjectId id2, ads_point pt1, ads_point pt2)
{
	AcGePoint3d spt, ept, spt1, ept1, spt2, ept2;
	BOOL NotIn1 = FALSE, NotIn2 = FALSE; //영역안에 점이 포함되지 않을 경우에 대한 처리
	double dist11, dist12, dist21, dist22;

	if (!getPointOfLine(spt1, ept1, id1)) return;
	if (!ptInArea(spt1, asPnt3d(pt1), asPnt3d(pt2)) 
		&& !ptInArea(ept1, asPnt3d(pt1), asPnt3d(pt2))) {
		NotIn1 = TRUE;
		dist11 = spt1.distanceTo(asPnt3d(pt1));
		dist12 = ept1.distanceTo(asPnt3d(pt1));
	}
	if (!getPointOfLine(spt2, ept2, id2)) return;
	if (!ptInArea(spt2, asPnt3d(pt1), asPnt3d(pt2)) 
		&& !ptInArea(ept2, asPnt3d(pt1), asPnt3d(pt2))) {
		NotIn2 = TRUE;
		dist21 = spt2.distanceTo(asPnt3d(pt1));
		dist22 = ept2.distanceTo(asPnt3d(pt1));
	}
	
	if (ptInArea(spt1, asPnt3d(pt1), asPnt3d(pt2))
		|| (NotIn1 && dist11 < dist12))
		spt = spt1;
	else spt = ept1;
	if (ptInArea(spt2, asPnt3d(pt1), asPnt3d(pt2)) 
		|| (NotIn2 && dist21 < dist22))
		ept = spt2;
	else ept = ept2;
	//새로운 개체 생성
	AcDbEntity *pEnt=NULL;
	acdbOpenObject(pEnt, id1, AcDb::kForRead); //error 검색할 필요 없음
	AcDbLine *pLine = new AcDbLine(spt, ept);
	pLine->setColorIndex(pEnt->colorIndex());
	pLine->setLayer(pEnt->layer());
	postToDb(pLine);
	pEnt->close();
}

void _WallBaseCap(LINELIST *Wall, ads_point pt1, ads_point pt2)
{
	if (!Wall->GetCount()) return;

	CList<_LINE*,_LINE*> LIST; //Cap을 씌우기 의한 목록 구조체
	POSITION POS;
	_LINE *L=NULL;
	AcDbObjectId objId;
	//목록 초기화
	POS = Wall->GetHeadPosition();
	while (POS) {
		objId = Wall->GetNext(POS);
		L = new _LINE;
		L->objId = objId;
		L->code = 0; //this will use cap code.
		LIST.AddTail(L);
	}
	int capCode = 0, findCode;
	POSITION bPOS, aPOS;
	AcDbObjectId layerId1, layerId2, capId1, capId2;
	POS = LIST.GetHeadPosition();
	_LINE *L1=NULL, *L2=NULL;
	while (POS) {
		//1.Step 같은 레이어 두개를 찾는다
		bPOS = POS;
		L1 = LIST.GetNext(POS);
		aPOS = POS;
		if (L1->code) continue; //코드가 주어진 것은 이미 Cap 작업을 진행한 개체이다.
		layerId1 = getLayerId(L1->objId);
		while (aPOS) {
			L2 = LIST.GetNext(aPOS);
			layerId2 = getLayerId(L2->objId);
			if (layerId1 == layerId2) break;
		}
		if (layerId1 != layerId2) continue;
		//2.Step Cap이 씌워져 있는지 찾는다. 있다면 해당 Id를 구한다
		capId1 = capId2 = 0;
		findCode = 0;
		while (bPOS) {
			L = LIST.GetPrev(bPOS);
			if (L->code) {
				capId1 = L->objId;
				findCode = L->code;
				break;
			}
		}
		while (aPOS) {
			L = LIST.GetNext(aPOS);
			if (L->code && L->code == findCode) {
				capId2 = L->objId;
				break;
			}
		}
		
		//3.Step Cap을 씌운다.
		if (capId1 && capId2) { //cap이 씌워져 있다면 먼저 현재 개체를 거리만큼 줄인다
			LINELIST W;
			W.append(L1->objId);
			W.append(L2->objId);
			_NarrowWall(capId1, &W, pt1, pt2, g_CapDist);
		} else if (capId1) { //반대쪽으로 코드를 찾지 못했다면 동등 레벨로 보면 된다.
			LINELIST W;
			W.append(L1->objId);
			W.append(L2->objId);
			_NarrowWall(capId1, &W, pt1, pt2, 0);
		} else if (capId2) {
			LINELIST W;
			W.append(L1->objId);
			W.append(L2->objId);
			_NarrowWall(capId2, &W, pt1, pt2, 0);
		}

		_ConnectLine(L1->objId, L2->objId, pt1, pt2);
		L1->code = L2->code = ++capCode;
	}

	//제거
	while (LIST.GetCount()) {
		L = LIST.RemoveHead();
		delete L;
	}
}

/***************************WOT*******************************************************/
//checkWOT : 개구부가 들어갈 수 있는지 여부를 판정하는 함수
//Input Data 
//	LIST : 벽체들에 대한 정보가 들어 있다.
//	pt : 기준 점이다.
//  bW : 벽 끝을 기준으로 하는지에 대한 boolean 값
//  DIST : 벽 끝에서의 거리
//  Width : 개구부 너비
//Output Data
//  RAD : 한쪽 방향으로 생길 경우 그 생성 각도
//Return Value
//  개구부가 생길수 있는 갯수
int checkWOT(LINELIST& LIST, ads_point& pt, BOOL bW, double Dist,
		double Width, double& RAD)
{
	//특정한 기준점에 대해서 벽 끝 설정 여부와 관계없이 작업하기 위해서
	//기준점을 새롭게 설정한다.
	AcGePoint3d spt, ept, bpt;
	ads_point ppt;
	if (!getPointOfLine(spt, ept, LIST.GetHead())) return 0;
	ads_point_set(pt, ppt);
	perpendicular(asDblArray(spt), asDblArray(ept), ppt);
	double d1, d2, baseWidth;
	if (bW) { //벽 끝이 설정되었다면 해당 벽체의 끝점을 설정한다.
		d1 = spt.distanceTo(asPnt3d(ppt));
		d2 = ept.distanceTo(asPnt3d(ppt));
		if (d1 < d2) bpt = spt;
		else bpt = ept;
		baseWidth = Dist + Width;
	} else {//설정되지 않았다면 ppt가 바로 기준점이 된다.
		bpt = asPnt3d(ppt);
		baseWidth = Width;
	}
	ads_point_set(asDblArray(bpt), pt);
	//양방향이 가능한지 검토한다.
	int direction=0;
	double radian;
	BOOL FIRST = TRUE;
	POSITION POS = LIST.GetHeadPosition();
	while (POS) {
		if (!getPointOfLine(spt, ept, LIST.GetNext(POS))) return 0;
		ads_point_set(asDblArray(bpt), ppt);
		perpendicular(asDblArray(spt), asDblArray(ept), ppt);
		d1 = spt.distanceTo(asPnt3d(ppt));
		d2 = ept.distanceTo(asPnt3d(ppt));
		if (d1 < baseWidth && d2 < baseWidth) {
			return 0;
		} else if (d1 > baseWidth && d2 > baseWidth) {
			if (direction != 1) direction = 2; //이미 한방향이 검색되었으면 한방향으로만 간다
		} else { //한방향인 경우 각도가 일정한지 검색
			if (d1 > baseWidth && d2 < baseWidth) {
				radian = ads_angle(ppt, asDblArray(spt));
			} 
			if (d1 < baseWidth && d2 > baseWidth) { 
				radian = ads_angle(ppt, asDblArray(ept));
			}
			normalizeRadian(radian);
			if (FIRST) { //처음으로 발견.. 초기화
				FIRST = FALSE;
				RAD = radian;
			} else {
				//각도가 같지 않을 경우 작업 불가
				if (radian > (RAD + PI/18) || radian < (RAD - PI/18)) 
					return 0;
			}
			direction = 1;
		} 
	}
	return direction;
}

//previewWOT : 개구부에 대한 미리보기 기능을 제공하며 선택된 영역의 좌표를 리턴한다
//Input Data 
//	LIST : 벽체들에 대한 정보가 들어 있다.
//	pt : 기준 점이다.
//  bW : 벽 끝을 기준으로 하는지에 대한 boolean 값
//  DIST : 벽 끝에서의 거리
//  Width : 개구부 너비
//  RAD : 한쪽 방향으로 생길 경우 그 생성 각도
//Return Value
//  개구부가 생기는 위치의 점 정보들.
//  0 - 1 && 2 - 3이 벽체가 잘려지는 경계선들이다.
AcGePoint3dArray previewWOT(LINELIST& LIST, ads_point bpt, BOOL bW, 
							double Dist, double Width, double RAD, int direction)
{
	AcGePoint3dArray ptArr1, ptArr2;
	AcGePoint3d spt, ept, spt1, ept1, spt2, ept2;
	ads_point ppt1, ppt2, pt1, pt2;
	double d1, d2, baseWidth;
	if (bW) //벽 끝이 설정되었다면 해당 벽체의 끝점을 설정한다.
		baseWidth = Dist + Width;
	else //설정되지 않았다면 ppt가 바로 기준점이 된다.
		baseWidth = Width;
	//벽체 양끝선에 대한 기본 두점을 구한다.
	ads_point_set(bpt, ppt1);
	ads_point_set(bpt, ppt2);
	if (!getPointOfLine(spt1, ept1, LIST.GetHead())) return ptArr1;
	perpendicular(asDblArray(spt1), asDblArray(ept1), ppt1);
	if (!getPointOfLine(spt2, ept2, LIST.GetTail())) return ptArr1;
	perpendicular(asDblArray(spt2), asDblArray(ept2), ppt2);
	
	//기본 두점을 기준으로 양쪽으로 조금 더 늘인다
	double radian = ads_angle(ppt2, ppt1);
	double dist = ads_distance(ppt1, ppt2);
	ads_polar(ppt1, radian, dist/5, pt1);
	radian = ads_angle(ppt1, ppt2);
	ads_polar(ppt2, radian, dist/5, pt2);

	AcDbObjectIdArray idArr;
	AcDbObjectId objId;
	//기준선 정보 저장
	spt = asPnt3d(pt1);
	ept = asPnt3d(pt2);
	
	//기준 문자 출력
	ads_point ipt1, ipt2;
	double baseRadian = ads_angle(pt2, pt1);
	double viewSize;
	VarGetReal(_T("VIEWSIZE"), viewSize); 
	double height = viewSize/80;
	ads_polar(pt1, baseRadian, height/2*3, ipt1);
	objId = printText(ipt1, _T("B"), 1); 
	idArr.append(objId);

	//절단되는 부분 사각 영역으로 표현
	//사각 영역 추출
	if (bW) {
		ads_polar(ppt1, RAD, Dist, pt1);
		ptArr1.append(asPnt3d(pt1));
		ads_polar(ppt2, RAD, Dist, pt2);
		ptArr1.append(asPnt3d(pt2));

		ads_polar(pt1, RAD, Width, pt1);
		ptArr1.append(asPnt3d(pt1));
		ads_polar(pt2, RAD, Width, pt2);
		ptArr1.append(asPnt3d(pt2));
	} else {
		ptArr1.append(asPnt3d(ppt1));
		ptArr1.append(asPnt3d(ppt2));
		if (direction == 1) {
			ads_polar(ppt1, RAD, Width, pt1);
			ptArr1.append(asPnt3d(pt1));
			ads_polar(ppt2, RAD, Width, pt1);
			ptArr1.append(asPnt3d(pt1));
		} else {
			ptArr2 = ptArr1;
			
			radian = ads_angle(ppt1, asDblArray(spt1));
			ads_polar(ppt1, radian, Width, pt1);
			ptArr1.append(asPnt3d(pt1));
			ads_polar(ppt1, radian+PI, Width, pt1);
			ptArr2.append(asPnt3d(pt1));
			
			//radian = ads_angle(ppt2, asDblArray(spt2));
			ads_polar(ppt2, radian, Width, pt1);
			ptArr1.append(asPnt3d(pt1));
			ads_polar(ppt2, radian+PI, Width, pt1);
			ptArr2.append(asPnt3d(pt1));
		}
	}
	//사각 Solid 생성	
	AcDbSolid *pSolid1=NULL, *pSolid2=NULL;
	pSolid1 = new AcDbSolid(ptArr1[0], ptArr1[1], ptArr1[2], ptArr1[3]);
	pSolid1->setColorIndex(2);
	pSolid1->setLayer(_T("0")); 
	postToDb(pSolid1, objId);
	idArr.append(objId);
	//첫번째 개체에 대한 문자 출력
	ads_point_set(asDblArray((asVec3d(asDblArray(ptArr1[0]))+asVec3d(asDblArray(ptArr1[3])))/2), ipt1);
	objId = printText(ipt1, _T("1"), 5); 
	idArr.append(objId);
	if (direction == 2) {
		pSolid2 = new AcDbSolid(ptArr2[0], ptArr2[1], ptArr2[2], ptArr2[3]);
		pSolid2->setColorIndex(2);
		pSolid2->setLayer(_T("0")); 
		postToDb(pSolid2, objId);
		idArr.append(objId);
		//두번째 개체에 대한 문자 출력
		ads_point_set(asDblArray((asVec3d(asDblArray(ptArr2[0]))+asVec3d(asDblArray(ptArr2[3])))/2), ipt2);
		objId = printText(ipt2, _T("2"), 5); 
		idArr.append(objId);
	} 
	//기준선 생성 : 기준선이 Preview 개체보다 위에 생성되게 하기 위해서 후에 만듬
	AcDbLine *pLine = new AcDbLine(spt, ept);
	pLine->setColorIndex(1);
	pLine->setLayer(_T("0")); 
	postToDb(pLine, objId);
	idArr.append(objId);

	//선택
	int select = 0;
	if (direction == 2) {
		while (1) {
			ads_initget(0, _T("1 2")); 
//-- by iknow... 2004.11.22 --//
			int res = GetPoint(asDblArray(spt), _T("\n선택(1)/선택(2)/<방향>: "), pt1); 
//			int res = ads_getpoint(asDblArray(spt), "\n선택(1)/선택(2)/<방향>: ", pt1);
			if (res == RTCAN) break;
			TCHAR kwd[3]; 
			if (res == RTKWORD && ads_getinput(kwd) == RTNORM) {
				if (kwd[0] == _T('1')) { 
					select = 1;
					break;
				} else if (kwd[0] == _T('2')) { 
					select = 2;
					break;
				}
			}
			if (res == RTNORM) {
				d1 = ads_distance(ipt1, pt1);
				d2 = ads_distance(ipt2, pt1);
				if (d1 < d2) select = 1;
				else select = 2;
				break;
			}
		}
	} else select = 1;
	if (select == 2) ptArr1 = ptArr2;
	if (select == 0) {
		while (ptArr1.length()) ptArr1.removeFirst();
	}
	//preview 개체들 모두 삭제
	while (idArr.length()) {
		ads_name ename;
		acdbGetAdsName(ename, idArr[0]);
		idArr.removeFirst();
		ads_entdel(ename);
	}
	return ptArr1;
}

ads_real WOT_GetWallAngle(ads_point pt)
{
	short chk=0;
	long i=0,sslen=0;
	TCHAR Col[100],Fin[100],Wal[100]; 
	ads_real ang=-0.0001;
	ads_point spt,ept,mpt;
	ads_name ssgrp,ssname;
	struct resbuf *ebuf,*rb;
	CString LAYER;

//-- by iknow... 2004.04.23 --//
	CpOsMode::GetPtr()->addMask(CpOsMode::kMODEOFF);

	/*
	//strcpy(Col,setlayer("C02")); 
	setlayer(_T("C02"), Col); // modified by lado    
	//strcpy(Fin,setlayer("C12"));
	setlayer(_T("C12"), Fin); // modified by lado    
	//strcpy(Wal,setlayer("C05"));
	setlayer(_T("C05"), Wal); // modified by lado    
	*/
	//-- ryu modify start...2007/10/30
	Check_Layer(_T("C02"), Col);	LAYER= Col;
	setLayer(LAYER);
	Check_Layer(_T("C12"), Fin);	LAYER= Fin;
	setLayer(LAYER);
	Check_Layer(_T("C05"), Wal);	LAYER= Wal;
	setLayer(LAYER);
	//-- ryu modify start...2007/10/30

	if(ads_ssget(_T("C"),pt,pt,NULL,ssgrp)==RTNORM) 
	{
		ads_sslength(ssgrp, (Adesk::Int32*)&sslen);
		for(i=0L;i<sslen;i++)
		{
			if(chk) break;
			ads_ssname(ssgrp,i,ssname);
			ebuf=ads_entget(ssname);
			rb=assoc(ebuf,8);
			if(_tcscmp(rb->resval.rstring,Col)==0 || _tcscmp(rb->resval.rstring,Fin)==0){	 			
				rb=assoc(ebuf,10); ads_point_set(rb->resval.rpoint,spt);
				rb=assoc(ebuf,11); ads_point_set(rb->resval.rpoint,ept);
				chk=1;
			}
			ads_relrb(ebuf);
		}
		ads_ssfree(ssgrp);

		ads_polar(spt,ang,ads_distance(spt,ept)/2,mpt);
		if(ads_distance(spt,pt)<ads_distance(spt,mpt))
		{
			ang=ads_angle(spt,ept);
		}
		else
		{
			ang=ads_angle(ept,spt);
		}

	}
	else
	{
		//ads_printf("\n>> Select correct wall line..");
		ads_printf(_T("\n<*ERROR*> 벽체를 정확하게 선택하세요.")); 
		return -1;
	}
	
	return ang;
}
/***************************End WOT***************************************************/

/***************************Begin WallSection****************************************/
//벽체선을 분리된 형태대로 나누어 준다.(정확한 벽체 정리를 위해서)
//입력값 
//     LIST : 합쳐진 상태의 기존의 벽체 
//     pt   : 기준점
//되돌리는 값
//     nLIST: 새로이 구축되어 나가는 새로운 벽체
void _WallSection(LINELIST& LIST, LINELIST& nLIST, ads_point pt)
{
	AcDbObjectId objId;
	AcGePoint3d spt, ept;
	ads_point ppt;

	POSITION POS = LIST.GetHeadPosition(), bPOS;
	while (POS) {
		bPOS = POS;
		objId = LIST.GetNext(POS);
		if (!getPointOfLine(spt, ept, objId)) continue;
		ads_point_set(pt, ppt);
		perpendicular(asDblArray(spt), asDblArray(ept), ppt);
		if (spt.isEqualTo(asPnt3d(ppt)) == Adesk::kTrue
			|| ept.isEqualTo(asPnt3d(ppt)) == Adesk::kTrue) continue;
		nLIST.append(objId);
		LIST.RemoveAt(bPOS);
	}
}
