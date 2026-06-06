// CpDbCompare.cpp: implementation of the CpDbCompare class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "resource.h"

#include "CpDbObject.h"
#include "CpObjPtrList.h"
#include "CpObjList.h"
#include "CpDbCompare.h"

#include "CpDbMatch.h"
#include "CpDbAgg.h"

#include "CpMetaData.h"

#include "CpGeRect.h"

#include "math.h" // fabs();

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CpDbCompare::CpDbCompare(const TCHAR *filename)	
{
	m_sGnrLayer = _T("");	
	m_nGnrColor = 0;
	m_sGnrLType = _T("");	

	m_nVPCount = 0;
	m_sVPLayer = _T("");	
	m_nVPColor = 0;
	m_sVPLType = _T("");	
	m_dVPScale = 0.0;
	m_bIsLayerFrozen = false;

	if (filename != NULL) m_strFileName.Format(filename);
	else m_strFileName.Format(_T("Unknown.dwg"));	
}

CpDbCompare::~CpDbCompare()
{

}


//////////////////////////////////////////////////////////////////////////////
//[LADO]

// SAVETIME 시스템 변수를 체크한다.
// 근데, 이 값은 registry에 저장하는 거라 check가 의미가 없을 텐데...
int CpDbCompare::CheckSavetime()
{
	int time; 
	if (!CpDbAgg::GetVarInt(_T("SAVETIME"), time)) return -1;	
	if (time != 10) {
		CpDbAgg::Write2Log(m_strFileName, IDS_COMMON_SAVETIME); 
		return 0;
	}
	return 1;
}

// 도면이 모형 공간 상태(tilemode=1)인지 도면 공간 상태(tilemode=0)인지 체크한다.
int CpDbCompare::CheckTilemode(const AcDbDatabase *pDatabase)
{
	if (pDatabase->tilemode()) {// 도면이 모형 공간 상태로 저장되었을 때
		CpDbAgg::Write2Log(m_strFileName, IDS_COMMON_TILEMODE);
		return 0;
	}
	else return 1;
}

// 단위 관련 시스템 변수들을 체크한다.
int CpDbCompare::CheckUnits(const AcDbDatabase *pDatabase)
{
	int result = 1;
	// 신 버전
	if (pDatabase->angbase() != 0.0) {
		CpDbAgg::Write2Log(m_strFileName, IDS_COMMON_ANGBASE);
		result = 0;
	}
	if (pDatabase->angdir() != 0) {
		CpDbAgg::Write2Log(m_strFileName, IDS_COMMON_ANGDIR);
		result = 0;
	}
	if (pDatabase->aunits() != 0) {
		CpDbAgg::Write2Log(m_strFileName, IDS_COMMON_AUNITS);
		result = 0;
	}
	if (pDatabase->auprec() != 0) {
		CpDbAgg::Write2Log(m_strFileName, IDS_COMMON_AUPREC);
		result = 0;
	}
	if (pDatabase->lunits() != 2) {
		CpDbAgg::Write2Log(m_strFileName, IDS_COMMON_LUNITS);
		result = 0;
	}
	if (pDatabase->luprec() != 4) {
		CpDbAgg::Write2Log(m_strFileName, IDS_COMMON_LUPREC);
		result = 0;
	}
	if (pDatabase->insunits() != AcDb::kUnitsMillimeters) {
		CpDbAgg::Write2Log(m_strFileName, IDS_COMMON_INSUNITS);
		result = 0;
	}

	return result;
}

