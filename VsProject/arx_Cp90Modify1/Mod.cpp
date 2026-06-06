#include "stdafx.h"
#include "aced.h"
#include "adslib.h"

//#include "dbid.h"
#include "adsdlg.h"


//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpMacro.h"
//#include "common.h"
//#include "cvar.h"
//#include "IsActiveCmd.h"
//#include "swlock.h"


//#include "adesk.h"
#include "mod.h"
//#include "header.h"





/*----------------------------------------------------------------------------*/
//                    Modify Tools (MOD)   96. 4. 25. PARK.                   //
/*----------------------------------------------------------------------------*/

BOOL Init()
{
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return FALSE;
	}

	CString DwgName;
	if (isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName);   
		return FALSE;
	}

	return TRUE;
}

extern "C"
void ModifyTools()
{
    ads_printf(_T("\n>> Modify Tool"));  

	if (!Init())	return;

    cpads_init();

    MOD_Modify();
    cpads_reco();
    ads_retvoid();
}



//////////////////////////////////////////////////////// segmented by iknow

extern "C"
void ModifyTools1()
{
    ads_printf(_T("\n>> Modify Tool 1"));  

	if (!Init())	return;
    cpads_init();

    MOD_Modify1();
    cpads_reco();
    ads_retvoid();
}

extern "C"
void ModifyTools2()
{
    ads_printf(_T("\n>> Modify Tool 2"));  

	if (!Init())	return;
    cpads_init();

    MOD_Modify2();
    cpads_reco();
    ads_retvoid();
}

extern "C"
void ModifyTools3()
{
    ads_printf(_T("\n>> Modify Tool 3"));  

	if (!Init())	return;
    cpads_init();

    MOD_Modify3();
    cpads_reco();
    ads_retvoid();
}



//-- by iknow... 2004.07.21 --//	명령 분할..
extern "C" void Fillet1Point()
{
    ads_printf(_T("\n>>Fillet1Point"));  

	if (!Init())	return;
    cpads_init();

    MOD_cor(); 
    cpads_reco();
    ads_retvoid();
}
extern "C" void WindowFillet()
{
    ads_printf(_T("\n>>WindowFillet"));  

	if (!Init())	return;
    cpads_init();

    MOD_bx();
    cpads_reco();
    ads_retvoid();
}
extern "C" void ExtendFillet()
{
    ads_printf(_T("\n>>ExtendFillet"));  

	if (!Init())	return;
    cpads_init();

    MOD_clf();
    cpads_reco();
    ads_retvoid();
}
extern "C" void XCrossClear()
{
    ads_printf(_T("\n>>XCrossClear"));  

	if (!Init())	return;
    cpads_init();

    MOD_pint();
    cpads_reco();
    ads_retvoid();
}
extern "C" void XTee3pClear()
{
    ads_printf(_T("\n>>XTee3pClear"));  

	if (!Init())	return;
    cpads_init();

    MOD_tee();
    cpads_reco();
    ads_retvoid();
}
extern "C" void XTee2pClear()
{
    ads_printf(_T("\n>>XTee2pClear"));  

	if (!Init())	return;
    cpads_init();

	//-- by iknow... 2007.3.26 --// 다른 명령 실행버그 수정..
	MOD_opl();		//MOD_fo();
    cpads_reco();
    ads_retvoid();
}
extern "C" void CornerOffsetFillet()
{
    ads_printf(_T("\n>>CornerOffsetFillet"));  

	if (!Init())	return;
    cpads_init();

	//-- by iknow... 2007.5.9 --//  다른 명령 실행버그 수정..
	MOD_fo();		//MOD_op();
    cpads_reco();
    ads_retvoid();
}
extern "C" void WallOpenClear()
{
    ads_printf(_T("\n>>WallOpenClear"));  

	if (!Init())	return;
    cpads_init();

	//-- by iknow... 2007.5.9 --//  다른 명령 실행버그 수정..
	MOD_op();		// MOD_opl();
    cpads_reco();
    ads_retvoid();
}
extern "C" void ParallelClear()
{
    ads_printf(_T("\n>>ParallelClear"));  

	if (!Init())	return;
    cpads_init();

    MOD_wc();
    cpads_reco();
    ads_retvoid();
}

extern "C"
void CenterLineFillet()
{
	ads_printf(_T("\n>>CenterLineFillet"));  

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

    cpads_init();

	TCHAR OldS[2];  
	_stprintf(OldS, _T("%s"), MOD_cen_lay);  
	_stprintf(MOD_cen_lay, _T("0"));  
    MOD_clf();
	_stprintf(MOD_cen_lay, _T("%s"), OldS);  

    cpads_reco();
    ads_retvoid();
}


Boolean MOD_Modify()
{
    int motool_id, mod_next = 3;
    ads_hdlg hdlg;

	TCHAR File[_MAX_PATH];  
	SearchDCLPath(_T("motool.dcl"), File);	// modify by iknow - 2003/01/07       
//	char* File =  SearchDCLPath("motool.dcl"); 
    ads_load_dialog(File, &motool_id);
    
    while(mod_next > 1)
    {
        if(ads_new_dialog(_T("motool"), motool_id, NULLCB , &hdlg) != RTNORM)                          
        {
            return kFalse;
        }

        MOD_mod_ini(hdlg);

        ads_start_dialog(hdlg, &mod_next);
        ads_unload_dialog(motool_id);
    
        if(mod_next == 2)
            MOD_get_motool();        
    
    } // end while - mod_next

    return kTrue;
}


//////////////////////////////////////////////////////// segmented by iknow

Boolean MOD_Modify1()
{
    int motool_id, mod_next = 3;
    ads_hdlg hdlg;

	TCHAR File[_MAX_PATH];  
	SearchDCLPath(_T("motool1.dcl"), File);	// modify by iknow - 2003/01/07    
//	char* File =  SearchDCLPath("motool1.dcl"); 
    ads_load_dialog(File, &motool_id);
    
    while(mod_next > 1)
    {
        if(ads_new_dialog(_T("motool1"), motool_id, NULLCB , &hdlg) != RTNORM)                          
        {
            return kFalse;
        }

        MOD_mod_ini(hdlg);

        ads_start_dialog(hdlg, &mod_next);
        ads_unload_dialog(motool_id);
    
        if(mod_next == 2)
            MOD_get_motool1();        
    
    } // end while - mod_next

    return kTrue;
}

Boolean MOD_Modify2()
{
    int motool_id, mod_next = 3;
    ads_hdlg hdlg;

	TCHAR File[_MAX_PATH];  
	SearchDCLPath(_T("motool2.dcl"), File);	// modify by iknow - 2003/01/07    
//	char* File = SearchDCLPath("motool2.dcl"); 
    ads_load_dialog(File, &motool_id);
    
    while(mod_next > 1)
    {
        if(ads_new_dialog(_T("motool2"), motool_id, NULLCB , &hdlg) != RTNORM)                           
        {  
            return kFalse;
        }

        MOD_mod_ini(hdlg);

        ads_start_dialog(hdlg, &mod_next);
        ads_unload_dialog(motool_id);
    
        if(mod_next == 2)
            MOD_get_motool2();        
    
    } // end while - mod_next

    return kTrue;
}

Boolean MOD_Modify3()
{
    int motool_id, mod_next = 3;
    ads_hdlg hdlg;

	TCHAR File[_MAX_PATH];  
	SearchDCLPath(_T("motool3.dcl"), File);	// modify by iknow - 2003/01/07    
//	char* File = SearchDCLPath("motool3.dcl"); 
    ads_load_dialog(File, &motool_id);
    
    while(mod_next > 1)
    {
        if(ads_new_dialog(_T("motool3"), motool_id, NULLCB , &hdlg) != RTNORM)                         
        {
            return kFalse;
        }

        MOD_mod_ini(hdlg);

        ads_start_dialog(hdlg, &mod_next);
        ads_unload_dialog(motool_id);
    
        if(mod_next == 2)
            MOD_get_motool3();        
    
    } // end while - mod_next

    return kTrue;
}



void MOD_mod_ini(ads_hdlg dbopenmark)
{
    TCHAR img_lst[9][4] = {_T("cor"), _T("bx"), _T("bx2"), _T("int"), _T("tee"), _T("opl"), _T("fo"), _T("op"), _T("wc")};  
    TCHAR tmp[20];  
    int n;

    // slide 
    for(n=0;n<9;n++)
    {
        _stprintf(tmp, _T("CADP0(")_T("%s")_T(")"), img_lst[n]);   
        c_sld_image(dbopenmark, img_lst[n], tmp);    
    }

    ////Hadez
    _tcscpy(MOD_motool_key, img_lst[chk_Slide]);  
    ads_mode_tile(dbopenmark, MOD_motool_key, 4);
    ////Hadez
    if (chk_ChkBt == 0) {
        _tcscpy(MOD_cen_lay, _T("1"));  
        ads_set_tile( dbopenmark, _T("cen_lay"), MOD_cen_lay);  
    }else if (chk_ChkBt == 1)  {
        ads_set_tile( dbopenmark, _T("cen_lay"), MOD_cen_lay);  
    }
    ////....

    ads_action_tile(dbopenmark, img_lst[0], MOD_com1);     // cor
    ads_action_tile(dbopenmark, img_lst[1], MOD_com2);     // bx
    ads_action_tile(dbopenmark, img_lst[2], MOD_com3);     // bx2
    ads_action_tile(dbopenmark, img_lst[3], MOD_com4);     // int
    ads_action_tile(dbopenmark, img_lst[4], MOD_com5);     // tee
    ads_action_tile(dbopenmark, img_lst[5], MOD_com6);     // opl
    ads_action_tile(dbopenmark, img_lst[6], MOD_com7);     // fo
    ads_action_tile(dbopenmark, img_lst[7], MOD_com8);     // op
    ads_action_tile(dbopenmark, img_lst[8], MOD_com9);     // wc
    ads_action_tile(dbopenmark, _T("cen_lay"), MOD_set_cen_lay);  
    ads_action_tile(dbopenmark, _T("accept"), MOD_accept_OK);  
    //ads_action_tile(dbopenmark, "help", );
}

