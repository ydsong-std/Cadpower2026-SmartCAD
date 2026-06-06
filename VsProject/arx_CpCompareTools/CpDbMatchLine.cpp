// CpDbMatchLine.cpp: implementation of the CpDbMatchLine class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "resource.h"

#include "CpDbObject.h"
#include "CpObjPtrList.h"
#include "CpDbAgg.h"

#include "CpDbMatch.h"

#include "math.h" // fabs();

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CpDbMatchLine::CpDbMatchLine()
{

}

CpDbMatchLine::~CpDbMatchLine()
{

}

bool CpDbMatchLine::MatchProperty(AcDbEntity *pSourceEnt, AcDbEntity *pTargetEnt)
{
//	acutPrintf("\n[PROPERTY] CpDbMatchLine::MatchProperty()");
	if( pSourceEnt->isKindOf(AcDbLine::desc()) == Adesk::kTrue &&
		pTargetEnt->isKindOf(AcDbLine::desc()) == Adesk::kTrue )
	{
		AcDbLine *pLine1 = (AcDbLine *) pSourceEnt;
		AcDbLine *pLine2 = (AcDbLine *) pTargetEnt;

		if( pLine1->startPoint() == pLine2->startPoint() &&
			pLine1->endPoint() == pLine2->endPoint() &&
			fabs(pLine1->thickness() - pLine2->thickness()) <= AcGeContext::gTol.equalPoint() &&
			pLine1->normal() == pLine2->normal() )
			return true;
		else if (pLine1->startPoint() == pLine2->endPoint() &&
			pLine1->endPoint() == pLine2->startPoint() &&
			fabs(pLine1->thickness() - pLine2->thickness()) <= AcGeContext::gTol.equalPoint() &&
			pLine1->normal() == pLine2->normal() )
			return true;

		// 중심선일 경우...
		// 두선의 방향 벡터가 평행이고, 한 선의 중심점에서 다른 선의 양 끝점으로 
		// 뻣은 두 벡터가 서로 평행하면 두 선은 동일한 중심선인 것으로 판단함.
		TCHAR *buf1, *buf2;	
		buf1 = pLine1->layer();
		buf2 = pLine2->layer();
	//	if (strcmpi(buf1, "Center") == 0 && strcmpi(buf2, "Center") == 0) {
		if (_tcsicmp(buf1, _T("Center")) == 0) {	
			AcGeVector3d vec1, vec2, cenvec1, cenvec2;
			vec1 = pLine1->endPoint() - pLine1->startPoint();
			vec2 = pLine2->endPoint() - pLine2->startPoint();
			AcGePoint3d cenPt1, cenPt2;
			cenPt1.x = (pLine1->endPoint().x + pLine1->startPoint().x)/2.0;
			cenPt1.y = (pLine1->endPoint().y + pLine1->startPoint().y)/2.0;
			cenPt1.z = pLine1->endPoint().z;
			cenPt2.x = (pLine2->endPoint().x + pLine2->startPoint().x)/2.0;
			cenPt2.y = (pLine2->endPoint().y + pLine2->startPoint().y)/2.0;
			cenPt2.z = pLine2->endPoint().z;
			//cenvec = cenPt2 - cenPt1;
			cenvec1 = pLine1->endPoint() - cenPt2;
			cenvec2 = pLine1->startPoint() - cenPt2;
			
			if (cenPt1 == cenPt2 && vec1.isParallelTo(vec2) && 
				pLine1->thickness() == pLine2->thickness() &&
				pLine1->normal() == pLine2->normal()) {
				acutDelString(buf1);
				acutDelString(buf2);
				return true;
			}
			//else if (vec1.isParallelTo(vec2) && vec1.isParallelTo(cenvec) &&
			else if (vec1.isParallelTo(vec2) && cenvec1.isParallelTo(cenvec2) &&
				pLine1->thickness() == pLine2->thickness() &&
				pLine1->normal() == pLine2->normal()) {
				acutDelString(buf1);
				acutDelString(buf2);
				return true;
			}
		}
		acutDelString(buf1);
		acutDelString(buf2);
	}
	return false;
}

