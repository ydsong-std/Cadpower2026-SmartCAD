// maMB2.cpp: implementation of the maMB2 class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
//#include "getAppPath.h" // blocked by lado

//#include "common.h" // added by lado
//#include "CVar.h" // added by lado

#include "maMB2.h"
#include "maarx.h"


#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

maMB2::maMB2()
{

}

maMB2::~maMB2()
{

}

//typedef BOOL (*CallFunc)(AcDbDatabase*pDB, char *curLayer, char *layer); // blocked by lado
void maMB2::Run()
{
	ads_name ss, ename;
	struct resbuf	*pFilter = NULL;
	long lLen = 0;
	AcDbObjectIdArray	idArr;
	ads_point sp, ep;	//modofied by iknow... unreferenced
//	ads_point sp, ep, sp1, ep1, pt1, pt2;

    TCHAR opt[128];	
	TCHAR layerName[255];	
	bool bOpt;

	ads_printf(_T("\n>> 다중 두점 끊기 2 (Multi Break With Two Point Ver2)..."));	
   	while (Adesk::kTrue) {
		ads_printf(_T("\n중심선 레이어도 적용하시겠습니까? :"));	
		ads_initget(NULL, _T("Yes No"));	
//-- by iknow... 2004.10.11 --// 사용자 요청으로 기본값 수정.
		if (ads_getkword(_T("[Yes/No] <No>: "), opt) == RTCAN) return;	
		if ((_tcscmp(opt, _T("Yes")) == 0)) {	
            bOpt = Adesk::kTrue;
            break;
        } else if ((_tcscmp(opt, _T("No")) == 0 || (_tcscmp(opt, _T("")) == 0))) {	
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
		// 1. 선택을 위한 두개의 Point를 받아들인다.
		if(acedGetPoint(NULL, _T("\n>>첫번째 선택점 :"), sp) != RTNORM)	
			return;
		if(acedGetPoint(sp, _T("\n>>두번째 선택점:"), ep) != RTNORM)	
			return;
		
		// 2. 중심선 선택여부에 따라 Entity선택한다.
		if(!bOpt)
		{
		//	GetCPLayer("C01", layerName);
			Check_Layer(_T("C01"), layerName); // modified by lado	
			ads_printf(_T("\n[INFO] layer name %s"), layerName);	
			pFilter = ads_buildlist(-4, _T("<NOT"), 8, layerName, -4, _T("NOT>"), RTNONE);	
		}
		if(ads_ssget(_T("C"), sp, ep, pFilter, ss) != RTNORM)	
		{
			ads_printf(_T("\n[ERROR] 선택된 Entity가 없습니다."));	
			return;
		}



		// 4. break 명령실행
		lLen = 0;
		while(!idArr.isEmpty())	// modofied by iknow
			idArr.removeFirst();
//		if(!idArr.isEmpty()) 
//			idArr.removeSubArray(0, idArr.length());
		if(maarx::enameToObjectIdArray(ss, lLen, idArr))
		{
#ifdef _MANIA_DEBUG
			ads_printf(_T("\n sslength = %d"), lLen);	
			ads_printf(_T("\n sslength = %d"), idArr.length());	
#endif

			set_var_int(_T("CMDECHO"), 0);	
			for(int i=0; i<idArr.length(); i++)
			{
#ifdef _MANIA_DEBUG
				ads_printf(_T("\n posint %f,%f"), sp[0], sp[1]);	
				ads_printf(_T("\n posint %f,%f"), ep[0], ep[1]);	
#endif
				acdbGetAdsName(ename, idArr.at(i));
				ads_command(RTSTR,	_T("BREAK"),	
							RTENAME, ename,
							RTSTR,	_T("F"),	
							RTPOINT, sp,
							RTPOINT, ep,
							RTNONE);

				ads_ssfree(ename);
			}
			set_var_int(_T("CMDECHO"), 1);	
		}
		ads_ssfree(ss);
	}
}