//////////////////////////////////////////////////////// segmented by iknow
void MOD_mod_ini1(ads_hdlg dbopenmark)
{
    TCHAR img_lst[3][4] = {_T("cor"), _T("bx"), _T("bx2")};  
    TCHAR tmp[20];  
    int n;

    // slide 
    for(n=0;n<3;n++)
    {
        _stprintf(tmp, _T("CADP0(")_T("%s")_T(")"), img_lst[n]);   
        c_sld_image(dbopenmark, img_lst[n], tmp);    
    }

    ////Hadez
    _tcscpy(MOD_motool_key, img_lst[chk_Slide]);  
    ads_mode_tile(dbopenmark, MOD_motool_key, 4);
    ////Hadez
    if (chk_ChkBt == 0) {
        _tcscpy(MOD_cen_lay, _T("1"));  
        ads_set_tile( dbopenmark, _T("cen_lay"), MOD_cen_lay);  
    }else if (chk_ChkBt == 1)  {
        ads_set_tile( dbopenmark, _T("cen_lay"), MOD_cen_lay);  
    }
    ////....

    ads_action_tile(dbopenmark, img_lst[0], MOD_com1);     // cor
    ads_action_tile(dbopenmark, img_lst[1], MOD_com2);     // bx
    ads_action_tile(dbopenmark, img_lst[2], MOD_com3);     // bx2
    ads_action_tile(dbopenmark, _T("cen_lay"), MOD_set_cen_lay);   
    ads_action_tile(dbopenmark, _T("accept"), MOD_accept_OK);   
    //ads_action_tile(dbopenmark, "help", );
}

void MOD_mod_ini2(ads_hdlg dbopenmark)
{
    TCHAR img_lst[3][4] = {_T("int"), _T("tee"), _T("opl")};  
    TCHAR tmp[20];  
    int n;

    // slide 
    for(n=3;n<6;n++)
    {
        _stprintf(tmp, _T("CADP0(")_T("%s")_T(")"), img_lst[n]);   
        c_sld_image(dbopenmark, img_lst[n], tmp);    
    }

    ////Hadez
    _tcscpy(MOD_motool_key, img_lst[chk_Slide]);  
    ads_mode_tile(dbopenmark, MOD_motool_key, 4);
    ////Hadez
    if (chk_ChkBt == 0) { 
        _tcscpy(MOD_cen_lay, _T("1"));  
        ads_set_tile( dbopenmark, _T("cen_lay"), MOD_cen_lay);  
    }else if (chk_ChkBt == 1)  {
        ads_set_tile( dbopenmark, _T("cen_lay"), MOD_cen_lay);  
    }
    ////....

    ads_action_tile(dbopenmark, img_lst[3], MOD_com4);     // int
    ads_action_tile(dbopenmark, img_lst[4], MOD_com5);     // tee
    ads_action_tile(dbopenmark, img_lst[5], MOD_com6);     // opl
    ads_action_tile(dbopenmark, _T("cen_lay"), MOD_set_cen_lay);  
    ads_action_tile(dbopenmark, _T("accept"), MOD_accept_OK);  
    //ads_action_tile(dbopenmark, "help", );
}

void MOD_mod_ini3(ads_hdlg dbopenmark)
{
    TCHAR img_lst[3][4] = {_T("fo"), _T("op"), _T("wc")};  
    TCHAR tmp[20];  
    int n;

    // slide 
    for(n=0;n<9;n++)
    {
        _stprintf(tmp, _T("CADP0(")_T("%s")_T(")"), img_lst[n]);   
        c_sld_image(dbopenmark, img_lst[n], tmp);    
    }

    ////Hadez
    _tcscpy(MOD_motool_key, img_lst[chk_Slide]);  
    ads_mode_tile(dbopenmark, MOD_motool_key, 4);
    ////Hadez
    if (chk_ChkBt == 0) {
        _tcscpy(MOD_cen_lay, _T("1"));  
        ads_set_tile( dbopenmark, _T("cen_lay"), MOD_cen_lay);  
    }else if (chk_ChkBt == 1)  {
        ads_set_tile( dbopenmark, _T("cen_lay"), MOD_cen_lay);  
    }
    ////....

    ads_action_tile(dbopenmark, img_lst[6], MOD_com7);     // fo
    ads_action_tile(dbopenmark, img_lst[7], MOD_com8);     // op
    ads_action_tile(dbopenmark, img_lst[8], MOD_com9);     // wc
    ads_action_tile(dbopenmark, _T("cen_lay"), MOD_set_cen_lay);  
    ads_action_tile(dbopenmark, _T("accept"), MOD_accept_OK);  
    //ads_action_tile(dbopenmark, "help", );
}



void MOD_get_motool()
{
    if(_tcsicmp(MOD_motool_key, _T("cor")) == 0)  
        MOD_cor();
    else if(_tcsicmp(MOD_motool_key, _T("bx")) == 0)  
        MOD_bx();
    else if(_tcsicmp(MOD_motool_key, _T("bx2")) == 0)  
        MOD_clf(); 
    else if(_tcsicmp(MOD_motool_key, _T("int")) == 0)  
        MOD_pint();
    else if(_tcsicmp(MOD_motool_key, _T("tee")) == 0)  
        MOD_tee();
    else if(_tcsicmp(MOD_motool_key, _T("opl")) == 0)  
        MOD_opl();
    else if(_tcsicmp(MOD_motool_key, _T("fo")) == 0)  
        MOD_fo();
    else if(_tcsicmp(MOD_motool_key, _T("op")) == 0)  
        MOD_op();
    else if(_tcsicmp(MOD_motool_key, _T("wc")) == 0)  
        MOD_wc();
} // end get_motool()

//////////////////////////////////////////////////////// segmented by iknow

void MOD_get_motool1()
{
    if(_tcsicmp(MOD_motool_key, _T("cor")) == 0)  
        MOD_cor();
    else if(_tcsicmp(MOD_motool_key, _T("bx")) == 0)  
        MOD_bx();
    else if(_tcsicmp(MOD_motool_key, _T("bx2")) == 0)  
        MOD_clf(); 
} // end get_motool1()

void MOD_get_motool2()
{
    if(_tcsicmp(MOD_motool_key, _T("int")) == 0)  
        MOD_pint();
    else if(_tcsicmp(MOD_motool_key, _T("tee")) == 0)  
        MOD_tee();
    else if(_tcsicmp(MOD_motool_key, _T("opl")) == 0)  
        MOD_opl();    
} // end get_motool2()

void MOD_get_motool3()
{
    if(_tcsicmp(MOD_motool_key, _T("fo")) == 0)  
        MOD_fo();
    else if(_tcsicmp(MOD_motool_key, _T("op")) == 0)  
        MOD_op();
    else if(_tcsicmp(MOD_motool_key, _T("wc")) == 0)  
        MOD_wc();
} // end get_motool3()


// Corner(intersect point) fillet _ Pick one point
void MOD_cor()
{
    ads_point p1;
	Adesk::Int32 len = 0;
    int re;
    ads_name en0, en1;

    while(1)
    {
        set_var_int(_T("OSMODE"), 32);  
        //_MSGTable(596);
        //re = ads_getpoint(0,MsgBUF/*"\n>> Pick corner[1.P] <*INT*> : "*/, p1);
		re = GetPoint(0,_T("\n기준점: "), p1);  
        if(re == RTNORM)
		{			   
//		   ads_point tmpPt;
           ads_ssget(_T("c"),  p1, p1, NULL, MOD_sobj); // 2002/02/05 Modified by iknow    
		}
        if(re == RTNONE || re == RTCAN || re == RTERROR) 
        {
            cpads_reco();
            ads_retvoid();
            return;
        }
        set_var_int(_T("OSMODE"), 0);  

        if(_tcsicmp(MOD_cen_lay, _T("1")) == 0)  
        {
            MOD_check_cen(&MOD_sobj);
        }
     
        ads_sslength(MOD_sobj, &len); 
        if(len > 0)                  
        {
            if(len == 1)
            {
                //_MSGTable(399);
                //ads_printf(MsgBUF/*"\n>> Error : Pick intersect point only ... "*/);  
				ads_printf(_T("\n<*ERROR*> 교차점을 선택하세요."));  
                ads_command(RTSTR, _T("fillet"), RTSTR, _T("r"), RTSTR, _T("0"), RTNONE);  
                ads_ssfree(MOD_sobj);
                len = 0;
                continue;
            }

            ads_ssname(MOD_sobj, 0, en0); 
            ads_ssname(MOD_sobj, 1, en1);

			set_var_int(_T("FILLETRAD"), 0);  
            ads_command(RTSTR, _T("FILLET"), RTSTR, _T("mid"), RTENAME, en0, RTSTR, _T("mid"), RTENAME, en1, RTNONE);  
        }
        else
        {
            //ads_printf("\n>> Excepted center layer.");
			//_MSGTable(380);
            //ads_printf(MsgBUF/*"\n>> Entity does not select"*/);  
			ads_printf(_T("\n<*ERROR*> 엔티티가 선택되지 않았습니다."));  
        }
        
        ads_ssfree(MOD_sobj);
        len = 0;
     }
}