// Model Space와 Paper Space의 엔터티 수 파악, Surface, Solid 객체 유무 파악한다.
int CpDbCompare::CheckModelVsPaper(CpObjList *pModelList, CpObjList *pPaperList)
{
	int modelcount = 0, papercount = 0;
	int surfacecount = 0, solidcount = 0;
	CpDbObject tempObj;
	AcDbObject *pObj;

	POSITION pos = pModelList->GetHeadPosition();

	int i;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
	for(i=0; i<pModelList->GetCount(); i++) {
		tempObj = pModelList->GetNext(pos);
		if (Acad::eOk != acdbOpenObject(pObj, tempObj.GetObjectId(), AcDb::kForRead)) {
		//	acedAlert("Error getting Object!!");
		//	continue;
			return -1;
		}
		if (pObj->isKindOf(AcDbEntity::desc()) == Adesk::kTrue) modelcount++;
		if (pObj->isKindOf(AcDbFace::desc()) == Adesk::kTrue) surfacecount++;
		if (pObj->isKindOf(AcDb3dSolid::desc()) == Adesk::kTrue) solidcount++;
		pObj->close();
	}
	
	pos = pPaperList->GetHeadPosition();
	for(i=0; i<pPaperList->GetCount(); i++) {
		tempObj = pPaperList->GetNext(pos);
		if (Acad::eOk != acdbOpenObject(pObj, tempObj.GetObjectId(), AcDb::kForRead)) {
		//	acedAlert("Error getting Object!!");
		//	continue;
			return -1;
		}
		if (pObj->isKindOf(AcDbEntity::desc()) == Adesk::kTrue) papercount++;
		if (pObj->isKindOf(AcDbFace::desc()) == Adesk::kTrue) surfacecount++;
		if (pObj->isKindOf(AcDb3dSolid::desc()) == Adesk::kTrue) solidcount++;
		pObj->close();
	}

	int result = 1;
	// Target 도면의 modelspace에 있는 Entity 개수가 너무 적을 때
	if (modelcount<input.m_nMSCount) {
		CpDbAgg::Write2Log(m_strFileName, IDS_MODEL_NOENT);
		result += 2;
	}
	// Target 도면의 paperspace에 있는 Entity 개수가 너무 적을 때
	if (papercount<input.m_nPSCount) {
		CpDbAgg::Write2Log(m_strFileName, IDS_PAPER_NOENT);
	//	CpDbAgg::Write2Log(m_strFileName, IDS_COMMON_UNCOMPLETE);
		result += 4;
	}
	// 1급 A형
	if (input.m_nType==0) {
		if (surfacecount>0) {// 도면에서 surface 객체가 발견되었을 때
			CpDbAgg::Write2Log(m_strFileName, IDS_MODEL_SURFACE);
			result += 8;
		}
		if (solidcount==0) {// 도면에 solid 객체가 없을 때
			CpDbAgg::Write2Log(m_strFileName, IDS_MODEL_NOSOLID);
			result += 16;
		}
	}
	// 1급 B형...
	if (input.m_nType==1) {
		if (solidcount>0) {// 도면에서 solid 객체가 발견되었을 때
			CpDbAgg::Write2Log(m_strFileName, IDS_MODEL_SOLID);
			result += 32;
		}
		if (surfacecount==0) {// 도면에 surface 객체가 없을 때
			CpDbAgg::Write2Log(m_strFileName, IDS_MODEL_NOSURFACE);
			result += 64;
		}
	}

	UINT ha = result < 0 ? (UINT)(-result) : 0;
	if (ha & 1 && ha & 2) CpDbAgg::Write2Log(m_strFileName, IDS_COMMON_UNCOMPLETE);
//	CpDbAgg::Write2Log(m_strFileName, IDS_COMMON_UNCOMPLETE); // for Debug

	return result;
}

// Dimension 개수 파악..
int CpDbCompare::CheckDimQuantity(CpObjList *pTargetList, CpObjList *pSourceList)
{
	CpDbObject tempObj;
	AcDbEntity *pEnt;
	int ScCount = 0, TgCount = 0;

	POSITION pos = pTargetList->GetHeadPosition();

	int i;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
	for(i=0; i<pTargetList->GetCount(); i++) {
		tempObj = pTargetList->GetNext(pos);
		if (Acad::eOk != acdbOpenObject(pEnt, tempObj.GetObjectId(), AcDb::kForRead)) {
		//	acedAlert("Error getting Object!!");
		//	continue;
			return -1;
		}

		if (pEnt->isKindOf(AcDbDimension::desc()) == Adesk::kTrue)
			TgCount ++;

		pEnt->close();
	}

	pos = pSourceList->GetHeadPosition();
	for(i=0; i<pSourceList->GetCount(); i++) {
		tempObj = pSourceList->GetNext(pos);
		if (Acad::eOk != acdbOpenObject(pEnt, tempObj.GetObjectId(), AcDb::kForRead)) {
		//	acedAlert("Error getting Object!!");
		//	continue;
			return -1;
		}

		if (pEnt->isKindOf(AcDbDimension::desc()) == Adesk::kTrue)
			ScCount ++;

		pEnt->close();
	}

	// Target 도면의 model space에 Dimension이 하나도 없을 때
	if (TgCount < 1) {
		CpDbAgg::Write2Log(m_strFileName, IDS_MODEL_NODIM);
		return 0;
	}
	// Target 도면의 model space에 있는 Dimension 개수가 Source보다 적을 때
	else if (TgCount < ScCount/2) {
		CpDbAgg::Write2Log(m_strFileName, IDS_MODEL_FEWDIM);
		return 2;
	}
	return 1;
}

// paper space check...
int CpDbCompare::CheckPaperSpace(CpObjList *pTargetList, CpObjList *pSourceList)
{
	int result = 1;
	result = ReadInPaperSpace(pSourceList);
	result = CheckGeneral(pTargetList);
	result = CheckOutline(pTargetList);
	result = CheckViewport(pTargetList);
	return result;
}

