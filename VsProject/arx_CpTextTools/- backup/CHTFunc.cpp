// CHTFunc.cpp: implementation of the CHTFunc class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
//#include "postToDb.h"
#include "CHTFunc.h"
#include "CHTDialog.h"
#include "TextFunc.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "cvar.h"



#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////


CHTFunc::CHTFunc()
{

}

CHTFunc::~CHTFunc()
{

}

void CHTFunc::go()
{
	if(!CheckFunction())	return;
	ads_printf(_T("\n>> 문자 내용 편집 (Text Change) ..."));  // Unicode 2006.05

	ads_name ssname;
	int status;
	struct resbuf *filter;

	ads_printf(_T("\n>> Text Change.."));  // Unicode 2006.05
	filter = ads_buildlist(-4, _T("<or"), // Unicode 2006.05
							RTDXF0, _T("TEXT"), // Unicode 2006.05
							RTDXF0, _T("MTEXT"), // Unicode 2006.05
							-4, _T("or>"), // Unicode 2006.05
							NULL);
	if (!filter) {
		ads_fail(_T(" 필터 초기화 실패...\n")); // Unicode 2006.05
		return;
	}
	status = ads_ssget(NULL, NULL, NULL, filter, ssname);
	ads_relrb(filter);
	long count;
	if (status != RTNORM) {
		ads_ssfree(ssname);
		return;
	}
	if (ads_sslength(ssname, &count)!=RTNORM) {
		ads_ssfree(ssname);
		return;
	}
	if (count == 0) return;
//	VarSetShort("CMDECHO", 0);
	ads_name ename;
	AcDbObjectId objId;
	AcDbObjectIdArray idArray;
	Acad::ErrorStatus es;
	for (int i=0; i<count; i++) {
		ads_ssname(ssname, i, ename);
		if ((es=acdbGetObjectId(objId, ename))!= Acad::eOk) {
			acadErrorStatusText(es);
			continue;
		}
		idArray.append(objId);
	}

	CAcModuleResourceOverride over;
	CHTDialog::StartDlg(acDocManager->curDocument(), idArray);
//	VarSetShort("CMDECHO", 1);
	if (!ads_name_nil(ssname)) ads_ssfree(ssname);
}
