#include "stdafx.h"
/*----- Header file define -----*/
//#include "header.h"
#include "adslib.h"
#include "adsdlg.h"
//#include "common.h"
#include "bmt.h"
#include <io.h> // access(); - added by lado
#include "UtilFunc.h" // added by lado

//#include "IsActiveCmd.h"
//#include "swLock.h" // added by lado

void BlockMakeTools()
{
	ads_printf(_T("\n>> Block Make Tool"));  

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	CString DwgName;
	if(isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName);  
		return;
	}

	BMT();
}

/***************************   BMT      *****************************/
int BMT()
{
    cpads_init();
    
	set_var_int(_T("OSMODE"),167); 

	bmt_main();
    ads_unload_dialog(dclID);
    
	cpads_reco();
    ads_retvoid();
    return RTNORM;
}
/***************************   BMT_MAIN    *****************************/
int bmt_main()
{
	TCHAR buf[_MAX_PATH];  
	SearchDCLPath(_T("BLMAKE.DCL"), buf); // added by lado   
    //if (ads_load_dialog(SearchDCLPath("BLMAKE.DCL"),  &dclID) != RTNORM)
	if (ads_load_dialog(buf, &dclID) != RTNORM) // modified by lado
       return RTERROR;
      if  (ads_new_dialog(_T("blmake"), dclID, (CLIENTFUNC)0, &hdlg)  == RTNORM)   
      {
        mode_block();
        if (status != 0) exe_block();
      }
    return RTNORM;
}
/********************      MODE_BLOCK      ********************/
int mode_block()
{
    ads_mode_tile(hdlg, _T("bname"), MODE_SETFOCUS);  
    ads_set_tile(hdlg, _T("bname"), Make_name);  
    ads_action_tile(hdlg, _T("bname"),  (CLIENTFUNC)block_name);  
    ads_action_tile(hdlg, _T("bi"),     (CLIENTFUNC)block_ins);  
    ads_action_tile(hdlg, _T("wbi"),    (CLIENTFUNC)wblock_ins);  
    ads_action_tile(hdlg, _T("wxi"),    (CLIENTFUNC)xref_ins);  
    ads_action_tile(hdlg, _T("exit"),    (CLIENTFUNC)exit_command);  
    ads_start_dialog(hdlg, &status);
    return RTNORM;
}
/*************************      EXE_BLOCK        ********************/
int exe_block()
{
    int result, mode = 0;
    struct resbuf *ass1, *ass2;

    result = _taccess(Make_name, mode);  
   
   tbl_search = ads_tblsearch(_T("BLOCK"), Make_name, 0);  
   ass1 = assoc(tbl_search, 1);
   ass2 = assoc(tbl_search, 2);

    if((ass1 == NULL) && (ass2 == NULL)) {
		switch(Mode_case) {
            case 1 : bmk();
                        break;
            case 2 : wm();
                        break;
            case 3 : wx();
                        break;
            default : status = 0;
        }
    }

    if((ass1 == NULL) && (ass2 != NULL)){
        if (Mode_case == 3) {
            //_MSGTable(850);
			//ads_printf(MsgBUF/*"XREF A has already been loaded."*/);
			ads_printf(_T("\n<*ERROR*> XREF가 이미 올려졌습니다."));  
        }
        else {
            if (((result == 0) && (tbl_search != NULL)) && Mode_case) {
            }
            else {
                if (_tcsicmp(Make_name, _T(""))){  
                    b_repl();
                }
            }

        if (b_repl_key == 1)
            switch (Mode_case) {
                case 1 : bmk();
                            break;
                case 2 : wm();
                            break;
                case 3 : wx();
                            break;
                default : status = 0;
            }
        }


    }
    if((ass1 != NULL) && (ass2 != NULL)){
       if ((Mode_case == 1) || (Mode_case == 2)) {
            //_MSGTable(448);
			//ads_printf(MsgBUF/*"Insert A block has already been loaded."*/);
		   ads_printf(_T("\n<*ERROR*> INSERT가 이미 올려졌습니다."));  
        }
        else {
            if (b_repl_key == 3) {
                if (_tcsicmp(Make_name, _T(""))){  
                    b_repl();
                }

                if (Mode_case == 1) {
                    wx();
                }
            }
        }
    }
    return RTNORM;
}
/********************   VOID CALLB   ?????   ********************/
void CALLB block_name(ads_callback_packet *cpkt)