// paper space에서 data 가져오기..
int CpDbCompare::ReadInPaperSpace(CpObjList *pSourceList)
{
	int srcCount = 0;
	CpDbObject *pObj;
	AcDbEntity *pEnt;
	AcGePoint3d oldPt(900, 900, 0);

	POSITION pos = pSourceList->GetHeadPosition();
	while (pos) {
		pObj = &pSourceList->GetNext(pos);
		if (Acad::eOk != acdbOpenObject(pEnt, pObj->GetObjectId(), AcDb::kForRead)) {
		//	acedAlert("Error getting Object!!");
		//	continue;
			return -1;
		}
		
		if (pEnt->isKindOf(AcDbViewport::desc()) == Adesk::kTrue) {

			srcCount ++;
			if (srcCount == 1) { pEnt->close(); continue; }

			AcDbViewport *pVPort = AcDbViewport::cast(pEnt);
			
			// 스케일 체크..
			AcDbExtents Ext;
			if (Acad::eOk != pVPort->getGeomExtents(Ext)) continue;
			if ((Ext.minPoint().x - oldPt.x) + (Ext.minPoint().y - oldPt.y) < 0) {
				oldPt = Ext.minPoint();

				m_sVPLayer = pVPort->layer();
				m_nVPColor = pVPort->colorIndex();
				m_sVPLType = pVPort->linetype();
				m_dVPScale = pVPort->customScale();
			}
		}
		else if (pEnt->isKindOf(AcDbText::desc()) == Adesk::kTrue) {
			m_sGnrLayer = pEnt->layer();
			m_nGnrColor = pEnt->colorIndex();
			m_sGnrLType = pEnt->linetype();
		}

		// 무조건...
		pObj->SetCheckFlag(MATCHED);
		pObj->SetMatchFlag(0);

		pEnt->close();
	}

	m_nVPCount = srcCount;
	return 1;
}

int CpDbCompare::CheckGeneral(CpObjList *pTargetList)
{
	UINT ret = 0;
	CpDbObject *pObj;
	AcDbEntity *pEnt;
	int nVPCount = 0;

	POSITION pos = pTargetList->GetHeadPosition();
	while (pos) {
		pObj = &pTargetList->GetNext(pos);
		if (Acad::eOk != acdbOpenObject(pEnt, pObj->GetObjectId(), AcDb::kForRead)) {
		//	acedAlert("Error getting Object!!");
		//	continue;
			return -1;
		}

		if (pEnt->isKindOf(AcDbViewport::desc()) == Adesk::kTrue) {
			nVPCount ++;

			if (nVPCount == 1) ret = 0;
			else {
				if (_tcsicmp(m_sVPLayer, pEnt->layer()) != 0) ret |= 2;	
				if (m_nVPColor != pEnt->colorIndex()) ret |= 4;
				if (_tcsicmp(m_sVPLType, pEnt->linetype()) != 0) ret |= 8;	
			}

			pObj->SetCheckFlag(ret==0 ? MATCHED : NONMATCHED);
			pObj->SetMatchFlag(ret);
		}
		else {
			if (_tcsicmp(m_sGnrLayer, pEnt->layer()) != 0) ret |= 2;	
			if (m_nGnrColor != pEnt->colorIndex()) ret |= 4;
			if (_tcsicmp(m_sGnrLType, pEnt->linetype()) != 0) ret |= 8;	

			pObj->SetCheckFlag(ret==0 ? MATCHED : NONMATCHED);
			pObj->SetMatchFlag(ret);
		}
		pEnt->close();
		ret = 0;
	}

	return 1;
}

int CpDbCompare::CountCheckBit(UINT bit)
{
	UINT temp = bit, tot = 0;
	while (temp>0) {
		tot += temp % 2; 
		temp /= 2; 
	}
	return tot;
}

