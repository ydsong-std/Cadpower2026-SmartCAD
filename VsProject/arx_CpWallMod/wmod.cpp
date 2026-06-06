#include "stdafx.h"
#include "wmod.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "cvar.h"

//Global Variable
BOOL g_WallDifferent = FALSE;
int g_BaseWall;
double g_CapDist = 100.0;

void WallLayerClear(ads_point pt1, ads_point pt2)
{
	ads_name set;
	BOOL isOK = getWallEntities(pt1, pt2, _T("W\0"), set); 
	if (!isOK) return;
	long count = 0;
	if (ads_sslength(set, (int32_t*)&count) == RTNORM && count) 
		ads_command(RTSTR, _T("_erase"), RTPICKS, set, RTSTR, _T(""), 0); 
	else ads_ssfree(set);
}

/***************************************************************************************/
/****************************** 벽체 정리(Cross & T & Corner) **************************/
//교차로나 T형 혹은 코너형인 경우에 대해서 기본적인 형태로 연결 작업을 한다.
/*
정리 규칙 
1. 마감선은 모든선에 대해서 교점을 구하고 해당 교점에 대해서 선 분할을 한다.
2. 마감선 이외의 선은 해당 레이어에 대해서만 교점을 구해서 선 분할을 한다.
3. 분할이 가능한 선은 추출되어서 분할이 되고 분할된 두 선은 다시 추가된다.
  */
void SameWallConnect(ads_point pt1, ads_point pt2)
{
	POSITION POS;
	LINELIST* Wall1=NULL, *Wall2=NULL;

	POS = g_WallList.GetHeadPosition();
	if (POS) Wall1 = g_WallList.GetNext(POS);
	if (POS) Wall2 = g_WallList.GetNext(POS);
	if (!Wall1 || !Wall2) return;
	
	if (Wall1->GetCount() < 2 || Wall2->GetCount() < 2) return;

	//선 정렬
	Wall1->sort(pt1);
	Wall2->sort(pt1);

	//레이어 별로 외곽의 두선씩만 추출하여 작업을 직행한다.
	LINELIST LayerW1, LayerW2;
	AcDbObjectId id1, id2, id3, id4;
//1.Step Fin* Layer
	//한쪽이 Fin이 있든지 다른 벽체에는 Fin이 없든지간에 작업을 진행 하도록 한다.
	//즉, 무조건 네개의 선을 추출하고 작업을 하는건 Fin* Layer만 하도록 한다.
	UnitWallProcess(Wall1->GetHead(), Wall1->GetTail(), 
			Wall2->GetHead(), Wall2->GetTail(), pt1, pt2, FALSE);
	//Fin Layer는 목록에서 제거시킨다.
	Wall1->removeLayer(_T("FIN")); 
	Wall2->removeLayer(_T("FIN")); 
//2.Step Col* Layer
	Wall1->gatherLayer(&LayerW1, _T("COL")); 
	Wall2->gatherLayer(&LayerW2, _T("COL")); 
	while (LayerW1.GetCount() || LayerW2.GetCount()) {
		id1 = LayerW1.RemoveHead();
		id2 = LayerW1.RemoveTail();
		id3 = LayerW2.RemoveHead();
		id4 = LayerW2.RemoveTail();
		if (id1 && id2 && id3 && id4)
			UnitWallProcess(id1, id2, id3, id4, pt1, pt2, TRUE);
		else
			//다음 작업은 서로 짝이 맞지 않는 경우에 대해서 단순한 형태로 정리하기 위함
			if (id1 && id2 && Wall2->GetHead() && Wall2->GetTail()) {
			AcDbObjectId objId;
			UnitDifferentWallProcess(id1, Wall2->GetHead(), Wall2->GetTail(), 
				pt1, pt2, TRUE, objId);
			UnitDifferentWallProcess(id2, Wall2->GetHead(), Wall2->GetTail(), 
				pt1, pt2, TRUE, objId);
		} else if (id3 && id4 && Wall1->GetHead() && Wall1->GetTail()) {
			AcDbObjectId objId;
			UnitDifferentWallProcess(id3, Wall1->GetHead(), Wall1->GetTail(), 
				pt1, pt2, TRUE, objId);
			UnitDifferentWallProcess(id4, Wall1->GetHead(), Wall1->GetTail(), 
				pt1, pt2, TRUE, objId);
		}
	}
	LayerW1.removeAll();
	LayerW2.removeAll();
//3.Step Wal* Layer
	Wall1->gatherLayer(&LayerW1, _T("WAL")); 
	Wall2->gatherLayer(&LayerW2, _T("WAL")); 
	while (LayerW1.GetCount() || LayerW2.GetCount()) {
		id1 = LayerW1.RemoveHead();
		id2 = LayerW1.RemoveTail();
		id3 = LayerW2.RemoveHead();
		id4 = LayerW2.RemoveTail();
		if (id1 && id2 && id3 && id4)
			UnitWallProcess(id1, id2, id3, id4, pt1, pt2, TRUE);
		else
			//다음 작업은 서로 짝이 맞지 않는 경우에 대해서 단순한 형태로 정리하기 위함
			if (id1 && id2 && Wall2->GetHead() && Wall2->GetTail()) {
			AcDbObjectId objId;
			UnitDifferentWallProcess(id1, Wall2->GetHead(), Wall2->GetTail(), 
				pt1, pt2, TRUE, objId);
			UnitDifferentWallProcess(id2, Wall2->GetHead(), Wall2->GetTail(), 
				pt1, pt2, TRUE, objId);
		} else if (id3 && id4 && Wall1->GetHead() && Wall1->GetTail()) {
			AcDbObjectId objId;
			UnitDifferentWallProcess(id3, Wall1->GetHead(), Wall1->GetTail(), 
				pt1, pt2, TRUE, objId);
			UnitDifferentWallProcess(id4, Wall1->GetHead(), Wall1->GetTail(), 
				pt1, pt2, TRUE, objId);
		}
	}
}