void MOD_bx()
{
    ads_point p1, p2;
    ads_name ss;
	Adesk::Int32 len=0;
    int re;
    ads_name en0, en1;
    struct resbuf *rb;
    struct resbuf *e_list1,*e_list2;
    ads_point sp1,sp2,ep1,ep2,pint;

    while(1)
    {
        //_MSGTable(430);
        //re = ads_getpoint(0, MsgBUF/*"\n>> First point[1.P] : "*/, p1);
		re = GetPoint(0, _T("\n시작점: "), p1);  
        if(re == RTNONE || re == RTCAN || re == RTERROR) {
            cpads_reco();
            ads_retvoid();
            return;
            }
        if(re == RTNORM) 
		{
            while(1) 
			{
                //_MSGTable(678);
                //re = ads_getcorner(p1, MsgBUF/*"\n>> Second point[2.P] : "*/, p2);
				re = GetCorner(p1, _T("\n다음점: "), p2);  
                if(re == RTNONE || re == RTCAN || re == RTERROR)
				{
                    cpads_reco();
                    ads_retvoid();
                    return;
                }
                if(re == RTNORM)
                    break;
            }
            
            ads_ssget(_T("c"), p1, p2, NULL, ss);  
            if(_tcsicmp(MOD_cen_lay, _T("1")) == 0)  
                MOD_check_cen(&ss);
            
            ads_sslength(ss, &len);
            
//			if(len==1 || len<0 || len>2)  // by merlin
			if(len==0 || len==1 || len<0 || len>2)		// modified by iknow
			{
				ads_alert(_T("\n지정된 범위를 벗어났습니다. 2개의 라인을 선택하십시요.."));  
				cpads_reco();
                ads_retvoid();
				return;
			}
//			if (len > 0)	// 정말 기가 막히는 군.. 에러 체크도 안하나?
			else
			{
                ads_ssname(ss, 0, en0); 
                ads_ssname(ss, 1, en1);

                e_list1 = ads_entget(en0);
                e_list2 = ads_entget(en1);

                if ((_tcsicmp((assoc(e_list1, 0))->resval.rstring, _T("LINE")) != 0) ||   
                    (_tcsicmp((assoc(e_list2, 0))->resval.rstring, _T("LINE")) != 0))  
				{

					cpads_reco();
                    ads_retvoid();
                    return;
				}

                rb = assoc(e_list1, 10);
                ads_point_set(rb->resval.rpoint, sp1);
                rb = assoc(e_list1, 11);
                ads_point_set(rb->resval.rpoint, ep1);
                rb = assoc(e_list2, 10);
                ads_point_set(rb->resval.rpoint, sp2);
                rb = assoc(e_list2, 11);
                ads_point_set(rb->resval.rpoint, ep2);

				if (ads_inters(sp1,ep1,sp2,ep2,0,pint)==RTNORM)
				{
                    ads_real tmp=MOD_clm_ext;
                    MOD_clm_ext=0.0;
                    MOD_cfi_line(pint, p1, e_list1); 
                    MOD_cfi_line(pint, p1, e_list2); 
                    MOD_clm_ext=tmp;
				}
			}			
		}
        else 
		{
			//_MSGTable(380);
            //ads_printf(MsgBUF/*"\n>> Entity does not select"*/);  
			ads_printf(_T("\n<*ERROR*> 엔티티가 선택되지 않았습니다."));  
		}
    } // end while
} // end bx()


void MOD_pint()
{
    ads_point p1, p2, p3, p5, p6, p7, p8;
    ads_real ang, ang1, ang2;
    ads_real dis, dis2;
	Adesk::Int32 len=0;
    int rt, re;
    ads_name ss;

    set_var_int(_T("OSMODE"), 32);  
    while(1)
    {
        //_MSGTable(425);
        //rt = ads_getpoint(0,MsgBUF/*"\n>> First intersection point[1.P] : "*/, p1);
		rt = GetPoint(0,_T("\n첫번째 교차점: "), p1);  
        if(rt == RTNONE || rt == RTERROR || rt == RTCAN)
        {
            set_var_int(_T("OSMODE"), 0);  
            cpads_reco();
            ads_retvoid();
            return;     // Pressed Enter or Space bar 
        }
        if(rt == RTNORM)
        {
            if(MOD_chk_pt(p1) == 0)
                continue;  // 교차점이 아님
            
            while(1)
            {
                //_MSGTable(674);
                //re = ads_getpoint(0, MsgBUF/*"\n>> Second intersection point[2.P] : "*/, p2);
				re = GetPoint(0, _T("\n두번째 교차점: "), p2);  
                if(re == RTNONE || re == RTCAN || re == RTERROR)
                {
                    set_var_int(_T("OSMODE"), 0);   
                    cpads_reco();
                    ads_retvoid();
                    return;  
                }
                else if(re == RTNORM)
                    break;
            }        
        }
    
	//	if(strcmpi(MOD_cen_lay, "1") == 0)
	//		MOD_check_cen(&ss);
		
		if(MOD_chk_pt(p2))
        {
            while(1)
            {
                //_MSGTable(801);
                //re = ads_getpoint(0, MsgBUF/*"\n>> Third intersection point[3.P] : "*/, p3); 
				re = GetPoint(0, _T("\n세번째 교차점: "), p3);   
                if(re == RTNONE || re == RTCAN || re == RTERROR)
                {    
                    set_var_int(_T("OSMODE"), 0);  
                    cpads_reco();
                    ads_retvoid();
                    return;
                }
                else if(re == RTNORM)
                    break;
            }
                    
            if(MOD_chk_pt(p3))
            {
                ang = ads_angle(p1, p2);
                ang1 = ads_angle(p2, p3);
                ang2 = ads_angle(p2, p1);
                dis = ads_distance(p1, p2)/2;
                dis2 = ads_distance(p2, p3)/2;
                ads_polar(p1, ang, dis, p5);

                re = ads_ssget(NULL, p5, NULL, NULL, ss); 
                ads_ssfree(ss);
                if(re == RTNORM)
                {
                    ads_name tmp;
                    ads_name ss;

                    ads_ssget(_T("c"), p5, p5, NULL, tmp);  
                    ads_sslength(tmp, &len);
                    ads_ssfree(tmp);
                    if(len != 1)
                    {
                        dis = dis/2;    
                        ads_polar(p1, ang, dis, p5);
                    }

                    dis = ads_distance(p1, p2)/2;
                    ads_polar(p2, ang1, dis2, p6);
                                
                    re = ads_ssget(NULL, p6, NULL, NULL, ss); 
                    ads_ssfree(ss);
                    if(re == RTNORM)
                    {
                        ads_name tmp;
                        ads_name ss;

                        ads_ssget(_T("c"), p6, p6, NULL, tmp);  
                        ads_sslength(tmp, &len);
                        ads_ssfree(tmp);
                        if(len != 1)
                        {
                            dis2 = dis2/2;
                            ads_polar(p2, ang1, dis2, p6);                                
                        }

                        dis2 = ads_distance(p2, p3)/2;
                        ads_polar(p1, ang1, dis2, p7);
                        
                        re = ads_ssget(NULL, p7, NULL, NULL, ss); 
                        ads_ssfree(ss);
                        if(re == RTNORM)
                        {
                            ads_name tmp;
                            ads_name ss;

                            ads_ssget(_T("c"), p7, p7, NULL, tmp);  
                            ads_sslength(tmp, &len);
                            ads_ssfree(tmp);
                            if(len != 1)
                            {
                                dis2 = dis2/2;
                                ads_polar(p1, ang1, dis2, p7);                                
                            }
                            ads_polar(p3, ang2, dis, p8);
                                        
                            re = ads_ssget(NULL, p8, NULL, NULL, ss); 
                            ads_ssfree(ss);
                            if(re == RTNORM)
                            {
                                ads_name tmp;
                                ads_ssget(_T("c"), p8, p8, NULL, tmp);  
                                ads_sslength(tmp, &len);
                                ads_ssfree(tmp);
                                if(len != 1)
                                {
                                    dis = dis/2;
                                    ads_polar(p3, ang2, dis, p8);                                
                                }
 
                                ads_command(RTSTR, _T("trim"), RTPOINT, p5, RTPOINT, p6,  
                                            RTPOINT, p7, RTPOINT, p8, RTSTR, _T(""), RTPOINT, p5,   
                                            RTPOINT, p6, RTPOINT, p7, RTPOINT, p8, RTSTR, _T(""), RTNONE);  
                                                                                      
                            } // end if ssget(p8)
                            else
                            {
                                //_MSGTable(394);
                                //ads_printf(MsgBUF/*"\n>> Error : Invalid data"*/);
								ads_printf(_T("\n<*ERROR*> 데이타 입력이 잘못 되었습니다."));  
                            }
                        } // end if ssget(p7)
                        else
                        {
                            //_MSGTable(394);
                            //ads_printf(MsgBUF/*"\n>> Error : Invalid data"*/); 
							ads_printf(_T("\n<*ERROR*> 데이타 입력이 잘못 되었습니다."));  
                        }
                    } // end if ssget(p6)
                    else
                    {
                        //_MSGTable(394);
                        //ads_printf(MsgBUF/*"\n>> Error : Invalid data"*/);
						ads_printf(_T("\n<*ERROR*> 데이타 입력이 잘못 되었습니다."));  
                    }
                } // end if ssget(p5)
                else
                {
                    //_MSGTable(394);
                    //ads_printf(MsgBUF/*"\n>> Error : Invalid data"*/);
					ads_printf(_T("\n<*ERROR*> 데이타 입력이 잘못 되었습니다."));  
                }
            } // end if(flag)
        } // end if  - MOD_chk_pt(p2)
    } // end while - p1
    set_var_int(_T("OSMODE"), 0);  
} // end pint()



