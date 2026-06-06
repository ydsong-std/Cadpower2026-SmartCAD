#include "stdafx.h"


//-- by iknow... 2004.12.13 --//	refactoring...
//#include "extDxfLib.h"
//#include "cvar.h"
//#include "swlock.h"

#include "TextFunc.h"
#include "TextUtil.h"	//-- by iknow... 2004.02.17 --//


void _setText(ads_name& ssname, long count, TCHAR str[]); 


//-- by iknow... 2004.02.17 --//
//
//	기능 수정...   renewal...
//	현재 CHT 와 기능이 유사하고, 사용자의 기능 개선 요청으로
//	명령별 약간의 차이를 두어 수정.
//
void TextAllSame()
{
	ads_printf(_T("\n>> 문자 내용 동일화 (Text All Same...)")); 
	ads_printf(_T("\n선택된 문자를 모두 동일한 문자 내용으로 변경합니다!")); 

	if (!CheckFunction())	return;

	//-- by iknow... 2007.5.3 --//
	AcRxClass* pDesc[] = { AcDbText::desc(),
						   AcDbMText::desc(),
						   NULL };

	AcDbObjectIdArray idArray; 
	Acad::ErrorStatus es = GetEntitySelection(idArray, pDesc);
	if(es != Acad::eOk)		return;

	ads_name ename;
	ads_point pt;
	ads_initget(RSG_OTHER, _T(" ")); 
	int ret = EntSel(_T("\n기준 문자선택 또는 [직접 입력(Enter)] : "), ename, pt); 

	TCHAR szBuf[256] = _T("\0"); 
	CString strCnt;
	if		(ret==RTCAN)	return;
	else if (ret==RTNORM) {
		AcDbObjectId idText;
		acdbGetObjectId(idText, ename);
		GetTextString(idText, strCnt);
	}
	else {
		ret = ads_getstring(0, _T("\n변경할 문자 내용을 입력하세요 : "), szBuf); 
		if (ret!=RTNORM)	return;
		strCnt = szBuf;
	}	
	if (strCnt.IsEmpty())	return;

	long len = idArray.length();
	for (long i=0; i<len;i++)
		SetTextString(idArray.at(i), strCnt);
}
//
//
//void TextAllSame()
//{
//	if(!CheckFunction()) return;		//-- by iknow... 2004.02.17 --//
//
//	ads_name ssname;
//	int status;
//	struct resbuf *filter;
//
//	ads_printf("\n>> Text All Same..");
//	filter = ads_buildlist(-4, "<or",
//							RTDXF0, "TEXT",
//							RTDXF0, "MTEXT",
//							-4, "or>",
//							NULL);
//	if (!filter) {
//		ads_fail(" 필터 초기화 실패...\n");
//		return;
//	}
//	status = ads_ssget(NULL, NULL, NULL, filter, ssname);
//	ads_relrb(filter);
//	long count;
//	if (status != RTNORM) {
//		ads_ssfree(ssname);
//		return;
//	}
//	if (ads_sslength(ssname, (Adesk::Int32*)&count)!=RTNORM) {
//		ads_ssfree(ssname);
//		return;
//	}
//	if (count == 0) return;
//	
//	double scale, textsize;
//	VarGetReal("LTSCALE", scale);
//
//	VarGetReal("TEXTSIZE", textsize);
//	char msg[256];
//	
//	status = ads_getstring(1, "입력할 글: ", msg);
//	if (status != RTNORM) {
//		ads_ssfree(ssname);
//		return;
//	}
//	
//	_setText(ssname, count, msg);
//	ads_ssfree(ssname);
//}


void _setText(ads_name& ssname, long count, TCHAR str[]) 
{
	AcDbText *pText=NULL;
	AcDbMText *pMText = NULL;
	AcDbObjectId objId;
	AcDbEntity *pEnt=NULL;
	BOOL ISMTEXT;
	ads_name ename;
	for (int i=0; i<count; i++) {
		ads_ssname(ssname, i, ename);

		if (acdbGetObjectId(objId, ename) != Acad::eOk) {
			ads_printf(_T("\n<*ERROR*> : ObjectID를 획득하지 못했습니다.")); 
			return;
		}
		if (acdbOpenAcDbEntity(pEnt, objId, AcDb::kForWrite) != Acad::eOk) {
			ads_printf(_T("\n<*ERROR*> : Entity를 획득하지 못했습니다.")); 
			return;
		}
		if (pEnt->isKindOf(AcDbText::desc())) ISMTEXT = FALSE;
		else ISMTEXT = TRUE;

		if (ISMTEXT) {
			pMText = (AcDbMText *)AcDbEntity::cast(pEnt);
			if (pMText == NULL) {
				pEnt->close();
				ads_printf(_T("\n<*ERROR*> : Casting fail.")); 
				return;
			}
			pMText->setContents(str);
		} else {
			pText = (AcDbText *)AcDbEntity::cast(pEnt);
			if (pText == NULL) {
				pEnt->close();
				ads_printf(_T("\n<*ERROR*> : Casting fail.")); 
				return;
			}
			pText->setTextString(str);
		}
		pEnt->close();
	}
}