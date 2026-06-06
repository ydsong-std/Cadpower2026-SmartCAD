#include "stdafx.h"
#include "AcSelection.h"

Acad::ErrorStatus GetEntitySelection(AcDbObjectIdArray& idArray, AcRxClass* pDesc[], int nDescNum)
{
	ads_name ss;
	int ret = ads_ssget(_T("_I"), NULL, NULL, NULL, ss);	// Unicode 2006.05
	Acad::ErrorStatus es;
	if(ret != RTNORM) {
		es = SelectEntity(idArray, pDesc, nDescNum);
		if(es == Acad::eInvalidInput) {
			ads_printf(_T("객체가 선택되지 않았습니다!\n"));	// Unicode 2006.05
			return es;
		}
		if(es != Acad::eOk)
			return es;
	}
	else {
		es = SelectEntity(idArray, ss, pDesc, nDescNum);
		if(es == Acad::eInvalidInput) {
			ads_printf(_T("객체가 선택되지 않았습니다!\n"));	// Unicode 2006.05
			return es;
		}			
		if(es != Acad::eOk)
			return es;
	}
	return Acad::eOk;
}

Acad::ErrorStatus SelectEntity(AcDbObjectIdArray& idArray, AcRxClass* pDesc[], int nDescNum)
{
	ads_name selection;
	int rc = ads_ssget(NULL, NULL, NULL, NULL, selection);
	if(rc != RTNORM)
		return Acad::eInvalidInput;
	return SelectEntity(idArray, selection, pDesc, nDescNum);
}

Acad::ErrorStatus SelectEntity(AcDbObjectIdArray& idArray, ads_name selection, AcRxClass* pDesc[], int nDescNum)
{
	Adesk::Int32 length;
	ads_sslength(selection, &length);
	if(length == 0)	{
		ads_ssfree(selection);
		return Acad::eInvalidInput;
	}
	ads_name entName;
	AcDbObjectId oId;
	AcDbEntity* pEnt;
	Acad::ErrorStatus es;
	long rejected = 0;
	for(long i=0; i<length; i++) {
		ads_ssname(selection, i, entName);
		acdbGetObjectId(oId, entName);
		es = acdbOpenAcDbEntity(pEnt, oId, AcDb::kForRead);
		if(es != Acad::eOk) {
			ads_ssfree(selection);
			return es;
		}
//-- by iknow... 2007.7.12 --// 필터처리 안할경우 추가..
		bool bReject = true;
		if (nDescNum==0)
			idArray.append(oId);
		else
		{
			for (int j=0;j<nDescNum;j++) {
				if (pEnt->isKindOf(pDesc[j])) {
					idArray.append(oId);
					bReject = false;
					break;
				}
			}
			if(bReject)
				rejected++;
		}
		pEnt->close();
	}
	if(rejected > 0)
		ads_printf(_T("%d 개의 객체가 필터처리 되었습니다!\n"), rejected);	// Unicode 2006.05
	ads_ssfree(selection);
	if(idArray.length() == 0)
		return Acad::eInvalidInput;
	return Acad::eOk;
}

//////////////////////////////////////////////////////////////////////////

Acad::ErrorStatus SelectEntity(AcDbObjectIdArray& idArray, ads_name selection, AcRxClass* pDesc[])
{
	Adesk::Int32 length;
	ads_sslength(selection, &length);
	if(length == 0)	
		return Acad::eInvalidInput;

	ads_name entName;
	AcDbObjectId oId;
	AcDbEntity* pEnt;
	Acad::ErrorStatus es;
	long rejected = 0;
	for(long i=0; i<length; i++) {
		ads_ssname(selection, i, entName);
		acdbGetObjectId(oId, entName);
		es = acdbOpenAcDbEntity(pEnt, oId, AcDb::kForRead);
		if(es != Acad::eOk)		continue;

		bool bReject = true;
		for (int j=0;pDesc[j]!=NULL;j++) 
		{
			if (pEnt->isKindOf(pDesc[j])) 
			{
				idArray.append(oId);
				bReject = false;
				break;
			}
		}
		if(bReject)
			rejected++;

		pEnt->close();
	}
	if(rejected > 0)
		ads_printf(_T("%d 개의 객체가 필터처리 되었습니다!\n"), rejected);	

	if(idArray.length() == 0)
		return Acad::eInvalidInput;
	return Acad::eOk;
}

Acad::ErrorStatus SelectEntity(AcDbObjectIdArray& idArray, AcRxClass* pDesc[])
{
	Acad::ErrorStatus es;
	ads_name selection;
	int rc = ads_ssget(NULL, NULL, NULL, NULL, selection);
	if(rc != RTNORM)
		es = Acad::eInvalidInput;
	else
		es = SelectEntity(idArray, selection, pDesc);
	if (selection)
		ads_ssfree(selection);
	return es;
}

Acad::ErrorStatus GetEntitySelection(AcDbObjectIdArray& idArray, AcRxClass* pDesc[])
{
	ads_name ss;
	int ret = ads_ssget(_T("_I"), NULL, NULL, NULL, ss);	
	Acad::ErrorStatus es;
	if(ret != RTNORM) 
	{
		es = SelectEntity(idArray, pDesc);
		if(es == Acad::eInvalidInput)
		{
			ads_printf(_T("객체가 선택되지 않았습니다!\n"));	
			return es;
		}
		if(es != Acad::eOk)
			return es;
	}
	else 
	{
		es = SelectEntity(idArray, ss, pDesc);
		if(es == Acad::eInvalidInput) 
		{
			ads_printf(_T("객체가 선택되지 않았습니다!\n"));	
			return es;
		}			
		if(es != Acad::eOk)		return es;
	}

	return Acad::eOk;
}