{
    _tcscpy(Make_name, cpkt->value);  
    if (_tcsicmp(Make_name, _T("")) != 0) {  
		if (ads_wcmatch(Make_name, _T("*[] `#`@`.`?`*`~`[`,`'!%^&()+={}|`;\"<>]*")) != RTNORM)   
{
            Mode_case_YN = 1;
        }
        else {
            //_MSGTable(470);
			//ads_printf(MsgBUF/*"Invalid characters in block name."*/);
			ads_printf(_T("\n<*ERROR*> 블럭명에 잘못된 문자가 있습니다."));  
            ads_mode_tile(hdlg, _T("bname"), MODE_SETFOCUS);  
            Mode_case_YN = 0;
        }
    }
}

/*----------------------------------------------------------------------------*/
void CALLB block_ins(ads_callback_packet *cpkt)

{
    if (_tcsicmp(Make_name, _T(""))) {  
       ads_done_dialog(cpkt->dialog, 1);
        Mode_case = 1;
    }
	else
	{
        // _MSGTable(254);
		//ads_alert(MsgBUF/*"Block name is null string."*/);
		ads_alert(_T("Block 이름이 올바르지 않습니다.")); // modified by lado  
        ads_mode_tile(cpkt->dialog, _T("bname"), MODE_SETFOCUS);  
	}
}
/*----------------------------------------------------------------------------*/
void CALLB wblock_ins(ads_callback_packet *cpkt)

{
    if (_tcsicmp(Make_name, _T(""))) {  
       ads_done_dialog(cpkt->dialog, 2);
        Mode_case = 2;
    }
	else
	{
        // _MSGTable(254);
		//ads_alert(MsgBUF/*"Block name is null string."*/);
		ads_alert(_T("Block 이름이 올바르지 않습니다.")); // modified by lado    
        ads_mode_tile(cpkt->dialog, _T("bname"), MODE_SETFOCUS);  
	}
}
/*----------------------------------------------------------------------------*/
void CALLB xref_ins(ads_callback_packet *cpkt)

{
    if (_tcsicmp(Make_name, _T(""))) {  
        ads_done_dialog(cpkt->dialog, 3);
        Mode_case = 3;
    }
	else
	{
        // _MSGTable(254);
		//ads_alert(MsgBUF/*"Block name is null string."*/);
		ads_alert(_T("Block 이름이 올바르지 않습니다.")); // modified by lado   
        ads_mode_tile(cpkt->dialog, _T("bname"), MODE_SETFOCUS);   
	}
}
/*----------------------------------------------------------------------------*/
void CALLB exit_command(ads_callback_packet *cpkt)

{
    ads_done_dialog(cpkt->dialog, DLGCANCEL);
}
/*----------------------------------------------------------------------------*/
void CALLB yes_key(ads_callback_packet *cpkt)

{
    ads_done_dialog(cpkt->dialog, 1);
    Mode_case_YN = 1;
}
/*----------------------------------------------------------------------------*/
void CALLB no_key(ads_callback_packet *cpkt)

{
    ads_done_dialog(cpkt->dialog, 2);
    Mode_case_YN = 2;
}

