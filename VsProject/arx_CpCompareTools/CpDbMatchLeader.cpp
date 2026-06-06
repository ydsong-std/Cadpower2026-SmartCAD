// CpDbMatchLeader.cpp: implementation of the CpDbMatchLeader class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "resource.h"

#include "CpDbObject.h"
#include "CpObjPtrList.h"
#include "CpDbMatch.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CpDbMatchLeader::CpDbMatchLeader()
{

}

CpDbMatchLeader::~CpDbMatchLeader()
{

}

int CpDbMatchLeader::RunMatch(AcDbEntity *pSrcEnt, AcDbEntity *pTarEnt)
{
	int ret = 0;
	
	if (pTarEnt->isKindOf( pSrcEnt->isA() ) == Adesk::kTrue) {
		if (!MatchProperty(pSrcEnt, pTarEnt)) ret |= 1;
		if (!MatchLayer(pSrcEnt, pTarEnt)) ret |= 2;
		if (!MatchColor(pSrcEnt, pTarEnt)) ret |= 4;
		if (!MatchLinetype(pSrcEnt, pTarEnt)) ret |= 8;
	}/*
	else if (pTarEnt->isKindOf(AcDbText::desc()) == Adesk::kTrue ||
		pTarEnt->isKindOf(AcDbMText::desc()) == Adesk::kTrue) {
		if (!MatchProperty(pSrcEnt, pTarEnt)) ret |= 1;
		if (!MatchLayer(pSrcEnt, pTarEnt)) ret |= 2;
		if (!MatchColor(pSrcEnt, pTarEnt)) ret |= 4;
		if (!MatchLinetype(pSrcEnt, pTarEnt)) ret |= 8;

		if (ret & 1 && ret & 2) ret = -1; // 무척 중요한 가정이다...
	}*/ // for CP
	else ret = -1;

	return ret;
}

bool CpDbMatchLeader::MatchProperty(AcDbEntity *pSourceEnt, AcDbEntity *pTargetEnt)
{
//	acutPrintf("\n[PROPERTY] CpDbMatchLeader::MatchProperty()");

	if( pSourceEnt->isKindOf(AcDbLeader::desc()) == Adesk::kTrue &&
		pTargetEnt->isKindOf(AcDbLeader::desc()) == Adesk::kTrue )
	{
		AcDbLeader *pLeader1 = (AcDbLeader *)pSourceEnt;
		AcDbLeader *pLeader2 = (AcDbLeader *)pTargetEnt;

		// Leader text와 Leader 객체 클래스를 비교하는 것으로 property 비교를 마무리 한다.
		AcDbEntity *pEnt1, *pEnt2;
		TCHAR *content1 = NULL, *content2 = NULL;	

		if (acdbOpenAcDbEntity(pEnt1, pLeader1->annotationObjId(), AcDb::kForRead) != Acad::eOk) 
			return false;
		if (acdbOpenAcDbEntity(pEnt2, pLeader2->annotationObjId(), AcDb::kForRead) != Acad::eOk) 
			return false;

		if (pEnt1->isKindOf(AcDbMText::desc()) == Adesk::kTrue) 
			content1 = AcDbMText::cast(pEnt1)->contents();
		if (pEnt2->isKindOf(AcDbMText::desc()) == Adesk::kTrue) 
			content2 = AcDbMText::cast(pEnt2)->contents();

		if (content1 && content2 && _tcsicmp(content1, content2) == 0) {	
			delete content1, content2;
			pEnt1->close();
			pEnt2->close();
			return true;
		}

		if (content1) delete content1;
		if (content2) delete content2;

		pEnt1->close();
		pEnt2->close();
	}
	else if (pTargetEnt->isKindOf(AcDbText::desc()) == Adesk::kTrue ||
			pTargetEnt->isKindOf(AcDbMText::desc()) == Adesk::kTrue) 
	{
		AcDbLeader *pLeader = (AcDbLeader *)pSourceEnt;
		AcDbEntity *pEnt;
		TCHAR *content1 = NULL, *content2 = NULL;	

		if (acdbOpenAcDbEntity(pEnt, pLeader->annotationObjId(), AcDb::kForRead) != Acad::eOk) 
			return false;

		if (pEnt->isKindOf(AcDbMText::desc()) == Adesk::kTrue) 
			content1 = AcDbMText::cast(pEnt)->contents();

		if (pTargetEnt->isKindOf(AcDbText::desc()) == Adesk::kTrue) 
			content2 = AcDbText::cast(pTargetEnt)->textString();
		else if (pTargetEnt->isKindOf(AcDbMText::desc()) == Adesk::kTrue) 
			content2 = AcDbMText::cast(pTargetEnt)->contents();

		if (content1 && content2 && _tcsicmp(content1, content2) == 0) {	
			delete content1, content2;
			pEnt->close();
			return true;
		}

		if (content1) delete content1;
		if (content2) delete content2;

		pEnt->close();
	}

	return false;
}
