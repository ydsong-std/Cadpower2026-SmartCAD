//
#include "stdafx.h"
#include "FinText.h"
#include "EntMake.h"
#include "TextDlg.h"
#include "ConfigDlg.h"
#include "Utility.h"
#include "dbpl.h"
#include "math.h"

class CFinText pFINTEXT;
static ads_name enameLastStretched;

int DragScanFunc (ads_point Pt, ads_matrix mat);

//*****************************************************************************
CFinText::CFinText()
{
}
//*****************************************************************************
CFinText::~CFinText()
{
}
//*****************************************************************************
void CFinText::DoOrderFinText(const int Order, const int DataRecordId, CString csMaterial)
{

	if (csMaterial.IsEmpty()) return;
	m_Order = Order;
	m_DataRecordId = DataRecordId;

	while (m_PList.isEmpty() != Adesk::kTrue) m_PList.removeFirst();
	while (m_AList.isEmpty() != Adesk::kTrue) m_AList.removeFirst();

	m_ScanCount = 0;
	m_Scale = getSysVarDouble(_T("LTSCALE"));	
	m_LeaderLen = 4 * m_Scale;
	m_Text = csMaterial;

	// Text를 쓸 위치의 점을 m_PList Array에 받는다. 
    if (!GetUserDefinePoint()) return;

	GenerateDraging();
	MakeTextEnt();

}
//*****************************************************************************
BOOL CFinText::DoOrderModify(AcDbObjectId objectId, 
							 const int Order, 
							 const int DataRecordId, 
							 CString csMaterial)
{

	while (m_PList.isEmpty() != Adesk::kTrue) m_PList.removeFirst();
	while (m_AList.isEmpty() != Adesk::kTrue) m_AList.removeFirst();

	Acad::ErrorStatus es;
	AcDbEntity *pEntity;
	es = acdbOpenAcDbEntity(pEntity, objectId, AcDb::kForRead);
	if (es != Acad::eOk) {
		acrx_abort(_T("Error..DoOrderModify : %d"), acadErrorStatusText(es));	
		return FALSE;
	}
	if (pEntity->isKindOf(AcDbBlockReference::desc()) != Adesk::kTrue) {
		return FALSE;
	}

	AcDbBlockReference *pBlockRef;
	pBlockRef = AcDbBlockReference::cast(pEntity);
	AcGePoint3d insertPt = pBlockRef->position();

	AcDbObjectId blockId = pBlockRef->blockTableRecord();
	if (blockId == AcDbObjectId::kNull) {
		pEntity->close();
		return FALSE;
	}

	CString OldString;
	if (!ArrowPointInit(blockId, insertPt, OldString)) {
		pEntity->close();
		return FALSE;
	}

	//기존글자와 새글자가 같은지 비교 검토
	if (csMaterial.CompareNoCase(OldString) == 0) {
		pEntity->close();
		return FALSE;
	}

	if (pEntity->upgradeOpen() != Acad::eOk) {
		pEntity->close();
		return FALSE;
	}
	if (pEntity->erase() != Acad::eOk) {
		pEntity->close();
		return FALSE;
	}
	pEntity->close();

	//새글자가 비어있으면 return
	if (csMaterial.IsEmpty()) return TRUE;
	m_Text = csMaterial;

	m_Order = Order;
	m_DataRecordId = DataRecordId;

	m_ScanCount = 0;
	m_Scale = getSysVarDouble(_T("LTSCALE"));	
	m_LeaderLen = 4 * m_Scale;

	MakeTextEnt();

	return TRUE;

}
//**********************************************************************
BOOL CFinText::DoOrderStretch()
{
    m_Order = IDO_STRETCH;
	while (m_PList.isEmpty() != Adesk::kTrue) m_PList.removeFirst();
	while (m_AList.isEmpty() != Adesk::kTrue) m_AList.removeFirst();

    setSysVarInt(_T("BLIPMODE"), 1);	

	ads_name ename;
    ads_point pt;
	int rc;
	rc = EntSel(_T("\n스트레치할 FinText를 선택하세요: "), ename, pt);	
	if (rc != RTNORM){
		ads_printf(_T("\nNothing selected."));
		return false;
	}

	AcDbObjectId objectId;
	Acad::ErrorStatus es;
	es = acdbGetObjectId(objectId, ename);
	if (es != Acad::eOk) {
		acrx_abort(_T("Error..DoOrderStretch : %d"), acadErrorStatusText(es));	
		return false;
	}

	AcDbEntity *pEntity;
	es = acdbOpenAcDbEntity(pEntity, objectId, AcDb::kForRead);
	if (es != Acad::eOk) {
		acrx_abort(_T("Error..DoOrderStretch : %d"), acadErrorStatusText(es));	
		return false;
	}
	if (pEntity->isKindOf(AcDbBlockReference::desc()) != Adesk::kTrue) {
		ads_printf(_T("\n선택한 것이 CpFinText Object가 아닙니다.!"));	
		return false;
	}
	AcDbBlockReference *pBlockRef;
	pBlockRef = AcDbBlockReference::cast(pEntity);
	AcGePoint3d insertPt = pBlockRef->position();

	double scale;
	bool ok; // 텍스트 핀 이외 판별 플래그
	int count = 0;
	struct resbuf *pRb, *pb;
	pRb = pEntity->xData(_T("CPFINTEXT"));	
	if (pRb != NULL) 
	{
		pb = pRb;
		while (pb)
		{
			if (pb->restype == AcDb::kDxfXdAsciiString)
				pCFG.setProject(pb->resval.rstring);
			else if (pb->restype == AcDb::kDxfXdReal)
				scale = pb->resval.rreal;
			else if (pb->restype == AcDb::kDxfXdInteger16) {
				if (count == 0) m_DataRecordId = pb->resval.rint;
//				else m_Order = pb->resval.rint; 
				else if (count == 1)  // modified by iknow
					m_Order = pb->resval.rint; 
				else
					ok = false;
				count++;
			}
			pb = pb->rbnext;
		}
		ads_relrb(pRb);
	}
	else {
		pEntity->close();
		ads_printf(_T("\n선택한 것이 CpFinText Object가 아닙니다.!"));	
		return false;
	}

	AcDbObjectId blockId = pBlockRef->blockTableRecord();
	if (blockId == AcDbObjectId::kNull) {
		pEntity->close();
		ads_printf(_T("\n블록 ID 찾기 실패.!"));	
		return false;
	}
	pEntity->close();

	// modified by iknow
//	if (m_Order == IDO_ROOMFIN || m_Order == IDO_ROOMNAME) return false; 
	if (m_Order == IDO_ROOMFIN || !ok) {	// IDO_ROOMFIN은 재료표 구분...ok는 실명 구분.
		ads_printf(_T("\n TextFin object를 선택하세요!"));	
		return false;
	}

	m_ScanCount = 0;
	m_Scale = getSysVarDouble(_T("LTSCALE"));	
	m_LeaderLen = 4 * m_Scale;
	/////////////////////////////////////////////////////////
	// 기존 Text Style을 적용.
	/////////////////////////////////////////////////////////

	CString OldString;
	if (!ArrowPointInit(blockId, insertPt, OldString)) {
		ads_printf(_T("\nPoint Entity 찾기 실패.!"));	
		return false;
	}
	m_Text = OldString; //Data파일을 읽지 않고 기존 OldString으로 쓴다.

	ads_command(RTSTR, _T("_ERASE"), RTENAME, ename, RTSTR, _T(""), 0);	

	ads_grdraw(asDblArray(m_PList[0]), asDblArray(m_PList[1]), 7, 0);

	GenerateDraging();
	MakeTextEnt();

	return true;

}
//**********************************************************************
BOOL CFinText::DoStretchEntity()
{
    m_Order = IDO_STRETCH;
	while (m_PList.isEmpty() != Adesk::kTrue) m_PList.removeFirst();
	while (m_AList.isEmpty() != Adesk::kTrue) m_AList.removeFirst();

	setSysVarInt(_T("CMDECHO"), 0);	
    setSysVarInt(_T("BLIPMODE"), 0);	

	ads_name ename;
	ads_name sset;
    int rc = ads_ssget(_T("p"), NULL, NULL, NULL, sset);	
    if (rc == RTNORM) {
		Adesk::Int32 length;
		ads_sslength(sset, &length);
		ads_ssname(sset, length-1L, ename);
		ads_ssfree(sset);
	}
	else 
	{
		rc = ads_entlast(ename);
		if (rc != RTNORM) return FALSE;
		if (ads_name_equal(ename, enameLastStretched) == 0) {
			ads_point pt;
			rc = EntSel(_T("\r스트레치할 FinText를 선택하세요: "), ename, pt);	
			if (rc != RTNORM){
				ads_printf(_T("\nNothing selected...cancel.\n"));
				return false;
			}
		}
	}
	
	AcDbObjectId objectId;
	Acad::ErrorStatus es;
	es = acdbGetObjectId(objectId, ename);
	if (es != Acad::eOk) {
		acrx_abort(_T("Error..DoStretchEntity : %d"), acadErrorStatusText(es));	
		return false;
	}

	AcDbEntity *pEntity;
	es = acdbOpenAcDbEntity(pEntity, objectId, AcDb::kForRead);
	if (es != Acad::eOk) {
		acrx_abort(_T("Error..DoStretchEntity : %d"), acadErrorStatusText(es));	
		return false;
	}
	if (pEntity->isKindOf(AcDbBlockReference::desc()) != Adesk::kTrue) {
		return false;
	}
	AcDbBlockReference *pBlockRef;
	pBlockRef = AcDbBlockReference::cast(pEntity);
	AcGePoint3d insertPt = pBlockRef->position();

	double scale;
	int count = 0;
	bool ok; // // added by iknow ..텍스트 핀 이외 판별 플래그
	struct resbuf *pRb, *pb;
	pRb = pEntity->xData(_T("CPFINTEXT"));	
	if (pRb != NULL) 
	{
		pb = pRb;
		while (pb)
		{
			if (pb->restype == AcDb::kDxfXdAsciiString)
				pCFG.setProject(pb->resval.rstring);
			else if (pb->restype == AcDb::kDxfXdReal)
				scale = pb->resval.rreal;
			else if (pb->restype == AcDb::kDxfXdInteger16) {
				if (count == 0) m_DataRecordId = pb->resval.rint;
//				else m_Order = pb->resval.rint; 
				else if (count == 1)  // modified by iknow
					m_Order = pb->resval.rint; 
				else
					ok = false;
				count++;
			}
			pb = pb->rbnext;
		}
		ads_relrb(pRb);
	}
	else {
		pEntity->close();
		return false;
	}
	
	AcDbObjectId blockId = pBlockRef->blockTableRecord();
	if (blockId == AcDbObjectId::kNull) {
		pEntity->close();
		return false;
	}
	pEntity->close();

	// modified by iknow
//	if (m_Order == IDO_ROOMFIN || m_Order == IDO_ROOMNAME) return false; 
	if (m_Order == IDO_ROOMFIN || !ok) {	// IDO_ROOMFIN은 재료표 구분...ok는 실명 구분.
		ads_printf(_T("\n TextFin object를 선택하세요!"));	
		return false;
	}

	m_ScanCount = 0;
	m_Scale = getSysVarDouble(_T("LTSCALE"));	
	m_LeaderLen = 4 * m_Scale;
	/////////////////////////////////////////////////////////
	// 기존 Text Style을 적용.
	/////////////////////////////////////////////////////////

	CString OldString;
	if (!ArrowPointInit(blockId, insertPt, OldString)) {
		return false;
	}
	m_Text = OldString; //Data파일을 읽지 않고 기존 OldString으로 쓴다.

	ads_command(RTSTR, _T("_ERASE"), RTENAME, ename, RTSTR, _T(""), 0);	

	ads_grdraw(asDblArray(m_PList[0]), asDblArray(m_PList[1]), 7, 0);

	GenerateDraging();
	MakeTextEnt();

	ads_name_set(ename, enameLastStretched);

	return true;

}
//*****************************************************************************
BOOL CFinText::GetUserDefinePoint()
{
    int rc;
    AcGePoint3d p1;
	
	setSysVarInt(_T("BLIPMODE"), 1);	

	rc = GetPoint(NULL, _T("지시선 시점: \n"), asDblArray(p1));	
    if(rc != RTNORM) return false;
	m_PList.append(p1);

	rc = GetPoint(asDblArray(p1), _T("지시선 끝점: \n"), asDblArray(p1));	
    if (rc != RTNORM) return false;
	m_PList.append(p1);

	GetArrowList();
	ads_grdraw(asDblArray(m_PList[0]), asDblArray(m_PList[1]), 7, 0);

	rc = GetPoint(asDblArray(p1), _T("마감글자쓰기 방향점: \n"), asDblArray(p1));	
    if (rc == RTNORM) m_PList.append(p1);
	else { 
		double ang;
		ang = ads_angle(asDblArray(m_PList[0]), asDblArray(m_PList[1]));
		ads_polar(asDblArray(m_PList[1]), ang, m_LeaderLen, asDblArray(p1));
		m_PList.append(p1);
	}

    return true;

}
//************************************************************************
void CFinText::GetArrowList()
{
	// 가장 가까운 선분을 start point로 보정 한다.
	struct resbuf rb1, rb2;
	rb1.restype = RT3DPOINT;
	ads_point_set(asDblArray(m_PList[0]), rb1.resval.rpoint);
	rb1.rbnext = &rb2;
	rb2.restype = RT3DPOINT;
	ads_point_set(asDblArray(m_PList[1]), rb2.resval.rpoint);
	rb2.rbnext = NULL;

	struct resbuf filter;
	filter.restype = 0;
	filter.resval.rstring = _T("LINE");	
	filter.rbnext = NULL;

	AcGePoint3d spt, ept, cpt, pt0;
	pt0 = m_PList[0];
	double len = m_PList[0].distanceTo(m_PList[1]);

	ads_name ss, ename;
	int rc = ads_ssget(_T("F"), &rb1, NULL, &filter, ss);	
	if (rc == RTNORM)
	{
		AcDbObjectId objId;
		AcDbEntity* pEnt;
		AcDbLine* pLine;
		Adesk::Int32 maxl;
		ads_sslength(ss, &maxl);
		if (maxl > 0L)
		{
			for (long l = 0; l < maxl; l++)
			{
				ads_ssname(ss, l, ename);
				acdbGetObjectId(objId, ename);
				acdbOpenAcDbEntity(pEnt, objId, AcDb::kForRead);
				pLine = AcDbLine::cast(pEnt);
				spt = pLine->startPoint();
				ept = pLine->endPoint();
				pLine->close();
				//ads_inters(asDblArray(spt), asDblArray(ept), 
				//		asDblArray(m_PList[0]), asDblArray(m_PList[1]), 
				//		0, asDblArray(cpt));
				intersPt(spt, ept, m_PList[0], m_PList[1], cpt);
				if (m_PList[0].distanceTo(cpt) < len) {
					len = m_PList[0].distanceTo(cpt);
					pt0 = cpt;
				}
				m_AList.append(cpt);
			}
		}
		ads_ssfree(ss);
	}
	
	m_PList[0] = pt0;
	if (m_AList.length() == 0) m_AList.append(pt0);
	else SortPointArray(m_PList[0], m_AList);

}

