// CpDbMatch3dPolyline.cpp: implementation of the CpDbMatch3dPolyline class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "resource.h"

#include "CpDbObject.h"
#include "CpObjPtrList.h"
#include "CpDbAgg.h"

#include "CpDbMatch.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CpDbMatch3dPolyline::CpDbMatch3dPolyline()
{

}

CpDbMatch3dPolyline::~CpDbMatch3dPolyline()
{

}

bool CpDbMatch3dPolyline::MatchProperty(AcDbEntity *pSourceEnt, AcDbEntity *pTargetEnt)
{
	// Polyline 이면
	// LWPOLYLINE == AcDb3dPolyline
	// PLINE == AcDb3dPolyline
	// 3DPOLY == AcDb3dPolyline
	// PLINETYPE 을 이용해 현재 Polyline을 설정할 수 있다.
	// 2DPOLYLINE Entity

	if( pSourceEnt->isKindOf(AcDb3dPolyline::desc()) == Adesk::kTrue &&
		pTargetEnt->isKindOf(AcDb3dPolyline::desc()) == Adesk::kTrue )
	{
		AcGePoint3d pt1, pt2;
		AcDb3dPolyline *pPline1;
		AcDb3dPolyline *pPline2;

		pPline1 = AcDb3dPolyline::cast(pSourceEnt);
		pPline2 = AcDb3dPolyline::cast(pTargetEnt);

		if(CheckVertexs(pPline1, pPline2))
			return true;
	}
	return false;
}

bool CpDbMatch3dPolyline::CheckVertexs(AcDb3dPolyline *pPline1, AcDb3dPolyline *pPline2)
{
	AcDbObjectIterator *pIter;
	AcDbEntity *pEnt1;
	AcDbVertex *pVert;
	pIter = pPline1->vertexIterator();
	for(pIter->start(); pIter->done(); pIter->step())
	{
		pEnt1 = pIter->entity();
		if(pEnt1->isKindOf(AcDbVertex::desc()) != Adesk::kTrue)
		{
			delete pIter;
			return false;
		}

		pVert = (AcDbVertex *) pEnt1;
		if( !IsContainVertex( pPline2, pVert) )
		{
			delete pIter;
			return false;
		}
	}
	delete pIter;
	return true;
}

bool CpDbMatch3dPolyline::IsContainVertex(AcDb3dPolyline *pPline, AcDbVertex *v)
{
	AcDbObjectIterator *pIter;
	AcDbEntity *pEnt1;
	AcDbVertex *pVert;

	pIter = pPline->vertexIterator();
	for(pIter->start(); pIter->done(); pIter->step())
	{
		pEnt1 = pIter->entity();
		if(pEnt1->isKindOf(AcDbVertex::desc()) != Adesk::kTrue)
		{
			delete pIter;
			return false;
		}

		pVert = (AcDbVertex *) pEnt1;
		if(pVert != v)
		{
			delete pIter;
			return false;
		}
	}
	delete pIter;
	return true;
}

// 대상 SS 엔터티가 두개 이상일 경우 그 중 하나만이 실제로 비교되어야 할 대상이므로,
// 그 외의 엔터티들은 flag를 초기화시켜 준다.
// 또, 대상 SS 엔터티들이 모두 NONMATCHED일 경우에는 그 중 가장 비슷한 영역을 
// 차지하고 있는 엔터티를 제외한 모든 엔터티들의 flag를 초기화시켜 준다.
// 아울러, MATCHED가 하나 이상일 경우 그 중 하나(random)를 제외한 모든 엔터티들에 
// 선 겹침 flag를 입력한다.
// return value	==> -1:ERROR 0:NONMATCHED 1:MATCHED 2:UNNEC
int CpDbMatch3dPolyline::CheckFurther(AcDbEntity *pOpenedSourceEnt, CpObjPtrList *pPtrList)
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
		AcDbEntity *pTempEnt = NULL;
		while (pos) {
			pObj = pPtrList->GetNext(pos);
			if (pObj->GetEntityPtr(pTempEnt) != Acad::eOk) return -1;
			dTemp = CpDbAgg::CompareExtArea(pTempEnt, pOpenedSourceEnt);
			if (dTemp <= dAreaGap) {
				if (pSimilarObj) {
				//	pSimilarObj->SetCheckFlag(UNCHECKED);
				//	pSimilarObj->SetMatchFlag(0);
					pObj->RestoreFlag();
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