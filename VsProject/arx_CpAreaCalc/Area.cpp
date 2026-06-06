
#include "stdafx.h"
#include "area.h"
#include "utility.h"
#include "ConfigDlg.h"
#include <math.h>


CArea gArea;
tDoubleLinkList<tAREA>	m_AreaList;
AcDbObjectIdArray		m_ObjectArray;

//////////////////////////////////////////////////////////////////////
CArea::CArea()
{
}

CArea::~CArea()
{
	if (m_VertexList.Count()) m_VertexList.FreeAll();
	if (m_ArcList.Count()) m_ArcList.FreeAll();
	
}
void CArea::ClearVertexList()
{
	m_VertexList.FreeAll();
	m_ArcList.FreeAll();
}
//////////////////////////////////////////////////////////////////////
BOOL CArea::DoAreaCalc(AcDbObjectId PolyId, const int AddMode)
{

	m_Scale	= acdbCurDwg()->ltscale();
	m_AddMode = AddMode;

	//m_PolyId = PolyId;
	AcDbObject *pObj;
	Acad::ErrorStatus es = acdbOpenObject(pObj, PolyId, AcDb::kForRead);

	if (pObj->isKindOf(AcDbPolyline::desc()) == Adesk::kTrue) {
		//LWPOLYLINE
		Make2dPolyLineVertexList(pObj);
	}
	else if (pObj->isKindOf(AcDb3dPolyline::desc()) == Adesk::kTrue) {
		//POLYLINE
		Make3dPolyLineVertexList(pObj);
	}
	pObj->close();

	int maxn = m_VertexList.Count();
	if (maxn < 2) {
		AfxMessageBox(_T("면적 계산할 Vertex List가 없습니다.")); 
		return FALSE;
	}

	//중복된 Vertex는 List에서 지운다.
	DeleteEqualVertex();

	//선분이 서로 교차히는지 검토하여 교차하는 선분이 있을 시
	//면적 계산을 취소 한다.
	int rc, count = 0;
	int i, j, k;
	maxn = m_VertexList.Count();
	tVERTEX *pThis, *pNext, *pV1, *pV2;
	for (i = 0; i < maxn-1; i++)
	{
		pThis = m_VertexList.Goto(i);
		pNext = m_VertexList.Goto(i+1);
		if (i == maxn-2) break;
		for (j = i+1; j < maxn; j++)
		{
			k = j+1;
			if (k == maxn) k = 0;
			pV1 = m_VertexList.Goto(j);
			pV2 = m_VertexList.Goto(k);
			rc = IsLineIntersection(pThis->pt, pNext->pt, pV1->pt, pV2->pt);
			if (rc == 1) count++;
		}
	}
	if (count > 0) {
		CString msg;
		msg.Format(_T("선분이 서로 교차하여 면적을 계산할 수 없습니다..=%d "),count); 
		AfxMessageBox(msg);
		return FALSE;
	}

	// Box를 위치시킬 기본 점을 구한다----------------------------------
	double maxX = 0;
	double maxY = 0;
	m_LengthPolyline = 0;
	pThis = m_VertexList.Top();
    while (pThis) 
	{
		if (pThis->pt.x > maxX) maxX = pThis->pt.x;
		if (pThis->pt.y > maxY) maxY = pThis->pt.y;
        pNext = m_VertexList.CurNextPtr();
		m_LengthPolyline = m_LengthPolyline + pThis->pt.distanceTo(pNext->pt);
        pThis = m_VertexList.Next();
    }
	m_BoxPt.x = maxX;
	m_BoxPt.y = maxY;
	m_BoxPt.z = 0.0;

	CreateTextStyle(gConfig.m_sUniFont, gConfig.m_sBigFont);

	if (m_ArcList.Count() > 0) CalcArcArea();

	BOOL bTri, bRec, bTra;
	for (;;)
	{
		bRec = FindRectangleArea();
		if (!bRec) {
			bTra = FindTrapezoidArea();
			if (!bTra) bTri = FindTriangleArea();
		}

		if (m_VertexList.Count() < 3) break;
	}
	
	if (m_VertexList.Count()) m_VertexList.FreeAll();
	if (m_ArcList.Count()) m_ArcList.FreeAll();

	return TRUE;

}