/******************************      RE_DIF       **************************/
int re_dif()
{
	TCHAR buf[_MAX_PATH];
	SearchDCLPath(_T("BLMAKE.DCL"), buf); // added by lado  
    if (tbl_search != NULL) {
        //if (ads_load_dialog("BLMAKE.DCL",  &dclID) == RTNORM) {
        //if (ads_load_dialog(SearchDCLPath("BLMAKE.DCL"),  &dclID) == RTNORM) {
		if (ads_load_dialog(buf,  &dclID) == RTNORM) { // modified by lado
            if  (ads_new_dialog(_T("b_exists"), dclID, (CLIENTFUNC)0, &hdlg)  == RTNORM) {  
            }
        }
    ads_action_tile(hdlg, _T("yes"),    (CLIENTFUNC)yes_key);  
    ads_action_tile(hdlg, _T("no"),    (CLIENTFUNC)no_key);  
    ads_start_dialog(hdlg, &re_dif_key);
    }
    return RTNORM;
}
/*****************************    B_REPL     *****************************/
int b_repl()
{
	TCHAR buf[_MAX_PATH];  
	SearchDCLPath(_T("BLMAKE.DCL"), buf); // added by lado  
    //if (ads_load_dialog("BLMAKE.DCL",  &dclID) == RTNORM) {
    //if (ads_load_dialog(SearchDCLPath("BLMAKE.DCL"),  &dclID) == RTNORM) {
	if (ads_load_dialog(buf,  &dclID) == RTNORM) { // modified by lado
        if  (ads_new_dialog(_T("b_repl"), dclID, (CLIENTFUNC)0, &hdlg)  == RTNORM) {  
        }
    }
    ads_action_tile(hdlg, _T("yes"),    (CLIENTFUNC)yes_key);  
    ads_action_tile(hdlg, _T("no"),    (CLIENTFUNC)no_key);  
    ads_start_dialog(hdlg, &b_repl_key);
    return RTNORM;
}

int wm()
{
    TCHAR eq_name[30]=_T("\0"), tmp[20]=_T("\0");      //TCHAR eq_name[30]=_T("\0"), TMP[20], tmp[20]=_T("\0");  
	Adesk::Int32 len = 0; long i = 0;
    ads_point org_po;
    ads_name ent_block, wdsn;
    struct resbuf *rent, *rh;

    //_MSGTable(459);
	//if  (ads_getpoint(NULL,MsgBUF/*"\n>> insert  point <*END*>  : "*/,  org_po) != RTNORM)
	if  (GetPoint(NULL,_T("\n삽입점: "), org_po) != RTNORM)  
       return 0;
   if (ads_ssget(NULL, NULL, NULL, NULL, ent_block) != RTNORM)
       return 0;

   TCHAR outpath[_MAX_PATH] = {0}, buf[_MAX_PATH] = {0};
   //-- by iknow... 2007.5.4 --//  비스타를 위해..저장경로 수정...
   _tcscpy(outpath, acpxDataLocation());
   _tcscat(outpath, _T("\\")); _tcscat(outpath, Make_name);  
   _tcscat(outpath,_T(".dwg"));

    _tcscpy(tmp,Make_name);  
    _tcscat(tmp,_T(".dwg"));  
    //if (ads_findfile(tmp, TMP) == RTNORM)
	if (ads_findfile(outpath, buf) == RTNORM) // modified by lado
    {
        ads_sslength(ent_block,&len);
        for (i = 0;i < len; i++){
           ads_ssname(ent_block, i, wdsn);
           rent = ads_entget(wdsn);
           rh = assoc(rent,0);
           if(_tcsicmp(rh->resval.rstring,_T("INSERT")) == 0)  
			   ads_command(RTSTR,_T("explode"),RTENAME,wdsn,0);  
		   ads_relrb(rent);
        }
        ads_ssget(_T("l"),NULL,NULL,NULL,ent_block);
        //ads_command(RTSTR,  "wblock", RTSTR,  Make_name, RTSTR,  "Y", RTSTR,  "", RTPOINT, org_po,
		ads_command(RTSTR, _T("wblock"), RTSTR, outpath, RTSTR, _T("Y"), RTSTR, _T(""), RTPOINT, org_po, // modified by lado  
                    RTPICKS, ent_block, RTSTR, _T(""), RTNONE); 
     if(tbl_search != NULL) {
        re_dif();
        if (Mode_case_YN == 1) {
           _tcscpy(eq_name, Make_name);  
           _tcscat(eq_name, _T("=")); 
           _tcscat(eq_name, Make_name);
           ads_command(RTSTR, _T("insert"), RTSTR, eq_name,
                    RTPOINT, org_po, RTSTR, _T(""), RTSTR, _T(""), RTSTR, _T(""), RTNONE);  
		   ads_command(RTSTR,_T("move"),RTSTR,_T("l"),RTSTR,_T(""),RTPOINT,org_po,RTSTR,PAUSE,RTNONE);  
        }
     }
     else
        ads_command(RTSTR, _T("insert"), RTSTR, Make_name,  
                    RTPOINT, org_po, RTSTR, _T(""), RTSTR, _T(""), RTSTR, _T(""), RTNONE);	   
    }
    else {
        //ads_command(RTSTR, "wblock", RTSTR, Make_name, RTSTR, "", RTPOINT, org_po,
		ads_command(RTSTR, _T("wblock"), RTSTR, outpath, RTSTR, _T(""), RTPOINT, org_po, // modified by lado   
                    RTPICKS, ent_block, RTSTR, _T(""), RTNONE);  
        ads_command(RTSTR, _T("insert"), RTSTR, Make_name,  
                    RTPOINT, org_po, RTSTR, _T(""), RTSTR, _T(""), RTSTR, _T(""), RTNONE);  
    }

	ads_command(RTSTR,_T("move"),RTSTR,_T("l"),RTSTR,_T(""),RTPOINT,org_po,RTSTR,PAUSE,RTNONE);  

	ads_ssfree(ent_block);

    return RTNORM;
}

