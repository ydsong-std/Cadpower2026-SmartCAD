// DeleteLayerFilter.cpp: implementation of the DeleteLayerFilter class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "dictFunc.h"
#include "actrans.h"
#include "DeleteLayerFilter.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif


void DelFilter()
{
	DeleteLayerFilter df;
	df.delFilter();
}

void autoDelFilter()
{
	DeleteLayerFilter df;
	df.autoDelFilter();
}

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

DeleteLayerFilter::DeleteLayerFilter()
{

}

DeleteLayerFilter::~DeleteLayerFilter()
{

}


void DeleteLayerFilter::autoDelFilter()
{
	bool bAuto;  
	CString strIni = acpxDataLocation(8) + _T("\\CPCFG.info");	
	_LoadPro(_T("DELFILTER"), _T("AUTO"), bAuto, false, strIni);	
	if (bAuto) {
		ads_printf(_T("\n레이어 필터 소거를 자동 실행합니다. - 주의!!! - (설정:DELFILTER)"));	
		deleteFilterProc();
	}
}

void DeleteLayerFilter::delFilter()
{
	ads_printf(_T("\n>> 레이어 필터 소거하기..."));	
	
	acDocManager->lockDocument(acDocManager->curDocument(), AcAp::kWrite);
	AcDbObject* pObj;
	AcDbObjectId idLayer = acdbCurDwg()->layerTableId();
	if (acdbOpenObject(pObj, idLayer, AcDb::kForRead)!=Acad::eOk)		return;
	AcDbObjectId extDictId = pObj->extensionDictionary();
	pObj->close();
	
	long lCount=0;
	AcDbDictionary* dict = openDictForWrite(_T("ACAD_LAYERFILTERS"), false, extDictId);	
    if (dict)
	{
        AcDbDictionaryIterator* dictIter = dict->newIterator();
        if (dictIter != NULL)
		{
            for (; !dictIter->done(); dictIter->next())
			{
				lCount++;
			}
            delete dictIter;            
        }            
        dict->close();
    }

//-- by iknow... 2004.08.17 --//	ACLYDICTIONARY - AC2005에서 새로 생긴 AcLyLayerFilter 클래스에서 생성.
	dict = openDictForWrite(_T("ACLYDICTIONARY"), false, extDictId);	
    if (dict)
	{
        AcDbDictionaryIterator* dictIter = dict->newIterator();
        if (dictIter != NULL)
		{
            for (; !dictIter->done(); dictIter->next())
			{
				lCount++;
			}
            delete dictIter;            
        }            
        dict->close();
    }

	acDocManager->unlockDocument(acDocManager->curDocument());
	ads_printf(_T("\n레이어 필터 - %d개"), lCount);	
	
	bool bAuto;  // 2007.1 x64 Migration bool->BOOL
	CString strIni = acpxDataLocation(8) + _T("\\CPCFG.info");	
	_LoadPro(_T("DELFILTER"), _T("AUTO"), bAuto, false, strIni);	
	CString strMsg;
	if (bAuto)
		strMsg = _T(", 자동소거 설정 - ON");
	else
		strMsg = _T(", 자동소거 설정 - OFF");
	ads_printf(strMsg);
	
	int ret = RTNORM;
	ads_initget(0, _T("Yes No Config"));	
	TCHAR buf[20] = _T("\0");	
	do {
		int ret = ads_getkword(_T("\n레이어 필터 모두 소거?  <Yes>(예) / No(아니오) / Config(설정) : "), buf);	
		if (ret==RTCAN)		return;
		if (ret==RTNONE) {
			_tcscpy(buf, _T("Yes"));	
			ret=RTNORM;
		}
	} while(ret!=RTNORM);
		
	if (_tcsicmp(buf, _T("Yes"))==0)	
		deleteFilterProc();
	else if (_tcsicmp(buf, _T("No"))==0)	
		return;
	else {
		ads_initget(0, _T("ON OFF"));	
		do {
			int ret = ads_getkword(_T("\nOpen시 레이어 필터 자동소거 설정 - 주의!!! - <ON>(켜기) / OFF(끄기) : "), buf);	
			if (ret==RTCAN)		return;
			if (ret==RTNONE) {
				_tcscpy(buf, _T("ON"));	
				ret=RTNORM;
			}
		} while(ret!=RTNORM);
		if (_tcsicmp(buf, _T("ON"))==0)	
			_SavePro(_T("DELFILTER"), _T("AUTO"), true, strIni);	
		else
			_SavePro(_T("DELFILTER"), _T("AUTO"), false, strIni);	
	}
}

void DeleteLayerFilter::deleteFilterProc()	// 삭제 프로세스..
{
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	CString DwgName;
	if (isActiveCmd(DwgName) || isActiveCmd(_T("_BlockInsert"), DwgName)) {	
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName);	
		return;
	}

	acDocManager->lockDocument(acDocManager->curDocument(), AcAp::kWrite);

	AcDbObject* pObj;
	AcDbObjectId idLayer = acdbCurDwg()->layerTableId();
	if (acdbOpenObject(pObj, idLayer, AcDb::kForRead)!=Acad::eOk)		return;
	AcDbObjectId extDictId = pObj->extensionDictionary();
	pObj->close();

	// 필터 카운트.
	long lCount=0;
	AcDbDictionary* dict = openDictForWrite(_T("ACAD_LAYERFILTERS"), false, extDictId);	
    if (dict)
	{
        AcDbDictionaryIterator* dictIter = dict->newIterator();
        if (dictIter != NULL)
		{
            for (; !dictIter->done(); dictIter->next())
			{
				lCount++;
				dict->remove(dictIter->objectId());				
			}			
            delete dictIter;            
        }            
        dict->close();
    }

//-- by iknow... 2004.08.17 --//	ACLYDICTIONARY - AC2005에서 새로 생긴 AcLyLayerFilter 클래스에서 생성.
	dict = openDictForWrite(_T("ACLYDICTIONARY"), false, extDictId);	
    if (dict)
	{
        AcDbDictionaryIterator* dictIter = dict->newIterator();
        if (dictIter != NULL)
		{
            for (; !dictIter->done(); dictIter->next())
			{
				lCount++;
				dict->remove(dictIter->objectId());				
			}			
            delete dictIter;            
        }            
        dict->close();
    }

	ads_printf(_T("\n총 %d개 레이어 필터가 소거 되었습니다."), lCount);	
	acDocManager->unlockDocument(acDocManager->curDocument());
}