void MOD_tee() 
{
    ads_point p1, p2, p3, p4, p5, p6, p7, p8;
    ads_real ang1, ang2, ang3;
    ads_real dis1, dis2;
	Adesk::Int32 len=0;
    int rt, re;

     set_var_int(_T("OSMODE"), 32);  
    while(1)
    {
        //_MSGTable(425);
        //rt = ads_getpoint(0,MsgBUF/*"\n>> First intersection point[1.P] : "*/, p1);
		rt = GetPoint(0,_T("\n첫번째 교차점: "), p1);  
        if(rt == RTNONE || rt == RTCAN || rt == RTERROR)
        {
            set_var_int(_T("OSMODE"), 0);  
            cpads_reco();
            ads_retvoid();
            return;     // Pressed Enter or Space bar 
        }
        if(rt == RTNORM)
        {
            if(MOD_chk_pt(p1) == 0)
                continue;  // 교차점이 아님
            
            while(1)
            {
                //_MSGTable(674);
                //re = ads_getpoint(0,MsgBUF/*"\n>> Second intersection point[2.P] : "*/, p2);
				re = GetPoint(0,_T("\n두번째 교차점: "), p2);  
                if(re == RTNONE || re == RTCAN || re == RTERROR)
                {
                    set_var_int(_T("OSMODE"), 0);  
                    cpads_reco();
                    ads_retvoid();
                    return;  
                }
                else if(re == RTNORM)
                    break;
            }        
        }
    
        if(MOD_chk_pt(p2))
        {
            while(1)
            {
                //_MSGTable(569);
                //re = ads_getpoint(0,MsgBUF/*"\n>> Opposite intersectionpoint[3.P] : "*/, p3); 
				re = GetPoint(0,_T("\n반대쪽 교차점: "), p3);   
                if(re == RTNONE || re == RTCAN || re == RTERROR)
                {    
                    set_var_int(_T("OSMODE"), 0);  
                    cpads_reco();
                    ads_retvoid();
                    return;
                }
                else if(re == RTNORM)
                    break;
            }
                    
            if(MOD_chk_pt(p3))
            {
                ads_name ss;
                int re;

                ang1 = ads_angle(p1, p2);
                ang2 = ads_angle(p2, p3);
                ang3 = ads_angle(p2, p1);
                dis1 = ads_distance(p2, p3)/2;
                dis2 = ads_distance(p1, p2)/2;
                ads_polar(p1, ang2, dis1, p4);

                re = ads_ssget(NULL, p4, NULL, NULL, ss); 
                ads_ssfree(ss);
                if(re == RTNORM)
                {
                    ads_name tmp;
                    ads_name ss;

                    ads_ssget(_T("c"), p4, p4, NULL, tmp);  
                    ads_sslength(tmp, &len);
                    ads_ssfree(tmp);
                    if(len != 1)
                    {
                        dis1 = dis1/2;    
                        ads_polar(p1, ang2, dis1, p4);
                    }
                                
                    dis1 = ads_distance(p2, p3)/2;
                    ads_polar(p2, ang2, dis1, p5);
                        
                    re = ads_ssget(NULL, p5, NULL, NULL, ss); 
                    ads_ssfree(ss);
                    if(re == RTNORM)
                    {
                        ads_name tmp;
                        ads_name ss;        

                        ads_ssget(_T("c"), p5, p5, NULL, tmp);  
                        ads_sslength(tmp, &len);
                        ads_ssfree(tmp);
                        if(len != 1)
                        {
                            dis1 = dis1/2;
                            ads_polar(p2, ang2, dis1, p5);                                
                        }

                        ads_polar(p1, ang3, 1.0, p6);
                        
                        re = ads_ssget(NULL, p6, NULL, NULL, ss); 
                        ads_ssfree(ss);
                        if(re == RTNORM)
                        {
                            ads_name ss;

                            ads_polar(p2, ang1, 1.0, p7);
                            
                            re = ads_ssget(NULL, p7, NULL, NULL, ss); 
                            ads_ssfree(ss);
                            if(re == RTNORM)
                            {
                                ads_name tmp;

                                ads_polar(p1, ang1, dis2, p8);
        
                                ads_ssget(_T("c"), p8, p8, NULL, tmp);  
                                ads_sslength(tmp, &len);
                                ads_ssfree(tmp);
                                if(len != 1)
                                {
                                    dis2 = dis2/2;
                                    ads_polar(p1, ang1, dis2, p8);                                
                                }

                                ads_command(RTSTR, _T("trim"), RTPOINT, p4, RTPOINT, p5, RTPOINT, p8  
                                            , RTSTR, _T(""), RTPOINT, p4, RTPOINT, p5, RTPOINT, p8,   
                                            RTSTR, _T(""), RTNONE);                                                               
                            } // end ssget(p7)
                            else
                            {
                                //_MSGTable(394);
                                //ads_printf(MsgBUF /*"\n>> Error : Invalid data"*/);
								ads_printf(_T("\n<*ERROR*> 데이타 입력이 잘못 되었습니다."));  
                            }
                        } // end ssget(p6)
                        else
                        {
                            //_MSGTable(394);
                            //ads_printf(MsgBUF /*"\n>> Error : Invalid data"*/);
							ads_printf(_T("\n<*ERROR*> 데이타 입력이 잘못 되었습니다."));  
                        }
                    } // end ssget(p5)
                    else
                    {
                        //_MSGTable(394);
                        //ads_printf( MsgBUF/*"\n>> Error : Invalid data"*/);
						ads_printf(_T("\n<*ERROR*> 데이타 입력이 잘못 되었습니다."));  
                    }
                } // end ssget(p4)
                else
                {
                    //_MSGTable(394);
                    //ads_printf(MsgBUF/*"\n>> Error : Invalid data"*/);
					ads_printf(_T("\n<*ERROR*> 데이타 입력이 잘못 되었습니다."));  
                }
            } // end if(MOD_chk_pt(p3))
        } //end if(MOD_chk_pt(p2))
    } // while p1
    set_var_int(_T("OSMODE"), 0);  
} // end tee()


void MOD_fo()
{
    ads_name sel, e_name;
	TCHAR l_name[20] = {0};
    ads_real o_dist;
    ads_point o_side;
    ads_name L1, L2, dd;
    ads_point p1;
	Adesk::Int32 len = 0;
    struct resbuf *epoint, *etype, *ep1, *ep2;


    while(1) // sel
    {
        int re;

        re = ads_ssget(NULL, NULL, NULL, NULL, sel);  // initialize      default prompt - Select Object :
        if(re == RTNONE || re == RTCAN || re == RTERROR)
        {
            cpads_reco();
            ads_retvoid();
            return;
        }
        else if(re == RTNORM)
        {
            if(_tcsicmp(MOD_cen_lay, _T("1")) == 0)  
            {
                MOD_check_cen(&sel);
            }
            
            ads_sslength(sel, &len);
            if(len > 0)
            {
                TCHAR LName[20];    // get current layer name    
                Boolean ret;
                int re;

                ads_ssname(sel, 0, e_name);
                epoint = assoc(ads_entget(e_name), 10); // start point or center point  of selected entity
                                
//				strcpy(LName, Get_Current_LayerName());
				VarGetString(_T("CLAYER"), LName);   
                _tcscpy(l_name, LName);   

                ret = get_layer_plus(_T("LAYER"), LName, _T("S"));  
                if(ret)
                {
                    _tcscpy(l_name, CommonTable[GetLayerPos].List);     
                }

                ads_menucmd(_T("s=off-dis"));  
                //_MSGTable(555);
                //re = ads_getdist(NULL,MsgBUF/*"\n>> Offset distance : "*/, &o_dist);
				re = GetDist(NULL,_T("\n변위: "), &o_dist);  
                if(re != RTNORM)
                {
                    cpads_reco();
                    ads_retvoid();
                    return;
                }
                ads_menucmd(_T("s=g"));  
                //_MSGTable(771);
                //re = ads_getpoint(NULL, MsgBUF/*"\n>> Side to offset : "*/, o_side);
				re = GetPoint(NULL, _T("\n방향: "), o_side);  
                if(re != RTNORM)
                {
                    cpads_reco();
                    ads_retvoid();
                    return;
                }
                etype = assoc(ads_entget(e_name), 0); // the type of entity
                if(_tcsicmp(etype->resval.rstring, _T("LINE")) == 0)     
                {                                                 // yes
                    ads_command(RTSTR, _T("pedit"), RTENAME, e_name, RTSTR, _T(""), RTSTR, _T("J"), RTPICKS, sel,    
                                RTSTR, _T(""),RTSTR, _T(""), RTNONE); // selected entity make to POLYLINE    
                    ads_ssadd(NULL, NULL, L1);// initialize
                    ads_ssget(_T("L"), NULL, NULL, NULL, L1);   
                    
					com_rtstart(0, 0, 0, o_dist, 0, 0);
					ads_command(RTSTR,_T("offset"), RTSTR_R,s4, RTPOINT,epoint->resval.rpoint,    
						        RTPOINT,o_side, RTSTR, _T(""),  RTNONE);     //   RTENAME L1    
					com_rtsend();

                    ads_ssadd(NULL, NULL, L2);
                    ads_ssget(_T("L"), NULL, NULL, NULL, L2);  // new entity    
                    
                    if(_tcsicmp(l_name, _T("")) != 0); // layer change     
                        ads_command(RTSTR, _T("change"), RTPICKS, L2, RTSTR, _T(""), RTSTR, _T("p"), RTSTR, _T("la"), RTSTR, l_name,   
                                    RTSTR, _T(""), RTNONE);  

                    set_var_int(_T("osmode"), 512);  
                    ads_command(RTSTR, _T("explode"), RTPICKS, L1, RTNONE);  
                    ads_command(RTSTR, _T("explode"), RTPICKS, L2, RTNONE);  
                    set_var_int(_T("osmode"), 0);  
                }
                else if(_tcsicmp(etype->resval.rstring, _T("POLYLINE")) == 0)   
                {
                    ads_entnext(e_name, dd);
                    ep1 = assoc(ads_entget(dd), 10);
                    ads_entnext(dd, dd);
                    ep2 = assoc(ads_entget(dd), 10);

                    ads_polar(ep1->resval.rpoint, ads_angle(ep1->resval.rpoint, ep2->resval.rpoint), 
                                ads_distance(ep1->resval.rpoint, ep1->resval.rpoint)/2, p1);

					com_rtstart(0, 0, 0, o_dist, 0, 0);
                    ads_command(RTSTR, _T("offset"),  RTSTR_R, s4,  RTPOINT, p1,   
						        RTPOINT, o_side,  RTSTR, _T(""),    RTNONE);  
					com_rtsend();

                    ads_ssget(_T("L"), NULL, NULL, NULL, L2);  
                    if(_tcsicmp(l_name, _T("")) != 0)  
                        ads_command(RTSTR, _T("change"), RTPICKS, L2, RTSTR, _T(""), RTSTR, _T("p"), RTSTR, _T("la"), RTSTR, l_name  
                                    , RTSTR, _T(""), RTNONE);  
                }
                else
                {
                    //_MSGTable(723);
                    //ads_printf(MsgBUF /*"\n>>Select Line or PLINE... "*/);          // 아래 반복문 생략
					ads_printf(_T("\n<*ERROR*> 선 혹은 폴리선을 선택하세요."));  
                }
            } // if(len>0)
        } //end if                         
        ads_ssfree(sel);
        set_var_int(_T("OSMODE"), 0);  
    } // end while
} // end fo()


// Corner(intersect point) fillet with extension line length.
// - Pick two point select