/////////////////////////////////////////////////////////////////////////
void CArea::Make2dPolyLineVertexList(const AcDbObject *pObj)
{
	AcDbPolyline *pPoly;
	if ((pPoly = AcDbPolyline::cast(pObj)) == NULL) return;

	double bulge, arc_bulge;
    AcGePoint2d pt, arc_p10, arc_p11, startpt;
    bool check_arc = false;
	unsigned int maxn = pPoly->numVerts();

    for (unsigned int i = 0; i < maxn; i++) {

		pPoly->getPointAt(i, pt); 
		if (i == 0) startpt = pt;
		pPoly->getBulgeAt(i, bulge);

		tVERTEX *pV = (tVERTEX *) new tVERTEX;
		pV->pt.x = pt.x;
		pV->pt.y = pt.y;
		pV->pt.z = 0;
		m_VertexList.Add(pV);

		if (bulge != 0.0) {
            if (check_arc) {
                arc_p11 = pt;
				tARC *pArc = (tARC *) new tARC;
				pArc->p10.x = arc_p10.x;
				pArc->p10.y = arc_p10.y;
				pArc->p10.z = 0;
				pArc->p11.x = arc_p11.x;
				pArc->p11.y = arc_p11.y;
				pArc->p11.z = 0;
				pArc->bulge = arc_bulge;
				m_ArcList.Add(pArc);
                arc_p10 = pt;
                arc_bulge = bulge;
            }
            else {
                arc_p10 = pt;
                arc_bulge = bulge;
                check_arc = true;
            }
        }
		else if (bulge == 0.0) {
            if (check_arc) {
                arc_p11 = pt;
				tARC *pArc = (tARC *) new tARC;
				pArc->p10.x = arc_p10.x;
				pArc->p10.y = arc_p10.y;
				pArc->p10.z = 0;
				pArc->p11.x = arc_p11.x;
				pArc->p11.y = arc_p11.y;
				pArc->p11.z = 0;
				pArc->bulge = arc_bulge;
				m_ArcList.Add(pArc);
            }
            check_arc = false;
        }

    }
	
	if (check_arc) {
        arc_p11 = startpt;
		tARC *pArc = (tARC *) new tARC;
		pArc->p10.x = arc_p10.x;
		pArc->p10.y = arc_p10.y;
		pArc->p10.z = 0;
		pArc->p11.x = arc_p11.x;
		pArc->p11.y = arc_p11.y;
		pArc->p11.z = 0;
		pArc->bulge = arc_bulge;
		m_ArcList.Add(pArc);
    }


}
/////////////////////////////////////////////////////////////////////////
void CArea::Make3dPolyLineVertexList(const AcDbObject *pObj)
{
	AcDb3dPolyline *pPoly;
	if ((pPoly = AcDb3dPolyline::cast(pObj)) == NULL) return;

    AcGePoint3d pt;

	AcDbObjectIterator* vertexIter = pPoly->vertexIterator();
	ASSERT(vertexIter != NULL);
	if (vertexIter == NULL) return;

	AcDb3dPolylineVertex* vertex;
	for (; !vertexIter->done(); vertexIter->step()) {
		if (acdbOpenObject(vertex, vertexIter->objectId(), AcDb::kForRead) == Acad::eOk) {
			if (vertex->vertexType() == AcDb::k3dSimpleVertex) {
				pt = vertex->position();
				tVERTEX *pV = (tVERTEX *) new tVERTEX;
				pV->pt.x = pt.x;
				pV->pt.y = pt.y;
				pV->pt.z = 0;
				m_VertexList.Add(pV);
			}
			vertex->close();
		}
	}
	delete vertexIter;

}
//////////////////////////////////////////////////////////////////////
BOOL CArea::IsInSidePolyline(AcGePoint3d pt1, AcGePoint3d pt2)
{
 tVERTEX *pThis, *pNext;
    AcGePoint3d p1, p2, p3, p4, q1;
    int rc;
    double ang, len;
 
    p1 = pt1;
    p2 = pt2;
    pThis = m_VertexList.Top();
    while (pThis) 
 {
        p3 = pThis->pt;
        pNext = m_VertexList.CurNextPtr();
        p4 = pNext->pt;
  rc = IsLineIntersection(p1, p2, p3, p4);
        if (rc == 1) return FALSE;// file://교차하는경우
        pThis = m_VertexList.Next();
    }
 
    ang = ads_angle(asDblArray(pt1), asDblArray(pt2));
    len = pt1.distanceTo(pt2) / 2.0;
    ads_polar(asDblArray(pt1), ang, len, asDblArray(p1));
 ads_polar(asDblArray(p1), dtr(0), m_LengthPolyline, asDblArray(p2));
 
    int countx = 0;
    pThis = m_VertexList.Top();
    while (pThis) {
        p3 = pThis->pt;
        pNext = m_VertexList.CurNextPtr();
        p4 = pNext->pt;
        rc = IsLineIntersection(p1, p2, p3, p4);
        if (rc > 0) countx++;
        pThis = m_VertexList.Next();
    }
 ads_polar(asDblArray(p1), dtr(90), m_LengthPolyline, asDblArray(p2));
 int county = 0;
 pThis = m_VertexList.Top();
    while (pThis) {
        p3 = pThis->pt;
        pNext = m_VertexList.CurNextPtr();
        p4 = pNext->pt;
        rc = IsLineIntersection(p1, p2, p3, p4);
        if (rc > 0) county++;
        pThis = m_VertexList.Next();
    }
 
    double mdx = fmod((double)countx, 2.0);
 double mdy = fmod((double)county, 2.0);
    if (mdx == 1.0 || mdy == 1.0) return TRUE;
    return FALSE;
 
}
/////////////////////////////////////////////////////////////////
// 사다리꼴형을 찿아 삼각형으로 분활하여 계산.
BOOL CArea::FindTrapezoidArea()
{
	AcDbObjectId lineId;
	tVERTEX *pV1, *pV2, *pV3, *pV4;
	int i, maxn, count, rc;
	int i1, i2, i3, i4;
	BOOL ts;
	double s1, s2, s3, s4, f1, f2;
	ads_point pc;

	maxn = m_VertexList.Count();
	if (maxn < 4) return FALSE;

	count = 0;
	for (i = 0; i < maxn; i++)
	{
		i1 = i;
		i2 = i1 + 1; if (i2 >= maxn) i2 = 0;
		i3 = i2 + 1; if (i3 >= maxn) i3 = 0;
		i4 = i3 + 1; if (i4 >= maxn) i4 = 0;
		pV1 = m_VertexList.Goto(i1);
		pV2 = m_VertexList.Goto(i2);
		pV3 = m_VertexList.Goto(i3);
		pV4 = m_VertexList.Goto(i4);
		if (pV1 && pV2 && pV3 && pV4)
		{
			//사각형을 닫는 선분이 polyline안에 있는지 검토 
			ts = IsInSidePolyline(pV1->pt, pV4->pt);
			if (ts == TRUE)
			{
				//대각점을 잇는 선분이 서로 교차 하는 지 검토
				rc = ads_inters(asDblArray(pV1->pt), asDblArray(pV3->pt),
								asDblArray(pV2->pt), asDblArray(pV4->pt), 
								1, pc);
				if (rc == RTNORM)
				{
					//대각선이교차하는경우는 사각형을 이루고 있다.
					s1 = ads_distance(pc, asDblArray(pV1->pt));
					s2 = ads_distance(pc, asDblArray(pV2->pt));
					s3 = ads_distance(pc, asDblArray(pV3->pt));
					s4 = ads_distance(pc, asDblArray(pV4->pt));
					f1 = min(s1,s3);
					f2 = min(s2,s4);
					
					CreateLayer(gConfig.m_sLayerLine, gConfig.m_iColorLine);
					if (m_VertexList.Count() > 4) {
						CreateLine(lineId, pV1->pt, pV4->pt);
						m_ObjectArray.append(lineId);
					}
					if (f1 < f2) {
						CreateLine(lineId, pV1->pt, pV3->pt);
						m_ObjectArray.append(lineId);
						CalcTriangle(pV1->pt, pV3->pt, pV2->pt);
						CalcTriangle(pV1->pt, pV3->pt, pV4->pt);
					}
					else {
						CreateLine(lineId, pV2->pt, pV4->pt);
						m_ObjectArray.append(lineId);
						CalcTriangle(pV2->pt, pV4->pt, pV1->pt);
						CalcTriangle(pV2->pt, pV4->pt, pV3->pt);
					}
					count++;
					
				}
			}
		}
		if (count) break;
	}

	if (count)
	{
		//사각성분의 2번째와 3번째의 절점을 삭제한다.
		pV2 = m_VertexList.Goto(i2);
		m_VertexList.SetDeleteMark();
		pV3 = m_VertexList.Goto(i3);
		m_VertexList.SetDeleteMark();
		m_VertexList.DeleteAllMarked();
		return TRUE;
	}

	return FALSE;

}
////////////////////////////////////////////////////////////////////
//사다리꼴을 제외한 삼각꼴을 찿아 삼각면적을 구한다.  
BOOL CArea::FindTriangleArea()
{
	tVERTEX *pVm, *pV1, *pV2;
	double ang, minang;
	int id, i, maxn, count;
	BOOL ts;

	maxn = m_VertexList.Count();
	if (maxn < 3) return FALSE;

	count = 0;
	id = -1;
	for (i = 0; i < maxn; i++)
	{
		pVm = m_VertexList.Goto(i);
		pV1 = m_VertexList.CurPrevPtr();
		pV2 = m_VertexList.CurNextPtr();
		if (pVm && pV1 && pV2)
		{
			ts = IsInSidePolyline(pV1->pt, pV2->pt);
			if (ts == TRUE)
			{
				ang = GetAngle3Point(pV1->pt, pVm->pt, pV2->pt);
				if (count == 0) { 
					minang = ang; 
					id = i;
				}
				else { 
					if (ang < minang) { minang = ang; id = i; }
				}
				count++;
			}
		}
	}

	AcDbObjectId lineId;
	if (count)
	{
		pVm = m_VertexList.Goto(id);
		pV1 = m_VertexList.CurPrevPtr();
		pV2 = m_VertexList.CurNextPtr();
		if (pVm && pV1 && pV2) {
			CreateLayer(gConfig.m_sLayerLine, gConfig.m_iColorLine);
			if (m_VertexList.Count() > 3) {
				CreateLine(lineId, pV1->pt, pV2->pt);
				m_ObjectArray.append(lineId);
			}
			CalcTriangle(pV1->pt, pV2->pt, pVm->pt);
		}
		m_VertexList.FreeCur(); //삼각형의 중간점 pVm 삭제 
		
		return TRUE;
	}

	return FALSE;

}

