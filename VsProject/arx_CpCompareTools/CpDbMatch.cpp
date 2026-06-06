// CpDbMatch.cpp: implementation of the CpDbMatch class.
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

CpDbMatch::CpDbMatch()
{

}

CpDbMatch::~CpDbMatch()
{

}

void CpDbMatch::Init()
{

}

void CpDbMatch::End()
{

}

// Main 'Match' function /////////////////////////////////////////////////////
//	Return value
//		-2: ERROR
//		-1: Type is not matched
//		0 : NM_NONE
//		1 : NM_PROPERTY
//		2 : NM_LAYER
//		4 :	NM_COLOR
//		8 :	NM_LINETYPE
//
int CpDbMatch::Run(AcDbEntity *pSrcEnt, AcDbEntity *pTarEnt)
{
	int ret = -2;
	Init();

	if((ret = RunMatch(pSrcEnt, pTarEnt)) == 0)
	{
	//	acutPrintf("\n[SAME] CpDbMatch::Run()");
	//	acutPrintf("\n[TODO] Now Object Property Same");
	}

	End();
	return ret;
}

int CpDbMatch::RunMatch(AcDbEntity *pSrcEnt, AcDbEntity *pTarEnt)
{
	int ret = 0;
	
	if (pTarEnt->isKindOf( pSrcEnt->isA() ) == Adesk::kTrue) {
		if (!MatchProperty(pSrcEnt, pTarEnt)) ret |= 1;
		if (!MatchLayer(pSrcEnt, pTarEnt)) ret |= 2;
		if (!MatchColor(pSrcEnt, pTarEnt)) ret |= 4;
		if (!MatchLinetype(pSrcEnt, pTarEnt)) ret |= 8;
	}
	else ret = -1;

	return ret;
}

bool CpDbMatch::MatchProperty(AcDbEntity *pSourceEnt, AcDbEntity *pTargetEnt)
{// 비교하고자 하는 엔터티 이외의 엔터티가 기준 도면에 있을 경우,
 // 해당 엔터티와 동일한 대상 도면 엔터티는 모두 property가 맞는 것으로한다.
	return true;
}

bool CpDbMatch::MatchLayer(AcDbEntity *pSourceEnt, AcDbEntity *pTargetEnt)
{
	bool result;
	TCHAR *SrcBuf = pSourceEnt->layer();	
	TCHAR *TarBuf = pTargetEnt->layer();	

	if (_tcsicmp(SrcBuf, TarBuf) == 0) result = true;	
	else result = false;

	acutDelString(SrcBuf);
	acutDelString(TarBuf);
	return result;
}

bool CpDbMatch::MatchColor(AcDbEntity *pSourceEnt, AcDbEntity *pTargetEnt)
{
	if (pSourceEnt->colorIndex() == pTargetEnt->colorIndex()) return true;
	else return false;
}

bool CpDbMatch::MatchLinetype(AcDbEntity *pSourceEnt, AcDbEntity *pTargetEnt)
{
	bool result;
	TCHAR *SrcBuf = pSourceEnt->linetype();	
	TCHAR *TarBuf = pTargetEnt->linetype();	

	if (_tcsicmp(SrcBuf, TarBuf) == 0) result = true;	
	else result = false;

	acutDelString(SrcBuf);
	acutDelString(TarBuf);
	return result;
}

int CpDbMatch::CheckFurther(AcDbEntity *pOpenedSourceEnt, CpObjPtrList *pPtrList)
{
	return 1;
}