void DifferentWallConnect(ads_point pt1, ads_point pt2)
{
	POSITION POS;
	LINELIST* Wall1=NULL, *Wall2=NULL;

	POS = g_WallList.GetHeadPosition();
	if (POS) Wall1 = g_WallList.GetNext(POS);
	if (POS) Wall2 = g_WallList.GetNext(POS);
	if (!Wall1 || !Wall2) return;
	
	if (Wall1->GetCount() < 2 || Wall2->GetCount() < 2) return;

	//////////////////////////////////////////////////////////////////////////
	{ //재질이 틀린 경우 잘리지 않을 벽체 선택을 한다
		int status;
		ads_name ename;
		ads_point pt;
		AcDbObjectId objId;
		BOOL noExist = TRUE;
		do {
			do {
				status = EntSel(_T("\n잘리지 않을 벽체 선택: "), ename, pt); 
				if (status == RTCAN || status == RTNONE) return;
			} while (status != RTNORM);
			acdbGetObjectId(objId, ename);
			POS = Wall1->Find(objId);
			if (POS) {
				noExist = FALSE;
				g_BaseWall = 1;
			}
			POS = Wall2->Find(objId);
			if (POS) {
				noExist = FALSE;
				g_BaseWall = 2;
			}
			if (noExist) 
				ads_printf(_T("\n<*WARNING*> 선택하신 개체는 현재 선택된 벽체 목록에 없는 개체 입니다.")); 
		} while (noExist);
	}
	/////////////////////////////////////////////////////////////////////////////////////

	//선 정렬
	Wall1->sort(pt1);
	Wall2->sort(pt1);

	AcDbObjectId id1, id2, id3, objId;
//Fin Layer는 이전과 동일한 방법으로 진행한다.
//1.Step Fin* Layer
	//한쪽이 Fin이던 다른 벽체에는 Fin이 없던간에 작업을 진행 하도록 한다.
	//즉, 무조건 네개의 선을 추출하고 작업을 하는건 Fin* Layer만 하도록 한다.
	UnitWallProcess(Wall1->GetHead(), Wall1->GetTail(), 
			Wall2->GetHead(), Wall2->GetTail(), pt1, pt2, FALSE);
	//Fin Layer는 목록에서 제거시킨다.
	Wall1->removeLayer(_T("FIN")); 
	Wall2->removeLayer(_T("FIN")); 
 
//2.Step etc Layer
	POS = Wall1->GetHeadPosition();
	id2 = Wall2->GetHead();
	id3 = Wall2->GetTail();
	while (POS) {
		id1 = Wall1->GetNext(POS);
		objId = 0;
		if (g_BaseWall == 1)
			UnitDifferentWallProcess(id1, id2, id3, pt1, pt2, TRUE, objId);
		else UnitDifferentWallProcess(id1, id2, id3, pt1, pt2, FALSE, objId);
		if (objId) Wall1->AddHead(objId);
	}
//3.Step 마무리 End Cap
	BOOL WALLIN;
	AcGePoint3d spt, ept;
	if (!getPointOfLine(spt, ept, id1)) return;
	if (ptInArea(spt, asPnt3d(pt1), asPnt3d(pt2)) 
		|| ptInArea(ept, asPnt3d(pt1), asPnt3d(pt2))) WALLIN = TRUE;
	else WALLIN = FALSE;
	if (WALLIN) {
		LINELIST nLIST;
		_WallSection(*Wall1, nLIST, pt1, pt2);
		nLIST.sort(pt1);
		_WallBaseCap(Wall1, pt1, pt2);
		_WallBaseCap(&nLIST, pt1, pt2);
	}

	POS = Wall2->GetHeadPosition();
	id2 = Wall1->GetHead();
	id3 = Wall1->GetTail();
	while (POS) {
		id1 = Wall2->GetNext(POS);
		objId = 0;
		if (g_BaseWall == 2)
			UnitDifferentWallProcess(id1, id2, id3, pt1, pt2, TRUE, objId);
		else UnitDifferentWallProcess(id1, id2, id3, pt1, pt2, FALSE, objId);
		if (objId) Wall2->AddHead(objId);
	}
	if (!getPointOfLine(spt, ept, id1)) return;
	if (ptInArea(spt, asPnt3d(pt1), asPnt3d(pt2)) 
		|| ptInArea(ept, asPnt3d(pt1), asPnt3d(pt2))) WALLIN = TRUE;
	else WALLIN = FALSE;
	if (WALLIN) {
		LINELIST nLIST;
		_WallSection(*Wall2, nLIST, pt1, pt2);
		nLIST.sort(pt1);
		_WallBaseCap(Wall2, pt1, pt2);
		_WallBaseCap(&nLIST, pt1, pt2);
	}
}