//////////////////////////////////////////////////////////////////////
BOOL CArea::FindRectangleArea()
{
    int rc;
    tVERTEX *pV0, *pV1, *pV2, *pV3, *pV4, *pV5;
    double a012, a123, a234, a345, len12, len34;
    AcGePoint3d p1, p2, p3, p4;
    AcDbObjectId objId;

	int maxn = m_VertexList.Count();
    if (maxn < 4) return FALSE;

	int i1, i2, i3, i4;
    int count = 0;
	double ang, len;
	int i = 0;
	int cycle = 0;

	for (;;)
    {

		i1 = i;
		i2 = i1 + 1; if (i2 >= maxn) i2 = 0;
		i3 = i2 + 1; if (i3 >= maxn) i3 = 0;
		i4 = i3 + 1; if (i4 >= maxn) i4 = 0;
		
		pV1 = m_VertexList.Goto(i1);
		if (!pV1) return FALSE;
		pV0 = m_VertexList.CurPrevPtr();
		if (!pV0) return FALSE;
		pV2 = m_VertexList.Goto(i2);
		if (!pV2) return FALSE;
		pV3 = m_VertexList.Goto(i3);
		if (!pV3) return FALSE;
		pV4 = m_VertexList.Goto(i4);
		if (!pV4) return FALSE;
		pV5 = m_VertexList.CurNextPtr();
		if (!pV5) return FALSE;

		a012 = RoundUp(rtd(GetAngle3Point(pV0->pt, pV1->pt, pV2->pt)), 4);
		a123 = RoundUp(rtd(GetAngle3Point(pV1->pt, pV2->pt, pV3->pt)), 4);
		a234 = RoundUp(rtd(GetAngle3Point(pV2->pt, pV3->pt, pV4->pt)), 4);
		a345 = RoundUp(rtd(GetAngle3Point(pV3->pt, pV4->pt, pV5->pt)), 4);

        if ((a123 == 90.0) && (a234 == 90.0)) 
		{
            rc = IsInSidePolyline(pV1->pt, pV4->pt);
            if (rc == TRUE) 
			{
                p1 = pV1->pt;
                p2 = pV2->pt;
                p3 = pV3->pt;
                p4 = pV4->pt;
                len12 = RoundUp(p1.distanceTo(p2), 0);
                len34 = RoundUp(p3.distanceTo(p4), 0);
                if (len12 == len34)
				{
					//양변의 길이가 동일 하면
                    if (a012 == 90.0) {
						m_VertexList.Goto(i1);
						m_VertexList.SetDeleteMark();
						m_VertexList.Goto(i2);
						m_VertexList.SetDeleteMark();
                    }
                    else {
						m_VertexList.Goto(i2);
						m_VertexList.SetDeleteMark();
                    }

                    if (a345 == 90.0) {
						m_VertexList.Goto(i3);
						m_VertexList.SetDeleteMark();
						m_VertexList.Goto(i4);
						m_VertexList.SetDeleteMark();
                    }
                    else {
						m_VertexList.Goto(i3);
						m_VertexList.SetDeleteMark();
                    }
                }
                else if (len12 < len34)
				{
					ang = ads_angle(asDblArray(p3), asDblArray(p4));
					len = p1.distanceTo(p2);
                    ads_polar(asDblArray(p3), ang, len, asDblArray(p4));
                    pV3->pt = p4;
                    if (a012 == 90.0) 
					{
						m_VertexList.Goto(i1);
						m_VertexList.SetDeleteMark();
						m_VertexList.Goto(i2);
						m_VertexList.SetDeleteMark();
                    }
                    else 
					{
						m_VertexList.Goto(i2);
						m_VertexList.SetDeleteMark();
                    }
                }
                else if (len12 > len34)
				{
					ang = ads_angle(asDblArray(p2), asDblArray(p1));
					len = p3.distanceTo(p4);
                    ads_polar(asDblArray(p2), ang, len, asDblArray(p1));
                    pV2->pt = p1;
                    if (a345 == 90.0)
					{
						m_VertexList.Goto(i3);
						m_VertexList.SetDeleteMark();
						m_VertexList.Goto(i4);
						m_VertexList.SetDeleteMark();
                    }
                    else 
					{
						m_VertexList.Goto(i3);
						m_VertexList.SetDeleteMark();
                    }
                }
				CalcRectangle(p1, p2, p3, p4);
				m_VertexList.DeleteAllMarked();
				CreateLayer(gConfig.m_sLayerLine, gConfig.m_iColorLine);
				if (m_VertexList.Count() > 2) {
					CreateLine(objId, p1, p4);
					m_ObjectArray.append(objId);
				}
                count++;
				i++;
            }
			else i++;
		}
		else i++;

		// Vertex가 새로 변경 되었고, 이웃 선분이 서로 평행 연속 선분이면
		// 그 Vertex를 삭제한다.
		if (count) DeleteContinuityVertexNode();

		maxn = m_VertexList.Count();
		if (maxn < 4) break;
		if (i >= maxn) break;

    }
	
	if (count) return TRUE;
	return FALSE;

}