/*-------------------------------------------------------------------------------------//
 *
 *  Date unknown.   Created by Chong-Suk, PARK.
 *
 *      Corner(intersect point) fillet with extension line length.
 *      Pick two point select
 *
 *  1996. 6. 26.    Changed by Seong-Il, RA.
 *
 *      Fillet command is not efficient.
 *      Mod_cli_line() takes three parameter. 
 *          - first parameter is intersection point.
 *          - second parameter is pick point
 *          - third parameter is selected entity resbuffer.
 *
 *-------------------------------------------------------------------------------------*/

void MOD_clf()
{    
    ads_real ext1; // ,ang1,ang2;  // modified by iknow
    ads_point ent1_pt, ent2_pt, int_pt;
    ads_name ent1, ent2;
    struct resbuf *ent1_list, *ent2_list, *etype, osm;
    struct resbuf *sp1rb, *sp2rb, *ep1rb, *ep2rb; 
    struct resbuf lts;
    TCHAR tmp[80];  
    int re;
	AcDbObjectId objId1, objId2;

    set_var_int(_T("osmode"), 0);  
    ads_getvar(_T("ltscale"), &lts);  
    ads_getvar(_T("osmode"), &osm);  

//-- by iknow... 2003.12.03 --//	MOD_clm_ext 가 0 일때도 값이 저장 될수 있도록 수정.
    if(MOD_clm_ext<0)
//	if(!MOD_clm_ext)
// 기본값을 300으로 수정
    {
        MOD_clm_ext = lts.resval.rreal * 6.0;
    }

    //_MSGTable(411);
    //sprintf(tmp, MsgBUF/*"\n>> Extension length<"*/); 
    //sprintf(tmp1, "<%.0f> : ", MOD_clm_ext);
    //strcat(tmp, tmp1); 

	_stprintf(tmp, _T("\n연장 길이 <%.0f>: "), MOD_clm_ext);  
    re = ads_getreal(tmp, &ext1);
    if(re == RTCAN || re == RTERROR)
    {
        ads_setvar(_T("osmode"), &osm);  
        cpads_reco();
        ads_retvoid();
        return;
    }    
    if(re != RTNORM)
        ext1 = MOD_clm_ext;
    else
        MOD_clm_ext = ext1;
    
    if(MOD_clm_ext < 0.0)
    {
        //_MSGTable(398);
        //ads_printf(MsgBUF/*"\n>> Error : Extension lenth must be positive number."*/);
		ads_printf(_T("\n<*ERROR*> 연장 길이는 양수이어야 합니다."));  
        ads_setvar(_T("osmode"), &osm);  
        cpads_reco();
        ads_retvoid();
        return;
    }

	CString cenlayer;
	//cenlayer.Format("%s", Check_Layer("C01"));
	TCHAR chktmp[12];  
	Check_Layer(_T("C01"), chktmp);	// modified by lado      
	cenlayer.Format(chktmp);


    while(1)
    {
        set_var_int(_T("osmode"), 512);  
        //_MSGTable(716);
        //re = ads_entsel(MsgBUF/*"\n>> Select first line : "*/, ent1, ent1_pt);
		re = EntSel(_T("\n첫번째 선 선택: "), ent1, ent1_pt);  
        set_var_int(_T("osmode"), 0);  
        if(re != RTNORM)
        {
            ads_setvar(_T("osmode"), &osm);  
            cpads_reco();
            ads_retvoid();
            return;
        }    
		
		acdbGetObjectId(objId1, ent1);
        if(re == RTNORM)                                                             
        {
            ent1_list = ads_entget(ent1);
            etype = assoc(ent1_list, 0);
			if(_tcsicmp(MOD_cen_lay, _T("1")) == 0) {  
				if(cenlayer.CompareNoCase(assoc(ent1_list, 8)->resval.rstring) == 0) {
					ads_printf(_T("\n<*WARNING*> 중심선 레이어 입니다."));  
					ads_relrb(ent1_list);
					continue;
				}
			}
            if(_tcsicmp(etype->resval.rstring, _T("LINE")) == 0)  
            {
                while(1)
                {
                    set_var_int(_T("osmode"), 512);  
                    //_MSGTable(760);
                    //re = ads_entsel(MsgBUF/*\n>> Select second line : "*/, ent2, ent2_pt);
					re = EntSel(_T("\n두번째 선 선택: "), ent2, ent2_pt);  
                    set_var_int(_T("osmode"), 0);  

                    if(re == RTNONE || re == RTCAN || re == RTERROR)
                    {
                        ads_setvar(_T("osmode"), &osm);  
                        cpads_reco();
                        ads_retvoid();
						ads_relrb(ent1_list);
                        return;
                    }
					acdbGetObjectId(objId2, ent2);
					if (objId1 == objId2) continue;
                    if(re == RTNORM)
                    {
						ent2_list = ads_entget(ent2);

						if(_tcsicmp(MOD_cen_lay, _T("1")) == 0)  
							if(cenlayer.CompareNoCase(assoc(ent2_list, 8)->resval.rstring) == 0)
							{
					            //_MSGTable(380);
								//ads_printf(MsgBUF/*"\n>> Entity does not select"*/);  
								ads_printf(_T("\n<*WARNING*> 중심선 레이어 입니다."));  
								ads_relrb(ent2_list);
								continue;
							}

                        etype = assoc(ent2_list, 0);
                        if(_tcsicmp(etype->resval.rstring, _T("LINE")) == 0)  
                        {
                            // for intersection point
                            sp1rb = assoc(ent1_list, 10);
                            ep1rb = assoc(ent1_list, 11);
                            sp2rb = assoc(ent2_list, 10);
                            ep2rb = assoc(ent2_list, 11);

							int status;
							ads_point ipt;
							status = ads_inters(sp1rb->resval.rpoint,ep1rb->resval.rpoint,
										sp2rb->resval.rpoint,ep2rb->resval.rpoint, 0, ipt);

							if(status != RTNORM){
								ads_printf(_T("\n<*WARNING*> 교점이 없습니다."));  
								ads_relrb(ent2_list);
								continue;
							}

                            ads_inters(sp1rb->resval.rpoint, ep1rb->resval.rpoint, sp2rb->resval.rpoint, 
                                       ep2rb->resval.rpoint, 0, int_pt);

                            MOD_cfi_line(int_pt, ent1_pt, ent1_list);
                            MOD_cfi_line(int_pt, ent2_pt, ent2_list);
                            break;
                        } else {   
							ads_printf(_T("\n<*ERROR*> 선을 선택하세요."));  
							ads_relrb(ent2_list);
                            continue;
                        }
						ads_relrb(ent2_list);
                    } else {
						ads_printf(_T("\n<*ERROR*> 두번째 엔티티가 선택되지 않았습니다."));  
                    }
                } // end while(1) - for ent2
            } else {
				ads_printf(_T("\n<*ERROR*> 선을 선택하세요."));  
            }
        } // end if(ent1)
		ads_relrb(ent1_list);
    } // end while
    ads_setvar(_T("osmode"), &osm);  
    ads_retvoid();
} // end MOD_clf()            



/*-------------------------------------------------------------------------------------//
 *
 *  Date unknown.   Created by Chong-Suk, PARK.
 *
 *  1996. 6. 26.    Changed by Seong-Il, RA.
 *
 *------------------------------------------------------------------------------------*/
void MOD_cfi_line(ads_point ip, ads_point pp, struct resbuf* ent_list)
{
    ads_real ang = 0;
//    ads_real dist1, dist2;
    ads_point np;
    struct resbuf* tmprb;
    struct resbuf *sprb, *eprb; 
    ads_point sp, ep;
  
    sprb = assoc(ent_list, 10);
    ads_point_set(sprb->resval.rpoint, sp);
    eprb = assoc(ent_list, 11);
    ads_point_set(eprb->resval.rpoint, ep);

    /* if ( sp[0] == ep[0] ) */  /*---- BY HAN -----*/
    if ( sp[0]-ep[0] > -0.00001 && sp[0]-ep[0] < 0.00001 )
    {
        if ( pp[1] < ip[1] )
        {
            if ( sp[1] < pp[1] )
            {
                ang = ads_angle(sp, ip);

                ads_polar(ip, ang, MOD_clm_ext, np);
                tmprb = assoc(ent_list, 11);
                tmprb->resval.rpoint[0] = np[0];
                tmprb->resval.rpoint[1] = np[1];
            }
            else
            {
                ang = ads_angle(ep, ip);

                ads_polar(ip, ang, MOD_clm_ext, np);
                tmprb = assoc(ent_list, 10);
                tmprb->resval.rpoint[0] = np[0];
                tmprb->resval.rpoint[1] = np[1];
            }
        }
        else
        {
            if ( sp[1] < pp[1] )
            {
                ang = ads_angle(ep, ip);

                ads_polar(ip, ang, MOD_clm_ext, np);
                tmprb = assoc(ent_list, 10);
                tmprb->resval.rpoint[0] = np[0];
                tmprb->resval.rpoint[1] = np[1];
            }
            else
            {
                ang = ads_angle(sp, ip);

                ads_polar(ip, ang, MOD_clm_ext, np);
                tmprb = assoc(ent_list, 11);
                tmprb->resval.rpoint[0] = np[0];
                tmprb->resval.rpoint[1] = np[1];
            }
        }
    }
    else
    {
        if ( pp[0] < ip[0] )
        {
            if ( sp[0] < pp[0] )
            {
                ang = ads_angle(sp, ip);

                ads_polar(ip, ang, MOD_clm_ext, np);
                tmprb = assoc(ent_list, 11);
                tmprb->resval.rpoint[0] = np[0];
                tmprb->resval.rpoint[1] = np[1];
            }
            else
            {
                ang = ads_angle(ep, ip);

                ads_polar(ip, ang, MOD_clm_ext, np);
                tmprb = assoc(ent_list, 10);
                tmprb->resval.rpoint[0] = np[0];
                tmprb->resval.rpoint[1] = np[1];
            }
        }
        else
        {
            if ( sp[0] < pp[0] )
            {
                ang = ads_angle(ep, ip);

                ads_polar(ip, ang, MOD_clm_ext, np);
                tmprb = assoc(ent_list, 10);
                tmprb->resval.rpoint[0] = np[0];
                tmprb->resval.rpoint[1] = np[1];
            }
            else
            {
                ang = ads_angle(sp, ip);

                ads_polar(ip, ang, MOD_clm_ext, np);
                tmprb = assoc(ent_list, 11);
                tmprb->resval.rpoint[0] = np[0];
                tmprb->resval.rpoint[1] = np[1];
            }
        }
    }

    ads_entmod(ent_list);
    ads_entmod(ent_list);

/*-------------------------------------------------------------------------------------//
 *  Old code

    if( ads_distance(intp, sp) < ads_distance(intp, ep) )     // start point 근처에서 교차한 경우
    {
        dist1 = ads_distance(ep, sp);
        dist2 = ads_distance(ep, intp) + MOD_clm_ext;

        if(dist1 < dist2)  // 길이를 늘려야 한다면  
        {
            if(dist1 < (dist2 - MOD_clm_ext)) // 교차점이 start point와 가까운 경우
            {
                ang = ads_angle(sp, intp);
            }
            else
                ang = ads_angle(ep, intp);
        }
        else
            ang = ads_angle(intp, sp);

        ads_polar(intp, ang, MOD_clm_ext, np);
        tmprb = assoc(ent_list, 10);
        tmprb->resval.rpoint[0] = np[0];
        tmprb->resval.rpoint[1] = np[1];
    }
    
    else        // end point 근처에서 교차한 경우
    {   
        dist1 = ads_distance(sp, ep);
        dist2 = ads_distance(sp, intp) + MOD_clm_ext;
        if(dist1 < dist2)
        {
            if(ads_distance(sp, ep) < ads_distance(sp, intp))
            {
                ang = ads_angle(ep, intp);
                ang = ads_angle(sp, intp);
            }
        }
        else
            ang = ads_angle(intp, ep);

        ads_polar(intp, ang, MOD_clm_ext, np);
        tmprb = assoc(ent_list, 11);
        tmprb->resval.rpoint[0] = np[0];
        tmprb->resval.rpoint[1] = np[1];
    }                                       
    ads_entmod(ent_list);
 
 *  To here...
 *-------------------------------------------------------------------------------------*/

} // end cfi_line()