// 대상 SS 엔터티가 두개 이상일 경우 그 중 하나만이 실제로 비교되어야 할 대상이므로,
// 그 외의 엔터티들은 flag를 초기화시켜 준다.
// 또, 대상 SS 엔터티들이 모두 NONMATCHED일 경우에는 그 중 가장 비슷한 영역을 
// 차지하고 있는 엔터티를 제외한 모든 엔터티들의 flag를 초기화시켜 준다.
// 아울러, MATCHED가 하나 이상일 경우 그 중 하나(random)를 제외한 모든 엔터티들에 
// 선 겹침 flag를 입력한다.
// return value	==> -1:ERROR 0:NONMATCHED 1:MATCHED 2:UNNEC
int CpDbMatchLine::CheckFurther(AcDbEntity *pOpenedSourceEnt, CpObjPtrList *pPtrList)
{
	int count = 0;
	CpDbObject *pObj;
	POSITION pos = pPtrList->GetHeadPosition();
	if (!pos) return -1;
	while (pos) {
		pObj = pPtrList->GetNext(pos);
		if (pObj->GetCheckFlag() == MATCHED) count++;
	}

	int result = 1;
	pos = pPtrList->GetHeadPosition();
	if (!pos) return -1;
	// 선 겹침 flag : m_eCheck=NONMATCHED, m_nMatch=0
	// 선 연결 상태 불량은 가려내는 것이 현재 구조로는 불가능하다고 판단되므로,
	// 불필요한 객체로서 처리하도록 한다.
	if (count > 1) {
		while (pos) {
			pObj = pPtrList->GetNext(pos);
			if (pObj->GetCheckFlag() == MATCHED && count>1) {
				pObj->SetCheckFlag(NONMATCHED);
				count--;
			}
			else if (pObj->GetCheckFlag() == NONMATCHED) {
			//	pObj->SetCheckFlag(UNCHECKED);
			//	pObj->SetMatchFlag(0);
				pObj->RestoreFlag();
			}
		}
		result = 1;
	}
	else if (count == 1) {
		while (pos) {
			pObj = pPtrList->GetNext(pos);
			if (pObj->GetCheckFlag() == NONMATCHED) {
			//	pObj->SetCheckFlag(UNCHECKED);
			//	pObj->SetMatchFlag(0);
				pObj->RestoreFlag();
			}
		}
		result = 1;
	}
	else if (count == 0) {
		double dAreaGap = 100000.0, dTemp; // code가 점점 지저분해지는 느낌이다. --;
		CpDbObject *pSimilarObj = NULL;
	//	CpDbObject *pFirstObj = NULL;
		AcDbEntity *pTempEnt = NULL;

	//	AcGePoint3d startPt, endPt;
	//	AcGeVector3d lineVec;
	//	bool bConnect;
		while (pos) {
			pObj = pPtrList->GetNext(pos);
			if (pObj->GetEntityPtr(pTempEnt) != Acad::eOk) return -1;
			/*
			AcDbLine *pTempLine = AcDbLine::cast(pTempEnt);
			bConnect = true;

			if (pFirstObj == NULL) {
				pFirstObj = pObj;
				startPt = pTempLine->startPoint();
				endPt = pTempLine->endPoint();
				lineVec = endPt - startPt;
				bConnect = false;

				dAreaGap = CpDbAgg::CompareExtArea(pTempEnt, pOpenedSourceEnt);
			}
			else {// 구현 해라...
				if (lineVec.isCodirectionalTo(pTempLine->endPoint() - pTempLine->startPoint()) == Adesk::kTrue) {
					if (pTempLine->startPoint() == endPt) endPt = pTempLine->endPoint();
					else if (pTempLine->endPoint() == startPt) startPt = pTempLine->startPoint();
					else bConnect = false;
				}
				else if (lineVec.isParallelTo(pTempLine->endPoint() - pTempLine->startPoint()) == Adesk::kTrue) {
					if (pTempLine->startPoint() == startPt) startPt = pTempLine->endPoint();
					else if (pTempLine->endPoint() == endPt) endPt = pTempLine->startPoint();
					else bConnect = false;
				}
				else bConnect = false;
			}

			if (bConnect) {
				pFirstObj->SetNMConnect(true);// pFirstObj에 선연결 불량 flag check...
				pObj->SetCheckFlag(MATCHED);
				pObj->SetMatchFlag(0);// pObj에 Matched check...
			}
			else {// 아 머리아퍼...
				if (pObj == pFirstObj) continue;
				dTemp = CpDbAgg::CompareExtArea(pTempEnt, pOpenedSourceEnt);
				if (dTemp <= dAreaGap) {
					if (pFirstObj) {
					//	pSimilarObj->SetCheckFlag(UNCHECKED);
					//	pSimilarObj->SetMatchFlag(0);
						pFirstObj->RestoreFlag();
					}
					pFirstObj = pObj;
					dAreaGap = dTemp;
				}
			}
			// 위 로직의 문제는, 연속한 세 선분이 DB에 순서가 엇갈려 들어가있을 경우..
			// 원하는 결과를 도출하지 못한다는 것이다.
			*/
			
			dTemp = CpDbAgg::CompareExtArea(pTempEnt, pOpenedSourceEnt);
			if (dTemp <= dAreaGap) {
				if (pSimilarObj) {
				//	pSimilarObj->SetCheckFlag(UNCHECKED);
				//	pSimilarObj->SetMatchFlag(0);
					pSimilarObj->RestoreFlag();
				}
				pSimilarObj = pObj;
				dAreaGap = dTemp;
			}
			
			pTempEnt->close();
		}
		result = 0;
	}
	else return -1;

	return result;
}