// Outline 체크..
int CpDbCompare::CheckOutline(CpObjList *pTargetList)
{
	int result = 1;
	CpDbObject *pObj;
	AcDbEntity *pEnt;
	enum {LEFT=1, RIGHT=2, TOP=4, BOTTOM=8};
	AcGePoint3d BottomLeft(10, 10, 0), BottomRight(287, 10, 0), TopLeft(10, 200, 0), TopRight(287, 200, 0);

	UINT OutlineExist = 0;
	UINT line_ret = 0, pline_ret = 0;
	POSITION pos = pTargetList->GetHeadPosition();
	while (pos) {
		pObj = &pTargetList->GetNext(pos);
		if (Acad::eOk != acdbOpenObject(pEnt, pObj->GetObjectId(), AcDb::kForRead)) {
		//	acedAlert("Error getting Object!!");
		//	continue;
			return -1;
		}
		
		int temp_ret = 0;
		if (pEnt->isKindOf(AcDbViewport::desc()) == Adesk::kTrue) {
			// 뭐라도 할까...?
		}
		else if (pEnt->isKindOf(AcDbLine::desc()) == Adesk::kTrue)
		{
			temp_ret = CheckLineOL(pEnt);
			if (line_ret == -1) { pEnt->close(); return -1; }
			line_ret |= (UINT)temp_ret;
			
		}
		else if (pEnt->isKindOf(AcDbPolyline::desc()) == Adesk::kTrue ||
			pEnt->isKindOf(AcDb2dPolyline::desc()) == Adesk::kTrue ||
			pEnt->isKindOf(AcDb3dPolyline::desc()) == Adesk::kTrue) 
		{
			temp_ret = CheckPLineOL(pEnt);
			if (temp_ret == -1) { pEnt->close(); return -1; }
			pline_ret = CountCheckBit((UINT)temp_ret) > CountCheckBit(pline_ret) ? 
						(UINT)temp_ret : pline_ret;
		}

		pEnt->close();
	}

	if (line_ret > 0) OutlineExist |= 1;
	if (pline_ret > 0) OutlineExist |= 2;

	if (OutlineExist == 3) 
		OutlineExist = CountCheckBit(line_ret) >= CountCheckBit(pline_ret) ? 1 : 2;

	switch (OutlineExist) {
	case 0:
		CpDbAgg::Write2Log(m_strFileName, IDS_PAPER_NOOUTLINE);
		result = 0;
		break;
	case 1:
		line_ret ^= 15;
		if (line_ret & BOTTOM) {
			CpDbAgg::Write2Log(m_strFileName, IDS_PAPER_INVOUTLINE, 1);
			CpDbAgg::DrawDonut(AcGePoint3d(140, 10, 0), 1, false);
			result = 2;
		}
		if (line_ret & LEFT) {
			CpDbAgg::Write2Log(m_strFileName, IDS_PAPER_INVOUTLINE, 2);
			CpDbAgg::DrawDonut(AcGePoint3d(10, 105, 0), 2, false);
			result = 2;
		}
		if (line_ret & TOP) {
			CpDbAgg::Write2Log(m_strFileName, IDS_PAPER_INVOUTLINE, 3);
			CpDbAgg::DrawDonut(AcGePoint3d(140, 200, 0), 3, false);
			result = 2;
		}
		if (line_ret & RIGHT) {
			CpDbAgg::Write2Log(m_strFileName, IDS_PAPER_INVOUTLINE, 4);
			CpDbAgg::DrawDonut(AcGePoint3d(287, 105, 0), 4, false);
			result = 2;
		}
		break;
	case 2:
		pline_ret ^= 15;
		if (pline_ret & 1) {
			CpDbAgg::Write2Log(m_strFileName, IDS_PAPER_INVOUTLINE, 1);
			CpDbAgg::DrawDonut(BottomLeft, 1, false);
			result = 2;
		}
		if (pline_ret & 2) {
			CpDbAgg::Write2Log(m_strFileName, IDS_PAPER_INVOUTLINE, 2);
			CpDbAgg::DrawDonut(BottomRight, 2, false);
			result = 2;
		}
		if (pline_ret & 4) {
			CpDbAgg::Write2Log(m_strFileName, IDS_PAPER_INVOUTLINE, 3);
			CpDbAgg::DrawDonut(TopLeft, 3, false);
			result = 2;
		}
		if (pline_ret & 8) {
			CpDbAgg::Write2Log(m_strFileName, IDS_PAPER_INVOUTLINE, 4);
			CpDbAgg::DrawDonut(TopRight, 4, false);
			result = 2;
		}
		break;
	}

	return result;
}

int CpDbCompare::CheckLineOL(AcDbEntity *pEnt)
{
	UINT ret = 0;
	enum {LEFT=1, RIGHT=2, TOP=4, BOTTOM=8};
	AcGePoint3d BottomLeft(10, 10, 0), BottomRight(287, 10, 0), TopLeft(10, 200, 0), TopRight(287, 200, 0);

	AcDbLine *pLine = AcDbLine::cast(pEnt);
			
	if ((pLine->startPoint() == BottomLeft && pLine->endPoint() == BottomRight) ||
		(pLine->startPoint() == BottomRight && pLine->endPoint() == BottomLeft)) {
		ret |= BOTTOM;
	}
	if ((pLine->startPoint() == BottomLeft && pLine->endPoint() == TopLeft) ||
		(pLine->startPoint() == TopLeft && pLine->endPoint() == BottomLeft)) {
		ret |= LEFT;
	}
	if ((pLine->startPoint() == TopLeft && pLine->endPoint() == TopRight) ||
		(pLine->startPoint() == TopRight && pLine->endPoint() == TopLeft)) {
		ret |= TOP;
	}
	if ((pLine->startPoint() == TopRight && pLine->endPoint() == BottomRight) ||
		(pLine->startPoint() == BottomRight && pLine->endPoint() == TopRight)) {
		ret |= RIGHT;
	}

	return (int)ret;
}

