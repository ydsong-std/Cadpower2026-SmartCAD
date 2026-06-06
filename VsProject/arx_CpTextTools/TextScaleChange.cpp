#include "stdafx.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "extDxfLib.h"
//#include "cvar.h"
//#include "swlock.h"

#include "TextFunc.h" // added by lado

void _setText(ads_name& ssname, long count, double scale);

void TextScaleChange()
{
	ads_printf(_T("\n>> Text Scale Change..")); 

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
	
	double ltscale, scale;
	VarGetReal(_T("LTSCALE"), ltscale); 
	TCHAR prompt[256]; 
	_stprintf(prompt, _T("적용할 축척<현재 도면 축척 %.0lf>: \0"), ltscale); 

	status = ads_getreal(prompt, &scale);
	if (status != RTNORM) {
		ads_ssfree(ssname);
		return;
	}
	
	_setText(ssname, count, scale/ltscale);
	ads_ssfree(ssname);
}

void _setText(ads_name& ssname, long count, double scale)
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
			pMText->setTextHeight(pMText->textHeight() * scale);
		} else {
			pText = (AcDbText *)AcDbEntity::cast(pEnt);
			if (pText == NULL) {
				pEnt->close();
				ads_printf(_T("\n<*ERROR*> : Casting fail.")); 
				return;
			}
			pText->setHeight(pText->height() * scale);
		}
		pEnt->close();
	}
}