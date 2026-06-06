// CpWindow.cpp : Defines the initialization routines for the DLL.
//

#include "stdafx.h"
#include <afxdllx.h>
//#include "common.h"

//#include "swlock.h"
//#include "cvar.h"
//#include "isActiveCmd.h"



#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


extern void WindowPlanProc(void);


////////////////////////////////////////////////////////////////////////
// 평면 창 그리기
extern "C" void WindowPlanDraw(void)
//void cmdWindowPlanDraw(void)
{
	ads_printf(_T("\n>> Window Plan Draw")); 

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	CString DwgName;
	if (isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName); 
		return;
	}

	//cpads_init();
	struct resbuf osmode, ortho, color;
	ads_getvar(_T("OSMODE"), &osmode); 
	ads_getvar(_T("ORTHOMODE"), &ortho); 
	AcDbObjectId objId = acdbCurDwg()->clayer(); 
	ads_getvar(_T("CECOLOR"), &color); // added by lado  

	WindowPlanProc();

	ads_setvar(_T("OSMODE"), &osmode); 
	ads_setvar(_T("ORTHOMODE"), &ortho); 
	acdbCurDwg()->setClayer(objId);
	ads_setvar(_T("CECOLOR"), &color); // added by lado   
	//cpads_reco();

}
/////////////////////////////////////////////////////////////////////////