//단위 선 처리 함수
BOOL _UnitLineProcess(AcDbObjectId UL, AcDbObjectId UL1, AcDbObjectId UL2,
					  ads_point pt1, ads_point pt2)
{
	int status;
	AcGePoint3d spt1, ept1, spt2, ept2, ipt1, ipt2, spt, ept;
	getPointOfLine(spt1, ept1, UL);
	
	//점이 영역안에 존재하는 경우와 포함 안되는 경우를 고려해야 한다.
	spt = spt1;	
	ept = ept1;
	if (ptInArea(spt1, asPnt3d(pt1), asPnt3d(pt2))) {
		spt = ept1;
		ept = spt1;
	} else if (ptInArea(ept1, asPnt3d(pt1), asPnt3d(pt2))) {
		spt = spt1; //포함되지 않는 점을 기준점으로 삼는다.
		ept = ept1;
	}

	getPointOfLine(spt2, ept2, UL1);
	status = ads_inters(asDblArray(spt1), asDblArray(ept1), asDblArray(spt2),
		asDblArray(ept2), 0, asDblArray(ipt1));
	if (status != RTNORM) return FALSE;
	getPointOfLine(spt2, ept2, UL2);
	status = ads_inters(asDblArray(spt1), asDblArray(ept1), asDblArray(spt2),
		asDblArray(ept2), 0, asDblArray(ipt2));
	if (status != RTNORM) return FALSE;
	
	//거리 관계를 통해서 spt - spt2       ept - ept2를 연결하도록 유도한다.
	double dist1, dist2;
	dist1 = spt.distanceTo(ipt1);
	dist2 = spt.distanceTo(ipt2);
	if (dist1 < dist2) {
		spt2 = ipt1;
		ept2 = ipt2;
	} else {
		spt2 = ipt2;
		ept2 = ipt1;
	}

	AcDbEntity *pEnt=NULL;
	acdbOpenObject(pEnt, UL, AcDb::kForWrite);
	AcDbLine *pLine = AcDbLine::cast(pEnt);
	
	//영역에 완전히 포함되는 개체는 생성되지 않도록 함
	if (ptInArea(spt, asPnt3d(pt1), asPnt3d(pt2)) 
		&& ptInArea(spt2, asPnt3d(pt1), asPnt3d(pt2))) {
		pLine->setEndPoint(ept);
		pLine->setStartPoint(ept2);
		pLine->close();
		return TRUE;
	}
	if (ptInArea(ept, asPnt3d(pt1), asPnt3d(pt2)) 
		&& ptInArea(ept2, asPnt3d(pt1), asPnt3d(pt2))) {
		pLine->setStartPoint(spt);
		pLine->setEndPoint(spt2);
		pLine->close();
		return TRUE;
	}
	pLine->setStartPoint(spt);
	pLine->setEndPoint(spt2);
	
	AcDbLine *nLine = new AcDbLine(ept2, ept);
	nLine->setNormal(pLine->normal());
	nLine->setLayer(pLine->layer());
	nLine->setColorIndex(pLine->colorIndex());
	postToDb(nLine);
	pLine->close();

	return TRUE;
}