int CpDbCompare::CheckPLineOL(AcDbEntity *pEnt)
{
	AcDbPolyline *pPline;
	AcDb2dPolyline *p2Pline;
	AcDb3dPolyline *p3Pline;

	AcGePoint3d BottomLeft(10, 10, 0), BottomRight(287, 10, 0), TopLeft(10, 200, 0), TopRight(287, 200, 0);
	AcGePoint3d pt;
	UINT ret = 0;

	AcDbExtents Ext;
	if (pEnt->getGeomExtents(Ext) != Acad::eOk) return -1;
	double TarArea = (Ext.maxPoint().x - Ext.minPoint().x) *
					(Ext.maxPoint().y - Ext.minPoint().y);
	if (TarArea < 277*190*0.6) return 0; // 넓이가 원래 외곽선 넓이의 0.6배보다 작으면..

	if (pEnt->isKindOf(AcDbPolyline::desc()) == Adesk::kTrue) {
		pPline = AcDbPolyline::cast(pEnt);
		
		for (unsigned int i=0; i<pPline->numVerts(); i++)
		{
			if (pPline->getPointAt(i, pt) != Acad::eOk) return -1;

			if (pt == BottomLeft) ret |= 1;
			if (pt == BottomRight) ret |= 2;
			if (pt == TopLeft) ret |= 4;
			if (pt == TopRight) ret |= 8;
		}
	}
	else if (pEnt->isKindOf(AcDb2dPolyline::desc()) == Adesk::kTrue) {
		p2Pline = AcDb2dPolyline::cast(pEnt);

		AcDbEntity *pEnt1;
		AcDb2dVertex *pVert;
		AcDbObjectIterator *pIter = p2Pline->vertexIterator();
		for (pIter->start(); pIter->done(); pIter->step())
		{
			pEnt1 = pIter->entity(); // 이 vertex는 database-resident가 아니다.
			if (pEnt1->isKindOf(AcDb2dVertex::desc()) != Adesk::kTrue)
			{
				delete pIter;
				return -1;
			}

			pVert = AcDb2dVertex::cast(pEnt1);
			pt = p2Pline->vertexPosition(*pVert);
			
			if (pt == BottomLeft) ret |= 1;
			if (pt == BottomRight) ret |= 2;
			if (pt == TopLeft) ret |= 4;
			if (pt == TopRight) ret |= 8;
		}
		delete pIter;
	}
	else if (pEnt->isKindOf(AcDb3dPolyline::desc()) == Adesk::kTrue) {
		p3Pline = AcDb3dPolyline::cast(pEnt);

		AcDbEntity *pEnt1;
		AcDb3dPolylineVertex *pVert;
		AcDbObjectIterator *pIter = p3Pline->vertexIterator();
		for (pIter->start(); pIter->done(); pIter->step())
		{
			pEnt1 = pIter->entity(); // 이 vertex는 database-resident가 아니다.
			if (pEnt1->isKindOf(AcDb3dPolylineVertex::desc()) != Adesk::kTrue)
			{
				delete pIter;
				return -1;
			}

			pVert = AcDb3dPolylineVertex::cast(pEnt1);
			pt = pVert->position();
			
			if (pt == BottomLeft) ret |= 1;
			if (pt == BottomRight) ret |= 2;
			if (pt == TopLeft) ret |= 4;
			if (pt == TopRight) ret |= 8;
		}
		delete pIter;
	}

	return (int)ret;
}

// viewport 체크..
int CpDbCompare::CheckViewport(CpObjList *pTargetList)
{
	int tarCount = 0, srcCount = m_nVPCount;
	AcGePoint3d oldPt(0,0,0);
	double tarScale = 0.0, srcScale = m_dVPScale;
	CpDbObject *pObj, *pOldObj = NULL;
	AcDbEntity *pEnt;
	UINT ret = 0;

	AcDbObjectId layerId = CpDbAgg::GetLayerId(m_sVPLayer);
//	if (layerId == AcDbObjectId::kNull) return -1; // 이런거 가지고 죽이면 안되지...

	POSITION pos = pTargetList->GetHeadPosition();
	while (pos) {
		pObj = &pTargetList->GetNext(pos);
		if (Acad::eOk != acdbOpenObject(pEnt, pObj->GetObjectId(), AcDb::kForRead)) {
		//	acedAlert("Error getting Object!!");
		//	continue;
			return -1;
		}

		if (pEnt->isKindOf(AcDbViewport::desc()) == Adesk::kTrue) {

			tarCount ++;

			AcDbViewport *pVPort = AcDbViewport::cast(pEnt);

			// 첫 viewport는 paperspace 기본 viewport이므로 scale check하지 않는다.
			if (tarCount == 1) {
				if (layerId != AcDbObjectId::kNull) {
				// 레이어 동결 체크..
					if (pVPort->isLayerFrozenInViewport(layerId)) 
						m_bIsLayerFrozen = true;
				}

				pObj->SetCheckFlag(MATCHED);
				pObj->SetVPScale(true);

				pEnt->close();
				continue;
			}

			// 스케일 체크..
			AcDbExtents Ext;
			if (Acad::eOk != pVPort->getGeomExtents(Ext)) continue;
			if ((Ext.minPoint().x - oldPt.x) + (Ext.minPoint().y - oldPt.y) > 0) {
				if (!pOldObj && tarScale > 0 && 
					fabs(tarScale - srcScale) > AcGeContext::gTol.equalPoint()) {
					pOldObj->SetCheckFlag(NONMATCHED);
					pOldObj->SetVPScale(false);
				}

				oldPt = Ext.minPoint();	
				tarScale = pVPort->customScale();
				pOldObj = pObj;
			}
			else {
				if (fabs(pVPort->customScale() - srcScale) > AcGeContext::gTol.equalPoint()) {
					pObj->SetCheckFlag(NONMATCHED);
					pObj->SetVPScale(false);
				}
			}
		}

		pEnt->close();
	}
	
	// Target 도면의 paperspace에 viewport가 기본 viewport 이외에 하나도 없을 때
	if (tarCount<=1) {
		CpDbAgg::Write2Log(m_strFileName, IDS_PAPER_NOVIEWPORT);
		return 2;
	}
	// Target 도면의 paperspace에 있는 viewport 개수가 Source보다 적을 때
	else if (tarCount < srcCount) {
		CpDbAgg::Write2Log(m_strFileName, IDS_PAPER_FEWVIEWPORT);
		return 3;
	}

	return 1;
}