///////////////////////////////////////////////////////////////////
void CArea::DeleteContinuityVertexNode()
{
    tVERTEX *pPrev, *pNext;
    double a1, a2, ang;
    int count = 0;

	int m =  m_VertexList.Count()-1;
    tVERTEX *pThis = m_VertexList.Top();
    while (pThis)
	{
		int i = m_VertexList.CurNo();
		pPrev = m_VertexList.CurPrevPtr();
		pNext = m_VertexList.CurNextPtr();
        a1 = ads_angle(asDblArray(pThis->pt), asDblArray(pPrev->pt));
        a2 = ads_angle(asDblArray(pThis->pt), asDblArray(pNext->pt));
        ang = RoundUp(rtd(fabs(a1 - a2)), 4);
        if (ang == 0.0 || ang == 180.0 || ang == 360.0)	{
			m_VertexList.SetDeleteMark();
			count++;
		}
        pThis = m_VertexList.Next();
    }
	if (count) m_VertexList.DeleteAllMarked();

}
/////////////////////////////////////////////////////////////////
void CArea::DeleteEqualVertex()
{
    tVERTEX *pThis, *pNext;
    double len;
	int count = 0;

    pThis = m_VertexList.Top();
    while (pThis) 
	{
		pNext = m_VertexList.CurNextPtr();
        len = RoundUp(pThis->pt.distanceTo(pNext->pt), 4);
        if (len == 0.0) {
            m_VertexList.SetDeleteMark();
            count++;
        }
        pThis = m_VertexList.Next();
    }
	if (count) m_VertexList.DeleteAllMarked();

}
////////////////////////////////////////////////////////////////////////
BOOL CArea::IsInSideArc(const AcGePoint3d pc, const AcGePoint3d pt1)
{
	tVERTEX *pThis, *pNext;
    AcGePoint3d p1, p2, p3, p4;
    int rc, count, endp;

	double ang = ads_angle(asDblArray(pt1), asDblArray(pc));
    ads_polar(asDblArray(pt1), ang, m_LengthPolyline, asDblArray(p1));
    
	count = 0;
	endp = 0;
    pThis = m_VertexList.Top();
    while (pThis)
	{
        p3 = pThis->pt;
        pNext = m_VertexList.CurNextPtr();
        p4 = pNext->pt;
		rc = IsLineIntersection(pt1, p1, p3, p4);
        if (rc > 0) {
            count++;
        }
        else if (rc == 0) {
			endp++;
			if (endp == 2) {
				count++;
				endp = 0;
			}
        }
        pThis = m_VertexList.Next();
    }
    double md = fmod((double)count, 2.0);
    if (md == 1.0) return TRUE;
    return FALSE;

}

