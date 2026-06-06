#include "stdafx.h"
#include "dbsymtb.h"
#include "postToDb.h"


#ifndef _ACR14
	#include "AcDbLMgr.h"
	#include "dbapserv.h"
	#include "migrtion.h"
#endif


//-- by iknow... 2004.03.02 --//
//	CVar.h 제거.
//
//-- by iknow... 2004.01.15 --//
//	기존 ModelSpace 일괄 저정에서....Layout 별 저장이 가능 하도록 수정.
//
//	캐드파워2004 버전 CpCommonFunc에 포함된  postToDb가
//	appendAcDbEntity 실패시 pSpaceRecord 를 닫지 않음.
//	실패의 경우. 종료..

Acad::ErrorStatus postToDb(AcDbEntity* pEnt, const TCHAR* pszBTR)
{
    AcDbObjectId idObj;
    return postToDb(pEnt, idObj, pszBTR);
}

Acad::ErrorStatus postToDb(AcDbEntity* pEnt, AcDbObjectId& idObj, const TCHAR* pszBTR)
{
    AcDbBlockTableRecord*	pRec = NULL;
	TCHAR szBTR[256] = _T("\0");
	struct resbuf rbb;
	int nTile, nCvpt;

	ads_getvar(_T("TILEMODE"),&rbb);
	nTile = rbb.resval.rint;
	ads_getvar(_T("CVPORT"),&rbb);
	nCvpt = rbb.resval.rint;

#ifdef _ACR14	
	if (pszBTR!=NULL)
		_tcscpy(szBTR, pszBTR);
	else {
		if(nTile==0 && nCvpt==1)
			_tcscpy(szBTR, ACDB_PAPER_SPACE);
		else
			_tcscpy(szBTR, ACDB_MODEL_SPACE);
	}
#else
	if (pszBTR!=NULL)
		_tcscpy(szBTR, pszBTR);
	else {
		if(nTile==0 && nCvpt==1) {
			const TCHAR* pszName = NULL;
			AcDbLayoutManager*	pMgr = acdbHostApplicationServices()->layoutManager();
			AcDbObjectId idBTR = pMgr->getActiveLayoutBTRId();
			if (acdbOpenObject(pRec, idBTR, AcDb::kForRead)!=Acad::eOk)
				_tcscpy(szBTR, ACDB_MODEL_SPACE);
			else {
				pRec->getName(pszName);
				pRec->close();
				_tcscpy(szBTR, pszName);
			}
		}
		else
			_tcscpy(szBTR, ACDB_MODEL_SPACE);
	}
#endif //_ACR14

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

