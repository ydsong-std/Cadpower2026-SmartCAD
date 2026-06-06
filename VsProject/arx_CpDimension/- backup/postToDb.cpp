#include "stdafx.h"
#include "dbsymtb.h"
#include "postToDb.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#ifndef _R14_
//	#include "AcDbLMgr.h"
//	#include "dbapserv.h"
//	#include "migrtion.h"
//#endif


//-- by iknow... 2004.03.02 --//
//	CVar.h 제거.
//
//-- by iknow... 2004.01.15 --//
//	기존 ModelSpace 일괄 저정에서....Layout 별 저장이 가능 하도록 수정.
//
//	캐드파워2004 버전 CpCommonFunc에 포함된  postToDb가
//	appendAcDbEntity 실패시 pSpaceRecord 를 닫지 않음.
//	실패의 경우. 종료..

Acad::ErrorStatus postToDb(AcDbEntity* pEnt, const TCHAR* pszBTR)	// Unicode 2006.05
{
    AcDbObjectId idObj;
    return postToDb(pEnt, idObj, pszBTR);
}

Acad::ErrorStatus postToDb(AcDbEntity* pEnt, AcDbObjectId& idObj, const TCHAR* pszBTR)	// Unicode 2006.05
{
    AcDbBlockTableRecord*	pRec = NULL;
	TCHAR szBTR[256] = _T("\0");	// Unicode 2006.05
	struct resbuf rbb;
	int nTile, nCvpt;

	ads_getvar(_T("TILEMODE"),&rbb);	// Unicode 2006.05
	nTile = rbb.resval.rint;
	ads_getvar(_T("CVPORT"),&rbb);	// Unicode 2006.05
	nCvpt = rbb.resval.rint;

//-- by iknow... 2004.12.13 --//	refactoring...
#ifdef _ACR14
//#ifdef _R14_	
	if (pszBTR!=NULL)
		_tcscpy(szBTR, pszBTR);	// Unicode 2006.05
	else {
		if(nTile==0 && nCvpt==1)
			_tcscpy(szBTR, ACDB_PAPER_SPACE);	// Unicode 2006.05
		else
			_tcscpy(szBTR, ACDB_MODEL_SPACE);	// Unicode 2006.05
	}
#else
	if (pszBTR!=NULL)
		_tcscpy(szBTR, pszBTR);	// Unicode 2006.05
	else {
		if(nTile==0 && nCvpt==1) {
			const TCHAR* pszName = NULL;	// Unicode 2006.05
			AcDbLayoutManager*	pMgr = acdbHostApplicationServices()->layoutManager();
			AcDbObjectId idBTR = pMgr->getActiveLayoutBTRId();
			if (acdbOpenObject(pRec, idBTR, AcDb::kForRead)!=Acad::eOk)
				_tcscpy(szBTR, ACDB_MODEL_SPACE);	// Unicode 2006.05
			else {
				pRec->getName(pszName);
				pRec->close();
				_tcscpy(szBTR, pszName);	// Unicode 2006.05
			}
		}
		else
			_tcscpy(szBTR, ACDB_MODEL_SPACE);	// Unicode 2006.05
	}
#endif //_R14_

    Acad::ErrorStatus		es;
    AcDbBlockTable*	pTbl = NULL;
	es = acdbCurDwg()->getBlockTable(pTbl, AcDb::kForRead);
    if (es != Acad::eOk)	return es;

	es = pTbl->getAt(szBTR, pRec, AcDb::kForWrite);
	pTbl->close();
    if (es != Acad::eOk)	return es;

	es = pRec->appendAcDbEntity(idObj, pEnt);
	pRec->close();
    if (es != Acad::eOk)	return es;

    return pEnt->close();
}


