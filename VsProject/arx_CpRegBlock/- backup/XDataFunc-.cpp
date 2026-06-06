// made by lado...

#include "StdAfx.h"
#include "stdarx.h"
#include "XDataFunc.h"

#define DICTNAME _T("CP_BLOCK_DATA") // Unicode 2006.05

bool AppendXData(const TCHAR* pszRegApp, AcDbObjectId idObj, const TCHAR* pszData) // Unicode 2006.05
{
	AcDbObject *pObj;
	if (acdbOpenObject(pObj, idObj, AcDb::kForWrite) != Acad::eOk) return false;

	struct resbuf *pRb, *pTemp;

	pRb = pObj->xData(pszRegApp);
	if (pRb) {
		pTemp = pRb;
		while (pTemp->rbnext) pTemp = pTemp->rbnext;
	}
	else {
		ads_regapp(pszRegApp);
		pRb = ads_newrb(AcDb::kDxfRegAppName);
		pTemp = pRb;
		pTemp->resval.rstring = _tcsdup(pszRegApp); // Unicode 2006.05
	}

	pTemp->rbnext = ads_newrb(AcDb::kDxfXdAsciiString);
	pTemp = pTemp->rbnext;
	pTemp->resval.rstring = _tcsdup(pszData); // Unicode 2006.05

	Acad::ErrorStatus es = pObj->setXData(pRb);
	pObj->close();
	ads_relrb(pRb);

	if (es == Acad::eOk) return true;
	else return false;
}

bool DelXData(const TCHAR* pszRegApp, AcDbObjectId idObj) // Unicode 2006.05
{
	AcDbObject *pObj;
	if (acdbOpenObject(pObj, idObj, AcDb::kForWrite) != Acad::eOk) return false;

	Acad::ErrorStatus es = Acad::eOk;
	struct resbuf *pRb = pObj->xData(pszRegApp);
	if (pRb) {
		es = pObj->setXData(NULL);
		ads_relrb(pRb);
	}

	pObj->close();

	if (es != Acad::eOk) return false;
	return true;
}

bool CreateXRec(const TCHAR* pszRegApp) // Unicode 2006.05
{
	Acad::ErrorStatus es;
	AcDbDictionary *pNamedobj, *pDict;
	es = acdbCurDwg()->getNamedObjectsDictionary(pNamedobj, AcDb::kForWrite);
	if (es != Acad::eOk) return false;
	es = pNamedobj->getAt(DICTNAME, (AcDbObject*&)pDict, AcDb::kForWrite);
	if (es == Acad::eKeyNotFound) {
		pDict = new AcDbDictionary;
		AcDbObjectId DictId;
		pNamedobj->setAt(DICTNAME, pDict, DictId);
	}
	pNamedobj->close();

	struct resbuf *pRb;
	AcDbXrecord *pXrec;
	AcDbObjectId xrecObjId;
	es = pDict->getAt(pszRegApp, (AcDbObject*&)pXrec, AcDb::kForWrite);
	if (es == Acad::eOk) {
		pXrec->rbChain(&pRb);
		if (pRb->restype == AcDb::kDxfText && _tcsicmp(pRb->resval.rstring, pszRegApp) == 0) // Unicode 2006.05
			goto finish;
	}

	pXrec = new AcDbXrecord;
	pDict->setAt(pszRegApp, pXrec, xrecObjId);

	pRb = ads_newrb(AcDb::kDxfText);
	pRb->resval.rstring = _tcsdup(pszRegApp); // Unicode 2006.05
	pXrec->setFromRbChain(*pRb);

finish:
	pXrec->close();
	pDict->close();
	ads_relrb(pRb);
	return true;
}

bool AppendXRec(const TCHAR* pszRegApp, const TCHAR* pszData) // Unicode 2006.05
{
	Acad::ErrorStatus es;
	AcDbDictionary *pNamedobj, *pDict;
	es = acdbCurDwg()->getNamedObjectsDictionary(pNamedobj, AcDb::kForRead);
	if (es != Acad::eOk) return false;
	es = pNamedobj->getAt(DICTNAME, (AcDbObject*&)pDict, AcDb::kForRead);
	pNamedobj->close();
	if (es != Acad::eOk) return false;

	AcDbXrecord *pXrec;
	es = pDict->getAt(pszRegApp, (AcDbObject*&)pXrec, AcDb::kForWrite);
	pDict->close();
	if (es != Acad::eOk) return false;

	struct resbuf *pRb, *pTemp;
	pXrec->rbChain(&pRb);
	pTemp = pRb;
	while (pTemp->rbnext) pTemp = pTemp->rbnext;

	pTemp->rbnext = ads_newrb(AcDb::kDxfText);
	pTemp = pTemp->rbnext;
	pTemp->resval.rstring = _tcsdup(pszData); // Unicode 2006.05

	pXrec->setFromRbChain(*pRb);
	pXrec->close();
	ads_relrb(pRb);
	return true;
}

bool GetXRec(const TCHAR* pszRegApp, resbuf** ppRb) // Unicode 2006.05
{
	Acad::ErrorStatus es;
	AcDbDictionary *pNamedobj, *pDict;
	es = acdbCurDwg()->getNamedObjectsDictionary(pNamedobj, AcDb::kForRead);
	if (es != Acad::eOk) return false;
	es = pNamedobj->getAt(DICTNAME, (AcDbObject*&)pDict, AcDb::kForRead);
	pNamedobj->close();
	if (es != Acad::eOk) {
	//	ads_printf("\nThere is No XRecord DICTIONARY...");
		return false;
	}

	AcDbXrecord *pXrec;
	es = pDict->getAt(pszRegApp, (AcDbObject*&)pXrec, AcDb::kForRead);
	pDict->close();
	if (es == Acad::eKeyNotFound) {
	//	ads_printf("\nThere is No XRecord...");
		return false;
	}

	pXrec->rbChain(ppRb);
	pXrec->close();

	return true;
}

bool DelXRec(const TCHAR* pszRegApp) // Unicode 2006.05
{
	Acad::ErrorStatus es;
	AcDbDictionary *pNamedobj, *pDict;
	es = acdbCurDwg()->getNamedObjectsDictionary(pNamedobj, AcDb::kForWrite);
	if (es != Acad::eOk) return false;

	es = pNamedobj->getAt(DICTNAME, (AcDbObject*&)pDict, AcDb::kForWrite);
	pNamedobj->close();
	if (es != Acad::eOk) return false;

	AcDbXrecord *pXrec;
	if (pDict->getAt(pszRegApp, (AcDbObject*&)pXrec, AcDb::kForWrite) != Acad::eOk) {
		pDict->close();
		return false;
	}

	pXrec->erase();
	pXrec->close();

	pDict->close();

	return true;
}