void MOD_op()
{
    ads_real inp, d1;
    ads_point pt1, pt2, pt3, pt4, pt5, pt11;
    TCHAR syn[5];   
	Adesk::Int32 ls=0;
    TCHAR tmp[50];  
    int re;

    ads_menucmd(_T("s=x"));  
    ads_menucmd(_T("s=op-scale"));  
    
    //sprintf(tmp1, "%.2f", MOD_dw);
    //sprintf(tmp, "\n>> Enter openning width <%s> : ", tmp1);
	_stprintf(tmp, _T("\n열리는 폭 <%.2f>: "), MOD_dw);  
    re = ads_getreal(tmp, &inp);    //_MSGTable(363) 
    if(re == RTCAN || re == RTERROR)
    {
        cpads_reco();
        ads_retvoid();
        return;
    }
    else if(re == RTNORM)
    {
        MOD_dw = inp;
    }
    ads_menucmd(_T("s=g"));  
    if(MOD_dw <= 0.0)
    {
        //_MSGTable(398);
        //ads_printf( MsgBUF/*"Error : Openning width must be positive number. "*/);
		ads_printf(_T("\n<*ERROR*> 열리는 폭은 양수이어야만 합니다."));  
        pt1[0] = 0.0; pt1[1] = 0.0, pt1[2] = 0.0;
    }
    
    ads_initget(0,_T("Yes No"));  
    //re = ads_getkword("\n>> Sill line ? <Y>es/No : ", syn);
	re = ads_getkword(_T("\n문턱을 그릴까요 ? <Y>/N: "), syn);  
    if(re == RTCAN || re == RTERROR) 
    {
        cpads_reco();
        ads_retvoid();
        return;
    }
    else if(re != RTNORM)
        _tcscpy(syn, _T("Yes"));  
    
    while(1)
    {
        int rept;//, rept1;  //modified by iknow
        ads_point pt10;
        struct resbuf* ela;
        ads_point middle1, middle2;
        ads_name ss, line1, line2;

        set_var_int(_T("OSMODE"), 512);  
        //_MSGTable(587);
        //rept = ads_getpoint(NULL, MsgBUF/*"\n>> Pick base point[1.P] <*NEA*> : "*/, pt);
		rept = GetPoint(NULL, _T("\n기준점: "), pt1);  
        if(rept != RTNORM) {
            cpads_reco();
            ads_retvoid();
            return;
        }

        set_var_int(_T("OSMODE"), 128);  
        //_MSGTable(810);
        //re = ads_getpoint(pt1, MsgBUF/*"\n>> Touch opposite wall[3.P] <*PER*> : "*/, pt3);
		re = GetPoint(pt1, _T("\n벽체 두께: "), pt3);  
        if(re == RTNONE || re == RTCAN || re == RTERROR)
        {
            cpads_reco();
            ads_retvoid();
            return;
        }

        set_var_int(_T("OSMODE"), 512);  
        //_MSGTable(563);
        //re = ads_getpoint(pt1, MsgBUF/*"\n>> Openning direction <*NEA*> : "*/, pt2);
		re = GetPoint(pt1, _T("\n열리는 방향: "), pt2);  
        if(re == RTNONE || re == RTCAN || re == RTERROR)
        {
            cpads_reco();
            ads_retvoid();
            return;
        }

        set_var_int(_T("OSMODE"), 0);  
        set_var_int(_T("BLIPMODE"), 0);  

        ads_polar(pt3, ads_angle(pt1, pt2), MOD_dw, pt10);
        ads_polar(pt1, ads_angle(pt1, pt2), MOD_dw, pt11);
        
        d1 = ads_distance(pt1, pt11);
        ads_polar(pt3, ads_angle(pt1, pt2), (d1/9.9), pt4);
        ads_polar(pt1, ads_angle(pt1, pt2), (d1/1.1), pt5);
        
        re = ads_ssget(_T("C"), pt4, pt5, NULL, ss);  
        if(re == RTNORM)
        {
            if(_tcsicmp(MOD_cen_lay, _T("1")) == 0)  
                MOD_check_cen(&ss);
            
            ads_sslength(ss, &ls);
            if(ls != 0)
            {
                ads_name s, e;
                ads_ssget(NULL, pt1, NULL, NULL, s);
                ads_ssname(s, 0, e);
                ela = assoc(ads_entget(e), 8);
                ads_command(RTSTR, _T("-LAYER"), RTSTR, _T("s"), RTSTR, ela->resval.rstring, RTSTR, _T(""), RTNONE);  
                ads_command(RTSTR, _T("LINE"), RTPOINT, pt1, RTPOINT, pt3, RTSTR, _T(""), RTNONE);  
                ads_entlast(line1);
                ads_command(RTSTR, _T("COPY"), RTSTR, _T("L"), RTSTR, _T(""), RTPOINT, pt1, RTPOINT, pt11, RTNONE);  
                ads_entlast(line2);
                
                ads_polar(pt1, ads_angle(pt1, pt11), (MOD_dw / 2), middle1);
                ads_polar(pt3, ads_angle(pt3, pt10), (MOD_dw / 2), middle2);
                
                MOD_SelectionTrim(line1, line2, middle1, middle2); 
            }  // end if -ls
            ads_ssfree(ss);
        } // end if - ss
        else
        {
            //ads_printf("\n>> Entity not found.");
			ads_printf(_T("\n<*ERROR*> 엔티티가 선택되지 않았습니다."));  
            ads_ssfree(ss);
            break;
        }

        if(_tcsicmp(syn, _T("Yes")) == 0)  
        {
            setlayer(_T("C07"));  
            ads_command(RTSTR, _T("line"), RTPOINT, pt1, RTPOINT, pt11, RTSTR, _T(""), RTNONE);  
            ads_command(RTSTR, _T("copy"), RTSTR, _T("L"), RTSTR, _T(""), RTPOINT, pt1, RTPOINT, pt3, RTNONE);  
        }
    } // end while - pt1     
    cpads_reco();
    ads_retvoid();
} // end op()

void MOD_opl()
{
    ads_point p1, p2, p3, p4, p5;
    ads_real ang1, dis1;
    ads_name s1, s2;
	Adesk::Int32 len=0;

    while(1)
    {
        int re ;
		set_var_int(_T("OSMODE"), 32);  

        //_MSGTable(425);
        //re = ads_getpoint(NULL, MsgBUF/*"\n>> First intersection point[F.P] : "*/, p1);             
		re = GetPoint(NULL, _T("\n첫번째 교차점: "), p1);               
        if(re == RTNONE || re == RTCAN || re == RTERROR) 
        {
            cpads_reco();
            ads_retvoid();
            return;
        }
        else if(re != RTNORM)
            continue;

        if(MOD_chk_pt(p1))
        {
            while(1)
            {
                //_MSGTable(674);
                //re = ads_getpoint(NULL, MsgBUF/*"\n>> Second intersection point[S.P] : "*/, p2);
				re = GetPoint(NULL, _T("\n두번째 교차점: "), p2);  
                if(re == RTNORM)
                    break;
                else if(re == RTNONE || re == RTCAN || re == RTERROR)
                {
                    cpads_reco();
                    ads_retvoid();
                    return;
                }
            }

            if(MOD_chk_pt(p2))
            {
                ads_name ss;
                int re;

                ang1 = ads_angle(p1, p2);
                dis1 = ads_distance(p1, p2)/2;
                ads_polar(p1, ang1, dis1, p3);
                
                re = ads_ssget(NULL, p3, NULL, NULL, ss);
                if(re == RTNORM)
                {
                    ads_sslength(ss, &len);
                    ads_ssfree(ss);
                    if(len != 1)
                    {
                        dis1 = dis1/2;
                        ads_polar(p1, ang1, dis1, p3);
                    }

                    /*MOD_opl_point(p1);
                    p4[0] = MOD_opl_pnt[0];
                    p4[1] = MOD_opl_pnt[1];

                    MOD_opl_point(p2);
                    p5[0] = MOD_opl_pnt[0];
                    p5[1] = MOD_opl_pnt[1];
					*/
	                ads_polar(p1, ang1+DTR(90), 100, p4);
	                ads_polar(p2, ang1+DTR(90), 100, p5);

					set_var_int(_T("OSMODE"), 0);  
					
      //  ads_command(RTSTR, "line", RTPOINT, p4, RTPOINT, p5, RTSTR, "", RTNONE);
/*
                    ads_ssget("c", p1, p1, NULL, s1);
                    ads_ssget("c", p2, p2, NULL, s2);
                    ads_command(RTSTR, "trim", RTPICKS, s1, RTPICKS, s2, RTSTR, "", RTPOINT, p3, RTPOINT, p4,
                                RTPOINT, p5, RTSTR, "", RTNONE);
*/

                    ads_ssget(_T("c"), p3, p3, NULL, s1);  
                    ads_command(RTSTR, _T("trim"), RTPICKS, s1, RTSTR, _T(""), RTPOINT, p4,  
                                RTPOINT, p5, RTSTR, _T(""), RTNONE);  
                    ads_ssget(_T("c"), p1, p1, NULL, s1);  
                    ads_ssget(_T("c"), p2, p2, NULL, s2);  
                    ads_command(RTSTR, _T("trim"), RTPICKS, s1, RTPICKS, s2, RTSTR, _T(""), RTPOINT, p3, RTSTR, _T(""), RTNONE);  
                }// end ssget(p3)
            } // end if MOD_chk_pt(p2)
        } // end if MOD_chk_pt(p1)
    } // end while  
} // end opl()

