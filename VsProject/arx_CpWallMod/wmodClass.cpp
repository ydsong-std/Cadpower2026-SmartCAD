#include "stdafx.h"
#include "wmodClass.h"
#include "cadfunc.h"
//#include "cadmath.h"

///////////////Global Variable//////////////////////////////////////////////
_WallList g_WallList;
////////////////////////////////////////////////////////////////////////////

////////Begin LINELIST Class Member Functions////////////////////////////////////
//
LINELIST::LINELIST() 
{
}

LINELIST::~LINELIST() 
{
	removeAll();
}

void LINELIST::append(ads_name& name)
{
	AcDbObjectId objId;

	acdbGetObjectId(objId, name);
	append(objId);
}

void LINELIST::append(AcDbObjectId objId)
{
	POSITION POS = m_lineList.GetHeadPosition();
	AcDbObjectId ID;
	while (POS) {
		ID = m_lineList.GetNext(POS);
		if (objId == ID) return;
	}
	m_lineList.AddTail(objId);
	setRadian(objId);
}

int LINELIST::GetCount()
{
	return m_lineList.GetCount();
}

POSITION LINELIST::GetHeadPosition()
{
	return m_lineList.GetHeadPosition();
}

AcDbObjectId LINELIST::GetNext(POSITION& POS)
{
	if (!POS) return NULL;
	return m_lineList.GetNext(POS);
}

AcDbObjectId LINELIST::GetHead()
{
	if (m_lineList.IsEmpty()) return 0;
	return m_lineList.GetHead();
}

void LINELIST::AddHead(AcDbObjectId objId)
{
	m_lineList.AddHead(objId);
}

AcDbObjectId LINELIST::GetTail()
{
	if (m_lineList.IsEmpty()) return 0;
	return m_lineList.GetTail();
}

AcDbObjectId LINELIST::RemoveHead()
{
	if (m_lineList.IsEmpty()) return 0;
	return m_lineList.RemoveHead();
}

AcDbObjectId LINELIST::RemoveTail()
{
	if (m_lineList.IsEmpty()) return 0;
	return m_lineList.RemoveTail();
}

void LINELIST::RemoveAt(POSITION POS)
{
	if (!POS) return;
	m_lineList.RemoveAt(POS);
}

POSITION LINELIST::Find(AcDbObjectId objId)
{
	return m_lineList.Find(objId);
}

void LINELIST::removeAll()
{
	m_lineList.RemoveAll();
}

void LINELIST::removeLayer(CString layer)
{
	POSITION POS, bPOS;
	AcDbEntity *pEnt=NULL;
	AcDbObjectId objId;
	POS = m_lineList.GetHeadPosition();
	CString eLayer;
	layer.MakeUpper();
	while (POS) {
		bPOS = POS;
		objId = m_lineList.GetNext(POS);
		acdbOpenObject(pEnt, objId, AcDb::kForRead);
		eLayer =  pEnt->layer();  // x64...
		pEnt->close();
		eLayer.MakeUpper();
		if (eLayer.Find(layer) == 0) 
			m_lineList.RemoveAt(bPOS);
	}
}

void LINELIST::extractLayer(LINELIST *LL, CString layer)
{
	POSITION POS, bPOS;
	AcDbEntity *pEnt=NULL;
	AcDbObjectId objId;
	POS = m_lineList.GetHeadPosition();
	CString eLayer;
	layer.MakeUpper();
	while (POS) {
		bPOS = POS;
		objId = m_lineList.GetNext(POS);
		acdbOpenObject(pEnt, objId, AcDb::kForRead);
		eLayer =  pEnt->layer();  // x64...
		pEnt->close();
		eLayer.MakeUpper();
		if (eLayer.Find(layer) == 0) {
			m_lineList.RemoveAt(bPOS);
			LL->append(objId);
		}
	}
}

void LINELIST::gatherLayer(LINELIST *LL, CString layer)
{
	POSITION POS;
	AcDbEntity *pEnt=NULL;
	AcDbObjectId objId;
	POS = m_lineList.GetHeadPosition();
	CString eLayer;
	layer.MakeUpper();
	while (POS) {
		objId = m_lineList.GetNext(POS);
		acdbOpenObject(pEnt, objId, AcDb::kForRead);
		eLayer =  pEnt->layer();  // x64...
		pEnt->close();
		eLayer.MakeUpper();
		if (eLayer.Find(layer) == 0) 
			LL->append(objId);
	}
}