////////////////////////////////////////////////////////////////////
void CArea::CalcArcArea()
{
    AcGePoint3d p10, p11, p0, p1, pc;
    double bulge, ang, dgr, r, len, a, x;
    double area, spc, textH;
	CString string;
    TCHAR nos[8]; 
    BOOL bRc;
    AcDbObjectId objId;

    tARC *pArc = m_ArcList.Top();
    while (pArc)
	{
        p10 = pArc->p10;
        p11 = pArc->p11;
        bulge = pArc->bulge;

        ang = ads_angle(asDblArray(p10), asDblArray(p11));
        len = p10.distanceTo(p11) / 2.0;
        ads_polar(asDblArray(p10), ang, len, asDblArray(p0));

        if (fabs(bulge) == 1.0)
		{
            // 180도의 Arc
            dgr = 180.0;
            if (bulge > 0) a = ang + dtr(90);
            else a = ang - dtr(90);
            spc = len;
            pc = p0;
            ads_polar(asDblArray(p0), a-dtr(180), spc/2.0, asDblArray(p1));

			// ryu code -> 최종 합산 면적에만 반올림
			//if (gConfig.m_bRoundUpCalc)
			//	 r = RoundUp(len/1000.0, gConfig.m_iDigitCalc);
			//else r = RoundDn(len/1000.0, gConfig.m_iDigitCalc);
			//	
			//area = gConfig.m_Pi * r * r * 180.0 / 360.0;
			//if (gConfig.m_bRoundUpArea)
			//	 area = RoundUp(area, gConfig.m_iDigitArea);
			//else area = RoundDn(area, gConfig.m_iDigitArea);
			r = len/1000.0;
			area = gConfig.m_Pi * r * r * 180.0 / 360.0;

			CString fm;
			fm.Format(_T("%s X %%.%df X %%.%df X 180/360"),  
				gConfig.getPiString(), 
				gConfig.m_iDigitCalc, gConfig.m_iDigitCalc);
            string.Format(fm, r ,r);

        }
        else if (fabs(bulge) < 1.0)
		{
			// 180도 미만의 Arc
            dgr = atan(fabs(bulge)) * 4.0;
            a = dgr / 2.0;
            x = len / tan(a);
			
            if (bulge > 0) a = ang + dtr(90);
            else a = ang - dtr(90);
            
            ads_polar(asDblArray(p0), a, x, asDblArray(pc));
            spc = p10.distanceTo(pc) - x;

            ads_polar(asDblArray(p0), 
					  ads_angle(asDblArray(pc), asDblArray(p0)),
					  spc/2.0, asDblArray(p1));
			
			// ryu code -> 최종 합산 면적에만 반올림
			//if (gConfig.m_bRoundUpCalc) {
			//	r = RoundUp(p10.distanceTo(pc)/1000.0, gConfig.m_iDigitCalc);
			//	dgr = RoundUp(rtd(dgr), gConfig.m_iDigitCalc);
			//	len = RoundUp(len*2.0/1000.0, gConfig.m_iDigitCalc);
			//	x = RoundUp(x/1000.0, gConfig.m_iDigitCalc);
			//}
			//else {
			//	r = RoundDn(p10.distanceTo(pc)/1000.0, gConfig.m_iDigitCalc);
			//	dgr = RoundDn(rtd(dgr), gConfig.m_iDigitCalc);
			//	len = RoundDn(len*2.0/1000.0, gConfig.m_iDigitCalc);
			//	x = RoundDn(x/1000.0, gConfig.m_iDigitCalc);
			//}
			//
			//area = (gConfig.m_Pi * r * r * dgr / 360.0) - (len * x / 2.0);
			//if (gConfig.m_bRoundUpArea)
			//	 area = RoundUp(area, gConfig.m_iDigitArea);
			//else area = RoundDn(area, gConfig.m_iDigitArea);
			r = p10.distanceTo(pc)/1000.0;
			dgr = rtd(dgr);
			len = len*2.0/1000.0;
			x = x/1000.0;
			area = (gConfig.m_Pi * r * r * dgr / 360.0) - (len * x / 2.0);

			CString fm;
			fm.Format(_T("%s X %%.%df X %%.%df X %%.%df/360 - %%.%df X %%.%df / 2"), 
				gConfig.getPiString(),
				gConfig.m_iDigitCalc, gConfig.m_iDigitCalc, gConfig.m_iDigitCalc, 
				gConfig.m_iDigitCalc, gConfig.m_iDigitCalc);
            string.Format(fm, r, r, dgr, len, x);

        }
        else if (fabs(bulge) > 1.0)
		{
			// 180도 이상인 Arc
            dgr = atan(fabs(bulge)) * 4.0;
            a = dtr(360.0) - dgr/2.0;
            x = len / tan(a);

            if (bulge > 0) a = ang - dtr(90);
            else a = ang + dtr(90);

            ads_polar(asDblArray(p0), a, x, asDblArray(pc));

            spc = p10.distanceTo(pc) + x;
            ads_polar(asDblArray(p0), 
					  ads_angle(asDblArray(p0), asDblArray(pc)),
					  spc/2.0, asDblArray(p1));
			
			// ryu code -> 최종 합산 면적에만 반올림
			//if (gConfig.m_bRoundUpCalc) {
			//	r = RoundUp(p10.distanceTo(pc)/1000.0, gConfig.m_iDigitCalc);
			//	dgr = RoundUp(rtd(dgr), gConfig.m_iDigitCalc);
			//	len = RoundUp(len*2.0/1000.0, gConfig.m_iDigitCalc);
			//	x = RoundUp(x/1000.0, gConfig.m_iDigitCalc);
			//}
			//else {
			//	r = RoundDn(p10.distanceTo(pc)/1000.0, gConfig.m_iDigitCalc);
			//	dgr = RoundDn(rtd(dgr), gConfig.m_iDigitCalc);
			//	len = RoundDn(len*2.0/1000.0, gConfig.m_iDigitCalc);
			//	x = RoundDn(x/1000.0, gConfig.m_iDigitCalc);
			//}

            //area = (gConfig.m_Pi * r * r * dgr / 360.0)+(len * x / 2.0);
			//if (gConfig.m_bRoundUpArea)
			//	 area = RoundUp(area, gConfig.m_iDigitArea);
			//else area = RoundDn(area, gConfig.m_iDigitArea);
			r = p10.distanceTo(pc)/1000.0;
			dgr = rtd(dgr);
			len = len*2.0/1000.0;
			x = x/1000.0;
			area = (gConfig.m_Pi * r * r * dgr / 360.0)+(len * x / 2.0);

			CString fm;
			fm.Format(_T("%s X %%.%df X %%.%df X %%.%df/360 + %%.%df X %%.%df / 2"), 
				gConfig.getPiString(),
				gConfig.m_iDigitCalc, gConfig.m_iDigitCalc, gConfig.m_iDigitCalc, 
				gConfig.m_iDigitCalc, gConfig.m_iDigitCalc);
            string.Format(fm, r, r, dgr, len, x);

        }

		CString temp;
        bRc =  IsInSideArc(pc, p1);
        if (bRc == TRUE) {
			//안으로 오목한 Arc 
			if (m_AddMode == 1) {
				temp.Format(_T("-(%s)"), string); 
				string = temp;
				area = area * (-1);
			}
			
		}
		else {
			//밖으로 볼록한 Arc
			if (m_AddMode == -1) {
				temp.Format(_T("-(%s)"), string); 
				string = temp;
				area = area * (-1);
			}
		}

		int no;
		tAREA *pArea = m_AreaList.Bottom();
		if (pArea == NULL) no = 1;
		else {
			if (pArea->no == -1) {
				m_AreaList.FreeCur();
				pArea = m_AreaList.Bottom();
			}
			if (pArea->no > 0) no = pArea->no + 1;
			else {
				pArea = m_AreaList.CurPrevPtr();
				no = pArea->no + 1;
			}
		}
		_stprintf(nos, _T("%d"), no); 

        ads_polar(asDblArray(p0), 
				  ads_angle(asDblArray(p0), asDblArray(p1)),
				  spc/2.0, asDblArray(p0));

        CreateLayer(gConfig.m_sLayerLine, gConfig.m_iColorLine);
		CreateLine(objId, p10, p11);
		m_ObjectArray.append(objId);

		textH = m_Scale * gConfig.m_dTextHeight;
		CreateCircle(objId, p0, textH);
		m_ObjectArray.append(objId);
        CreateLayer(gConfig.m_sLayerText, gConfig.m_iColorText);
		CreateText(objId, nos, p0, textH, 0, AcDb::kTextCenter, AcDb::kTextVertMid);
		m_ObjectArray.append(objId);

		pArea = new tAREA;
		if (pArea != NULL)
		{
			pArea->no = no;
			pArea->objectId = objId;
			pArea->string = string;
			pArea->area = area;
			m_AreaList.Add(pArea);
		}

        pArc = m_ArcList.Next();

    }

}

