// maMB.cpp: implementation of the maMB class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "maMB.h"

//#include "common.h" // added by lado
//#include "CVar.h" // added by lado

#include "maarx.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

maMB::maMB()
{

}

maMB::~maMB()
{

}

void maMB::Run()
{
	ads_name ss, ename;
	struct resbuf	*pFilter = NULL;
	long lLen = 0;
	long i=0;
	AcDbObjectIdArray	idArr;
	ads_point sp1, ep1;	//modofied by iknow... unreferenced
//	ads_point sp, ep, sp1, ep1;
    TCHAR opt[128];	
	TCHAR layerName[255];	
	bool bOpt;

	ads_printf(_T("\n>> 다중 두점 끊기 (Multi Break With Two Point)..."));	
   	while (Adesk::kTrue) {
		ads_printf(_T("\n중심선 레이어도 적용하시겠습니까? :"));	
		ads_initget(NULL, _T("Yes No"));	
//-- by iknow... 2004.10.11 --// 사용자 요청으로 기본값 수정.
		if (ads_getkword(_T("[Yes/No] <No>: "), opt) == RTCAN) return;	
		if ((_tcscmp(opt, _T("Yes")) == 0)) {	
            bOpt = Adesk::kTrue;
            break;
        } else if ((_tcscmp(opt, _T("No")) == 0) || (_tcscmp(opt, _T("")) == 0)) {	
            bOpt = Adesk::kFalse;
            break;
	    }
//		if (ads_getkword("[Yes/No] <Yes>: ", opt) == RTCAN) return;
//		if ((strcmp(opt, "Yes") == 0) || (strcmp(opt, "") == 0)) {
//            bOpt = Adesk::kTrue;
//            break;
//        } else if ((strcmp(opt, "No") == 0)) {
//            bOpt = Adesk::kFalse;
//            break;
//	    }

	}
	while(1)
	{
		/*
		// 1. 선택을 위한 두개의 Point를 받아들인다.
		if(ads_getpoint(NULL, "\n>>첫번째 선택점 :", sp) != RTNORM)
			return;
		if(ads_getcorner(sp, "\n>>두번째 선택점:", ep) != RTNORM)
			return;
		*/ // modified by lado
		
		// 2. 중심선 선택여부에 따라 Entity선택한다.
		if(!bOpt)
		{
		//	GetCPLayer("C01", layerName);
			Check_Layer(_T("C01"), layerName); // modified by lado	
			ads_printf(_T("\n[INFO] layer name %s"), layerName);	
			pFilter = ads_buildlist(-4, _T("<NOT"), 8, layerName, -4, _T("NOT>"), RTNONE);	
		}

	//	if(ads_ssget("C", sp, ep, pFilter, ss) != RTNORM)
		if(ads_ssget(NULL, NULL, NULL, pFilter, ss) != RTNORM) // modified by lado
		{
			ads_printf(_T("\n[ERROR] 선택된 Entity가 없습니다."));	
			return;
		}
		// 4. ss to ObjectIdArray, Highlight 명령실행
		lLen = 0;
		while(!idArr.isEmpty())	// modofied by iknow
			idArr.removeFirst();
//		if(!idArr.isEmpty()) idArr.removeSubArray(0, idArr.length());
		if(maarx::enameToObjectIdArray(ss, lLen, idArr))
			maarx::RedrawObjIdArr(idArr, 3);

		// 3. Breaking을 위한 두 포인트를 받아들인다.
		if(acedGetPoint(NULL, _T("\n>>첫번째 Break점 :"), sp1) != RTNORM)	
		{
			maarx::RedrawObjIdArr(idArr, 4);
			ads_ssfree(ss);
			ads_printf(_T("\n[ERROR] Point가 입력되지 않았습니다."));	
			return;
		}
		if(acedGetPoint(sp1, _T("\n>>두번째 Break점 :"), ep1) != RTNORM)	
		{
			maarx::RedrawObjIdArr(idArr, 4);
			ads_ssfree(ss);
			ads_printf(_T("\n[ERROR] Point가 입력되지 않았습니다."));	
			return;
		}
		maarx::RedrawObjIdArr(idArr, 4);
		
#ifdef _MANIA_DEBUG
		ads_printf(_T("\n sslength = %d"), lLen);	
		ads_printf(_T("\n sslength = %d"), idArr.length());	
#endif
		set_var_int(_T("CMDECHO"), 0);		//-- by iknow... 2003.05.23 --//	
		for(i=0; i<idArr.length(); i++)
		{
//			set_var_int("CMDECHO", 0);	//-- by iknow... 2003.05.23 --//
			acdbGetAdsName(ename, idArr.at(i));
			ads_command(RTSTR,	_T("BREAK"),	
						RTENAME, ename,
						RTSTR,	_T("F"),	
						RTPOINT, sp1,
						RTPOINT, ep1,
						RTNONE);
//			ads_ssfree(ename);			//-- by iknow... 2003.05.23 --//
//			set_var_int("CMDECHO", 1);
		}
		set_var_int(_T("CMDECHO"), 1);	
		ads_ssfree(ss);
	}
}