// join to parallel line
void MOD_wc()
{
    ads_name ent1,ent2,ss;
    ads_point pnt1,pnt2, sp1, ep1, sp2,ep2,tpt,pt;
    ads_point base1,base2,base3,base4;
    ads_real ang,ang2;
    TCHAR lay1[20],lay2[20],ltype1[20],ltype2[20],baselay[20];  
    int re,ret,sel;
    struct resbuf *lay,*ltype;

    sel = 1;

    while(1)
    {
//      _MSGTable(430); // modified by iknow
//      re = ads_entsel(MsgBUF/*"\n>> First point[f.p] : "*/, ent1, pnt1);             
		re = EntSel(_T("\n>> First point[f.p] : "), ent1, pnt1);               
        if(re == RTNONE || re == RTCAN || re == RTERROR) 
        {
            cpads_reco();
            ads_retvoid();
            return;
        }
        else if(re == RTNORM)
        {
            if(_tcsicmp(MOD_cen_lay, _T("1")) == 0)  
            {

                ads_ssadd(NULL, NULL, ss);
                ads_ssadd(ent1, ss, ss);
                re = MOD_check_cen(&ss);
                if(re == kTrue)    // ss에서 CEN 이 delete된 경우
                {
                    //ads_printf("\n>> Except center line.");
                    continue;
                }        
            }

            if(_tcsicmp(assoc(ads_entget(ent1), 0)->resval.rstring, _T("LINE")) != 0)  
            {
                //_MSGTable(773);
                //ads_printf(MsgBUF/*"\n>> Sorry, this is not line entity!... "*/);
				ads_printf(_T("\n<*ERROR*> 선이 아닙니다."));	  				
                continue;
            }
            else
            {
                Cpoint(sp1,assoc(ads_entget(ent1), 10)->resval.rpoint);
                Cpoint(ep1,assoc(ads_entget(ent1), 11)->resval.rpoint);
                ltype = assoc(ads_entget(ent1), 6);
                if(ltype == NULL)
                    _tcscpy(ltype1,_T("bylayer"));  
                else
                    _tcscpy(ltype1,ltype->resval.rstring);  

                lay = assoc(ads_entget(ent1), 8);
                if(lay == NULL) 
                    _tcscpy(lay1,_T("bylayer"));  
                else 
                    _tcscpy(lay1,lay->resval.rstring);  
                
//              _MSGTable(678);  //modified by iknow
//              re = ads_entsel(MsgBUF/*"\n>> Second Point[S.P] : "*/, ent2, pnt2);
				re = EntSel(_T("\n>> Second Point[S.P] : "), ent2, pnt2);  
                if(re == RTNONE || re == RTCAN || re == RTERROR) 
                {
                    //ads_printf(_MSGTable(389));
					ads_printf(_T("\n<*ERROR*> 엔티티가 선택되지 않았습니다."));  
                    cpads_reco();
                    ads_retvoid();
                    return;
                }
                else if(re == RTNORM)
                {
                    if(_tcsicmp(MOD_cen_lay, _T("1")) == 0)  
                    {

                        ads_ssadd(NULL, NULL, ss);
                        ads_ssadd(ent2, ss, ss);
                        re = MOD_check_cen(&ss);
                        if(re == kTrue)    // ss에서 CEN 이 delete된 경우
                        {
                            //ads_printf("\n>> Except center line.");
                            continue;
                        }        
                    }

                    if(_tcsicmp(assoc(ads_entget(ent2), 0)->resval.rstring, _T("LINE")) != 0)  
                    {
                        //_MSGTable(773);
                        //ads_printf(MsgBUF/*"\n>> Sorry, this is not line entity!... "*/);
						ads_printf(_T("\n<*ERROR*> 엔티티가 선택되지 않았습니다."));	  						
                        continue;
                    }
                    else
                    {
                        Cpoint(sp2,assoc(ads_entget(ent2), 10)->resval.rpoint);
                        Cpoint(ep2,assoc(ads_entget(ent2), 11)->resval.rpoint);
                        ltype = assoc(ads_entget(ent2), 6);
                        if(ltype == NULL)
                            _tcscpy(ltype2,_T("bylayer"));  
                        else
                            _tcscpy(ltype2,ltype->resval.rstring);

                        lay = assoc(ads_entget(ent2), 8);
                        if(lay == NULL) 
                            _tcscpy(lay2,_T("bylayer"));  
                        else 
                            _tcscpy(lay2,lay->resval.rstring);  
                
                        // 1. 
                        ret = ads_inters(sp1,ep1,sp2,ep2,0,pt);
                        if(ret == RTNORM ||  ret == RTCAN)
                        {
                            //ads_printf("\n >> The entity is not parallel to the other one.");
							ads_printf(_T("\n<*ERROR*> 두개의 엔티티가 서로 평행하지 않습니다."));  
                            cpads_reco();
                            ads_retvoid();
                            return;
                        }

                        // 1.5.
                        if(ads_angle(sp1,ep1) != ads_angle(sp2,ep2))
                        {
                            Cpoint(tpt,sp2);
                            Cpoint(sp2,ep2);
                            Cpoint(ep2,tpt);
                        }

                        // 2.
                        if(ads_distance(pnt1,sp1) > ads_distance(pnt1,ep1))
                        {
                            Cpoint(base1,sp1);
                            Cpoint(base2,ep1);
                            sel = 1;
                        }
                        else
                        {
                            Cpoint(base1,ep1);
                            Cpoint(base2,sp1);
                            sel = 2;
                        }

                        // 3.
                        if(sel == 1)
                        {
                            Cpoint(base4,sp2);
                        }
                        else
                        {
                            Cpoint(base4,ep2);
                        }
                        
                        // 4.
                        ang = ads_angle(sp1,ep1)+DTR(90);
                        ads_polar(base2,ang,100000,tpt);

                        ang2 = ads_angle(sp2,ep2);
                        ads_polar(sp2,ang2,1000000,ep2);
                        ads_polar(ep2,ang2+DTR(180),2000000,sp2);

                        ret = ads_inters(base2,tpt,sp2,ep2,1,pt);
                        if(ret != RTNORM)
                        {
                            ang = ads_angle(sp1,ep1)+DTR(270);
                            ads_polar(base2,ang,100000,tpt);
                            ret = ads_inters(base2,tpt,sp2,ep2,1,pt);
                            if(ret != RTNORM)
                            {
                                cpads_reco();
                                ads_retvoid();
                                return;
                            }
                        }
                        
                        ads_polar(base2,ang,ads_distance(base2,pt),base3);

                        // 5.
                        ads_entdel(ent1);
                        ads_entdel(ent2);

                        ads_getvar(_T("CLAYER"), &cu_ola);  
                        _tcscpy(baselay,cu_ola.resval.rstring);  

                        Make_Clayer(lay1);
                        ads_command(RTSTR,_T("linetype"),RTSTR,_T("s"),RTSTR,ltype1,RTSTR,_T(""),0);  
                        ads_command(RTSTR, _T("line"), RTPOINT, base1, RTPOINT, base2, RTSTR, _T(""), RTNONE);  
                        ads_command(RTSTR, _T("line"), RTPOINT, base2, RTPOINT, base3, RTSTR, _T(""), RTNONE);  

                        Make_Clayer(lay2);
                        ads_command(RTSTR,_T("linetype"),RTSTR,_T("s"),RTSTR,ltype2,RTSTR,_T(""),0);  
                        ads_command(RTSTR, _T("line"), RTPOINT, base3, RTPOINT, base4, RTSTR, _T(""), RTNONE);  
                        
                        Make_Clayer(baselay);
                    }
                }
            }
        }
    }
}

Boolean MOD_check_cen(ads_name* ss)
{
	Adesk::Int32 len = 0;
    TCHAR L[20];   
    struct resbuf* LL; 
    Boolean status = kFalse;
    ads_name k;
    int i;

    //char* tmp = Check_Layer("C01");
	TCHAR chktmp[12];  
	Check_Layer(_T("C01"), chktmp);	// modified by lado   

    if(_tcsicmp(chktmp, _T("")) == 0)    
    {
        return kFalse;       // CEN layer does not exist
    }

    _tcscpy(L, chktmp);     // CEN layer;   
    
    ads_sslength(*ss, &len);
    
    for(i=0; i<len; i++)
    {
        ads_ssname(*ss, i, k);
        LL = assoc(ads_entget(k), 8);   
        if(_tcsicmp(LL->resval.rstring, L) == 0)     // CEN layer is not apply             
        {
            ads_ssdel(k, *ss);
            status = kTrue;     
            if(ads_sslength(*ss,&len)!=RTNORM) return 0;
            i--;
            continue;
        }
    }

    return status;
} // end MOD_check_cen