// layer table의 구성을 비교한다.
int CpDbCompare::CheckLayerTable(AcDbDatabase *pTarDB, AcDbDatabase *pSrcDB)
{/*
	const int layerCount = 7; // 배열의 index로 사용하기 위해서는 const로 선언되어야 함.

	char layerName[layerCount][20] = {
		"0", "Model", "Center", "Hidden", "Dim", "Mview", "Solid"
	};
	int layerColor[layerCount] = {
		7, 7, 3, 2, 1, 4, 6
	};
*/
	// Source에서 data 가져오기
	AcDbLayerTable *pTable;
	if (Acad::eOk != pSrcDB->getLayerTable(pTable, AcDb::kForRead)) {
		acedAlert(_T("Error getting Layer Table!"));	
		return -1;
	}

	AcDbLayerTableIterator *pIter;
	if (Acad::eOk != pTable->newIterator(pIter)) {
		acedAlert(_T("Error getting Layer Table Iterator!"));	
		pTable->close();
		return -1;
	}
	pTable->close();

	int i=0;
//	for(pIter->start(); !pIter->done(); pIter->step()) i++;
//	const int layerCount = i; // 이게 왜 안되는 거야... 
//	const int layerCount = 10;
	
	TCHAR layerName[40][20];	
	int layerColor[40];
	TCHAR layerLtype[40][30];	
//	CStringArray layerName;
//	CUIntArray layerColor;

//	i = 0;
	TCHAR *buf;	
	AcDbLayerTableRecord *pRecord;
	for(pIter->start(); !pIter->done(); pIter->step(), i++) {
		if (Acad::eOk != pIter->getRecord(pRecord, AcDb::kForRead)) {
			acedAlert(_T("Error getting Layer Table Record!"));	
			continue;
		}
		if (Acad::eOk != pRecord->getName(buf)) {
			acedAlert(_T("Error getting Layer name!"));	
			pRecord->close();
			continue;
		}

		_tcscpy(layerName[i], buf);	
		delete buf;

		//layerName.Add(buf);
		layerColor[i] = (int)pRecord->color().colorIndex();
		//layerColor.Add((UINT)pRecord->color().colorIndex());

		AcDbLinetypeTableRecord *pTempRec;
		if (acdbOpenObject(pTempRec, pRecord->linetypeObjectId(), AcDb::kForRead) != Acad::eOk) {
			acedAlert(_T("Error getting layer's linetype object!"));	
			pRecord->close();
			continue;
		}
		if (pTempRec->getName(buf) != Acad::eOk) {
			acedAlert(_T("Error getting layer's linetype name!"));	
			pRecord->close();
			pTempRec->close();
			continue;
		}
		_tcscpy(layerLtype[i], buf);	
		delete buf;

		pTempRec->close();
		pRecord->close();
	}
	int layerCount = i;
	delete pIter;

	// Target을 Source와 비교하기
//	AcDbLayerTable *pTable;
	if (Acad::eOk != pTarDB->getLayerTable(pTable, AcDb::kForRead)) {
		acedAlert(_T("Error getting Layer Table!"));	
		return -1;
	}

//	AcDbLayerTableIterator *pIter;
	if (Acad::eOk != pTable->newIterator(pIter)) {
		acedAlert(_T("Error getting Layer Table Iterator!"));;	
		pTable->close();
		return -1;
	}
	pTable->close();

	int check = 0, wrong = 0, nm_color = 0, nm_ltype = 0;
	bool bFreezed = false;
//	char *buf;
//	AcDbLayerTableRecord *pRecord;
	for(pIter->start(); !pIter->done(); pIter->step()) {
		if (Acad::eOk != pIter->getRecord(pRecord, AcDb::kForRead)) {
			acedAlert(_T("Error getting Layer Table Record!"));	
			continue;
		}
		if (Acad::eOk != pRecord->getName(buf)) {
			acedAlert(_T("Error getting Layer name!"));	
			pRecord->close();
			continue;
		}
		// 각각의 레이어들의 이름과 색, 선종류가 정확한지 검사한다
		for (i=0; i<layerCount; i++) {
			if (_tcsicmp(layerName[i], buf) == 0) {	
			//if (layerName[i].CompareNoCase(buf) == 0) {
				if (layerColor[i] == (int)pRecord->color().colorIndex()) 
					nm_color++;

				if (IsLTypeCorrect(layerLtype[i], pRecord->linetypeObjectId())) 
					nm_ltype++;

				// mview 레이어는 freeze되어 있는지 확인한다.
			//	if (pRecord->isFrozen())
			//		if (strcmpi(buf, "Mview") == 0 || 
			//			(int)pRecord->color().colorIndex() == 4)
			//			bFreezed = true;
			// for CP
				check++;
				break;
			}
		}
		if (i==layerCount) wrong++;
		pRecord->close();
		delete buf;
	}

	// 레이어의 수가 layerCount와 같지 않거나, 정해진 설정과 다른 레이어가 존재하면 
	int result = 1;
	if (check != layerCount || wrong > 0) {
		CpDbAgg::Write2Log(m_strFileName, IDS_COMMON_LAYERNAME);
		result = 0;
	}
	// color가 다른 레이어가 있을 경우
	if (nm_color != check) {
		CpDbAgg::Write2Log(m_strFileName, IDS_COMMON_LAYERCOLOR);
		result = 0;
	}
	// Linetype이 다른 레이어가 있을 경우
	if (nm_ltype != check) {
		CpDbAgg::Write2Log(m_strFileName, IDS_COMMON_LAYERLTYPE);
		result = 0;
	}
	// Mview 레이어가 Freeze되어 있을 경우
//	if (bFreezed) {
//	//	CpDbAgg::Write2Log(m_strFileName, IDS_COMMON_LAYERFREEZED);
//		m_bIsLayerFrozen = true;
//	} // for CP

	return result;
}