//*****************************************************************************
void CFinText::SortPointArray(const AcGePoint3d sPt, AcGePoint3dArray& pArray)
{
	int curId = 0, nexId, ok = true;
	int maxn = pArray.length();
	double curLen, nexLen;
	while (ok)
	{
		curLen = pArray[curId].distanceTo(sPt);
		nexId = curId + 1;
		if (nexId >= maxn) return;
		nexLen = pArray[nexId].distanceTo(sPt);
		if (curLen > nexLen)
		{
			pArray.swap(curId, nexId);
			curId--;
			if (curId < 0) curId = 0;
		}
		else curId++;
		if (curId >= maxn) return;
	}

}
//************************************************************************
BOOL CFinText::DrawArrow(AcDbBlockTableRecord*& newBlkRec, 
						 const AcGePoint3d startPt)
{
    double ang;
    AcGePoint3d p1, p2, p3, sPt;
	AcGePoint2dArray vertex;
	Acad::ErrorStatus es;

	CreateLayer(pCFG.getArrowLayer(), pCFG.getArrowColor());
    ang = ads_angle(asDblArray(m_PList[0]), asDblArray(m_PList[1]));

	for (int i = 0; i < m_AList.length(); i++) {
		
		ZeroBasePoint(m_AList, i, sPt);
		arxPolar0(sPt, ang, pCFG.getArrowSize() * m_Scale, p1);
		arxPolar0(p1, ang + dtr(90), pCFG.getArrowSize() * m_Scale / 2.0, p2);
		arxPolar0(p1, ang - dtr(90), pCFG.getArrowSize() * m_Scale / 2.0, p3);

		if (i == 0) {
			vertex.append(asPnt2d(asDblArray(sPt)));
			vertex.append(asPnt2d(asDblArray(p2)));
			vertex.append(asPnt2d(asDblArray(p3)));
			vertex.append(asPnt2d(asDblArray(sPt)));
		}
		else {
			vertex[0] = asPnt2d(asDblArray(sPt));
			vertex[1] = asPnt2d(asDblArray(p2));
			vertex[2] = asPnt2d(asDblArray(p3));
			vertex[3] = asPnt2d(asDblArray(sPt));
		}

		// Arrow를 그린다.
		if (pCFG.getArrowType() == 0) {	
			//속빈 화살촉.
			es = BlockMakePolyline(newBlkRec, vertex, Adesk::kFalse,
									0.0, 0.0, 0.0, pCFG.getArrowColor());
			if (es != Acad::eOk) {
				acrx_abort(_T("Error..DrawArrow : %d"), acadErrorStatusText(es));	
				return false;
			}
		}
		else if (pCFG.getArrowType() == 1) {
			es = BlockMakeSolid(newBlkRec, vertex, pCFG.getArrowColor());
			if (es != Acad::eOk) {
				acrx_abort(_T("Error..DrawArrow : %d"), acadErrorStatusText(es));	
				return false;
			}
		}
		else if (pCFG.getArrowType() == 2) {
			es = BlockMakeCircle(newBlkRec, sPt, 
					pCFG.getArrowSize() * m_Scale / 2.0, pCFG.getArrowColor());
			if (es != Acad::eOk) {
				acrx_abort(_T("Error..DrawArrow : %d"), acadErrorStatusText(es));	
				return false;
			}
		}
		else if (pCFG.getArrowType() == 3) {
			es = BlockMakeDonut(newBlkRec, sPt, 
					pCFG.getArrowSize() * m_Scale / 2.0, pCFG.getArrowColor());
			if (es != Acad::eOk) {
				acrx_abort(_T("Error..DrawArrow : %d"), acadErrorStatusText(es));	
				return false;
			}
		}


	}
		
	CreateLayer(_T("DEFPOINTS"));	
    ZeroBasePoint(m_PList, 0, p1);
	es = BlockMakePoint(newBlkRec, p1, 256);
	if (es != Acad::eOk) {
		acrx_abort(_T("Error..DrawArrow : %d"), acadErrorStatusText(es));	
		return false;
	}

	ZeroBasePoint(m_PList, 1, p1);
	es = BlockMakePoint(newBlkRec, p1, 256);
	if (es != Acad::eOk) {
		acrx_abort(_T("Error..DrawArrow : %d"), acadErrorStatusText(es));	
		return false;
	}

	ZeroBasePoint(m_PList, 2, p1);
    es = BlockMakePoint(newBlkRec, p1, 256);
	if (es != Acad::eOk) {
		acrx_abort(_T("Error..DrawArrow : %d"), acadErrorStatusText(es));	
		return false;
	}

	// 화살촉의 바로위의 선만 그린다.
	CreateLayer(pCFG.getArrowLayer(), pCFG.getArrowColor());
	ZeroBasePoint(m_PList, 0, p1);
    ZeroBasePoint(m_PList, 1, p2);
	es = BlockMakeLine(newBlkRec, p1, p2, pCFG.getArrowColor());
	if (es != Acad::eOk) {
		acrx_abort(_T("Error..DrawArrow : %d"), acadErrorStatusText(es));	
		return false;
	}

    return true;

}


