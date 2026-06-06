// maLIE.cpp: implementation of the maLIE class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "maLIE.h"
//#include "maAcEd.h" //blocked by iknow

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

maLIE::maLIE()
{

}

maLIE::~maLIE()
{

}

void maLIE::Run()
{
	AcDbObjectId objId;
	if(!maarx::selectOneEnt(CString(_T(">>Entity 선택 :")), objId)) 
		return;

	ads_name	ename;
	struct resbuf *pRB;
	CString msg;

	if(acdbGetAdsName(ename, objId) != Acad::eOk)
	{
		ads_printf(_T("\n[ERROR] ename 변환오류.")); 
		return;
	}
	pRB = ads_entget(ename);

	while(pRB)
	{
		if(pRB->restype == 0)
		{
			msg = pRB->resval.rstring;
			ads_printf(_T("\n>>선택된 name의 이름은[%s]입니다."), msg); 
		}
		pRB = pRB->rbnext;
	}

	ads_relrb(pRB);
	ads_ssfree(ename);
}