bool CpDbCompare::IsLTypeCorrect(const TCHAR *pLtype, AcDbObjectId tempId)	
{
	// ini에 있는 linetype 데이터는 반드시 모두 대문자여야 한다!!
	bool result = false;
	TCHAR *buf;	

	AcDbLinetypeTableRecord *pTempRec;
	if (acdbOpenObject(pTempRec, tempId, AcDb::kForRead) != Acad::eOk) {
		acedAlert(_T("Error getting layer's linetype object!"));	
		return false;
	}
	if (pTempRec->getName(buf) != Acad::eOk) {
		acedAlert(_T("Error getting layer's linetype name!"));	
		pTempRec->close();
		return false;
	}
	pTempRec->close();

	CString temp1(pLtype), temp2(buf);
	delete buf;
//	temp1.MakeUpper(); temp2.MakeUpper();
/*
	if (input.m_strLTContin.Find(temp1) != NULL &&
		input.m_strLTContin.Find(temp2) != NULL) result = true;

	else if (input.m_strLTCenter.Find(temp1) != NULL &&
		input.m_strLTCenter.Find(temp2) != NULL) result = true;

	else if (input.m_strLTHidden.Find(temp1) != NULL &&
		input.m_strLTHidden.Find(temp2) != NULL) result = true;
*/
	if (temp1.CompareNoCase(temp2)==0) result = true; // for CP
	
	return result;
}

// Dimension 관련 시스템 변수를 체크한다.
int CpDbCompare::CheckDimVar(const AcDbDatabase *pDatabase)
{
	int result = 0;
	// DIMASO 값이 ON이 아닐 때
	if (!pDatabase->dimaso()) {
		CpDbAgg::Write2Log(m_strFileName, IDS_COMMON_DIMASO);
		result += 1;
	}
	// DIMCEN값이 0이 아닐 때
	if (pDatabase->dimcen() != 0.0) {
		CpDbAgg::Write2Log(m_strFileName, IDS_COMMON_DIMCEN);
		result += 2;
	}
	return result;
}

bool CpDbCompare::IsSmallEnough(const AcDbEntity *pEntity)
{
	AcDbExtents ext;
	CpGeRect rect;

	if (pEntity->getGeomExtents(ext) != Acad::eOk) return false;
	if (!rect.Set(ext.minPoint(), ext.maxPoint())) return false;
	if (rect.CalcArea() > 1.0) return false;

	return true;
}

//[END LADO]
///////////////////////////////////////////////////////////////////////////


//////////////////////////////////////////////////////////////////////////////
//[MANIA]
void CpDbCompare::Init()
{
//	acutPrintf("\n\n---Start Compare Process...---");
}

void CpDbCompare::End()
{
//	acutPrintf("\n---End Compare Process...---");
}