//************************************************************************
// 기존에 있는 Entity의 point를 찿아 m_PList Array에 삽입.
//
BOOL CFinText::ArrowPointInit(const AcDbObjectId blockId, const AcGePoint3d insertPt,
							  CString& OldString)
{

	OldString.Empty();

	AcDbBlockTableRecord *pBlockDef;
	Acad::ErrorStatus es;
	es = acdbOpenObject(pBlockDef, blockId, AcDb::kForRead);
	if (es != Acad::eOk) return false;

	AcDbBlockTableRecordIterator *pBlockIter;
	pBlockDef->newIterator(pBlockIter);

	int tc = 0;
	TCHAR *pStr;	
	AcDbEntity *pEntity;
	AcDbPoint *pPoint;
	AcDbText *pText;
	AcGePoint3d cpt;
	AcDbObjectId TextStyleObjectId = AcDbObjectId::kNull;
	int pointcount = 0;

	for (pBlockIter->start(); !pBlockIter->done(); pBlockIter->step())
	{
		pBlockIter->getEntity(pEntity, AcDb::kForRead);

		if (pEntity->isKindOf(AcDbPoint::desc()) == Adesk::kTrue)
		{
			pPoint = AcDbPoint::cast(pEntity);
			cpt = pPoint->position();
			if (pointcount == 0) cpt = insertPt;
			else {
				cpt.x = cpt.x + insertPt.x;
				cpt.y = cpt.y + insertPt.y;
				cpt.z = 0.0;
			}
			pointcount++;
			m_PList.append(cpt);
		}
		else if (pEntity->isKindOf(AcDbText::desc()) == Adesk::kTrue)
		{
			pText = AcDbText::cast(pEntity);
			pStr = pText->textString();
			if (tc == 0) OldString = pStr;
			else {
				OldString += _T("+");	
				OldString += pStr;
			}
			free(pStr);
			TextStyleObjectId = pText->textStyle();
			tc++;
		}
		else if (pEntity->isKindOf(AcDbPolyline::desc()) == Adesk::kTrue)
		{
			AcDbPolyline *pPoly = AcDbPolyline::cast(pEntity);
			pPoly->getPointAt(0, cpt);
			double wid;
			pPoly->getConstantWidth(wid);
			if (wid > 0.0) {
				// incase donut
				AcGePoint3d pt, p0;
				pPoly->getPointAt(1, pt);
				double ang = ads_angle(asDblArray(cpt), asDblArray(pt));
				double dis = cpt.distanceTo(pt);
				ads_polar(asDblArray(cpt), ang, dis / 2.0, asDblArray(p0));
				cpt = p0;
			}
			cpt.x = cpt.x + insertPt.x;
			cpt.y = cpt.y + insertPt.y;
			cpt.z = 0.0;
			m_AList.append(cpt);
		}
		else if (pEntity->isKindOf(AcDbSolid::desc()) == Adesk::kTrue)
		{
			AcDbSolid *pSolid = AcDbSolid::cast(pEntity);
			pSolid->getPointAt(0, cpt);
			cpt.x = cpt.x + insertPt.x;
			cpt.y = cpt.y + insertPt.y;
			cpt.z = 0.0;
			m_AList.append(cpt);
		}
		else if (pEntity->isKindOf(AcDbCircle::desc()) == Adesk::kTrue)
		{
			AcDbCircle *pCircle = AcDbCircle::cast(pEntity);
			cpt = pCircle->center();
			cpt.x = cpt.x + insertPt.x;
			cpt.y = cpt.y + insertPt.y;
			cpt.z = 0.0;
			m_AList.append(cpt);
		}
		pEntity->close();
	}
	delete pBlockIter;
	pBlockDef->close();

	return true;

}
//************************************************************************
BOOL CFinText::MakeTextEnt()
{
    int count;
    AcGePoint3d q1, q2, q3, q4, qq, p0;
    double h, sp, ang;

    double llen, lang, vang, textang;
	AcDb::TextHorzMode TextHorzMode;
    GetArrowValue(m_PList, llen, lang, vang, textang, TextHorzMode);

	CreateLayer(pCFG.getTextLayer(), pCFG.getTextColor());

	AcDbBlockTableRecord* newBlkRec;
	AcDbObjectId newBlkRecId;
	Acad::ErrorStatus es;
	es = defineNewAnonymousBlock(newBlkRec, newBlkRecId);
	if (es != Acad::eOk) {
		acrx_abort(_T("Error..MakeTextEnt : %d"), acadErrorStatusText(es));	
		return false;
	}
	if (newBlkRec == NULL) {
		ads_printf(_T("\nError..Can't make a block record."));	
		return false;
	}

	TCHAR *blockname;	
	newBlkRec->getName(blockname);

	p0.set(0, 0, 0);
	//arrow 부분을 그린다.
    if (!DrawArrow(newBlkRec, p0)) return false;

    ZeroBasePoint(m_PList, 1, q1);

    h = m_Scale * pCFG.getTextHeight();
	ang = get_angle3point(m_PList[0], m_PList[1], m_PList[2]);
	ang = RoundDn(ang, 4);
	
	// 글자 줄 간격 설정.
	sp = h * 1.7;
	if (ang > 0.0 && sin(ang) > 0) sp = sp / sin(ang);

	CString csText;
	csText = m_Text;
	TCHAR *string, *pStr;	
	string = csText.GetBuffer(csText.GetLength()+2);
	_tcscat(string, _T("+"));	
	CString text;

	CreateTextStyle(pCFG.getTextUniFont(), pCFG.getTextBigFont());

    count = 0;
    pStr = _tcstok(string, _T("+\\"));	
    while (pStr != NULL)
	{
		ads_polar(asDblArray(q1), lang, llen, asDblArray(q2));
		ads_polar(asDblArray(q2), lang, m_Scale, asDblArray(q3));
        if (TextHorzMode == AcDb::kTextLeft) q4.set(0, 0, 0);
        else q4 = q3;

		// lead line를 그린다.
		CreateLayer(pCFG.getArrowLayer(), pCFG.getArrowColor());
		es = BlockMakeLine(newBlkRec, q1, q2, pCFG.getArrowColor());
		if (es != Acad::eOk) {
			acrx_abort(_T("Error..MakeTextEnt : %d"), acadErrorStatusText(es));	
			return false;
		}

		// 글자를 쓴다.
		CreateLayer(pCFG.getTextLayer(), pCFG.getTextColor());
		text = pStr;
		es = BlockMakeText(newBlkRec, text, q3, 
					pCFG.getTextHeight() * m_Scale,	textang, 
					TextHorzMode, AcDb::kTextVertMid, pCFG.getTextColor());
		if (es != Acad::eOk) {
			acrx_abort(_T("Error..MakeTextEnt : %d"), acadErrorStatusText(es));	
			return false;
		}
		
		ads_polar(asDblArray(q1), vang, sp, asDblArray(q1));
        pStr = _tcstok(NULL, _T("+\\"));	
        count++;

    }

	if (count > 1) {
		// 글자가 1줄 이상이면 lead head line을 그린다.
		CreateLayer(pCFG.getArrowLayer(), pCFG.getArrowColor());
		ZeroBasePoint(m_PList, 1, q1);
		ads_polar(asDblArray(q1), vang, (count - 1) * sp, asDblArray(q2));
		es = BlockMakeLine(newBlkRec, q1, q2, pCFG.getArrowColor());
		if (es != Acad::eOk) {
			acrx_abort(_T("Error..MakeTextEnt : %d"), acadErrorStatusText(es));	
			return false;
		}

	}

	es = newBlkRec->close();
	if (es != Acad::eOk) {
		acrx_abort(_T("Error..MakeTextEnt : %d"), acadErrorStatusText(es));	
		return false;
	}

	CreateLayer(pCFG.getTextLayer(), pCFG.getTextColor());

	//생성된 AnonymousBlock을 insert한다.
	AcDbBlockReference* pBlockRef = new AcDbBlockReference;
	AcDbDatabase* pDb = acdbCurDwg();
	
	pBlockRef->setDatabaseDefaults(pDb);
	pBlockRef->setBlockTableRecord(newBlkRecId);

	AcGeVector3d normal;
	AcGeVector3d x = pDb->pucsxdir();
    AcGeVector3d y = pDb->pucsydir();
    normal = x.crossProduct(y);
    normal.normalize();
	pBlockRef->setNormal(normal);
	pBlockRef->setPosition(m_PList[0]);
	pBlockRef->setRotation(0.0);
	AcGeScale3d scalefactor;
	scalefactor.set(1, 1, 1); 
	pBlockRef->setScaleFactors(scalefactor);


	// XDATA 목록을 만들어 붙인다.
	ads_regapp(_T("CPFINTEXT"));	
	struct resbuf *xdata = NULL;
	xdata = ads_buildlist(AcDb::kDxfRegAppName,		_T("CPFINTEXT"),	
						  AcDb::kDxfXdAsciiString,	pCFG.getProject(),
						  AcDb::kDxfXdReal,			m_Scale,
						  AcDb::kDxfXdInteger16,	m_DataRecordId,
						  AcDb::kDxfXdInteger16,	m_Order,
						  0);

	pBlockRef->setXData(xdata);
	addToModelSpaceAndClose(pBlockRef);
	if (xdata) ads_relrb(xdata);

	return true;

}