//주어진 점을 기준으로 선들을 가까운 거리별로 정렬한다.
void LINELIST::sort(const ads_point pt)
{
	CList<_LINE*,_LINE*> LIST;
	_LINE* L=NULL, *cL=NULL;
	POSITION POS = m_lineList.GetHeadPosition();
	POSITION cPOS, bPOS;
	AcDbObjectId objId;
	while (POS) {
		objId = m_lineList.GetNext(POS);
		L = new _LINE;
		L->objId = objId;
		L->dist = distancePL(asPnt3d(pt), objId);
		if (L->dist == -1) { //error
			delete L;
			while (LIST.GetCount()) {
				L = LIST.RemoveHead();
				delete L;
			}
			return;
		}
		//정렬해서 삽입
		cPOS = LIST.GetHeadPosition();
		if (!cPOS) {//처음
			LIST.AddTail(L);
			continue;
		}
		BOOL INSERT = FALSE;
		while (cPOS) { //중간
			bPOS = cPOS;
			cL = LIST.GetNext(cPOS);
			if (L->dist < cL->dist) {
				LIST.InsertBefore(bPOS, L);
				INSERT = TRUE;
				break;
			}
		}
		if (!INSERT) LIST.AddTail(L); //마지막
	}
	m_lineList.RemoveAll(); //초기화
	//정렬된 순서대로 재 입력
	while (LIST.GetCount()) {
		L = LIST.RemoveHead();
		m_lineList.AddTail(L->objId);
		delete L;
	}
}

void LINELIST::setRadian(double radian)
{
	m_radian = radian;
}

void LINELIST::setRadian(ads_name& name)
{
	AcDbObjectId objId;
	
	acdbGetObjectId(objId, name);
	
	setRadian(objId);
}

void LINELIST::setRadian(AcDbObjectId objId)
{
	AcDbEntity *pEnt=NULL;
	Acad::ErrorStatus es;

	es = acdbOpenObject(pEnt, objId, AcDb::kForRead);
	if (es != Acad::eOk) return;
	if (!pEnt->isKindOf(AcDbLine::desc())) {
		pEnt->close();
		return;
	}
	AcDbLine *pLine = NULL;
	pLine = AcDbLine::cast(pEnt);
	if (pLine == NULL) {
		pEnt->close();
		return;
	}
	AcGePoint3d spt, ept;
	spt = pLine->startPoint();
	ept = pLine->endPoint();
	pLine->close();
	m_radian = ads_angle(asDblArray(spt), asDblArray(ept));
}

BOOL LINELIST::isParallel(ads_name& name)
{
	AcDbObjectId objId;
	
	acdbGetObjectId(objId, name);
	
	return isParallel(objId);
}

BOOL LINELIST::isParallel(AcDbObjectId objId)
{
	AcDbEntity *pEnt=NULL;
	Acad::ErrorStatus es;

	es = acdbOpenObject(pEnt, objId, AcDb::kForRead);
	if (es != Acad::eOk) return FALSE;
	if (!pEnt->isKindOf(AcDbLine::desc())) {
		pEnt->close();
		return FALSE;
	}
	AcDbLine *pLine = NULL;
	pLine = AcDbLine::cast(pEnt);
	if (pLine == NULL) {
		pEnt->close();
		return FALSE;
	}
	AcGePoint3d spt, ept;
	spt = pLine->startPoint();
	ept = pLine->endPoint();
	pLine->close();

	double radian = ads_angle(asDblArray(spt), asDblArray(ept));

	double ang1, ang2;
	ang1 = RTD(radian);
	ang2 = RTD(m_radian);
	CString sub, tmp;
	sub.Format(_T("%.4lf"), ang1 - ang2);  
	if (sub.GetAt(0) == _T('-')) {  
		tmp = sub;
		sub = tmp.Right(tmp.GetLength()-1);
	}
	//if (sub == 0.0 || sub == 180.0 || sub == 360.0) return TRUE;
	if (sub.Find(_T("0.0")) == 0  
		|| sub.Find(_T("180.0")) == 0  
		|| sub.Find(_T("360.0")) == 0) return TRUE;  
	return FALSE;
}
//
////////End LINELIST Class Member Functions////////////////////////////////////