//한쪽 선이 포함되는 경우에 한해서 작업
BOOL _UnitLineProcess(AcDbObjectId UL1, AcDbObjectId UL2,
					  ads_point pt1, ads_point pt2)
{
	int status;
	AcGePoint3d spt1, ept1, spt2, ept2, ipt;
	getPointOfLine(spt1, ept1, UL1);
	getPointOfLine(spt2, ept2, UL2);
	status = ads_inters(asDblArray(spt1), asDblArray(ept1), asDblArray(spt2),
		asDblArray(ept2), 0, asDblArray(ipt));
	if (status != RTNORM) return FALSE;

	AcDbEntity *pEnt=NULL;
	acdbOpenObject(pEnt, UL1, AcDb::kForWrite);
	AcDbLine *pLine = AcDbLine::cast(pEnt);
	if (ptInArea(spt1, asPnt3d(pt1), asPnt3d(pt2)))
		pLine->setStartPoint(ipt);
	else pLine->setEndPoint(ipt);
	pLine->close();

	return TRUE;
}

BOOL _CheckTeeLine(AcDbObjectId L1, AcDbObjectId L2, AcDbObjectId BL,
					  ads_point pt1, ads_point pt2)
{
	int status;
	AcGePoint3d spt1, ept1, spt2, ept2, ipt1, ipt2, tpt;
	getPointOfLine(spt1, ept1, BL);
	getPointOfLine(spt2, ept2, L2);
	status = ads_inters(asDblArray(spt1), asDblArray(ept1), asDblArray(spt2),
		asDblArray(ept2), 0, asDblArray(ipt1));
	if (status != RTNORM) return FALSE;
	getPointOfLine(spt2, ept2, L1);
	status = ads_inters(asDblArray(spt1), asDblArray(ept1), asDblArray(spt2),
		asDblArray(ept2), 0, asDblArray(ipt2));
	if (status != RTNORM) return FALSE;
	if (ptInArea(spt1, asPnt3d(pt1), asPnt3d(pt2)))
		tpt = ept1;
	else if (ptInArea(ept1, asPnt3d(pt1), asPnt3d(pt2)))
		tpt = spt1;
	else return FALSE;

	//ipt1이 작업할 교점으로 인식되도록 바꾼다.
	double dist1, dist2;
	dist1 = tpt.distanceTo(ipt1);
	dist2 = tpt.distanceTo(ipt2);
	if (dist1 > dist2) {
		tpt = ipt1;
		ipt1 = ipt2;
		ipt2 = tpt;
	}
	
	BOOL isOK = FALSE;
	dist1 = distancePL(ipt1, L1);
	dist2 = distancePL(ipt2, L1);
	if (dist1 < dist2) isOK = TRUE;

	return isOK;
}

