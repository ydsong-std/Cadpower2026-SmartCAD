// CpDbMatchEllipse.cpp: implementation of the CpDbMatchEllipse class.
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

CpDbMatchEllipse::CpDbMatchEllipse()
{

}

CpDbMatchEllipse::~CpDbMatchEllipse()
{

}

bool CpDbMatchEllipse::MatchProperty(AcDbEntity *pSourceEnt, AcDbEntity *pTargetEnt)
{
//	acutPrintf("\n[PROPERTY] CpDbMatchEllipse::MatchProperty()");
	if( pSourceEnt->isKindOf(AcDbEllipse ::desc()) == Adesk::kTrue &&
		pTargetEnt->isKindOf(AcDbEllipse ::desc()) == Adesk::kTrue )
	{
		AcDbEllipse *pEllipse1 = (AcDbEllipse *) pSourceEnt;
		AcDbEllipse *pEllipse2 = (AcDbEllipse *) pTargetEnt;
		if( fabs(pEllipse1->startAngle() - pEllipse2->startAngle()) <= AcGeContext::gTol.equalPoint() &&
			fabs(pEllipse1->endAngle() - pEllipse2->endAngle()) <= AcGeContext::gTol.equalPoint() &&
			pEllipse1->majorAxis().isParallelTo(pEllipse2->majorAxis()) == Adesk::kTrue &&
			pEllipse1->minorAxis().isParallelTo(pEllipse2->minorAxis()) == Adesk::kTrue &&
			pEllipse1->center() == pEllipse2->center() &&
			pEllipse1->normal() == pEllipse2->normal())
			return true;
/*		else if (pEllipse1->startAngle() == pEllipse2->endAngle() &&
			pEllipse1->endAngle() == pEllipse2->startAngle() &&
			pEllipse1->majorAxis() == - pEllipse2->majorAxis() &&
			pEllipse1->minorAxis() == - pEllipse2->minorAxis() &&
			pEllipse1->center() == pEllipse2->center() &&
			pEllipse1->normal() == pEllipse2->normal())
			return true;
*/	}
	return false;
}

// 대상 SS 엔터티가 두개 이상일 경우 그 중 하나만이 실제로 비교되어야 할 대상이므로,
// 그 외의 엔터티들은 flag를 초기화시켜 준다.
// 또, 대상 SS 엔터티들이 모두 NONMATCHED일 경우에는 그 중 가장 비슷한 영역을 
// 차지하고 있는 엔터티를 제외한 모든 엔터티들의 flag를 초기화시켜 준다.
// 아울러, MATCHED가 하나 이상일 경우 그 중 하나(random)를 제외한 모든 엔터티들에 
// 선 겹침 flag를 입력한다.
// return value	==> -1:ERROR 0:NONMATCHED 1:MATCHED 2:UNNEC
int CpDbMatchEllipse::CheckFurther(AcDbEntity *pOpenedSourceEnt, CpObjPtrList *pPtrList)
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