void perpendicular(ads_point pt1, ads_point pt2, ads_point& pt3)
{
	double angle;
	ads_point pt4;
	angle = ads_angle(pt1, pt2);
	angle = rtd(angle);
	angle = angle - 90;
	if (angle < 0) angle = 360 + angle;
	ads_polar(pt3, dtr(angle), 1000, pt4);
	ads_inters(pt1, pt2, pt3, pt4, 0, pt3);
}

//////////////////////////////////////////////////////////////////////////////////
void CArea::CalcTriangle(AcGePoint3d p1, AcGePoint3d p2, AcGePoint3d p3)
{
    double len1, len2, len3, ang, a;
    double a123, a231, a312, base, height;
    AcGePoint3d pt1, pt2, pt3, p0, q1, q2, q3;
	int no;
    TCHAR nos[8]; 
	AcDbObjectId objId;

	CreateLayer(gConfig.m_sLayerLine, gConfig.m_iColorLine);
	double textH = gConfig.m_dTextHeight * m_Scale;

    len1 = p1.distanceTo(p2);
    len2 = p2.distanceTo(p3);
    len3 = p3.distanceTo(p1);

//-- by iknow... 2005.11.18 --//
// 반올림후 합산한 면적 산정 방식이 실제 전체 면적과 오차가 커서.
// 최종 합산 면적에서만 반올림 실행..
	a123 = rtd(GetAngle3Point(p1, p2, p3));
	a231 = rtd(GetAngle3Point(p2, p3, p1));
	a312 = rtd(GetAngle3Point(p3, p1, p2));
    //a123 = RoundUp(rtd(GetAngle3Point(p1, p2, p3)), 4);
    //a231 = RoundUp(rtd(GetAngle3Point(p2, p3, p1)), 4);
    //a312 = RoundUp(rtd(GetAngle3Point(p3, p1, p2)), 4);
//

	tAREA *pArea = m_AreaList.Bottom();
	if (pArea == NULL) no = 1;
	else {
		if (pArea->no == -1) {
			m_AreaList.FreeCur();
			pArea = m_AreaList.Bottom();
		}
		if (pArea->no > 0) no = pArea->no + 1;
		else {
			pArea = m_AreaList.CurPrevPtr();
			no = pArea->no + 1;
		}
	}
	_stprintf(nos, _T("%d"), no); 

    if (a123 == 90.0)
	{
		//2선분의 교각이 90도일 경우
        p0 = p2;
        if (len1 >= len2) {
            base = len1/1000.0;
            height = len2/1000.0;
        }
        else {
            base = len2/1000.0;
            height = len1/1000.0;
        }

//-- by iknow... 2005.11.18 --//
// 반올림후 합산한 면적 산정 방식이 실제 전체 면적과 오차가 커서.
// 최종 합산 면적에서만 반올림 실행..
		//if (gConfig.m_bRoundUpCalc) {
		//	base = RoundUp(base, gConfig.m_iDigitCalc);
		//	height = RoundUp(height, gConfig.m_iDigitCalc);
		//}
		//else {
		//	base = RoundDn(base, gConfig.m_iDigitCalc);
		//	height = RoundDn(height, gConfig.m_iDigitCalc);
		//}
//
        if ((base == 0.0) || (height == 0.0)) return;

		// 직교 mark를 그린다.
		a = ads_angle(asDblArray(p2), asDblArray(p1));
        ads_polar(asDblArray(p0), a, textH/2.0, asDblArray(pt1));
		a = ads_angle(asDblArray(p2), asDblArray(p3));
        ads_polar(asDblArray(p0), a, textH/2.0, asDblArray(pt3));
        ads_polar(asDblArray(pt1), a, textH/2.0, asDblArray(pt2));
		
        CreateLine(objId, pt1, pt2);
		m_ObjectArray.append(objId);
		CreateLine(objId, pt2, pt3);
		m_ObjectArray.append(objId);

		// 면적 번호를 쓴다.
		a = ads_angle(asDblArray(p1), asDblArray(p3));
        ads_polar(asDblArray(p1), a, p1.distanceTo(p3)/2.0, asDblArray(pt2));
		a = ads_angle(asDblArray(p0), asDblArray(pt2));
        ads_polar(asDblArray(p0), a, p0.distanceTo(pt2)/2.0, asDblArray(p0));

		CreateCircle(objId, p0, textH);
		m_ObjectArray.append(objId);

        CreateLayer(gConfig.m_sLayerText, gConfig.m_iColorText);
		CreateText(objId, nos, p0, textH, 0, AcDb::kTextCenter, AcDb::kTextVertMid);
		m_ObjectArray.append(objId);

    }
    else if (a231 == 90.0) 
	{
        p0 = p3;
        if (len2 >= len3) {
            base = len2/1000.0;
            height = len3/1000.0;
        }
        else {
            base = len3/1000.0;
            height = len2/1000.0;
        }
//-- by iknow... 2005.11.18 --//
// 반올림후 합산한 면적 산정 방식이 실제 전체 면적과 오차가 커서.
// 최종 합산 면적에서만 반올림 실행..
		//if (gConfig.m_bRoundUpCalc) {
		//	base = RoundUp(base, gConfig.m_iDigitCalc);
		//	height = RoundUp(height, gConfig.m_iDigitCalc);
		//}
		//else {
		//	base = RoundDn(base, gConfig.m_iDigitCalc);
		//	height = RoundDn(height, gConfig.m_iDigitCalc);
		//}
//
        if ((base == 0.0) || (height == 0.0)) return;

		a = ads_angle(asDblArray(p3), asDblArray(p2));
        ads_polar(asDblArray(p0), a, textH/2.0, asDblArray(pt1));
		a = ads_angle(asDblArray(p3), asDblArray(p1));
        ads_polar(asDblArray(p0), a, textH/2.0, asDblArray(pt3));
		a = ads_angle(asDblArray(p3), asDblArray(p1));
        ads_polar(asDblArray(pt1), a, textH/2.0, asDblArray(pt2));

		CreateLine(objId, pt1, pt2);
		m_ObjectArray.append(objId);
		CreateLine(objId, pt2, pt3);
		m_ObjectArray.append(objId);

		a = ads_angle(asDblArray(p1), asDblArray(p2));
        ads_polar(asDblArray(p1), a, p1.distanceTo(p2)/2.0, asDblArray(pt2));
		a = ads_angle(asDblArray(p0), asDblArray(pt2));
        ads_polar(asDblArray(p0), a, p0.distanceTo(pt2)/2.0, asDblArray(p0));

		CreateCircle(objId, p0, textH);
		m_ObjectArray.append(objId);

        CreateLayer(gConfig.m_sLayerText, gConfig.m_iColorText);
		CreateText(objId, nos, p0, textH, 0, AcDb::kTextCenter, AcDb::kTextVertMid);
		m_ObjectArray.append(objId);

    }
    else if (a312 == 90.0) 
	{
        p0 = p1;
        if (len3 >= len1) {
            base = len3/1000.0;
            height = len1/1000.0;
        }
        else {
            base = len1/1000.0;
            height = len3/1000.0;
        }
//-- by iknow... 2005.11.18 --//
// 반올림후 합산한 면적 산정 방식이 실제 전체 면적과 오차가 커서.
// 최종 합산 면적에서만 반올림 실행..
		//if (gConfig.m_bRoundUpCalc) {
		//	base = RoundUp(base, gConfig.m_iDigitCalc);
		//	height = RoundUp(height, gConfig.m_iDigitCalc);
		//}
		//else {
		//	base = RoundDn(base, gConfig.m_iDigitCalc);
		//	height = RoundDn(height, gConfig.m_iDigitCalc);
		//}
//
        if ((base == 0.0) || (height == 0.0)) return;

		a = ads_angle(asDblArray(p1), asDblArray(p3));
        ads_polar(asDblArray(p0), a, textH/2.0, asDblArray(pt1));
		a = ads_angle(asDblArray(p1), asDblArray(p2));
        ads_polar(asDblArray(p0), a, textH/2.0, asDblArray(pt3));
        ads_polar(asDblArray(pt1), a, textH/2.0, asDblArray(pt2));

		CreateLine(objId, pt1, pt2);
		m_ObjectArray.append(objId);
		CreateLine(objId, pt2, pt3);
		m_ObjectArray.append(objId);

		a = ads_angle(asDblArray(p2), asDblArray(p3));
        ads_polar(asDblArray(p2), a, p2.distanceTo(p3)/2.0, asDblArray(pt2));
		a = ads_angle(asDblArray(p0), asDblArray(pt2));
        ads_polar(asDblArray(p0), a, p0.distanceTo(pt2)/2.0, asDblArray(p0));

		CreateCircle(objId, p0, textH);
		m_ObjectArray.append(objId);

        CreateLayer(gConfig.m_sLayerText, gConfig.m_iColorText);
        CreateText(objId, nos, p0, textH, 0, AcDb::kTextCenter, AcDb::kTextVertMid);
		m_ObjectArray.append(objId);

    }
    else 
	{
        if ((len1 >= len2) && (len1 >= len3)) {
            pt1 = p1; pt2 = p2; pt3 = p3;
        }
        else if ((len2 >= len1) && (len2 >= len3)) {
            pt1 = p2; pt2 = p3; pt3 = p1;
        }
        else {
            pt1 = p3; pt2 = p1; pt3 = p2;
        }

        len1 = pt1.distanceTo(pt2);
        len2 = pt2.distanceTo(pt3);
        ang  = GetAngle3Point(pt1, pt2, pt3);
        len3 = len2 * cos(ang);
		a = ads_angle(asDblArray(pt2), asDblArray(pt1));
        ads_polar(asDblArray(pt2), a, len3, asDblArray(p0));

		//p0를 새로이 구함
		ads_point pt4;
		ads_point_set(asDblArray(pt3), pt4);
		perpendicular(asDblArray(pt2), asDblArray(pt1), pt4);
		p0.set(pt4[X], pt4[Y], pt4[Z]);

		base = len1/1000.0;
		height = p0.distanceTo(pt3)/1000.0;

//-- by iknow... 2005.11.18 --//
// 반올림후 합산한 면적 산정 방식이 실제 전체 면적과 오차가 커서.
// 최종 합산 면적에서만 반올림 실행..
		//if (gConfig.m_bRoundUpCalc) {
		//	base = RoundUp(base, gConfig.m_iDigitCalc);
		//	height = RoundUp(height, gConfig.m_iDigitCalc);
		//}
		//else {
		//	base = RoundDn(base, gConfig.m_iDigitCalc);
		//	height = RoundDn(height, gConfig.m_iDigitCalc);
		//}
//
        if ((base == 0.0) || (height == 0.0)) return;

		//삼각형의 높이 선분 
		CreateLine(objId, p0, pt3);
		m_ObjectArray.append(objId);

        len1 = p0.distanceTo(pt3);
        ang = ads_angle(asDblArray(p0), asDblArray(pt3));

        ads_polar(asDblArray(p0), ang-dtr(90), textH/2.0, asDblArray(q1));
        ads_polar(asDblArray(q1), ang, textH/2.0, asDblArray(q2));
        ads_polar(asDblArray(p0), ang, textH/2.0, asDblArray(q3));

		//직교선분
		CreateLine(objId, q1, q2);
		m_ObjectArray.append(objId);
		CreateLine(objId, q2, q3);
		m_ObjectArray.append(objId);

        ads_polar(asDblArray(p0), ang, len1/2.0, asDblArray(p0));
		CreateCircle(objId, p0, textH);
		m_ObjectArray.append(objId);
        CreateLayer(gConfig.m_sLayerText, gConfig.m_iColorText);
        CreateText(objId, nos, p0, textH, 0, AcDb::kTextCenter, AcDb::kTextVertMid);
		m_ObjectArray.append(objId);

    }

	pArea = new tAREA;
	if (pArea != NULL)
	{
		pArea->no = no;
		pArea->objectId = objId;
		CString fm, string;
		fm.Format(_T("%%.%df X %%.%df / 2"), gConfig.m_iDigitCalc, gConfig.m_iDigitCalc); 
		string.Format(fm, base, height);

		double area = (base * height) / 2.0;
		area = CheckDoubleError(area, gConfig.m_iDigitArea);

//-- by iknow... 2005.11.18 --//
// 반올림후 합산한 면적 산정 방식이 실제 전체 면적과 오차가 커서.
// 최종 합산 면적에서만 반올림 실행..
		//if (gConfig.m_bRoundUpCalc) 
		//	 area = RoundUp(area, gConfig.m_iDigitArea);
		//else area = RoundDn(area, gConfig.m_iDigitArea);
//
		if (m_AddMode == -1) {
			pArea->string.Format(_T("-(%s)"), string); 
			pArea->area = area * -1;
		}
		else {
			pArea->string = string;
			pArea->area = area;
		}

		m_AreaList.Add(pArea);

	}
}
///////////////////////////////////////////////////////////////////////////
void CArea::CalcRectangle(const AcGePoint3d p1, const AcGePoint3d p2, 
					   const AcGePoint3d p3, const AcGePoint3d p4)
{
	int no;
    TCHAR nos[8]; 
    AcGePoint3d p0;
    AcDbObjectId objId;

	double ang = ads_angle(asDblArray(p1), asDblArray(p3));
    ads_polar(asDblArray(p1), ang, p1.distanceTo(p3)/2.0, asDblArray(p0));

	double textH = gConfig.m_dTextHeight * m_Scale;
	CreateCircle(objId, p0, textH);
	m_ObjectArray.append(objId);
	CreateLayer(gConfig.m_sLayerText, gConfig.m_iColorText);
	
	tAREA *pArea = m_AreaList.Bottom();
	if (pArea == NULL) no = 1;
	else {
		if (pArea->no == -1) {
			m_AreaList.FreeCur();
			pArea = m_AreaList.Bottom();
		}
		if (pArea->no > 0) no = pArea->no + 1;
		else {
			pArea = m_AreaList.CurPrevPtr();
			no = pArea->no + 1;
		}
	}
	_stprintf(nos, _T("%d"), no); 
	CreateText(objId, nos, p0, textH, 0, AcDb::kTextCenter, AcDb::kTextVertMid);
	m_ObjectArray.append(objId);

	double base=0, height=0;

//-- by iknow... 2005.11.18 --//
// 반올림후 합산한 면적 산정 방식이 실제 전체 면적과 오차가 커서.
// 최종 합산 면적에서만 반올림 실행..
	base = p1.distanceTo(p2)/1000.0;
	height = p2.distanceTo(p3)/1000.0;

	//if (gConfig.m_bRoundUpCalc) {
	//	base = RoundUp(p1.distanceTo(p2)/1000, gConfig.m_iDigitCalc);
	//	height = RoundUp(p2.distanceTo(p3)/1000, gConfig.m_iDigitCalc);
	//}Z
	//else {
	//	base = RoundDn(p1.distanceTo(p2)/1000, gConfig.m_iDigitCalc);
	//	height = RoundDn(p2.distanceTo(p3)/1000, gConfig.m_iDigitCalc);
	//}

	pArea = new tAREA;
	if (pArea != NULL)
	{
		pArea->no = no;
		pArea->objectId = objId;
		CString fm, string;
		fm.Format(_T("%%.%df X %%.%df"), gConfig.m_iDigitCalc, gConfig.m_iDigitCalc); 
		string.Format(fm, base, height);

		double area = base * height;
		area = CheckDoubleError(area, gConfig.m_iDigitArea);

//-- by iknow... 2005.11.18 --//
// 반올림후 합산한 면적 산정 방식이 실제 전체 면적과 오차가 커서.
// 최종 합산 면적에서만 반올림 실행..
		//if (gConfig.m_bRoundUpArea) 
		//	 area = RoundUp(area, gConfig.m_iDigitArea);
		//else area = RoundDn(area, gConfig.m_iDigitArea);
//
		if (m_AddMode == -1) {
			pArea->string.Format(_T("-(%s)"), string); 
			pArea->area = -area;
		}
		else {
			pArea->string = string;
			pArea->area = area;
		}

		m_AreaList.Add(pArea);
	}

}
///////////////////////////////////////////////////////////////////////////////