/*****************************************************************************/
BOOL CFinText::GenerateDraging()
{
    ads_name ss, ename;
    setSysVarInt(_T("BLIPMODE"), 0);	// blipmode를 off시키고.	

	CreateLayer(_T("DEFPOINTS"));	

	// arrow 시작점에 point entity를 create한다.
	Acad::ErrorStatus es;
	es = CreatePoint(m_PList[0]);
	if (es != Acad::eOk) {
		acrx_abort(_T("Error..GenerateDraging : %d"), acadErrorStatusText(es));	
		return false;
	}

	ads_ssadd(NULL, NULL, ss);
	ads_entlast(ename);			// point entity name을 받아.
	ads_ssadd(ename, ss, ss);	// selection set에 추가 한다.

	m_Arrow.p10 = m_PList[0];
	m_Arrow.p11 = m_PList[1];
	m_Arrow.t10 = m_Arrow.p10;
	m_Arrow.t11 = m_Arrow.p11;

	m_ArrowAng = ads_angle(asDblArray(m_PList[0]), asDblArray(m_PList[1]));
	m_LeaderAng = ads_angle(asDblArray(m_PList[1]), asDblArray(m_PList[2]));
	m_ArrowLeaderCon = 0;

	double ad = RoundDn(rtd(m_ArrowAng), 4);
	double ld = RoundDn(rtd(m_LeaderAng), 4);

	if (ad == ld) m_ArrowLeaderCon = 1;		//Arrow line과 leader line은 평행임.
	
	if (ad == 0.0 || ad == 90.0 || ad == 180.0 || ad == 270.0 || ad == 360.0) 
		 m_ArrowOrtho = 1;		//Arrow line이 직교모드임.
	else m_ArrowOrtho = 0;		//Arrow line이 직교모드가 않임.

	if (m_ArrowLeaderCon) {
        if ((m_ArrowAng > dtr(90)) && (m_ArrowAng < dtr(271)))
             m_HeaderAng = m_ArrowAng - dtr(90);
        else m_HeaderAng = m_ArrowAng + dtr(90);
    }
	else m_HeaderAng = m_ArrowAng;

	double llen, lang, vang, textang;
	AcDb::TextHorzMode TextHorzMode;
	GetArrowValue(m_PList, llen, lang, vang, textang, TextHorzMode);

	double ang;
	ang = get_angle3point(m_PList[0], m_PList[1], m_PList[2]); //세점사이의 각도
	ang = RoundDn(ang, 4); // 소수4자리 반올림

	m_LeaderSpc = pCFG.getTextHeight() * m_Scale * 2.0;
	if (ang > dtr(0) && sin(ang) > dtr(0)) m_LeaderSpc = m_LeaderSpc / sin(ang);
	
	AcGePoint3d q1, q2, q3, qq;
	CString material;
	double h, w;
	CMemberPoint *mem;

	CString csText;
	csText = m_Text;
	TCHAR *text = csText.GetBuffer(csText.GetLength()+1);	
	q1 = m_PList[1];

	CreateTextStyle(pCFG.getTextUniFont(), pCFG.getTextBigFont());

	// m_Text를 +\\/ 문자로 분해하여 leader선분과 text선분의 point를 계산한다.
    TCHAR* pstr = _tcstok(text, _T("+\\"));	
    while (pstr != NULL)
	{
        ads_polar(asDblArray(q1), m_LeaderAng, m_LeaderLen, asDblArray(q2));
		ads_polar(asDblArray(q2), textang - dtr(90), 
					pCFG.getTextHeight() * m_Scale / 2.0, asDblArray(qq));
		ads_polar(asDblArray(qq), m_LeaderAng, m_Scale, asDblArray(q3));

		mem = new CMemberPoint;
		mem->p10 = q1;
		mem->p11 = q2;
		mem->t10 = q1;
		mem->t11 = q2;
		m_LeaderList.AddTail(mem);

		material = pstr;
		GetTextSize(material, pCFG.getTextHeight() * m_Scale, pCFG.getTextWidth(), w, h);

		mem = new CMemberPoint;
		mem->p10 = q3;
		ads_polar(asDblArray(mem->p10), m_HeaderAng, h, asDblArray(mem->p11));
		ads_polar(asDblArray(mem->p10), m_LeaderAng, w, asDblArray(mem->t10));
		ads_polar(asDblArray(mem->p11), m_LeaderAng, w, asDblArray(mem->t11));
		m_BoxList.AddTail(mem);

		ads_polar(asDblArray(q1), m_HeaderAng, m_LeaderSpc, asDblArray(q1));
        pstr = _tcstok(NULL, _T("+\\"));	

    }


	CMemberPoint* pm = (CMemberPoint *)m_LeaderList.GetHead();
	m_LeadHead.p10 = pm->p10;

	pm = (CMemberPoint *)m_LeaderList.GetTail();
	m_LeadHead.p11 = pm->p10;
	m_LeadHead.t10 = m_LeadHead.p10;
	m_LeadHead.t11 = m_LeadHead.p11;

	m_PBase = m_PList[2];	//text첫줄의 base point
	
	m_ScanCount = 0;
	ads_point pt;
	int rc = DragGen(ss, _T("\r재료마감 설정 point :                   "),	
						0, DragScanFunc, pt);

	while (!m_LeaderList.IsEmpty()) delete m_LeaderList.RemoveHead();
	while (!m_BoxList.IsEmpty()) delete m_BoxList.RemoveHead();

    ads_ssname(ss, 0L, ename);
	AcDbObjectId objectId;
	AcDbEntity *pEntity;
	acdbGetObjectId(objectId, ename);
	acdbOpenAcDbEntity(pEntity, objectId, AcDb::kForWrite);
	pEntity->erase();
	pEntity->close();
    ads_ssfree(ss);

    ads_redraw(NULL, 0);

    if (rc == RTNORM) return true;
    return false;

}