int MOD_chk_pt(ads_point pt)
{
    ads_name ptsel;
    int flag = 0;
	Adesk::Int32 len=0;

    ads_ssget(_T("c"), pt, pt, NULL, ptsel);  
    if(_tcsicmp(MOD_cen_lay, _T("1")) == 0)  
         MOD_check_cen(&ptsel);
    if(ptsel)
    {    
        ads_sslength(ptsel, &len);
        if(len > 1)
            flag = 1;
        else
        {
            //_MSGTable(399);
            //ads_printf(MsgBUF/*"\n>> Error : Pick intersect point only..."*/);  
			ads_printf(_T("\n<*ERROR*> 교차점을 선택하세요."));   
            flag = 0;
        }    
    } //end if - ptsel
    else
    {
        //_MSGTable(399);
        //ads_printf(MsgBUF/*"\n>> Error : Pick intersect point only..."*/);  
		ads_printf(_T("\n<*ERROR*> 교차점을 선택하세요."));   
    }
    
    ads_ssfree(ptsel);
    return flag;
} // end MOD_chk_pt()

void MOD_opl_point(ads_point pt1)
{
    ads_name ss1;
    struct resbuf* LL1, *rpoint, *opoint;
    ads_point pt;
    ads_real an1, an2;
    ads_real di1, di2;
    ads_real ang;
    ads_name en;
    
    pt[0] = pt1[0];
    pt[1] = pt1[1];

    ads_ssget(_T("c"), pt, pt, NULL, ss1);         

    ads_ssname(ss1, 0, en); 
    LL1 = ads_entget(en);
    rpoint = assoc(LL1, 10);
    opoint = assoc(LL1, 11);

    an1 = ads_angle(rpoint->resval.rpoint, opoint->resval.rpoint);
    an2 = ads_angle(opoint->resval.rpoint, rpoint->resval.rpoint);

    ads_ssname(ss1, 1, en);
    LL1 = ads_entget(en);
    rpoint = assoc(LL1, 10);
    opoint = assoc(LL1, 11);

    di1 = ads_distance(rpoint->resval.rpoint, pt);
    di2 = ads_distance(opoint->resval.rpoint, pt);
    if(di1 < di2)
        ang = ads_angle(pt, rpoint->resval.rpoint);
    else
        ang = ads_angle(pt, opoint->resval.rpoint);
    
    ads_polar(pt, ang, 1.0, MOD_opl_pnt);
}


/*--------------------------MOD CallBack Function----------------------------*/
static void CALLB MOD_com1(ads_callback_packet* cpkt)
{
    ads_mode_tile(cpkt->dialog, MOD_motool_key, 4);
     _tcscpy(MOD_motool_key, _T("cor"));    
    ads_mode_tile(cpkt->dialog, MOD_motool_key, 4);
    ads_done_dialog(cpkt->dialog, 2);    //status == 2 whose meaning depend on application    
    chk_Slide = 0;   ////Hadez
}

/*----------------------------------------------------------------------------*/
static void CALLB MOD_com2(ads_callback_packet* cpkt)
{
    ads_mode_tile(cpkt->dialog, MOD_motool_key, 4);
     _tcscpy(MOD_motool_key, _T("bx"));    
    ads_mode_tile(cpkt->dialog, MOD_motool_key, 4);
    ads_done_dialog(cpkt->dialog, 2);    //status == 2 whose meaning depend on application    
    chk_Slide = 1;   ////Hadez
}

/*----------------------------------------------------------------------------*/
static void CALLB MOD_com3(ads_callback_packet* cpkt)
{
    ads_mode_tile(cpkt->dialog, MOD_motool_key, 4);
     _tcscpy(MOD_motool_key, _T("bx2"));    
    ads_mode_tile(cpkt->dialog, MOD_motool_key, 4);
    ads_done_dialog(cpkt->dialog, 2);    //status == 2 whose meaning depend on application    
    chk_Slide = 2;   ////Hadez
}

/*----------------------------------------------------------------------------*/
static void CALLB MOD_com4(ads_callback_packet* cpkt)
{
    ads_mode_tile(cpkt->dialog, MOD_motool_key, 4);
     _tcscpy(MOD_motool_key, _T("int"));    
    ads_mode_tile(cpkt->dialog, MOD_motool_key, 4);
    ads_done_dialog(cpkt->dialog, 2);    //status == 2 whose meaning depend on application    
    chk_Slide = 3;   ////Hadez
}

/*----------------------------------------------------------------------------*/
static void CALLB MOD_com5(ads_callback_packet* cpkt)
{
    ads_mode_tile(cpkt->dialog, MOD_motool_key, 4);
     _tcscpy(MOD_motool_key, _T("tee"));    
    ads_mode_tile(cpkt->dialog, MOD_motool_key, 4);
    ads_done_dialog(cpkt->dialog, 2);    //status == 2 whose meaning depend on application    
    chk_Slide = 4;   ////Hadez
}

/*----------------------------------------------------------------------------*/
static void CALLB MOD_com6(ads_callback_packet* cpkt)
{
    ads_mode_tile(cpkt->dialog, MOD_motool_key, 4);
     _tcscpy(MOD_motool_key, _T("opl"));    
    ads_mode_tile(cpkt->dialog, MOD_motool_key, 4);
    ads_done_dialog(cpkt->dialog, 2);    //status == 2 whose meaning depend on application    
    chk_Slide = 5;   ////Hadez
}

/*----------------------------------------------------------------------------*/
static void CALLB MOD_com7(ads_callback_packet* cpkt)
{
    ads_mode_tile(cpkt->dialog, MOD_motool_key, 4);
     _tcscpy(MOD_motool_key, _T("fo"));    
    ads_mode_tile(cpkt->dialog, MOD_motool_key, 4);
    ads_done_dialog(cpkt->dialog, 2);    //status == 2 whose meaning depend on application    
    chk_Slide = 6;   ////Hadez
}

/*----------------------------------------------------------------------------*/
static void CALLB MOD_com8(ads_callback_packet* cpkt)
{
    ads_mode_tile(cpkt->dialog, MOD_motool_key, 4);
     _tcscpy(MOD_motool_key, _T("op"));    
    ads_mode_tile(cpkt->dialog, MOD_motool_key, 4);
    ads_done_dialog(cpkt->dialog, 2);    //status == 2 whose meaning depend on application    
    chk_Slide = 7;   ////Hadez
}

/*----------------------------------------------------------------------------*/
static void CALLB MOD_com9(ads_callback_packet* cpkt)
{
    ads_mode_tile(cpkt->dialog, MOD_motool_key, 4);
     _tcscpy(MOD_motool_key, _T("wc"));    
    ads_mode_tile(cpkt->dialog, MOD_motool_key, 4);
    ads_done_dialog(cpkt->dialog, 2);    //status == 2 whose meaning depend on application    
    chk_Slide = 8;   ////Hadez
}

/*----------------------------------------------------------------------------*/
static void CALLB MOD_set_cen_lay(ads_callback_packet* cpkt) 
{
	if (cpkt->value == NULL || cpkt->value[0] == EOS) return;

    if(_tcsicmp(MOD_cen_lay, _T("1")) == 0)  
        _tcscpy(MOD_cen_lay, _T("0"));   
    else 
        _tcscpy(MOD_cen_lay, _T("1"));  
    
    chk_ChkBt = 1;    ////Hadez

}

/*----------------------------------------------------------------------------*/
static void CALLB MOD_accept_OK(ads_callback_packet *cpkt)
{
    ads_done_dialog(cpkt->dialog, 2);  // status >= DLGSTATUS whose meaning depends on application.
}

/* Trim selected entity by PARK CHONG SUK  please take me----------------------*/
void MOD_SelectionTrim(ads_name line1, ads_name line2, ads_point middle1, ads_point middle2)
{
	Adesk::Int32 len = 0; long j = 0;  // absolutely 
    ads_point wallPt1, wallPt2, inter[10];
    ads_name sel_trim_obj, NAME;
    int pcsj;
//-- by iknow... 2003.05.30 --//
    TCHAR* layername, tmp[16];  
//  char* layername, *tmp = '\0';

    ads_name_clear(sel_trim_obj);
    ads_name_clear(NAME);

    for ( pcsj = 0; pcsj < 10; pcsj++)
    {
        inter[pcsj][0] = 0; inter[pcsj][1] = 0; inter[pcsj][2] = 0;  
    }

    ads_ssadd(NULL, NULL, sel_trim_obj);

    ads_ssget(_T("c"), middle1, middle2, NULL, sel_trim_obj);  
    ads_sslength(sel_trim_obj, &len);
    
    // check entity to trim. _If there are no entity, function skips trim.
    if ( len == 0 )
    {
        return;
    }
    for(j = 0; j < len ; j++)
    {
        ads_ssname(sel_trim_obj, j, NAME);

        if(_tcsicmp(MOD_cen_lay, _T("1")) == 0)  
        {               
            layername = assoc(ads_entget(NAME), 8)->resval.rstring;
            //tmp = Check_Layer("C01");
			Check_Layer(_T("C01"), tmp);	// modified by lado		    	
			if(_tcsicmp(layername, tmp) == 0)  {   
                continue;
            }
        }
        ads_point_set(assoc(ads_entget(NAME), 10)->resval.rpoint, wallPt1);
        ads_point_set(assoc(ads_entget(NAME), 11)->resval.rpoint, wallPt2);

        // get intersection point
        ads_inters(wallPt1, wallPt2, middle1, middle2, 0, inter[j]);

    }   // for loop

    for ( pcsj = j; pcsj < 10; ++pcsj)
    {
        inter[pcsj][0] = 0; inter[pcsj][1] = 0; inter[pcsj][2] = 0;  
    }            
    // command prompt

//-- by iknow... 2003.05.30 --// 하나씩 안 잘리고 남는 에러 발생, 낱개로 분리.
	for (int i=0;i<j;i++)	{
		ads_command(RTSTR, _T("trim"), RTENAME, line1, RTENAME, line2, RTSTR, _T(""), RTPOINT, inter[i], RTSTR, _T(""),RTNONE);   
	}
//    ads_command(RTSTR, "trim", RTENAME, line1, RTENAME, line2, RTSTR, "", RTPOINT, inter[0], RTPOINT, inter[1], 
//                RTPOINT, inter[2], RTPOINT, inter[3], RTPOINT, inter[4], RTPOINT, inter[5], 
//                RTPOINT, inter[6],  RTPOINT, inter[7], RTPOINT, inter[8], RTPOINT, inter[9], RTSTR, "",RTNONE);	
}