int wx()
{ 
	TCHAR tmp[20]=_T("\0");		//TCHAR TMP[20], tmp[20]=_T("\0");  
	Adesk::Int32 len = 0; long i = 0;
    ads_point org_po;
    ads_name ent_block, wdsn;
    struct resbuf *rent, *rh;

    //_MSGTable(459);
	//if  (ads_getpoint(NULL,MsgBUF/*"\n>> insert  point <*END*>  : "*/,  org_po) != RTNORM)
	if  (GetPoint(NULL,_T("\n삽입점: "),org_po) != RTNORM)  
       return 0;
    if (ads_ssget(NULL, NULL, NULL, NULL, ent_block) != RTNORM)
       return 0;

	TCHAR outpath[_MAX_PATH] = {0}, buf[_MAX_PATH] = {0};  
	//-- by iknow... 2007.5.4 --//  비스타를 위해..저장경로 수정...
	_tcscpy(outpath, acpxDataLocation());
	_tcscat(outpath, _T("\\")); _tcscat(outpath, Make_name);  
	_tcscat(outpath,_T(".dwg"));

    _tcscpy(tmp,Make_name);  
    _tcscat(tmp,_T(".dwg"));  
    //if (ads_findfile(tmp, TMP) == RTNORM)
	if (ads_findfile(outpath, buf) == RTNORM) // modified by lado
    {
        ads_sslength(ent_block,&len);
        for (i = 0;i < len; i++){
           ads_ssname(ent_block, i, wdsn);
           rent = ads_entget(wdsn);
           rh = assoc(rent,0);
           if(_tcsicmp(rh->resval.rstring,_T("INSERT")) == 0)  
             ads_command(RTSTR,_T("explode"),RTENAME,wdsn,0);  
		   ads_relrb(rent);
        }
        //ads_command(RTSTR,  "wblock", RTSTR,  Make_name, RTSTR,  "Y", RTSTR,  "", RTPOINT, org_po,
		ads_command(RTSTR, _T("wblock"), RTSTR, outpath, RTSTR, _T("Y"), RTSTR, _T(""), RTPOINT, org_po, // modified by lado    
                    RTPICKS, ent_block, RTSTR, _T(""), RTNONE);    
    }
    else {
        //ads_command(RTSTR, "wblock", RTSTR, Make_name, RTSTR, "", RTPOINT, org_po,  
		ads_command(RTSTR, _T("wblock"), RTSTR, outpath, RTSTR, _T(""), RTPOINT, org_po, // modified by lado   
                    RTPICKS, ent_block, RTSTR, _T(""), RTNONE);   
        //ads_command(RTSTR, "xref", RTSTR, "", RTSTR, Make_name, RTPOINT, org_po,
		ads_command(RTSTR, _T("xref"), RTSTR, _T(""), RTSTR, outpath, RTPOINT, org_po, // modified by lado    
                    RTSTR, _T(""), RTSTR, _T(""), RTSTR, _T(""),RTNONE);   	  	
    }
    re_dif();
    if (Mode_case_YN == 1) {
        //ads_command(RTSTR, "xref", RTSTR, "r", RTSTR, Make_name, RTPOINT, org_po, RTNONE);
		ads_command(RTSTR, _T("xref"), RTSTR, _T("r"), RTSTR, outpath, RTPOINT, org_po, RTNONE); // modified by lado    
        //ads_command(RTSTR, "xref", RTSTR, "", RTSTR, Make_name, RTPOINT, org_po,
		ads_command(RTSTR, _T("xref"), RTSTR, _T(""), RTSTR, outpath, RTPOINT, org_po, // modified by lado   
                    RTSTR, _T(""), RTSTR, _T(""), RTSTR, _T(""),RTNONE);	   	
    }

	ads_command(RTSTR,_T("move"),RTSTR,_T("l"),RTSTR,_T(""),RTPOINT,org_po,RTSTR,PAUSE,RTNONE);   

	ads_ssfree(ent_block);

    return RTNORM;
}