/*************************************************************************
  지시선 포인트배열에 의하여 재료글자의 방향과 각도를 계산한다.
  llen = Leader선분의 길이
  lang = Leader선분의 각도
  vang = Text 줄이 증가되는, LeaderHead line Radian 각도
  textang = Text 줄이 써지는 Radian 각도
  justify = Text Alignment  TEXT_LEFT, TEXT_RIGHT
-------------------------------------------------------------------------*/
void CFinText::GetArrowValue (const AcGePoint3dArray plist,
							  double& llen,
							  double& lang,
							  double& vang,
							  double& textang,
							  AcDb::TextHorzMode& TextHorzMode)
{
	lang = ads_angle(asDblArray(plist[1]), asDblArray(plist[2]));
    llen = plist[1].distanceTo(plist[2]);
    vang = ads_angle(asDblArray(plist[0]), asDblArray(plist[1]));

    if (floor(rtd(lang)) == floor(rtd(vang))) {
        if ((lang > dtr(90)) && (lang < dtr(271)))
             vang = lang - dtr(90);
        else vang = lang + dtr(90);
    }

    if ((lang > dtr(90)) && (lang < dtr(271))) {
        textang = lang - dtr(180);
        TextHorzMode = AcDb::kTextRight;
    }
    else {
        textang = lang;
        TextHorzMode = AcDb::kTextLeft;
    }

}


