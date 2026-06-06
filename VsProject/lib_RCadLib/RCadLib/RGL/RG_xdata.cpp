#include "stdafx.h"

BOOL rg_NewString(LPCTSTR source, TCHAR *&target)
{
    target = (TCHAR *)malloc((unsigned) (_tcslen((TCHAR*)source) + 1));
    if (target == NULL)
		return false;
    (void) _tcscpy(target, source);
	return true;
}

void rg_addXdataList(RgRbList& rbList, int xType, LPCTSTR sData, double rData, int iData)
{
	resbuf*	resbuf;
	resbuf = acutNewRb(xType);

	switch(xType){
		case 1001:   //-- AppName
		case 1000:   //-- String
			acutNewString(sData, resbuf->resval.rstring);
			break;
		case 1070:   //-- short
	        resbuf->resval.rint = static_cast<short>(iData);
			break;
		case 1040:   //-- real
	        resbuf->resval.rreal = rData;
			break;
	}
	rbList.addTail(resbuf);
}

void rg_setRegAppName(AcDbObject* pEnt, LPCTSTR appName)
{
	AcDbDatabase* db = pEnt->database();

    AcDbRegAppTable* regAppTbl;
    Acad::ErrorStatus es;

	es = db->getSymbolTable(regAppTbl, AcDb::kForRead);

    if (es == Acad::eOk) {
        if (regAppTbl->has(appName) == false) {
            es = regAppTbl->upgradeOpen();
            if (es == Acad::eOk) {
                AcDbRegAppTableRecord* newRec = new AcDbRegAppTableRecord;
                es = newRec->setName(appName);
                if (es == Acad::eOk){
                    es = regAppTbl->add(newRec);
                    if (es == Acad::eOk)
                        newRec->close();
                    else{
                        ASSERT(0);
                        delete newRec;
						}
					}
                else{
                    ASSERT(0);
                    delete newRec;
					}
				}
            else{
                ASSERT(0);
				}
        }
        regAppTbl->close();
		}
    else{
        ASSERT(0);
		}
}

void rg_setXdataList(AcDbObject* pEnt, LPCTSTR lpApp, LPCTSTR lpSubj, RgStringArray& svList)
{
	if (!pEnt->isWriteEnabled())
		return;
	rg_setRegAppName(pEnt, lpApp);

	RgRbList rbList;
	rg_addXdataList(rbList, 1001, lpApp, 0, 0);
	rg_addXdataList(rbList, 1000, lpSubj, 0, 0);

	for (int in=0; in<svList.Length(); in++)
		rg_addXdataList(rbList, 1000, svList[in], 0, 0);

	pEnt->setXData(rbList.data());
}

void rg_setXdataList(AcDbObjectId EntId, LPCTSTR lpApp, LPCTSTR lpSubj, RgStringArray& svList)
{
	AcDbObject* pObj = rg_OpenObject(EntId, true);
	if (pObj)
	{
		rg_setXdataList(pObj, lpApp, lpSubj, svList);
		pObj->close();
	}
}

void rg_setXdata(AcDbObject* pEnt, LPCTSTR lpApp, LPCTSTR lpSubj, LPCTSTR sValue)
{
	RgStringArray svList;
	svList.Append(sValue);

	rg_setXdataList(pEnt, lpApp, lpSubj, svList);
}

void rg_setXdata(AcDbObjectId EntId, LPCTSTR lpApp, LPCTSTR lpSubj, LPCTSTR sValue)
{
	RgStringArray svList;
	svList.Append(sValue);

	rg_setXdataList(EntId, lpApp, lpSubj, svList);
}

void rg_resetXdata(AcDbEntity* pEnt, LPCTSTR lpApp, LPCTSTR lpSubj, LPCTSTR sValue)
{
	if (!pEnt->isWriteEnabled())
		return;

	rg_SetEntity(pEnt, acdbCurDwg());

	AcDbObjectId EntId;
	int entType = rg_EntType(pEnt->isA()->dxfName());
	switch(entType)
	{
	case LIN_TYPE:
		{
		AcGePoint3d p1,p2;
		rg_GetLine(AcDbLine::cast(pEnt),p1,p2);
		EntId = rg_MakeLine(p1, p2);
		}
		break;
	case PLW_TYPE:
		{
		AcGePoint3dArray apt;
		rg_GetPline(AcDbPolyline::cast(pEnt), apt);
		EntId = rg_MakePLine(apt);
		}
		break;
	default:
		return;
	}

	pEnt->erase();
	rg_setXdata(EntId, _T("$COSPEC$"), lpSubj, sValue);
}

void rg_getXdataList(AcDbObject* pEnt, LPCTSTR lpApp, CString& sSubj, RgStringArray& svList)
{
	struct resbuf* resbuf;
	resbuf = pEnt->xData(lpApp);

	struct resbuf* rb = resbuf;
	for (int index=0; rb ; ) // && index<2; )
	{
		if (rb->restype==1000)
		{
			CString str = rb->resval.rstring;
			if (index==0)	sSubj = str;
			else			svList.Append(str);
			index++;
		}
		rb = rb->rbnext;
	}
	ads_relrb(resbuf);
}

void rg_getXdataList(AcDbObjectId EntId, LPCTSTR lpApp, CString& sSubj, RgStringArray& svList)
{
	AcDbObject* pObj = rg_OpenObject(EntId, false, true);
	if (pObj){
		rg_getXdataList(pObj, lpApp, sSubj, svList);
		pObj->close();
	}
}

void rg_getXdata(AcDbObject* pEnt, LPCTSTR lpApp, CString& sSubj, CString& sValue)
{
	RgStringArray svList;
	rg_getXdataList(pEnt, lpApp, sSubj, svList);
	if (svList.Length())
	sValue = svList[0];
}

CString rg_getXdata(AcDbObject* pEnt, LPCTSTR lpApp)
{
	CString sSubj, sValue;
	rg_getXdata(pEnt, lpApp, sSubj, sValue);
	return sSubj;
}

void rg_getXdata(AcDbObject* pEnt, LPCTSTR lpApp, CString& sSubj, RgStringArray& svList)
{
	CString sValue;
	rg_getXdata(pEnt, lpApp, sSubj, sValue);

	rg_strsplit(sValue, svList);
}

void rg_resetXdata(AcDbObjectId EntId, LPCTSTR lpApp, LPCTSTR lpSubj, LPCTSTR sValue)
{
	AcDbObject* pObj = rg_OpenObject(EntId, true);
	if (pObj)
	{
		rg_resetXdata(EntId, lpApp, lpSubj, sValue);
		pObj->close();
	}
}