//단위 벽체 처리 함수
void UnitWallProcess(AcDbObjectId Unit11, AcDbObjectId Unit12, 
			   AcDbObjectId Unit21, AcDbObjectId Unit22,
			   ads_point pt1, ads_point pt2, BOOL FIN)
{
	//Type 별로 작업을 하기 위한 구분 코드
	BOOL U1IN, U2IN;
	AcGePoint3d spt, ept;
	if (!getPointOfLine(spt, ept, Unit11)) return;
	if (ptInArea(spt, asPnt3d(pt1), asPnt3d(pt2)) 
		|| ptInArea(ept, asPnt3d(pt1), asPnt3d(pt2))) U1IN = TRUE;
	else U1IN = FALSE;
	if (!getPointOfLine(spt, ept, Unit21)) return;
	if (ptInArea(spt, asPnt3d(pt1), asPnt3d(pt2)) 
		|| ptInArea(ept, asPnt3d(pt1), asPnt3d(pt2))) U2IN = TRUE;
	else U2IN = FALSE;

	//첫번째 벽체 ==> Cross & Tee & Corner 상황 발생
	if (isFinLayer(Unit11) || FIN) {
		if (U1IN && U2IN) {//Corner
			if (!_UnitLineProcess(Unit11, Unit21, pt1, pt2)) return;
		} else if (!U1IN && U2IN) { //T
			//T Trim이며, 자신이 잘려도 되는 개체 인지 판정을 해야 한다.
			//잘리기 위한 조건 : 포함되지 않는 쪽의 두선과 포함되는 한쪽 선을 
			//넣어서 생기는 교점 중에서 포함되는 선의 가까운 교점이 자신의 선상에 있다면
			//잘라도 된다.
			if (_CheckTeeLine(Unit11, Unit12, Unit21, pt1, pt2)) {
				if (!_UnitLineProcess(Unit11, Unit21, Unit22, pt1, pt2)) return;
			}
		} else {//Cross or T
			if (!_UnitLineProcess(Unit11, Unit21, Unit22, pt1, pt2)) return;
		}
	}
	if (isFinLayer(Unit12) || FIN) {
		if (U1IN && U2IN) {//Corner
			if (!_UnitLineProcess(Unit12, Unit22, pt1, pt2)) return;
		} else if (!U1IN && U2IN) { //T
			if (_CheckTeeLine(Unit12, Unit11, Unit21, pt1, pt2)) {
				if (!_UnitLineProcess(Unit12, Unit21, Unit22, pt1, pt2)) return;
			}
		} else {//Cross or T
			if (!_UnitLineProcess(Unit12, Unit21, Unit22, pt1, pt2)) return;
		}
	}

	//두번째 벽체 ==> Cross & Corner 상황 발생 
	// Tee는 발생하지 않는다. 작업 시작 전에 포함되는 벽체가 선행 벽체로 잡히도록 되어 있다
	if (isFinLayer(Unit21) || FIN) {
		if (U1IN && U2IN) {//Corner
			if (!_UnitLineProcess(Unit21, Unit11, pt1, pt2)) return;
		} else if (U1IN && !U2IN) { //T
			if (_CheckTeeLine(Unit21, Unit22, Unit11, pt1, pt2)) {
				if (!_UnitLineProcess(Unit21, Unit11, Unit12, pt1, pt2)) return;
			}
		} else {//Cross or T
			if (!_UnitLineProcess(Unit21, Unit11, Unit12, pt1, pt2)) return;
		}
	}
	if (isFinLayer(Unit22) || FIN) {
		if (U1IN && U2IN) {//Corner
			if (!_UnitLineProcess(Unit22, Unit12, pt1, pt2)) return;
		} else if (U1IN && !U2IN) { //T
			if (_CheckTeeLine(Unit22, Unit21, Unit11, pt1, pt2)) {
				if (!_UnitLineProcess(Unit22, Unit11, Unit12, pt1, pt2)) return;
			}
		} else {//Cross or T
			if (!_UnitLineProcess(Unit22, Unit11, Unit12, pt1, pt2)) return;
		}
	}
}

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
/************************** End 벽체 정리(Cross & T & Corner) **************************/
/***************************************************************************************/

/***************************************************************************************/
/************************* 벽체 End Cap ************************************************/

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