/********************************       BMK     ****************************/
int bmk()
{
	Adesk::Int32 len = 0; long i = 0;
    ads_point org_po;
    ads_name ent_block, wdsn;
    struct resbuf *rent, *rh;

    //_MSGTable(459);
	//if  (ads_getpoint(NULL,MsgBUF/*"\n>> insert  point <*END*>  : "*/,  org_po) != RTNORM)
	if  (GetPoint(NULL,_T("\n삽입점: "),org_po) != RTNORM)  
       return 0;
    if (ads_ssget(NULL, NULL, NULL, NULL, ent_block) == RTERROR) {
		ads_printf(_T("\n<*ERROR*> 정확하게 선택이 되지 않았습니다."));  
		//ads_printf("\n>> Selection failed.");
		return 0;
	}

    if (tbl_search != NULL) {
        ads_sslength(ent_block,&len);
        for (i = 0;i < len; i++){
           ads_ssname(ent_block, i, wdsn);
           rent = ads_entget(wdsn);
           rh = assoc(rent,0);
           if(_tcsicmp(rh->resval.rstring,_T("INSERT")) == 0)  
             ads_command(RTSTR,_T("explode"),RTENAME,wdsn,0);  
		   ads_relrb(rent);
        }
        ads_ssget(_T("l"),NULL,NULL,NULL,ent_block);  
        ads_command(RTSTR, _T("block"), RTSTR, Make_name, RTSTR, _T("Y"), RTPOINT, org_po,  
                    RTPICKS, ent_block, RTSTR, _T(""), RTNONE);  
        re_dif();
        if (Mode_case_YN == 1) {
			// 1999.02.22 수정
           ads_command(RTSTR, _T("insert"), RTSTR, Make_name,  
			   RTPOINT, org_po, RTSTR, _T(""), RTSTR, _T(""), RTSTR, _T(""), RTNONE); 			
        }
    }
    else {
        ads_command(RTSTR, _T("block"), RTSTR, Make_name, RTPOINT, org_po,  
                    RTPICKS, ent_block, RTSTR, _T(""), RTNONE);  
        ads_command(RTSTR, _T("insert"), RTSTR, Make_name,  
                    RTPOINT, org_po, RTSTR, _T(""), RTSTR, _T(""), RTSTR, _T(""), RTNONE);  	
    }

	ads_command(RTSTR,_T("move"),RTSTR,_T("l"),RTSTR,_T(""),RTPOINT,org_po,RTSTR,PAUSE,RTNONE);  

	ads_ssfree(ent_block);

    return RTNORM;
}

