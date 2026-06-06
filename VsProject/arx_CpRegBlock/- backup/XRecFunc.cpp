// made by lado

#include "StdAfx.h"
#include "StdArx.h"
#include "XRecFunc.h"

bool CreateXRec(const TCHAR* pszRegApp) // Unicode 2006.05
{
	Acad::ErrorStatus es;
	AcDbDictionary *pNOD;
	es = acdbCurDwg()->getNamedObjectsDictionary(pNOD, AcDb::kForRead);
	if (es != Acad::eOk) return false;

	AcDbXrecord *pXrec;
	es = pNOD->getAt(pszRegApp, (AcDbObject*&)pXrec, AcDb::kForRead);
	if (es == Acad::eKeyNotFound) {
		pXrec = new AcDbXrecord;
		AcDbObjectId idXRec;
		pNOD->upgradeOpen();
		pNOD->setAt(pszRegApp, pXrec, idXRec);
	}
	else if (es != Acad::eOk) {
		pNOD->close();
		return false;
	}

	pXrec->close();
	pNOD->close();

	return true;
}

// The application calling this function is responsible for freeing up the memory 
// used by the resbuf list that *ppRb points to after this function completes successfully.
bool GetXRec(const TCHAR* pszRegApp, resbuf** ppRb) // Unicode 2006.05
{
	Acad::ErrorStatus es;
	AcDbDictionary *pNOD;
	es = acdbCurDwg()->getNamedObjectsDictionary(pNOD, AcDb::kForRead);
	if (es != Acad::eOk) return false;

	AcDbXrecord *pXrec;
	es = pNOD->getAt(pszRegApp, (AcDbObject*&)pXrec, AcDb::kForRead);
	pNOD->close();
	if (es != Acad::eOk) return false;

	es = pXrec->rbChain(ppRb);
	pXrec->close();
	if (es != Acad::eOk) return false;

	return true;
}

bool SetXRec(const TCHAR* pszRegApp, resbuf* pRb) // Unicode 2006.05
{
	Acad::ErrorStatus es;
	AcDbDictionary *pNOD;
	es = acdbCurDwg()->getNamedObjectsDictionary(pNOD, AcDb::kForRead);
	if (es != Acad::eOk) return false;

	AcDbXrecord *pXrec;
	es = pNOD->getAt(pszRegApp, (AcDbObject*&)pXrec, AcDb::kForWrite);
	pNOD->close();
	if (es != Acad::eOk) return false;

	es = pXrec->setFromRbChain(*pRb);
	pXrec->close();
	if (es != Acad::eOk) return false;

	return true;
}

// dxf code - AcDb::kDxfText
bool AppendXRec(const TCHAR* pszRegApp, const TCHAR* pszData) // Unicode 2006.05
{
	Acad::ErrorStatus es;
	AcDbDictionary *pNOD;
	es = acdbCurDwg()->getNamedObjectsDictionary(pNOD, AcDb::kForRead);
	if (es != Acad::eOk) return false;

	AcDbXrecord *pXrec;
	es = pNOD->getAt(pszRegApp, (AcDbObject*&)pXrec, AcDb::kForWrite);
	pNOD->close();
	if (es != Acad::eOk) return false;

	struct resbuf *pRb;
	es = pXrec->rbChain(&pRb);
	if (pRb) {
		struct resbuf *pTemp = pRb;
		while (pTemp->rbnext) pTemp = pTemp->rbnext;

		pTemp->rbnext = ads_newrb(AcDb::kDxfText);
		pTemp = pTemp->rbnext;
		pTemp->resval.rstring = _tcsdup(pszData); // Unicode 2006.05
	} else {
		pRb = ads_newrb(AcDb::kDxfText);
		pRb->resval.rstring = _tcsdup(pszData); // Unicode 2006.05
	}

	es = pXrec->setFromRbChain(*pRb);
	pXrec->close();
	ads_relrb(pRb);
	if (es != Acad::eOk) return false;

	return true;
}

// dxf code - AcDb::kDxfSoftPointerId
bool AppendXRec(const TCHAR* pszRegApp, const AcDbObjectId& idData) // Unicode 2006.05
{
	Acad::ErrorStatus es;
	AcDbDictionary *pNOD;
	es = acdbCurDwg()->getNamedObjectsDictionary(pNOD, AcDb::kForRead);
	if (es != Acad::eOk) return false;

	AcDbXrecord *pXrec;
	es = pNOD->getAt(pszRegApp, (AcDbObject*&)pXrec, AcDb::kForWrite);
	pNOD->close();
	if (es != Acad::eOk) return false;

	struct resbuf *pRb;
	es = pXrec->rbChain(&pRb);
	if (pRb) {
		struct resbuf *pTemp = pRb;
		while (pTemp->rbnext) pTemp = pTemp->rbnext;

		pTemp->rbnext = ads_newrb(AcDb::kDxfSoftPointerId);
		pTemp = pTemp->rbnext;
	//	pTemp->resval.rstring = strdup(pszData);
		acdbGetAdsName(pTemp->resval.rlname, idData);
	} else {
		pRb = ads_newrb(AcDb::kDxfSoftPointerId);
	//	pRb->resval.rstring = strdup(pszData);
		acdbGetAdsName(pRb->resval.rlname, idData);
	}

	es = pXrec->setFromRbChain(*pRb);
	pXrec->close();
	ads_relrb(pRb);
	if (es != Acad::eOk) return false;

	return true;
}

bool DelXRec(const TCHAR* pszRegApp) // Unicode 2006.05
{
	Acad::ErrorStatus es;
	AcDbDictionary *pNOD;
	es = acdbCurDwg()->getNamedObjectsDictionary(pNOD, AcDb::kForRead);
	if (es != Acad::eOk) return false;

	AcDbXrecord *pXrec;
	es = pNOD->getAt(pszRegApp, (AcDbObject*&)pXrec, AcDb::kForWrite);
	pNOD->close();
	if (es != Acad::eOk) return false;

	es = pXrec->erase();
	pXrec->close();
	if (es != Acad::eOk) return false;

	return true;
}