#include "stdafx.h"
/*----- Header file define -----*/
//#include "header.h" // blocked by lado
#include "adslib.h" // added by lado
#include "adsdlg.h" // added by lado


//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpVersion.h" // added by lado
//#include "swlock.h"
//#include "common.h"

#include "ii.h"




int ii_list_no=0, ii_libmode_no=0;	


void LastIconAction(void)
{
    ads_printf(_T(">>  Last icon action")); 

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}

	FILE *fp;
	TCHAR path[2048]=_T("\0"); 

	cpads_init();

	_stprintf(path, _T("%s\\ii.scr"), acpxDataLocation(8));
    fp = _tfopen(path, _T("wt"));
    if (fp == NULL) 
	{
		ads_printf(_T("\n<*ERROR*> '%s' 파일을 열 수 없습니다."),path);   
        return;
    }

	//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지, 유니코드 지원..
	fprintf(fp, "lib%d%d\n", ii_list_no, ii_libmode_no);  
    fclose(fp); 

	ads_command( RTSTR, _T("script"), RTSTR, path, 0);
	cpads_reco();
}