////////Begin _WallList Class Member Functions////////////////////////////////////
//
_WallList::_WallList() 
{
	removeAll();
}

void _WallList::append(ads_name& name)
{
	AcDbObjectId objId;

	acdbGetObjectId(objId, name);
	
	append(objId);
}

void _WallList::append(AcDbObjectId objId)
{
	LINELIST *LL = NULL;

	//벽체 처음 생성일 경우
	if (m_wallList.GetCount() == 0) {
		LL = new LINELIST;
		LL->append(objId);
		m_wallList.AddTail(LL);
		return;
	}
	
	//동일한 각도의 벽체가 존재하는 경우
	POSITION POS = m_wallList.GetHeadPosition();
	while (POS) {
		LL = m_wallList.GetNext(POS);
		if (LL->isParallel(objId)) {
			LL->append(objId);
			return;
		}
	}

	//동일한 변체가 없을 경우 새로운 벽체 추가
	LL = new LINELIST;
	LL->append(objId);
	m_wallList.AddTail(LL);
}

POSITION _WallList::GetHeadPosition()
{
	return m_wallList.GetHeadPosition();
}

LINELIST* _WallList::GetHead()
{
	return m_wallList.GetHead();
}

LINELIST* _WallList::GetNext(POSITION& POS)
{
	if (!POS) return NULL;
	return m_wallList.GetNext(POS);
}

void _WallList::removeAll()
{
	while (m_wallList.GetCount()) {
		LINELIST *LL = m_wallList.RemoveHead();
		delete LL;
	}
}

//벽체의 수를 리턴
int _WallList::count()
{
	return m_wallList.GetCount();
}

//벽체의 수정 유형을 판정해서 돌려준다.
// 11 : 마감 정리
// 20 : 교차로 정리
// 21 : T 정리
// 22 : 코너 정리
// -1 : Error
//앞의 숫자는 벽체수 , 뒤의 숫자는 영역에 들어가는 벽체의 수
int _WallList::modifyType(ads_point pt1, ads_point pt2)
{
	int checkArea(AcDbObjectId, ads_point, ads_point);
	LINELIST *LL = NULL;
	AcDbObjectId objId;
	POSITION lPOS, wPOS;
	wPOS = m_wallList.GetHeadPosition();
	int code = 0;
	int W1=0, W2;
	while (wPOS) {
		LL = m_wallList.GetNext(wPOS);
		lPOS = LL->GetHeadPosition();
		W2=0;
		while (lPOS) {
			objId = LL->GetNext(lPOS);
			int status = checkArea(objId, pt1, pt2);
			if (status >= W2) W2 = status;
			else return -1;
		}
		W1 = W1+10+W2;
	}
	return W1;
}

int checkArea(AcDbObjectId objId, ads_point pt1, ads_point pt2)
{
	AcDbEntity *pEnt=NULL;
	AcDbLine *pLine=NULL;

	acdbOpenObject(pEnt, objId, AcDb::kForRead);
	if (pEnt==NULL) return -1;
	pLine = AcDbLine::cast(pEnt);
	if (pLine==NULL) return -1;
	AcGePoint3d spt, ept;
	spt = pLine->startPoint();
	ept = pLine->endPoint();
	pEnt->close();

	AcGePoint3d lc, tc;
	if (pt1[X] < pt2[X]) {
		lc.x = pt1[X];
		tc.x = pt2[X];
	} else {
		tc.x = pt1[X];
		lc.x = pt2[X];
	}
	if (pt1[Y] < pt2[Y]) {
		lc.y = pt1[Y];
		tc.y = pt2[Y];
	} else {
		tc.y = pt1[Y];
		lc.y = pt2[Y];
	}

	int s, e;
	if (spt.x >= lc.x && spt.x <= tc.x && spt.y >= lc.y && spt.y <= tc.y)
		s = 1;
	else s = 0;

	if (ept.x >= lc.x && ept.x <= tc.x && ept.y >= lc.y && ept.y <= tc.y)
		e = 1;
	else e = 0;

	return (s+e);
}
//
////////End _WallList Class Member Functions////////////////////////////////////