/////////////////////////////////////////////////////////////////////////////////
//  The function must return RTNORM if it modifies the metrix,
//  RTNONE if it doesn't, or RTERROR to terminate the transformation.
//  If the scnf funtion return RTERROR, ads_draggen() returns RTCAN.
//
int DragScanFunc (ads_point Pt, ads_matrix mat)
{
    AcGePoint3d p11, p0, p1, pc, sPt;
    double spc;
	double w, h, ad, ld;

	sPt.set(Pt[X], Pt[Y], Pt[Z]);

	//t10,t11 이전스캔후의 point.
	ads_grdraw(asDblArray(pFINTEXT.m_Arrow.t10), asDblArray(pFINTEXT.m_Arrow.t11), -1, 0);
	ad = ads_angle(asDblArray(pFINTEXT.m_Arrow.p10), asDblArray(pFINTEXT.m_Arrow.p11));
	ld = ads_angle(asDblArray(pFINTEXT.m_Arrow.t10), asDblArray(pFINTEXT.m_Arrow.t11));

	// 새로 스캔한 Pt값에 의한 point값 재 계산.
	if (pFINTEXT.m_ArrowLeaderCon)
	{
		//Arrow line과 leader line이 평행이면.
		if (RoundDn(rtd(ad), 2) == RoundDn(rtd(ld), 2))
		{
			ads_polar(asDblArray(sPt), pFINTEXT.m_LeaderAng - dtr(180), pFINTEXT.m_LeaderLen, asDblArray(p0));
			ads_polar(asDblArray(p0), pFINTEXT.m_ArrowAng + dtr(90), 1000, asDblArray(p1));
		}
		else {
			ads_polar(asDblArray(sPt), ld - dtr(180), pFINTEXT.m_LeaderLen, asDblArray(p0));
			ads_polar(asDblArray(p0), pFINTEXT.m_ArrowAng + dtr(90), 1000, asDblArray(p1));
			spc = pFINTEXT.m_Arrow.p10.distanceTo(pFINTEXT.m_Arrow.p11);
			ads_polar(asDblArray(pFINTEXT.m_Arrow.p10), ld, spc, asDblArray(pFINTEXT.m_Arrow.p11));
		}
	}
	else 
	{
		//Arrow line과 leader line이 평행이 아니면.
		ads_polar(asDblArray(sPt), pFINTEXT.m_LeaderAng - dtr(180), pFINTEXT.m_LeaderLen, asDblArray(p0));
		ads_polar(asDblArray(p0), pFINTEXT.m_ArrowAng + dtr(90), 1000, asDblArray(p1));
		if (RoundDn(rtd(ad),2) != RoundDn(rtd(ld),2)) 
		{
			spc = pFINTEXT.m_Arrow.p10.distanceTo(pFINTEXT.m_Arrow.p11);
			ads_polar(asDblArray(pFINTEXT.m_Arrow.p10), ld, spc, asDblArray(pFINTEXT.m_Arrow.p11));
		}
	}

	//Arrow line과 leader line의 교차점을 찿아 pc에 저장.
	ads_inters(asDblArray(pFINTEXT.m_Arrow.p10), asDblArray(pFINTEXT.m_Arrow.p11), 
		asDblArray(p0), asDblArray(p1), 0, asDblArray(pc));

	if (pFINTEXT.m_PList[0].distanceTo(pc) > pFINTEXT.m_LeaderSpc)
	{
		//Arrow line의 길이가 leader space보다 클 경우에 
		//Arrow line의 end point값을 보정 한다.
		pFINTEXT.m_Arrow.t11 = pc;
		pFINTEXT.m_PList[1] = pc;
	}

	/////////////////
	pFINTEXT.m_ArrowAng = ads_angle(asDblArray(pFINTEXT.m_Arrow.p10), asDblArray(pFINTEXT.m_Arrow.p11));
	double aad = RoundDn(rtd(pFINTEXT.m_ArrowAng), 2);
	if (pFINTEXT.m_AList.length() > 1)
	{
		double aa = ads_angle(asDblArray(pFINTEXT.m_AList[0]), asDblArray(pFINTEXT.m_AList[pFINTEXT.m_AList.length()-1]));
		double acd = RoundDn(rtd(aa), 2);
		if (aad == acd)
			pFINTEXT.m_Arrow.t10 = pFINTEXT.m_AList[0];
		else {
			//Arrow의 방향이 바뀌면.
			pFINTEXT.m_Arrow.t10 = pFINTEXT.m_AList[pFINTEXT.m_AList.length()-1];
			pFINTEXT.m_Arrow.p10 = pFINTEXT.m_AList[pFINTEXT.m_AList.length()-1];
			pFINTEXT.m_PList[0] = pFINTEXT.m_AList[pFINTEXT.m_AList.length()-1];
			pFINTEXT.m_AList = pFINTEXT.m_AList.reverse();
		}
	}
	/////////////////
	
	ads_grdraw(asDblArray(pFINTEXT.m_Arrow.t10), asDblArray(pFINTEXT.m_Arrow.t11), -1, 0);
	
	pFINTEXT.m_ArrowAng = ads_angle(asDblArray(pFINTEXT.m_Arrow.p10), asDblArray(pFINTEXT.m_Arrow.p11));
	//header line angle값을 보정 한다.
	if (pFINTEXT.m_ArrowLeaderCon)
	{
		//Arrow line과 leader line이 평행이면.
        if ((pFINTEXT.m_ArrowAng > dtr(90)) && (pFINTEXT.m_ArrowAng < dtr(271)))
			 pFINTEXT.m_HeaderAng = pFINTEXT.m_ArrowAng - dtr(90);
        else pFINTEXT.m_HeaderAng = pFINTEXT.m_ArrowAng + dtr(90);
    }
	else pFINTEXT.m_HeaderAng = pFINTEXT.m_ArrowAng;
		

	CMemberPoint* tbox;
	CMemberPoint* pm;
	POSITION pos;
	POSITION position = pFINTEXT.m_LeaderList.GetHeadPosition(); 
	
	int id = 0;
	while (position != NULL) 
	{
		pm = (CMemberPoint *)pFINTEXT.m_LeaderList.GetNext(position);
		if (id == 0) {
			pFINTEXT.m_LeaderAng = ads_angle(asDblArray(pm->t10), asDblArray(pm->t11));
			pFINTEXT.m_LeaderLen = pm->p10.distanceTo(pm->p11);
		}

		if (pFINTEXT.m_ArrowLeaderCon) {
			if (pFINTEXT.m_ScanCount) 
				ads_grdraw(asDblArray(pm->t10), asDblArray(pm->t11), -1, 0);
		}
		else {
			if (pFINTEXT.m_ArrowOrtho) {
				if (id > 0) {
					if (pFINTEXT.m_ScanCount) 
						ads_grdraw(asDblArray(pm->t10), asDblArray(pm->t11), -1, 0);
				}
			}
			else {
				if (pFINTEXT.m_ScanCount) 
					ads_grdraw(asDblArray(pm->t10), asDblArray(pm->t11), -1, 0);
			}
		}

		ads_polar(asDblArray(pFINTEXT.m_PList[1]), pFINTEXT.m_HeaderAng, id * pFINTEXT.m_LeaderSpc, asDblArray(pm->t10));
		if (pFINTEXT.m_ArrowLeaderCon)
		{
			ads_polar(asDblArray(pm->t10), pFINTEXT.m_ArrowAng, pFINTEXT.m_LeaderLen, asDblArray(pm->t11));
		}
		else {
			ads_polar(asDblArray(pm->t10), pFINTEXT.m_LeaderAng, pFINTEXT.m_LeaderLen, asDblArray(pm->t11));
			ads_polar(Pt, pFINTEXT.m_HeaderAng, 1000, asDblArray(p0));
			ads_inters(asDblArray(pm->t10), asDblArray(pm->t11), 
						Pt, asDblArray(p0), 0, asDblArray(pm->t11));
			//intersPt(pm->t10, pm->t11, asPnt3d(Pt), p0, pm->t11);
		}

		if (pFINTEXT.m_ArrowLeaderCon) 
			ads_grdraw(asDblArray(pm->t10), asDblArray(pm->t11), -1, 0);
		else {
			if (pFINTEXT.m_ArrowOrtho) {
				if (id > 0) 
					ads_grdraw(asDblArray(pm->t10), asDblArray(pm->t11), -1, 0);
			}
			else ads_grdraw(asDblArray(pm->t10), asDblArray(pm->t11), -1, 0);
		}

		if (id == 0) pFINTEXT.m_PList[2] = pm->t11;
		pFINTEXT.m_LeaderAng = ads_angle(asDblArray(pm->t10), asDblArray(pm->t11));

		pos = pFINTEXT.m_BoxList.FindIndex(id);
		tbox = (CMemberPoint *)pFINTEXT.m_BoxList.GetAt(pos);

		if (pFINTEXT.m_ScanCount)
		{
			ads_grdraw(asDblArray(tbox->p10), asDblArray(tbox->t10), -1, 0);
			ads_grdraw(asDblArray(tbox->p11), asDblArray(tbox->t11), -1, 0);
			ads_grdraw(asDblArray(tbox->p10), asDblArray(tbox->p11), -1, 0);
			ads_grdraw(asDblArray(tbox->t10), asDblArray(tbox->t11), -1, 0);
		}
		w = tbox->p10.distanceTo(tbox->t10);
		h = tbox->p10.distanceTo(tbox->p11);
		ads_polar(asDblArray(pm->t11), pFINTEXT.m_LeaderAng, pFINTEXT.m_Scale, asDblArray(p11));
		ads_polar(asDblArray(p11), pFINTEXT.m_LeaderAng - dtr(90), h/2.0, asDblArray(tbox->p10));
		ads_polar(asDblArray(tbox->p10), pFINTEXT.m_LeaderAng + dtr(90), h, asDblArray(tbox->p11));
		ads_polar(asDblArray(tbox->p10), pFINTEXT.m_LeaderAng, w, asDblArray(tbox->t10));
		ads_polar(asDblArray(tbox->p11), pFINTEXT.m_LeaderAng, w, asDblArray(tbox->t11));
		ads_grdraw(asDblArray(tbox->p10), asDblArray(tbox->t10), -1, 0);
		ads_grdraw(asDblArray(tbox->p11), asDblArray(tbox->t11), -1, 0);
		ads_grdraw(asDblArray(tbox->p10), asDblArray(tbox->p11), -1, 0);
		ads_grdraw(asDblArray(tbox->t10), asDblArray(tbox->t11), -1, 0);

		id++;
    }

	if (pFINTEXT.m_LeaderList.GetCount() > 1) {
		if (pFINTEXT.m_ScanCount) 
			ads_grdraw(asDblArray(pFINTEXT.m_LeadHead.t10), asDblArray(pFINTEXT.m_LeadHead.t11), -1, 0);
		
		pFINTEXT.m_LeadHead.t10 = pFINTEXT.m_Arrow.t11;
		spc = pFINTEXT.m_LeadHead.p10.distanceTo(pFINTEXT.m_LeadHead.p11);
		ads_polar(asDblArray(pFINTEXT.m_LeadHead.t10), pFINTEXT.m_HeaderAng, spc, asDblArray(pFINTEXT.m_LeadHead.t11));
		ads_grdraw(asDblArray(pFINTEXT.m_LeadHead.t10), asDblArray(pFINTEXT.m_LeadHead.t11), -1, 0);
	}

	pFINTEXT.m_ScanCount = 1;

    return RTNONE;

}