void WallEndCap(ads_point pt1, ads_point pt2)
{
	LINELIST* Wall=NULL;

	Wall = g_WallList.GetHead();
	if (!Wall || Wall->GetCount() < 2) return;

	//선 정렬
	Wall->sort(pt1);

	AcDbObjectId id1, id2, id3;
	//1.Step Fin* Layer
	id1 = Wall->GetHead();
	id2 = Wall->GetTail();
	//둘다 Fin Layer 라면..
	//연결을 시키고 내부의 다른 선들은 Fin과 선과의 간격 만큼 안으로 들인다.
	if (isFinLayer(id1) && isFinLayer(id2)) {
		Wall->RemoveHead();
		Wall->RemoveTail();
		id3 = Wall->GetHead();
		if (id1 && id2 && id3) {
			double dist = distanceLL(id1, id3);
			_NarrowWall(id1, Wall, pt1, pt2, dist);
		}
		//두 선(Fin)을 연결한다.
		_ConnectLine(id1, id2, pt1, pt2);
	}
	//Fin Layer는 목록에서 제거시킨다.
	Wall->removeLayer(_T("FIN")); 
	
	//2.Step 나머지 선들은 기본 정리를 한다.
	_WallBaseCap(Wall, pt1, pt2);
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
		} else if (capId1) { //둘중 하나만 찾았다면, 동등 레벨로 보고 위치를 맞춘다.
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
/************************* end 벽체 End Cap ********************************************/
/***************************************************************************************/

/****************************ConnectLine2***********************************************/
//선의 연장 및 기존의 캡 삭제
void _ConnectLine2(ads_name ename1, ads_point pt1, 
				   ads_name ename2, ads_point pt2, 
				   ads_name baseEname, ads_point pt3, int Type)
{
	AcDbObjectId ID1, ID2, BID;

	acdbGetObjectId(ID1, ename1);
	acdbGetObjectId(ID2, ename2);
	acdbGetObjectId(BID, baseEname);

	//1.Step 기존의 캡이 존재하는지 확인하고 삭제한다.
	AcGePoint3d spt1, ept1, spt2, ept2, bpt1, bpt2;
	if (!getPointOfLine(spt1, ept1, ID1)) return;
	if (!getPointOfLine(spt2, ept2, ID2)) return;
	//기준되는 두점을 구한다.
	double d1, d2;
	d1 = spt1.distanceTo(asPnt3d(pt1));
	d2 = ept1.distanceTo(asPnt3d(pt1));
	if (d1 < d2) bpt1 = spt1;
	else bpt1 = ept1;
	d1 = spt2.distanceTo(asPnt3d(pt2));
	d2 = ept2.distanceTo(asPnt3d(pt2));
	if (d1 < d2) bpt2 = spt2;
	else bpt2 = ept2;
	//두선의 간격 
	double LineDist = distanceLL(ID1, ID2); 
	/*d1 = distanceLL(ID2, BID);
	if (LineDist < d1) LineDist = d1;
	d1 = distanceLL(ID1, BID);
	if (LineDist < d1) LineDist = d1;*/

	//두선의 레이어를 획득
//	char *layer1=NULL, *layer2=NULL;
//	layer1 = getLayer(ID1);
//	layer2 = getLayer(ID2);
//	if (!layer1 || !layer2) {
//		free(layer1);	free(layer2);
//		return;
//	}
	TCHAR layer1[64] = {0}, layer2[64] = {0};
	getLayer(ID1, layer1);
	getLayer(ID2, layer2);
	if (!layer1[0] || !layer2[0]) return;

	struct resbuf *filter=NULL;
	filter = ads_buildlist(-4, _T("<or"),  
		8, layer1, 8, layer2, 
		-4, _T("or>"), 
		RTDXF0, _T("LINE"), 0); 
	free(layer1);	free(layer2);
	if (filter == NULL) return;
	ads_name ssname, ename;
	int status = ads_ssget(_T("X"), NULL, NULL, filter, ssname); 
	if (status != RTNORM) return;
	long count;
	if (ads_sslength(ssname, (Adesk::Int32*)&count) == RTNORM && count) {
		AcDbObjectId objId;
		AcGePoint3d spt, ept;
		double length;
		AcGeTol tol;
		tol.setEqualPoint(0.001);
		for (int i=0; i<count; i++) {
			ads_ssname(ssname, i, ename);
			acdbGetObjectId(objId, ename);
			if (!getPointOfLine(spt, ept, objId)) continue;
			length = spt.distanceTo(ept);
			//선의 길이가 현재 두 선분의 간격+알파보다 작다면 검토 대상
			if (length > (LineDist + 0.1)) continue;
			//한점이라도 일치하면 삭제하고 본다.
			if (spt.isEqualTo(bpt1, tol) || 
				spt.isEqualTo(bpt2, tol) || 
				ept.isEqualTo(bpt1, tol) ||
				ept.isEqualTo(bpt2, tol))
				ads_entdel(ename);
		}
	}
	//2.Step Type에 따른 작업 진행
	double baseDist;
	if (Type == 0) baseDist = 0;
	else baseDist = g_CapDist;
	AcGePoint3d spt, ept; 
	AcGePoint3d vspt, vept; //가상의 기준선
	if (!getPointOfLine(spt, ept, BID)) return;

	AcGePoint3d ipt;
	double radian;
	if (Type == 0 || Type == 1) {
		//기준선에 대해서 교점을 구하고 그 교점에서 작업선 방향으로 거리만큼 띄운
		//가상의 선을 만들어서 그 선과의 교점을 구해서 작업선을 조정한다.
		//첫번째 선 처리
		status = ads_inters(asDblArray(spt), asDblArray(ept),
		asDblArray(spt1), asDblArray(ept1), 0, asDblArray(ipt));
		if (status != RTNORM) return;
		if (spt1 == bpt1) 
			radian = ads_angle(asDblArray(spt1), asDblArray(ept1));
		else radian = ads_angle(asDblArray(ept1), asDblArray(spt1));
		ads_polar(asDblArray(ipt), radian, baseDist, asDblArray(vspt));
		ads_polar(asDblArray(vspt), radian+PI/2, 1000, asDblArray(vept));
		status = ads_inters(asDblArray(vspt), asDblArray(vept),
					asDblArray(spt1), asDblArray(ept1), 0, asDblArray(ipt));
		if (status != RTNORM) return;
		if (spt1 == bpt1) 
			setPointToLine(ipt, ept1, ID1);
		else setPointToLine(spt1, ipt, ID1);
		bpt1 = ipt;
		//두번째 선 처리
		status = ads_inters(asDblArray(spt), asDblArray(ept),
		asDblArray(spt2), asDblArray(ept2), 0, asDblArray(ipt));
		if (status != RTNORM) return;
		if (spt2 == bpt2) 
			radian = ads_angle(asDblArray(spt2), asDblArray(ept2));
		else radian = ads_angle(asDblArray(ept2), asDblArray(spt2));
		ads_polar(asDblArray(ipt), radian, baseDist, asDblArray(vspt));
		ads_polar(asDblArray(vspt), radian+PI/2, 1000, asDblArray(vept));
		status = ads_inters(asDblArray(vspt), asDblArray(vept),
					asDblArray(spt2), asDblArray(ept2), 0, asDblArray(ipt));
		if (status != RTNORM) return;
		if (spt2 == bpt2) 
			setPointToLine(ipt, ept2, ID2);
		else setPointToLine(spt2, ipt, ID2);
		bpt2 = ipt;
		//bpt1 - bpt2를 잇는 새로운 선 생성
		AcDbLine *pEnt=NULL, *pLine=NULL, *pNewLine=NULL;
		acdbOpenObject(pEnt, ID1, AcDb::kForRead);
		pLine = AcDbLine::cast(pEnt);
		pNewLine = new AcDbLine(bpt1, bpt2);
		pNewLine->setNormal(pLine->normal());
		pNewLine->setLayer(pLine->layer());
		pNewLine->setColorIndex(pLine->colorIndex());
		pLine->close();
		postToDb(pNewLine);
	} else {
		//기준선에 대해서 가까운 선은 기준선의 한점에서 거리만큼 띄운점과 연결을 하고
		//먼 선은 기준선의 한점과 연결을 한다.(직교로)
		AcGePoint3d bpt;
		//기준선의 기준점을 구한다.
		d1 = spt.distanceTo(asPnt3d(pt3));
		d2 = ept.distanceTo(asPnt3d(pt3));
		if (d1 < d2) bpt = spt;
		else bpt = ept;
		d1 = distancePL(bpt, ID1);
		d2 = distancePL(bpt, ID2);
		//가까운 거리의 선(ID1)과 먼거리의 선(ID2)을 구분한다.
		AcGePoint3d tmp;
		AcDbObjectId tmpID;
		if (d1 < d2) { //뒤집는다.
			tmpID = ID1; ID1 = ID2; ID2 = tmpID;
			tmp = bpt1; bpt1 = bpt2; bpt2 = tmp;
			getPointOfLine(spt1, ept1, ID1);
			getPointOfLine(spt2, ept2, ID2);
		} 
		//첫번째 선을 작업한다.
		ads_point ppt; //perpendicular point
		ads_point_set(asDblArray(bpt), ppt);
		perpendicular(asDblArray(spt1), asDblArray(ept1), ppt);
		if (spt1 == bpt1) 
			setPointToLine(asPnt3d(ppt), ept1, ID1);
		else setPointToLine(spt1, asPnt3d(ppt), ID1);
		//첫번째 선과의 연결선을 생성한다.(bpt - ppt)
		AcDbLine *pEnt=NULL, *pLine=NULL, *pNewLine=NULL;
		acdbOpenObject(pEnt, ID1, AcDb::kForRead);
		pLine = AcDbLine::cast(pEnt);
		pNewLine = new AcDbLine(bpt, asPnt3d(ppt));
		pNewLine->setNormal(pLine->normal());
		pNewLine->setLayer(pLine->layer());
		pNewLine->setColorIndex(pLine->colorIndex());
		pLine->close();
		postToDb(pNewLine);
		//두번째 선을 작업한다.
		if (spt == bpt)
			radian = ads_angle(asDblArray(spt), asDblArray(ept));
		else radian = ads_angle(asDblArray(ept), asDblArray(spt));
		ads_polar(asDblArray(bpt), radian, baseDist, asDblArray(vspt));
		ads_point_set(asDblArray(vspt), ppt);
		perpendicular(asDblArray(spt2), asDblArray(ept2), ppt);
		if (spt2 == bpt2) 
			setPointToLine(asPnt3d(ppt), ept2, ID2);
		else setPointToLine(spt2, asPnt3d(ppt), ID2);
		//두번째 선과의 연결선을 생성한다.(ppt - vspt)
		acdbOpenObject(pEnt, ID2, AcDb::kForRead);
		pLine = AcDbLine::cast(pEnt);
		pNewLine = new AcDbLine(asPnt3d(ppt), vspt);
		pNewLine->setNormal(pLine->normal());
		pNewLine->setLayer(pLine->layer());
		pNewLine->setColorIndex(pLine->colorIndex());
		pLine->close();
		postToDb(pNewLine);
	}
}
/****************************End ConnectLine2*****************************************/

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
			int res = GetPoint(asDblArray(spt), _T("\n선택(1)/선택(2)/<방향>: "), pt1); 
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

//벽체선을 분리된 형태대로 나누어 준다.(정확한 벽체 정리를 위해서)
//조건 : 선분 두 점 중 한점이 영역 안에 포함이 될 경우에 한함
//입력값 
//     LIST : 합쳐진 상태의 기존의 벽체 
//     pt1  : 영역 시작점
//     pt2  : 영역 끝점
//되돌리는 값
//     nLIST: 새로이 구축되어 나가는 새로운 벽체
void _WallSection(LINELIST& LIST, LINELIST& nLIST, ads_point pt1, ads_point pt2)
{
	AcDbObjectId objId;
	AcGePoint3d spt, ept, bpt;
	ads_point ppt;
	double dist1, dist2;

	POSITION POS = LIST.GetHeadPosition(), bPOS;
	//영역 안에 포함되는 점을 기준으로 pt1에 가까운 벽체선들과 pt2에 가까운 벽체선으로 나눈다
	while (POS) {
		bPOS = POS;
		objId = LIST.GetNext(POS);
		if (!getPointOfLine(spt, ept, objId)) continue;
		if (ptInArea(spt, asPnt3d(pt1), asPnt3d(pt2))) bpt = spt;
		else bpt = ept;
		ads_point_set(pt1, ppt);
		perpendicular(asDblArray(spt), asDblArray(ept), ppt);
		dist1 = bpt.distanceTo(asPnt3d(ppt));
		ads_point_set(pt2, ppt);
		perpendicular(asDblArray(spt), asDblArray(ept), ppt);
		dist2 = bpt.distanceTo(asPnt3d(ppt));
		if (dist1 < dist2) continue;
		nLIST.append(objId);
		LIST.RemoveAt(bPOS);
	}
}
/***************************End WallSection****************************************/