int CpDbCompare::RunCompare(CpObjPtrList *pPtrList, AcDbEntity *pOpenedSourceEnt)
{
	bool isViewport = false;

	CpDbMatch *pMatch = NULL;
	AcDbEntity *pTargetEnt;
	CpDbObject *pObj;
	
	// 일대다 비교...
	POSITION pos = pPtrList->GetHeadPosition();
	int entCount = pPtrList->GetCount();

	int nType = 0, result = 1;
	if (!pos) return -1;
	while (pos)
	{
		if (pMatch) { delete pMatch; pMatch = NULL; } // pMatch를 while 밖으로 끌고나갈 수 있게 하기 위해 여기서 지워준다.

		pObj = pPtrList->GetNext(pos);

		if (pObj->GetCheckFlag() == MATCHED) {
			pPtrList->RemoveObject(pObj); // pos는 이미 이 다음 값을 가지므로 상관없다.
			entCount--;
			continue;
		}

		if(pObj->GetEntityPtr(pTargetEnt) != Acad::eOk) 
		{
		//	acedAlert("\n[ERROR] acdbOpenObject");
			return -1;
		}
	
		if (IsSmallEnough(pTargetEnt)) {
			pObj->SetCheckFlag(MATCHED); // 무조건...
			pTargetEnt->close();
			continue;
		}
	
		if(pOpenedSourceEnt->isKindOf(AcDbLine::desc()) == Adesk::kTrue)
			pMatch = new CpDbMatchLine;
		else if(pOpenedSourceEnt->isKindOf(AcDbArc::desc()) == Adesk::kTrue)
			pMatch = new CpDbMatchArc;
		else if(pOpenedSourceEnt->isKindOf(AcDbCircle::desc()) == Adesk::kTrue)
			pMatch = new CpDbMatchCircle;
		else if(pOpenedSourceEnt->isKindOf(AcDbEllipse::desc()) == Adesk::kTrue)
			pMatch = new CpDbMatchEllipse;
		else if(pOpenedSourceEnt->isKindOf(AcDbPolyline::desc()) == Adesk::kTrue)
			pMatch = new CpDbMatchPolyline;
		else if(pOpenedSourceEnt->isKindOf(AcDb2dPolyline::desc()) == Adesk::kTrue)
			pMatch = new CpDbMatch2dPolyline;
		else if(pOpenedSourceEnt->isKindOf(AcDb3dPolyline::desc()) == Adesk::kTrue)
			pMatch = new CpDbMatch3dPolyline;
		else if (pOpenedSourceEnt->isKindOf(AcDbText::desc()) == Adesk::kTrue ||
			pOpenedSourceEnt->isKindOf(AcDbMText::desc()) == Adesk::kTrue) {
			pObj->SetCheckFlag(MATCHED); // 무조건...
			pTargetEnt->close();
			continue;
		}
		else if (pOpenedSourceEnt->isKindOf(AcDbDimension::desc()) == Adesk::kTrue) {
			pMatch = new CpDbMatchDimension;
			nType = 3;
		}
		else if (pOpenedSourceEnt->isKindOf(AcDbLeader::desc()) == Adesk::kTrue) {
			pMatch = new CpDbMatchLeader;
			nType = 3;
		}
		else {
			pMatch = new CpDbMatch;
			nType = 1;
		}

		int res = pMatch->Run(pOpenedSourceEnt, pTargetEnt); // main compare process...

		if (res >= 0) {
			switch (nType) {
			case 3: // Dimension...
			//	if (res & (UINT)16) { 
			//		pObj->SetExpDim(true); 
			//		res &= ~UINT(16); 
			//	}
				pObj->SetNMDim(bool(res & NM_PROPERTY));
			case 0:
				pObj->SetCheckFlag(res == 0 ? MATCHED : NONMATCHED);
				pObj->SetMatchFlag((UINT)res);
				break;
		//	case 3: // Dimension...
		//		pObj->SetNMDim(bool(res & NM_PROPERTY));
		//	case 1: // else...
		//		if (pObj->GetCheckFlag() == UNCHECKED || res == 0 || pObj->GetMatchFlag() & NM_PROPERTY) 
		//			pObj->SetMatchFlag((UINT)res); // 음... 왜 이랬드라...?
		//		pObj->SetCheckFlag(res == 0 ? MATCHED : NONMATCHED);
		//		break;
			case 2: // not used at present...
				if (res == 0) {
					pObj->SetCheckFlag(MATCHED);
					pObj->SetMatchFlag((UINT)res);
				}
				break;
			}
			result = int(res == 0);
		}

		pTargetEnt->close();
		//delete pMatch;

		if (nType == 0 && entCount < 2) break; // 굳이 이걸 해야 될 이유가...?
	}

	if (!pMatch) return 1; // text, mtext의 경우엔 Match 객체를 생성하지 않으므로...

	if (pPtrList->GetCount() > 1) 
		result = pMatch->CheckFurther(pOpenedSourceEnt, pPtrList);

	delete pMatch; 
	pMatch = NULL;
	return result;
}

int CpDbCompare::Run(CpObjPtrList *pPtrList, AcDbEntity *pEnt)
{
	Init();
	int ret;
	ret = RunCompare(pPtrList, pEnt);
	End();
	return ret;
}

//[END MANIA]
///////////////////////////////////////////////////////////////////////////

