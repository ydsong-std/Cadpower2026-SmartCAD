#include "stdafx.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "extDxfLib.h"
//#include "cvar.h"
//#include "swlock.h"

#include "TextFunc.h" // added by lado

void _setTextSize(ads_name& ssname, long count, double textsize);
void _getTextSize(ads_name& ssname, double& textsize);

void TextSizeModify()
{
	ads_printf(_T("\n>> Text Size Modify..")); 

	if(!CheckFunction()) return;		//-- by iknow... 2004.02.17 --//

	ads_name ssname;
	int status;
	struct resbuf *filter;

	filter = ads_buildlist(-4, _T("<or"), 
							RTDXF0, _T("TEXT"), 
							RTDXF0, _T("MTEXT"), 
							-4, _T("or>"), 
							NULL);
	if (!filter) {
		ads_fail(_T(" 필터 초기화 실패...\n")); 
		return;
	}
	status = ads_ssget(NULL, NULL, NULL, filter, ssname);
	ads_relrb(filter);
	long count;
	if (status != RTNORM) {
		ads_ssfree(ssname);
		return;
	}
	if (ads_sslength(ssname, (Adesk::Int32*)&count)!=RTNORM) {
		ads_ssfree(ssname);
		return;
	}
	if (count == 0) return;
	
	//////////////////////////////////////////////////////////////////////////
	// 99.08.26  Scale을 적용하지 않은 순수 사이즈를 보이기를 사용자들이 원함
	//////////////////////////////////////////////////////////////////////////
	double textsize, oldtextsize; //scale 
	//VarGetReal("LTSCALE", scale);
	_getTextSize(ssname, textsize);
	oldtextsize = textsize;

	//VarGetReal("TEXTSIZE", textsize);
	TCHAR msg[50]; 
	_stprintf(msg, _T("문자 높이<%.2lf>: \0"), textsize); ///scale); 
	status = ads_getreal(msg, &textsize);
	if (status == RTCAN) {
		ads_ssfree(ssname);
		return;
	}
	if (status != RTNORM) {
		//VarGetReal("TEXTSIZE", textsize);
		//textsize = textsize / scale;
		textsize = oldtextsize;
	}
	if (textsize <= 0) textsize = 0.2;
	
	//textsize = textsize * scale;

	VarSetReal(_T("TEXTSIZE"), textsize); 
	
	_setTextSize(ssname, count, textsize);

	if (!ads_name_nil(ssname)) ads_ssfree(ssname);		//-- by iknow... 2004.08.23 --//
//	ads_ssfree(ssname);
}

void _getTextSize(ads_name& ssname, double& textsize)
{
	AcDbText *pText=NULL;
	AcDbMText *pMText = NULL;
	AcDbObjectId objId;
	AcDbEntity *pEnt=NULL;
	BOOL ISMTEXT;
	ads_name ename;
	
	ads_ssname(ssname, 0, ename);

	textsize = 0;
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
		textsize = pMText->textHeight();
	} else {
		pText = (AcDbText *)AcDbEntity::cast(pEnt);
		if (pText == NULL) {
			pEnt->close();
			ads_printf(_T("\n<*ERROR*> : Casting fail.")); 
			return;
		}
		textsize = pText->height();
	}
	pEnt->close();
}

void _setTextSize(ads_name& ssname, long count, double textsize)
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
			pMText->setTextHeight(textsize);
		} else {
			pText = (AcDbText *)AcDbEntity::cast(pEnt);
			if (pText == NULL) {
				pEnt->close();
				ads_printf(_T("\n<*ERROR*> : Casting fail."));  
				return;
			}
			pText->setHeight(textsize);
		}
		pEnt->close();
	}
}