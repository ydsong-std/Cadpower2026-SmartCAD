#include "stdafx.h"
/*----- Header file define -----*/
//#include "header.h" // blocked by lado
#include "adslib.h" // added by lado
#include "adsdlg.h" // added by lado


//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpVersion.h" // added by lado
//#include "common.h"
//#include "CPMacro.h"
//#include "cvar.h"
//#include "swlock.h"

#include "led.h"



short pcolor;
struct resbuf *rbp,*rbp1;
void dimheadset(ads_hdlg HDLG,TCHAR *k_style);	// added by iknow.  


//-- by iknow... 2007.3.23 --// 동작시 오스냅 일시 해제 방지, 텍스트 정상 위치 입력
void cpads_init_led()
{
	ads_getvar(_T("OSMODE"),    &cu_osm);

    ads_getvar(_T("CECOLOR"),   &cu_oco);
	set_var_int(_T("CECOLOR"), 256);

	ads_getvar(_T("PLINEWID"),  &cu_pwid);
	set_var_real(_T("PLINEWID"),0);

	ads_getvar(_T("CLAYER"),    &cu_ola);
	ads_getvar(_T("ORTHOMODE"), &cu_oor);

	set_var_int(_T("CMDECHO"), 0);
}

void cpads_reco_led()
{
	ads_setvar(_T("OSMODE"),    &cu_osm);

    ads_setvar(_T("CECOLOR"),   &cu_oco);
	ads_setvar(_T("PLINEWID"),  &cu_pwid);

	ads_setvar(_T("CLAYER"),    &cu_ola);
	ads_setvar(_T("ORTHOMODE"), &cu_oor);

	set_var_int(_T("CMDECHO"), 1);	
}

/***********************    COMMAND C:test  START ***********************/
void LED(void)
{
    ads_printf(_T("\n>> Leader Draw"));  

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}

    TCHAR leader_tmp[20]=_T("\0"), led_sel_tmp[20]=_T("\0");  
    int i;
    short tmpcolor;

	cpads_init_led();	//-- by iknow... 2007.3.23 --// 동작시 오스냅 일시 해제 방지, 텍스트 정상 위치 입력

	int dynMode = xacGetVarInt(_T("DYNMODE")); 
	xacSetVarInt(_T("DYNMODE"), 3);

	if(_tcscmp(led_layer,_T("\0"))==0) // by ryu
	{
		TCHAR temp_led_layer[20]=_T("");
		if(!Check_Layer(_T("C22"), temp_led_layer))
		{
			set_var_int(_T("CMDECHO"),0); 
			setlayer(_T("C22"), temp_led_layer);
			set_var_int(_T("CMDECHO"),1);
		}
		_tcscpy(led_layer, temp_led_layer);
	}	

	if(_tcscmp(let_layer,_T("\0"))==0) // by ryu
	{
		TCHAR temp_let_layer[20]=_T("");
		if(!Check_Layer(_T("C17"), temp_let_layer))
		{
			set_var_int(_T("CMDECHO"),0); 
			setlayer(_T("C17"), temp_let_layer);
			set_var_int(_T("CMDECHO"),1);
		}

		_tcscpy(let_layer, temp_let_layer);
	}

	// if(_tcsicmp(led_layer,_T("\0")) == 0)  
	//   //strcpy(led_layer,setlayer("C22"));
	//setlayer(_T("C22"), led_layer);	// modify by lado    

	// if(_tcsicmp(let_layer,_T("\0")) == 0)  
	//   //strcpy(let_layer,setlayer("C17"));
	//setlayer(_T("C17"), let_layer);	// modify by lado  

    ads_getvar(_T("DIMTXT"), &dim_txt);   
//    itoa((int)cu_dsc.resval.rreal, led_mark_size, 10); // blocked by lado

	dclID = 0;
	ledhdlg = NULL;
	
    LTL_ACT = 0;
	TCHAR str[_MAX_PATH]=_T("\0");
	SearchDCLPath(_T("LEADER.DCL"), str);  
	if (ads_load_dialog(str, &dclID) == RTNORM) { 		// modify by iknow - 2003/01/07	
//	if (ads_load_dialog(SearchDCLPath("LEADER.DCL"),  &dclID) == RTNORM) {
        if  (ads_new_dialog(_T("leader"), dclID, (CLIENTFUNC)0, &ledhdlg)  != RTNORM) {   
            ads_unload_dialog(dclID);	
            cpads_reco_led();	//-- by iknow... 2007.3.23 --// 동작시 오스냅 일시 해제 방지, 텍스트 정상 위치 입력
			ads_retvoid();
            return;
        }
    }
	
    for (i= 1; i < 10; i++) 
	{	 
        _stprintf(leader_tmp, _T("%d"), i);	  	
        _stprintf(led_sel_tmp, _T("CADP2(lel0%d)"), i);   
		
        c_sld_image(ledhdlg, leader_tmp, led_sel_tmp);
    }
	
    ads_set_tile(ledhdlg,_T("lea_tex_size"),led_txt_size);   
    ads_set_tile(ledhdlg,_T("lea_mak_size"),led_mark_size);   
    ads_set_tile(ledhdlg,_T("led_angle"),led_angle);   
    ads_set_tile(ledhdlg,_T("lea_line_angle"),led_line_angle);   
    ads_set_tile(ledhdlg,_T("lea_line_length"),led_line_length);   
    
	switch (angle_mode) 
	{
        case 1 : ads_set_tile(ledhdlg,_T("free_angle"),   _T("1"));  
                ads_mode_tile(ledhdlg,_T("lea_line_angle"),  MODE_DISABLE);  
                 break;
        case 2 : ads_set_tile(ledhdlg,_T("fix_angle"),    _T("1"));  
                ads_mode_tile(ledhdlg,_T("lea_line_angle"),  MODE_ENABLE);  
                 break;
        default : break;
    }
    dimheadset(ledhdlg,_T("t_style"));  
    ads_set_tile(ledhdlg,_T("t_style"),LED_STNO);  
    if (lead_mode < 4) 
	{
        ads_mode_tile(ledhdlg, _T("fix_angle"),   MODE_ENABLE);  
        ads_mode_tile(ledhdlg, _T("lfix_length"), MODE_ENABLE);  
    }
    else 
	{
        ads_mode_tile(ledhdlg, _T("fix_angle"),   MODE_DISABLE); 
        ads_mode_tile(ledhdlg, _T("lfix_length"), MODE_DISABLE); 
        ads_mode_tile(ledhdlg,_T("lea_line_angle"),  MODE_DISABLE); 
        ads_mode_tile(ledhdlg,_T("lea_line_length"),  MODE_DISABLE); 
        ads_set_tile(ledhdlg,_T("free_angle"),     _T("1")); 
        ads_set_tile(ledhdlg,_T("lfree_length"),   _T("1")); 
    }
	
    switch (length_mode) 
	{
        case 1 : ads_set_tile(ledhdlg,_T("lfree_length"),   _T("1")); 
                ads_mode_tile(ledhdlg,_T("lea_line_length"),  MODE_DISABLE); 
                 break;
        case 2 : ads_set_tile(ledhdlg,_T("lfix_length"),    _T("1")); 
                ads_mode_tile(ledhdlg,_T("lea_line_length"),  MODE_ENABLE); 
                 break;
        default : break;
    }
    sld_sprintf();

    if ( 5 < lead_mode) {
//	added by iknow
		c_sld_image(ledhdlg, _T("1"), _T("")); 
		c_sld_image(ledhdlg, _T("2"), _T("")); 
		c_sld_image(ledhdlg, _T("3"), _T("")); 
		ads_mode_tile(ledhdlg,_T("1"),  MODE_DISABLE); 
		ads_mode_tile(ledhdlg,_T("2"),  MODE_DISABLE); 
		ads_mode_tile(ledhdlg,_T("3"),  MODE_DISABLE); 

//        if (0 < leader_mode < 4) 
//		{
//            ;//ads_mode_tile(ledhdlg,"4", MODE_SETFOCUS);
//        }
	}
    
     ads_set_tile(ledhdlg, _T("s_name2"), led_layer); 
     ads_set_tile(ledhdlg, _T("t_name2"), let_layer); 

     tmpcolor = led_color;
     if(led_color == 256)
     {
        if ((rbp=ads_tblsearch(_T("LAYER"), led_layer, 0)) == NULL) 
		{	setlayer(_T("C22"));	} 
		
        rbp1=assoc(rbp,COLORNUM_GC);
//-- by iknow... 2006.6.28 --//  빈번한 다운의 원인인가?
		if (rbp1!=NULL)
			pcolor=rbp1->resval.rint;
		else
			pcolor=256;
        tmpcolor = pcolor;
     }
     col_settile (ledhdlg, tmpcolor, _T("sl_image"), _T("sl_text")); 
     if(led_color == 256)
        ads_set_tile(ledhdlg, _T("sl_text"), _T("BYLAYER")); 

     tmpcolor = let_color;
     if(let_color == 256)
     {
        if ((rbp=ads_tblsearch(_T("LAYER"), let_layer, 0)) == NULL) 
		{	setlayer(_T("C17"));	} 
        rbp1=assoc(rbp,COLORNUM_GC);
//-- by iknow... 2006.6.28 --//  빈번한 다운의 원인인가?
		if (rbp1!=NULL)
			pcolor=rbp1->resval.rint;
		else
			pcolor=256;
        tmpcolor = pcolor;
     }
     col_settile (ledhdlg, tmpcolor, _T("tl_image"), _T("tl_text")); 
     if(let_color == 256)
        ads_set_tile(ledhdlg, _T("tl_text"), _T("BYLAYER")); 
	
    ads_action_tile(ledhdlg, _T("led_angle"), (CLIENTFUNC)LED_AngleInput); 
    ads_action_tile(ledhdlg, _T("lea_tex_size"), (CLIENTFUNC)txt_height); 
    ads_action_tile(ledhdlg, _T("lea_mak_size"), (CLIENTFUNC)mark_size); 
    ads_action_tile(ledhdlg, _T("t_style"),      (CLIENTFUNC)txt_style); 
    ads_action_tile(ledhdlg, _T("leader_type"),  (CLIENTFUNC)leader_type); 
    ads_action_tile(ledhdlg, _T("free_angle"),     (CLIENTFUNC)free_ang); 
    ads_action_tile(ledhdlg, _T("fix_angle"),      (CLIENTFUNC)fix_ang); 
    ads_action_tile(ledhdlg, _T("lea_line_angle"),(CLIENTFUNC)lea_line_angle); 
    ads_action_tile(ledhdlg, _T("lfree_length"), (CLIENTFUNC)free_length); 
    ads_action_tile(ledhdlg, _T("lfix_length"),  (CLIENTFUNC)fix_length); 
    ads_action_tile(ledhdlg, _T("lea_line_length"),(CLIENTFUNC)lea_line_length); 
    ads_action_tile(ledhdlg, _T("1"),      (CLIENTFUNC)led_ic); 
    ads_action_tile(ledhdlg, _T("2"),      (CLIENTFUNC)led_ic); 
    ads_action_tile(ledhdlg, _T("3"),      (CLIENTFUNC)led_ic); 
    ads_action_tile(ledhdlg, _T("4"),      (CLIENTFUNC)led_ic); 
    ads_action_tile(ledhdlg, _T("5"),      (CLIENTFUNC)led_ic); 
    ads_action_tile(ledhdlg, _T("6"),      (CLIENTFUNC)led_ic); 
    ads_action_tile(ledhdlg, _T("7"),      (CLIENTFUNC)led_ic); 
    ads_action_tile(ledhdlg, _T("8"),      (CLIENTFUNC)led_ic); 
    ads_action_tile(ledhdlg, _T("9"),      (CLIENTFUNC)led_ic); 
    ads_action_tile(ledhdlg, _T("s_name1"),       (CLIENTFUNC)s_name1); 
    ads_action_tile(ledhdlg, _T("t_name1"),       (CLIENTFUNC)t_name1); 
    ads_action_tile(ledhdlg, _T("sl_image"),       (CLIENTFUNC)sl_image); 
    ads_action_tile(ledhdlg, _T("tl_image"),       (CLIENTFUNC)tl_image); 
//	
    ads_start_dialog(ledhdlg, &status);
    ads_unload_dialog(dclID);
	
    if (status == 1) {
    //    ads_command(RTSTR, "_.dim",
    //    RTSTR, "_style", RTSTR, _LED_TSTYLE,
    //    RTSTR, "_exit",
    //    RTNONE); // blocked by lado
        draw_dir_point1();
    }
    cpads_reco_led();	//-- by iknow... 2007.3.23 --// 동작시 오스냅 일시 해제 방지, 텍스트 정상 위치 입력
    ads_retvoid();

	xacSetVarInt(_T("DYNMODE"), dynMode);
}


/********************    VOID CALLB ????(CPKT)    ************/
void CALLB LED_AngleInput(ads_callback_packet *cpkt) {
    _stprintf(led_angle, _T("%s\0"), cpkt->value); 
}

void CALLB txt_height(ads_callback_packet *cpkt) {
    _tcscpy(led_txt_size, cpkt->value); 
}

void CALLB mark_size(ads_callback_packet *cpkt) {
    _tcscpy(led_mark_size, cpkt->value); 
}

void CALLB txt_style(ads_callback_packet *cpkt)
{
    unsigned short NO;

    NO = (unsigned short)_ttoi(cpkt->value); 
    _tcscpy(_LED_TSTYLE, STYArray[NO].StyleName);  
    _itot(NO, LED_STNO,10); 
}

void CALLB leader_type(ads_callback_packet *cpkt)

{
	ledhdlg1 = NULL;
    TCHAR lead_mode_tmp[30]=_T("\0"), tmp_name[30]=_T("\0"); 

    if  (ads_new_dialog(_T("led_select"), dclID, (CLIENTFUNC)0, &ledhdlg1)  == RTNORM) { 
    }
    _stprintf(lead_mode_tmp, _T("%d"),lead_mode);
    //ads_mode_tile(ledhdlg1, lead_mode_tmp,    MODE_SETFOCUS);
    _stprintf(tmp_name,_T("CADP2(leos0%d)"), leader_mode); 
   c_sld_image(ledhdlg1, _T("1"), tmp_name); 
    _stprintf(tmp_name,_T("CADP2(leom0%d)"), leader_mode); 
   c_sld_image(ledhdlg1, _T("2"), tmp_name); 
    _stprintf(tmp_name,_T("CADP2(leon0%d)"), leader_mode); 
   c_sld_image(ledhdlg1, _T("3"), tmp_name); 
	_stprintf(tmp_name,_T("CADP2(leas0%d)"), leader_mode); 
   c_sld_image(ledhdlg1, _T("4"), tmp_name); 
   _stprintf(tmp_name,_T("CADP2(less0%d)"), leader_mode); 
   c_sld_image(ledhdlg1, _T("5"), tmp_name); 
   if(leader_mode <= 3)
	   _tcscpy(tmp_name,_T("CADP2(lems04)")); 
   else
	   _stprintf(tmp_name,_T("CADP2(lems0%d)"), leader_mode); 
   c_sld_image(ledhdlg1, _T("6"), tmp_name); 
   if(leader_mode <= 3)
	   _tcscpy(tmp_name,_T("CADP2(lemm04)")); 
   else
	   _stprintf(tmp_name,_T("CADP2(lemm0%d)"), leader_mode); 
   c_sld_image(ledhdlg1, _T("7"), tmp_name); 

    ads_action_tile(ledhdlg1, _T("1"),    (CLIENTFUNC)led_ic1); 
    ads_action_tile(ledhdlg1, _T("2"),    (CLIENTFUNC)led_ic1); 
    ads_action_tile(ledhdlg1, _T("3"),    (CLIENTFUNC)led_ic1); 
    ads_action_tile(ledhdlg1, _T("4"),    (CLIENTFUNC)led_ic1); 
    ads_action_tile(ledhdlg1, _T("5"),    (CLIENTFUNC)led_ic1); 
    ads_action_tile(ledhdlg1, _T("6"),    (CLIENTFUNC)led_ic1); 
    ads_action_tile(ledhdlg1, _T("7"),    (CLIENTFUNC)led_ic1); 
	
    ads_start_dialog(ledhdlg1, &status);
//modified by iknow
/*
    if (lead_mode < 4) {
        ads_mode_tile(ledhdlg, "fix_angle",       MODE_ENABLE);
        ads_mode_tile(ledhdlg, "lfix_length",     MODE_ENABLE);
		ads_mode_tile(ledhdlg,"1", MODE_ENABLE);
		ads_mode_tile(ledhdlg,"2", MODE_ENABLE);
		ads_mode_tile(ledhdlg,"3", MODE_ENABLE);
//        if (0 < leader_mode < 4) {
//            ;//ads_mode_tile(ledhdlg,"4", MODE_SETFOCUS);
//        }
    }
    else {
        ads_mode_tile(ledhdlg, "fix_angle",       MODE_DISABLE);
        ads_mode_tile(ledhdlg, "lfix_length",     MODE_DISABLE);
        ads_mode_tile(ledhdlg,"lea_line_angle",   MODE_DISABLE);
        ads_mode_tile(ledhdlg,"lea_line_length",  MODE_DISABLE);
        if (lead_mode > 5) {
        ads_mode_tile(ledhdlg,"1", MODE_DISABLE);
        ads_mode_tile(ledhdlg,"2", MODE_DISABLE);
        ads_mode_tile(ledhdlg,"3", MODE_DISABLE);
//            if (0 < leader_mode < 4) {
//                ;//(ledhdlg,"4", MODE_SETFOCUS);
//            }
        }
        ads_set_tile(ledhdlg,"free_angle",     "1");
        ads_set_tile(ledhdlg,"lfree_length",   "1");
    }
*/
    if (lead_mode < 4) {
        ads_mode_tile(ledhdlg, _T("fix_angle"),       MODE_ENABLE); 
        ads_mode_tile(ledhdlg, _T("lfix_length"),     MODE_ENABLE); 
    }
    else {
        ads_mode_tile(ledhdlg, _T("fix_angle"),       MODE_DISABLE); 
        ads_mode_tile(ledhdlg, _T("lfix_length"),     MODE_DISABLE); 
        ads_mode_tile(ledhdlg,_T("lea_line_angle"),   MODE_DISABLE); 
        ads_mode_tile(ledhdlg,_T("lea_line_length"),  MODE_DISABLE); 
        ads_set_tile(ledhdlg,_T("free_angle"),     _T("1")); 
        ads_set_tile(ledhdlg,_T("lfree_length"),   _T("1")); 
    }
//	added by iknow
    if (lead_mode > 5) {
		c_sld_image(ledhdlg, _T("1"), _T("")); 
		c_sld_image(ledhdlg, _T("2"), _T("")); 
		c_sld_image(ledhdlg, _T("3"), _T("")); 
		ads_mode_tile(ledhdlg,_T("1"), MODE_DISABLE); 
		ads_mode_tile(ledhdlg,_T("2"), MODE_DISABLE); 
		ads_mode_tile(ledhdlg,_T("3"), MODE_DISABLE); 
	}
	else {
		c_sld_image(ledhdlg, _T("1"), _T("CADP2(lel01)")); 
		c_sld_image(ledhdlg, _T("2"), _T("CADP2(lel02)")); 
		c_sld_image(ledhdlg, _T("3"), _T("CADP2(lel03)")); 
		ads_mode_tile(ledhdlg,_T("1"), MODE_ENABLE); 
		ads_mode_tile(ledhdlg,_T("2"), MODE_ENABLE); 
		ads_mode_tile(ledhdlg,_T("3"), MODE_ENABLE); 
	}

    if (cpkt->reason == 4) {
        ads_done_dialog(ledhdlg1, DLGOK);
    }
    sld_sprintf();
}
void CALLB free_ang()
{
    angle_mode = 1;
   ads_mode_tile(ledhdlg,_T("lea_line_angle"),  MODE_DISABLE); 
}
void CALLB fix_ang()
{
    angle_mode = 2;
   ads_mode_tile(ledhdlg,_T("lea_line_angle"),  MODE_ENABLE); 
}
void CALLB lea_line_angle(ads_callback_packet *cpkt)

{
    _tcscpy(led_line_angle, cpkt->value); 
}
void CALLB free_length()
{
    length_mode = 1;
   ads_mode_tile(ledhdlg,_T("lea_line_length"),  MODE_DISABLE); 
}
void CALLB fix_length()
{
    length_mode = 2;
   ads_mode_tile(ledhdlg,_T("lea_line_length"),  MODE_ENABLE); 
}
void CALLB lea_line_length(ads_callback_packet *cpkt)

{
    _tcscpy(led_line_length, cpkt->value); 
}
/***************************************************************/
void   CALLB  led_ic (ads_callback_packet  *cpkt)
{
    TCHAR led_i[TILE_STR_LIMIT]; 
    ads_get_attr_string(cpkt->tile, _T("key"), led_i, TILE_STR_LIMIT); 
    leader_mode = _ttoi(led_i); 
	sld_sprintf();
}
void CALLB s_name1(ads_callback_packet *cpkt)

{
    get_layer(_T("LAYER"),led_layer,_T("S")); 

    //strcpy(led_layer,RET_HEAD->name);
	if(_tcsicmp(mValue, _T("-1")) != 0) 
	{
		_tcscpy(led_layer, CommonTable[GetLayerPos].List); 
		ads_set_tile(cpkt->dialog, _T("s_name2"), led_layer); 
		led_color = 256;
		rbp=ads_tblsearch(_T("layer"),led_layer,0); 
        rbp1=assoc(rbp,COLORNUM_GC);
//-- by iknow... 2006.6.28 --//  빈번한 다운의 원인인가?
		if (rbp1!=NULL)
			pcolor=rbp1->resval.rint;
		else
			pcolor=256;
		col_settile(ledhdlg, pcolor, _T("sl_image"), _T("sl_text")); 
		ads_set_tile(ledhdlg, _T("sl_text"), _T("BYLAYER")); 
	}
	else {	_tcscpy(mValue, _T("0"));	} 
}
void CALLB t_name1(ads_callback_packet *cpkt)

{
    get_layer(_T("LAYER"),let_layer,_T("S")); 
    //strcpy(let_layer,RET_HEAD->name);
	if(_tcsicmp(mValue, _T("-1")) != 0) 
	{
		_tcscpy(let_layer, CommonTable[GetLayerPos].List); 
		ads_set_tile(cpkt->dialog, _T("t_name2"), let_layer); 
		let_color = 256;
		rbp=ads_tblsearch(_T("layer"),let_layer,0); 
        rbp1=assoc(rbp,COLORNUM_GC);
//-- by iknow... 2006.6.28 --//  빈번한 다운의 원인인가?
		if (rbp1!=NULL)
			pcolor=rbp1->resval.rint;
		else
			pcolor=256;
		col_settile(ledhdlg, pcolor, _T("tl_image"), _T("tl_text")); 
		ads_set_tile(ledhdlg, _T("tl_text"), _T("BYLAYER")); 
	}
	else {	_tcscpy(mValue, _T("0"));	} 
}

/*------------------------------------------------------------------------*/
void CALLB sl_image()
{
//-- by iknow... 2007.3.22 --// acolordlg 에러 문제로 대체..
	int nColor = led_color;
	if (acedSetColorDialog(nColor, Adesk::kTrue, led_color))
	{
		led_color = nColor;
		if (led_color==256)
		{
			pcolor = getLayerColor(led_layer);
			col_settile(ledhdlg, pcolor, _T("sl_image"), _T("sl_text"));
			ads_set_tile(ledhdlg, _T("sl_text"), _T("BYLAYER"));
		}
		else
			col_settile (ledhdlg, led_color, _T("sl_image"), _T("sl_text"));
	}
	//led_color = (short)acolordlg(led_color);
	//if(led_color == 256)
	//{
	//	rbp=ads_tblsearch(_T("layer"),led_layer,0); 
	//	rbp1=assoc(rbp,COLORNUM_GC);
	//	if (rbp1!=NULL)
	//		pcolor=rbp1->resval.rint;
	//	else
	//		pcolor=256;
	//	col_settile(ledhdlg, pcolor, _T("sl_image"), _T("sl_text")); 
	//	ads_set_tile(ledhdlg, _T("sl_text"), _T("BYLAYER")); 
	//}
	//else
	//	col_settile (ledhdlg, led_color, _T("sl_image"), _T("sl_text")); 
}
/*------------------------------------------------------------------------*/
void CALLB tl_image()
{
//-- by iknow... 2007.3.22 --// acolordlg 에러 문제로 대체..
	int nColor = let_color;
	if (acedSetColorDialog(nColor, Adesk::kTrue, let_color))
	{
		let_color = nColor;
		if (let_color==256)
		{
			pcolor = getLayerColor(let_layer);
			col_settile(ledhdlg, pcolor, _T("tl_image"), _T("tl_text"));
			ads_set_tile(ledhdlg, _T("tl_text"), _T("BYLAYER"));
		}
		else
			col_settile (ledhdlg, let_color, _T("tl_image"), _T("tl_text"));
	}
	//let_color = (short)acolordlg(let_color);
	//if(let_color == 256)
	//{
	//	rbp=ads_tblsearch(_T("layer"),let_layer,0);
	//	rbp1=assoc(rbp,COLORNUM_GC);
	//	if (rbp1!=NULL)
	//		pcolor=rbp1->resval.rint;
	//	else
	//		pcolor=256;
	//	col_settile(ledhdlg, pcolor, _T("tl_image"), _T("tl_text"));
	//	ads_set_tile(ledhdlg, _T("tl_text"), _T("BYLAYER"));
	//}
	//else
	//	col_settile (ledhdlg, let_color, _T("tl_image"), _T("tl_text"));
//
}
/***************************************************************/
void CALLB  led_ic1 (ads_callback_packet  *cpkt)
{
    TCHAR led_i[TILE_STR_LIMIT]; 
    ads_get_attr_string(cpkt->tile, _T("key"), led_i, TILE_STR_LIMIT); 
    lead_mode = _ttoi(led_i); 
    if (cpkt->reason == 4) {
        ads_done_dialog(ledhdlg1, DLGOK);
    }
}

void sld_sprintf()
{
    TCHAR tmp_name[20]=_T("\0"), image_no[10]= _T("\0"); 
    switch (lead_mode) {
        case 1 :
			_stprintf(tmp_name,_T("CADP2(leos0%d)"), leader_mode); break; 
        case 2 : 
			_stprintf(tmp_name,_T("CADP2(leom0%d)"), leader_mode); break; 
        case 3 :
			_stprintf(tmp_name,_T("CADP2(leon0%d)"), leader_mode); break; 
        case 4 :
			_stprintf(tmp_name,_T("CADP2(leas0%d)"), leader_mode); break; 
        case 5 :
			_stprintf(tmp_name,_T("CADP2(less0%d)"), leader_mode); break; 
        case 6 : 
			if(leader_mode < 4)
               leader_mode = 4;
            _stprintf(tmp_name,_T("CADP2(lems0%d)"), leader_mode); break; 
        case 7 : 
			if(leader_mode < 4)
               leader_mode = 4;
            _stprintf(tmp_name,_T("CADP2(lemm0%d)"), leader_mode); break; 
        default : break;
    }
    _stprintf(image_no, _T("%d"), leader_mode); 
    c_sld_image(ledhdlg, _T("verdraw11"), tmp_name); 
    //ads_mode_tile(ledhdlg,image_no, MODE_SETFOCUS);
}

/******************  DRAW POINT *********************/
void draw_dir_point1()
{
	// begin-lado
	struct resbuf rb;
	TCHAR oldStyle[20]; 
	ads_getvar(_T("TEXTSTYLE"), &rb); 
	_tcscpy(oldStyle, rb.resval.rstring); 
//	ads_printf("\n>> %s, %s", LED_STNO, _LED_TSTYLE);
	set_var_char(_T("TEXTSTYLE"), _LED_TSTYLE); 
	// end-lado
//leader type(1 of 7)

	//-- by iknow... 2007.3.23 --// 동작시 오스냅 일시 해제 방지, 텍스트 정상 위치 입력
	ads_setvar(_T("OSMODE"),    &cu_osm);
	
    switch (lead_mode) {
        case 1 : point_draw1();
                    break;
        case 2 : point_draw2();
                    break;
        case 3 : point_draw3();
                    break;
        case 4 : point_draw4();
                    break;
        case 5 : point_draw5();
                    break;
        case 6 : point_draw6();
                    break;
        case 7 : point_draw7();
                    break;
    }
	
	set_var_char(_T("TEXTSTYLE"), oldStyle); // added by lado           
}

/************************** DRAW FUNCTION **********************/
void point_draw1()
{
	ads_real led_dist = 0.0;// added by iknow
	
    int loop = 1, txt_mode = 1, i=1;
    int dcl_txt = 0;
    ads_real angle_int, angle_dis, length_int;
    ads_point led_pt1, led_pt2, led_pt3, arrow_point;
    TCHAR txt_str[50], text_LR[4]= _T("\0");  
    ads_real tmp_size;

    ads_point /*tmp1_led_pt1,*/tmp2_led_pt2; //blocked by iknow
    ads_point tmp_txt_pt;	//	added by iknow

    ads_real  txt_hight, mark_size;

    Make_Clayer(led_layer);
    set_color(led_color);
	mark_size = _tstof(led_mark_size);
	angle_int = DTR(_tstof(led_line_angle));
	length_int = _tstof(led_line_length);

    //_MSGTable(430);
	//if (ads_getpoint(NULL,MsgBUF/*"\n>> First point : "*/, led_pt1) != RTNORM)
	if (acedGetPoint(NULL,_T("\n지시선 시작점 지정: "), led_pt1) != RTNORM)  
            return; 

    //ads_command(RTSTR, "orthomode", RTSTR, "0", 0);
	set_var_int(_T("orthomode"), 0);  

    //_MSGTable(678);
	//if (ads_getpoint(led_pt1,MsgBUF/*"\n>> Second point : "*/, led_pt2) != RTNORM)     
	if (acedGetPoint(led_pt1,_T("\n지시선 꺽인점 지정: "), led_pt2) != RTNORM)
            return;
    angle_dis = ads_distance(led_pt1, led_pt2);
    if (angle_mode == 2) {
        ads_polar(led_pt1, angle_int, angle_dis, led_pt2);
    }
    else {
        angle_int = ads_angle(led_pt1, led_pt2);
    }
    switch (leader_mode) {
        case 1 :
                    //ads_polar(led_pt1, angle_int, cu_ltscl.resval.rreal*3, arrow_point);
                    ads_polar(led_pt1, angle_int, mark_size*3, arrow_point);
                    tmp_size = mark_size;
                    break;
        case 2 :
                    //ads_polar(led_pt1,       angle_int,      cu_ltscl.resval.rreal*0.75, arrow_point);
                    ads_polar(led_pt1, angle_int, mark_size*0.75, arrow_point);
                    tmp_size = mark_size*3;
               break;
    }
	//-- by iknow... 2007.3.23 --// 동작시 오스냅 일시 해제 방지, 텍스트 정상 위치 입력
	set_var_int(_T("OSMODE"),  0);

    arrow_mode12(led_pt1,led_pt2, arrow_point,tmp_size,mark_size,angle_int);
    //ads_command(RTSTR, "orthomode", RTSTR, "1", 0);
	set_var_int(_T("orthomode"), 1);  

	//-- by iknow... 2007.3.23 --// 동작시 오스냅 일시 해제 방지, 텍스트 정상 위치 입력
	ads_setvar(_T("OSMODE"), &cu_osm);

    //_MSGTable(871);
	//if  (ads_getpoint(led_pt2,MsgBUF/*"\n>>  Location  point  : "*/,  led_pt3)  != RTNORM)
	if  (acedGetPoint(led_pt2,_T("\n지시선 끝점 지정: "),  led_pt3)  != RTNORM)    
            return;

	//-- by iknow... 2007.3.23 --// 동작시 오스냅 일시 해제 방지, 텍스트 정상 위치 입력
	set_var_int(_T("OSMODE"), 0);

    if (length_mode == 2) {
         ads_polar(led_pt2, ads_angle(led_pt2, led_pt3), length_int, led_pt3);
    }
//ads_angle(led_pt2, led_pt3)
    ads_command(RTSTR, _T("pline"), RTPOINT, led_pt2,RTPOINT, led_pt3, RTSTR, _T(""), RTNONE);   

/************************   TEXT DRAW ***************************/
    while (loop == 1) {
        Make_Clayer(let_layer);
        set_color(let_color);
        txt_hight = _tstof(led_txt_size);
        ads_polar(led_pt2, DTR(270), txt_hight * 1.500, tmp2_led_pt2);
//	modified by iknow
//      ads_polar(led_pt3, ads_angle(led_pt2, led_pt3), dim_txt.resval.rreal * cu_dsc.resval.rreal, tmp1_led_pt1);
        ads_polar(led_pt3, ads_angle(led_pt2, led_pt3), txt_hight * 0.3, tmp_txt_pt);

        //_MSGTable(911);
		//ads_printf(MsgBUF/*"\n>> Press <D> to use Leader Text Library : "*/);
		if (ads_getstring(1,_T("\n라이브러리 대화상자(D)/<문자 입력> : "), txt_str) != RTNORM)   
            return;
        if (_tcslen(txt_str) >= 1) {  
            if ((((((txt_str[0] == _T('D'))) || ((txt_str[0] == _T('d')))) &&  
                (_tcslen(txt_str) == 1))) && (_tcslen(txt_str) == 1)){  
                //LTL_A();
                LTLMain();
                _tcscpy(tmp_get_name,ltl_tmp_get_name);  
                dcl_txt = 1; 
				while (tmp_get_name[_tcslen(tmp_get_name)-1] &&   
					tmp_get_name[_tcslen(tmp_get_name)-1] == _T(' '))  
					tmp_get_name[_tcslen(tmp_get_name)-1] = _T('\0');  
            }
            if (txt_mode == 1) {
                if (dcl_txt == 1) _tcscpy(txt_str, tmp_get_name);  
                if (led_pt1[0] < led_pt2[0]) {
                    _tcscpy(text_LR, _T("ML"));  
                }
                if (led_pt1[0] > led_pt2[0]) {
                    _tcscpy(text_LR, _T("MR"));  
                }
				//if (angle_mode == 2 && led_pt2[0] < led_pt3[0]) {
                if (led_pt2[0] < led_pt3[0]) {
                    _tcscpy(text_LR, _T("ML"));  
                }
				//if (angle_mode == 2 && led_pt2[0] > led_pt3[0]) {
                if (led_pt2[0] > led_pt3[0]) {
                    _tcscpy(text_LR, _T("MR"));  
                }

                ads_command(RTSTR,_T("text"),  RTSTR,_T("j"), RTSTR,text_LR, RTPOINT,tmp_txt_pt,   
							RTSTR,led_txt_size, RTSTR,led_angle, RTSTR,txt_str, RTNONE);
                txt_mode = 0; dcl_txt = 0;
                if (i++ == 40) loop = 0;
            }
            else {
				led_dist = led_dist + (txt_hight * 1.50000);//	added by iknow
				ads_polar(tmp_txt_pt, DTR(270), led_dist, tmp_txt_pt);//	added by iknow

                if (dcl_txt == 1) _tcscpy(txt_str, tmp_get_name);  

//	modified by iknow
//              ads_command(RTSTR, "text", RTSTR, "", RTSTR, txt_str, RTNONE);
                ads_command(RTSTR,_T("text"),  RTSTR,_T("j"), RTSTR,text_LR, RTPOINT,tmp_txt_pt,   
							RTSTR,led_txt_size, RTSTR,led_angle, RTSTR,txt_str, RTNONE);

                if (i++ == 40) loop = 0;
                dcl_txt = 0;
            }
        }
        else
          loop = 0;

    }
/************************   TEXT DRAW ***************************/

}

void point_draw2()
{
    int loop = 1, loop1 = 1;
    ads_real angle_int, angle_dis, length_int, led_dist = 0.0,led_23dist = 0.0,led_23ang = 0.0;
    ads_point led_pt1, led_pt2, led_pt3, arrow_point,led_pt4;
    TCHAR txt_str[50]=_T("\0") ,text_LR[4] = _T("\0");  
    ads_real tmp_size;

    ads_point tmp1_led_pt1,tmp2_led_pt2, tmp3_led_pt3;
	ads_point tmp_txt_pt; // added by iknow

    ads_real  txt_hight, mark_size;

    Make_Clayer(led_layer);
    set_color(led_color);
	mark_size= _tstof(led_mark_size);
	angle_int = DTR(_tstof(led_line_angle));
	length_int = _tstof(led_line_length);

    //ads_command(RTSTR, "orthomode", RTSTR, "0", 0);
	set_var_int(_T("orthomode"), 0);  

    //_MSGTable(430);
	//if (ads_getpoint(NULL,MsgBUF/*"\n>> First point : "*/, led_pt1) != RTNORM)
	if (acedGetPoint(NULL,_T("\n지시선 시작점 지정: "), led_pt1) != RTNORM)  
            return;
    //_MSGTable(678);
	//if (ads_getpoint(led_pt1,MsgBUF/*"\n>> Second point : "*/, led_pt2) != RTNORM)
	if (acedGetPoint(led_pt1,_T("\n지시선 꺽인점 지정: "), led_pt2) != RTNORM)  
            return;
    angle_dis = ads_distance(led_pt1, led_pt2);
    if (angle_mode == 2) {
        ads_polar(led_pt1, angle_int, angle_dis, led_pt2);
    }
    else {
        angle_int = ads_angle(led_pt1, led_pt2);
    }

    switch (leader_mode) {
        case 1 :
                    //ads_polar(led_pt1, angle_int, cu_ltscl.resval.rreal*3, arrow_point);
                    ads_polar(led_pt1, angle_int, mark_size*3, arrow_point);
                    tmp_size = mark_size;
                    break;
        case 2 :
                    //ads_polar(led_pt1,       angle_int,      cu_ltscl.resval.rreal*0.75, arrow_point);
                    ads_polar(led_pt1, angle_int, mark_size*0.75, arrow_point);
                    tmp_size = mark_size * 3;
                    break;
    }

	//-- by iknow... 2007.3.23 --// 동작시 오스냅 일시 해제 방지, 텍스트 정상 위치 입력
	set_var_int(_T("OSMODE"), 0);

    arrow_mode12(led_pt1,led_pt2, arrow_point,tmp_size,mark_size,angle_int);
    //ads_command(RTSTR, "orthomode", RTSTR, "1", 0);
	set_var_int(_T("orthomode"), 1);  

	//-- by iknow... 2007.3.23 --// 동작시 오스냅 일시 해제 방지, 텍스트 정상 위치 입력
	ads_setvar(_T("OSMODE"), &cu_osm);

    //_MSGTable(871);
	//if  (ads_getpoint(led_pt2,MsgBUF/*"\n>>  Location  point  : "*/,  led_pt3)  !=  RTNORM)
	if  (acedGetPoint(led_pt2,_T("\n지시선 끝점 지정: "),  led_pt3)  !=  RTNORM)  
            return;

	//-- by iknow... 2007.3.23 --// 동작시 오스냅 일시 해제 방지, 텍스트 정상 위치 입력
	set_var_int(_T("OSMODE"), 0);

    led_23dist = ads_distance(led_pt2,led_pt3);
    led_23ang = ads_angle(led_pt2,led_pt3);
    if (length_mode == 2)
         ads_polar(led_pt2, ads_angle(led_pt2, led_pt3), length_int, led_pt3);
    ads_command(RTSTR, _T("pline"), RTPOINT, led_pt2,RTPOINT, led_pt3, RTSTR, _T(""), RTNONE);  

/************************   TEXT DRAW ***************************/
    Cpoint(led_pt4,led_pt2); 
    txt_hight = _tstof(led_txt_size);
    while (loop == 1) {
        Make_Clayer(let_layer);
        set_color(let_color);

//modified by iknow
//		ads_polar(led_pt3, ads_angle(led_pt2, led_pt3), dim_txt.resval.rreal * cu_dsc.resval.rreal, tmp1_led_pt1);
		ads_polar(led_pt3, ads_angle(led_pt2, led_pt3), txt_hight * 0.3, tmp1_led_pt1);
        //_MSGTable(911);
		//ads_printf(MsgBUF/*"\n>> Press <D> to use Leader Text Library : "*/);
		if (ads_getstring(1,_T("\n라이브러리 대화상자(D)/<문자 입력> : "), txt_str) != RTNORM)  
            return;

        if (_tcslen(txt_str) >= 1) {
            if ((((((txt_str[0] == _T('D'))) || ((txt_str[0] == _T('d')))) &&  
                (_tcslen(txt_str) == 1))) && (_tcslen(txt_str) == 1)){  
                //LTL_A();
                LTLMain();
                _tcscpy(tmp_get_name,ltl_tmp_get_name);  
				while (tmp_get_name[_tcslen(tmp_get_name)-1] &&  
					tmp_get_name[_tcslen(tmp_get_name)-1] == _T(' ')) 
					tmp_get_name[_tcslen(tmp_get_name)-1] = _T('\0'); 
                _tcscpy(txt_str, tmp_get_name); 
            }
            if (led_pt1[0] < led_pt2[0]) {
                _tcscpy(text_LR, _T("ML"));  
            }
            if (led_pt1[0] > led_pt2[0]) {
                _tcscpy(text_LR, _T("MR"));  
            }
			//if (angle_mode == 2 && led_pt2[0] < led_pt3[0]) {
            if (led_pt2[0] < led_pt3[0]) {
                _tcscpy(text_LR, _T("ML"));  
            }
			//if (angle_mode == 2 && led_pt2[0] > led_pt3[0]) {
            if (led_pt2[0] > led_pt3[0]) {
                _tcscpy(text_LR, _T("MR"));  
            }
            ads_command(RTSTR,_T("text"), RTSTR, _T("j"), RTSTR,text_LR, RTPOINT,tmp1_led_pt1,   
				        RTSTR,led_txt_size, RTSTR,led_angle, RTSTR,
            txt_str, RTNONE);

            loop1 = 1;
            while (loop1 == 1) 
            {
               //_MSGTable(911);
			   //ads_printf(MsgBUF/*"\n>>  Press <D>  to use  Leader Text  Library : "*/);
				if (ads_getstring(1,_T("\n라이브러리 대화상자(D)/<문자 입력> : "), txt_str) != RTNORM)  
                   return;

//added by iknow 
			   if(txt_str[0]==_T('\0')) {  
				   loop = 0;
				   loop1 = 0;
			   }

               if (_tcslen(txt_str) >= 1) {  
//	blocked by iknow
//              led_dist = led_dist + (txt_hight * 1.50000);  
//              ads_polar(led_pt3,  ads_angle(led_pt2,  led_pt3),  dim_txt.resval.rreal  * cu_dsc.resval.rreal, tmp1_led_pt1);
//
                //ads_polar(led_pt3, ads_angle(led_pt2, led_pt3), txt_hight * 1.5000, tmp3_led_pt3);  //modified by iknow
                //led_pt3[0] = tmp3_led_pt3[0];
                //led_pt3[1] = tmp3_led_pt3[1];
                //led_pt3[2] = tmp3_led_pt3[2];
                if ((((((txt_str[0] == _T('D'))) || ((txt_str[0] == _T('d')))) &&  
                     (_tcslen(txt_str) == 1))) && (_tcslen(txt_str) == 1)){  
                     //LTL_A();
                     LTLMain();
                     _tcscpy(tmp_get_name,ltl_tmp_get_name);  
					 while (tmp_get_name[_tcslen(tmp_get_name)-1] &&   
						tmp_get_name[_tcslen(tmp_get_name)-1] == _T(' '))  
						tmp_get_name[_tcslen(tmp_get_name)-1] = _T('\0');  
                     _tcscpy(txt_str, tmp_get_name);  
                }
// blocked by iknow
//              ads_command(RTSTR, "text", RTSTR, "", RTSTR, txt_str, RTNONE);

// added by iknow
// MULITY LINE DRAW
//			    Cpoint(led_pt4,led_pt2);

				ads_polar(led_pt4, DTR(270), led_dist+(txt_hight*1.50000), tmp2_led_pt2);  //modified by iknow
				if (length_mode == 2)
				 ads_polar(tmp2_led_pt2, led_23ang, length_int, tmp3_led_pt3);
				else
				 ads_polar(tmp2_led_pt2, led_23ang, led_23dist, tmp3_led_pt3);

//added by iknow
		        Make_Clayer(let_layer);
				set_color(let_color);

				ads_polar(tmp3_led_pt3,ads_angle(led_pt2,led_pt3),txt_hight * 0.3, tmp_txt_pt);
				
                ads_command(RTSTR, _T("text"), RTSTR, _T("j"), RTSTR,text_LR, RTPOINT,tmp_txt_pt,  
							RTSTR,led_txt_size, RTSTR,led_angle, RTSTR, txt_str, RTNONE);

				Make_Clayer(led_layer);
				set_color(led_color);
				ads_command(RTSTR,_T("pline"), RTPOINT, led_pt4, RTSTR, _T("w"),   
						   RTSTR,_T("0.0"), RTSTR,_T("0.0"),  RTPOINT,tmp2_led_pt2,  RTPOINT,tmp3_led_pt3,  
						   RTSTR,  _T(""),  RTNONE);  
//              led_dist = 0.0;   //blocked by iknow
				Cpoint(led_pt4,tmp2_led_pt2);
				Cpoint(led_pt2,tmp2_led_pt2);
				Cpoint(led_pt3,tmp3_led_pt3);
// MULITY LINE DRAW END

               }
               else
                 loop1 = 0;
            }

// blocked by iknow
/*
// MULITY LINE DRAW
               ads_polar(led_pt4, DTR(270), led_dist+ (txt_hight*1.50000), tmp2_led_pt2);
               if (length_mode == 2)
                 ads_polar(tmp2_led_pt2, led_23ang, length_int, tmp3_led_pt3);
               else
                 ads_polar(tmp2_led_pt2, led_23ang, led_23dist, tmp3_led_pt3);

               Make_Clayer(led_layer);
               set_color(led_color);
               ads_command(RTSTR,"pline", RTPOINT, led_pt4, RTSTR, "w", 
				           RTSTR,"0.0", RTSTR,"0.0",  RTPOINT,tmp2_led_pt2,  RTPOINT,tmp3_led_pt3, 
						   RTSTR,  "",  RTNONE);
               led_dist = 0.0;
               Cpoint(led_pt4,tmp2_led_pt2);
               Cpoint(led_pt2,tmp2_led_pt2);
               Cpoint(led_pt3,tmp3_led_pt3);
// MULITY LINE DRAW END
*/
        }

//  blocked by ikonw
/*
        else  {
            loop = 0;
            ads_command(RTSTR, "erase",RTSTR, "l", RTSTR, "",RTNONE);
        }
*/

    }
/************************   TEXT DRAW ***************************/

}

void point_draw3()
{
    int loop1 = 1;
    ads_real led_dist = 0.0,led_23dist = 0.0,led_23ang = 0.0;
    ads_point led_pt4,led_sp,led_ep;
    int loop = 1;
    ads_real angle_int, angle_dis, length_int;
    ads_point led_pt1, led_pt2, led_pt3, arrow_point, tmp_pt2;
    TCHAR txt_str[50], bftxt_str[50] = _T("\0"),text_LR[4]= _T("\0");  
    ads_real tmp_size;

    ads_point tmp1_led_pt1,tmp2_led_pt2, tmp3_led_pt3;
	ads_point tmp_txt_pt; // added by iknow

    ads_point inters_point, pre_inters_point;
    ads_real  txt_hight, mark_size;

    Make_Clayer(led_layer);
    set_color(led_color);
	mark_size= _tstof(led_mark_size);
	angle_int = DTR(_tstof(led_line_angle));
	length_int = _tstof(led_line_length);
    //ads_command(RTSTR, "orthomode", RTSTR, "0", 0);
	set_var_int(_T("orthomode"), 0); 


    //_MSGTable(430);
	//if (ads_getpoint(NULL,MsgBUF/*"\n>> First point : "*/, led_pt1) != RTNORM)
	if (acedGetPoint(NULL,_T("\n지시선 시작점 지정: "), led_pt1) != RTNORM)  
            return;
    //_MSGTable(678);
	//if (ads_getpoint(led_pt1,MsgBUF/*"\n>> Second point : "*/, led_pt2) != RTNORM)
	if (acedGetPoint(led_pt1,_T("\n지시선 꺽인점 지정: "), led_pt2) != RTNORM)  
            return;
    angle_dis = ads_distance(led_pt1, led_pt2);
    tmp_pt2[0]=led_pt2[0]; tmp_pt2[1]=led_pt2[1]; tmp_pt2[2]=led_pt2[2];
    if (angle_mode == 2) {
        ads_polar(led_pt1, angle_int, angle_dis, led_pt2);
        tmp_pt2[0]=led_pt2[0]; tmp_pt2[1]=led_pt2[1]; tmp_pt2[2]=led_pt2[2];
    }
    else {
        angle_int = ads_angle(led_pt1, led_pt2);
    }

    switch (leader_mode) {
        case 1 :
                    //ads_polar(led_pt1, angle_int, cu_ltscl.resval.rreal*3, arrow_point);
                    ads_polar(led_pt1, angle_int, mark_size*3, arrow_point);
                    tmp_size = mark_size;
                    break;
        case 2 :
                    //ads_polar(led_pt1,       angle_int,      cu_ltscl.resval.rreal*0.75, arrow_point);
                    ads_polar(led_pt1, angle_int, mark_size*0.75, arrow_point);
                    tmp_size = mark_size * 3;
                    break;
    }

	//-- by iknow... 2007.3.23 --// 동작시 오스냅 일시 해제 방지, 텍스트 정상 위치 입력
	set_var_int(_T("OSMODE"), 0);

    arrow_mode3(led_pt1,led_pt2, arrow_point,tmp_size,mark_size,angle_int);
    //ads_command(RTSTR, "orthomode", RTSTR, "1", 0);
	set_var_int(_T("orthomode"), 1);  

	//-- by iknow... 2007.3.23 --// 동작시 오스냅 일시 해제 방지, 텍스트 정상 위치 입력
	ads_setvar(_T("OSMODE"), &cu_osm);

    //_MSGTable(871);
	//if  (ads_getpoint(led_pt2,MsgBUF/*"\n>>  Rocation  point  : "*/,  led_pt3)  != RTNORM)
	if  (acedGetPoint(led_pt2,_T("\n지시선 끝점 지정: "),  led_pt3)  != RTNORM)  
            return;

    Cpoint(led_sp,led_pt1);
    Cpoint(led_ep,led_pt2);
    led_23dist = ads_distance(led_pt2,led_pt3);
    led_23ang = ads_angle(led_pt2,led_pt3);
    if (length_mode == 2)
         ads_polar(led_pt2, ads_angle(led_pt2, led_pt3), length_int, led_pt3);

	//-- by iknow... 2007.3.23 --// 동작시 오스냅 일시 해제 방지, 텍스트 정상 위치 입력
	set_var_int(_T("OSMODE"), 0);

    ads_command(RTSTR, _T("pline"), RTPOINT, led_pt2,RTPOINT, led_pt3, RTSTR, _T(""), RTNONE);  

	//-- by iknow... 2007.3.23 --// 동작시 오스냅 일시 해제 방지, 텍스트 정상 위치 입력
	ads_setvar(_T("OSMODE"), &cu_osm);

/************************   TEXT DRAW ***************************/
    Cpoint(led_pt4,led_pt2);
	Cpoint(pre_inters_point, led_pt2);
    txt_hight = _tstof(led_txt_size);
    while (loop == 1) {
        Make_Clayer(let_layer);
        set_color(let_color);

//modified by iknow
//      ads_polar(led_pt3, ads_angle(led_pt2, led_pt3), dim_txt.resval.rreal * cu_dsc.resval.rreal, tmp1_led_pt1);
        ads_polar(led_pt3, ads_angle(led_pt2, led_pt3), txt_hight * 0.3, tmp1_led_pt1);
        //_MSGTable(911);
		//ads_printf(MsgBUF/*"\n>> Press <D> to use Leader Text Library : "*/);
		if (ads_getstring(1,_T("\n라이브러리 대화상자(D)/<문자 입력> : "), txt_str) != RTNORM)  
            return;
        if (_tcslen(txt_str) >= 1) {  
            _tcscpy(bftxt_str,txt_str);  
            if ((((((txt_str[0] == _T('D'))) || ((txt_str[0] == _T('d')))) &&  
                (_tcslen(txt_str) == 1))) && (_tcslen(txt_str) == 1)){  
                //LTL_A();
                LTLMain();
                _tcscpy(tmp_get_name,ltl_tmp_get_name);  
				while (tmp_get_name[_tcslen(tmp_get_name)-1] &&   
						tmp_get_name[_tcslen(tmp_get_name)-1] == _T(' '))  
						tmp_get_name[_tcslen(tmp_get_name)-1] = _T('\0');  
                _tcscpy(txt_str, tmp_get_name);  
            }
            if (led_pt1[0] < led_pt2[0]) {
                _tcscpy(text_LR, _T("ML"));  
            }
            if (led_pt1[0] > led_pt2[0]) {
                _tcscpy(text_LR, _T("MR"));  
            }
			//if (angle_mode == 2 && led_pt2[0] < led_pt3[0]) {
            if (led_pt2[0] < led_pt3[0]) { 
                _tcscpy(text_LR, _T("ML"));  
            }
			//if (angle_mode == 2 && led_pt2[0] > led_pt3[0]) {
            if (led_pt2[0] > led_pt3[0]) {
                _tcscpy(text_LR, _T("MR"));  
            }

            ads_command(RTSTR,_T("text"), RTSTR, _T("j"), RTSTR, text_LR, RTPOINT,tmp1_led_pt1,  
			            RTSTR,led_txt_size, RTSTR, led_angle, RTSTR,txt_str, RTNONE);

            loop1 = 1;
            while (loop1 == 1)
            {
               //_MSGTable(911);
			   //ads_printf(MsgBUF/*"\n>>  Press <D>  to use  Leader Text  Library : "*/);
				if (ads_getstring(1,_T("\n라이브러리 대화상자(D)/<문자 입력> : "), txt_str) != RTNORM)  
                   return;

//added by iknow
			   if(txt_str[0]==_T('\0')) {  
				   loop = 0;
				   loop1 = 0;
			   }

               if (_tcslen(txt_str) >= 1) {  

//	blocked by iknow
//              led_dist = led_dist + (txt_hight * 1.50000);
//              ads_polar(led_pt3,  ads_angle(led_pt2,  led_pt3),  dim_txt.resval.rreal  * cu_dsc.resval.rreal, tmp1_led_pt1);

                //ads_polar(led_pt3, DTR(270), txt_hight * 1.5000, tmp3_led_pt3);
                //led_pt3[0] = tmp3_led_pt3[0];
                //led_pt3[1] = tmp3_led_pt3[1];
                //led_pt3[2] = tmp3_led_pt3[2];
                if ((((((txt_str[0] == _T('D'))) || ((txt_str[0] == _T('d')))) &&  
                     (_tcslen(txt_str) == 1))) && (_tcslen(txt_str) == 1)){  
                     //LTL_A();
                     LTLMain();
                     _tcscpy(tmp_get_name,ltl_tmp_get_name);  
					 while (tmp_get_name[_tcslen(tmp_get_name)-1] &&   
						tmp_get_name[_tcslen(tmp_get_name)-1] == _T(' '))  
						tmp_get_name[_tcslen(tmp_get_name)-1] = _T('\0');  
                     _tcscpy(txt_str, tmp_get_name);  
                }
//blocked by iknow
//             ads_command(RTSTR, "text", RTSTR, "", RTSTR, txt_str, RTNONE);

//added by iknow
// MULITY LINE DRAW
               ads_polar(led_pt4,DTR(270),led_dist+(txt_hight*1.50000),tmp2_led_pt2);
               if (length_mode == 2)
                 ads_polar(tmp2_led_pt2, led_23ang, length_int, tmp3_led_pt3);
               else
                 ads_polar(tmp2_led_pt2, led_23ang, led_23dist, tmp3_led_pt3);

//added by iknow
//             ads_polar(tmp3_led_pt3,DTR(180),1000000.0,tmpled4);
			   ads_polar(tmp3_led_pt3, ads_angle(tmp2_led_pt2,tmp3_led_pt3), txt_hight * 0.3, tmp_txt_pt);

               ads_inters(led_sp,led_ep,tmp2_led_pt2,tmp3_led_pt3,0, inters_point);

		       Make_Clayer(let_layer);
			   set_color(let_color);
			   ads_command(RTSTR, _T("text"), RTSTR, _T("j"), RTSTR,text_LR, RTPOINT,tmp_txt_pt,  
						   RTSTR,led_txt_size, RTSTR,led_angle, RTSTR, txt_str, RTNONE);

               Make_Clayer(led_layer);
               set_color(led_color);

			   //-- by iknow... 2007.3.23 --// 동작시 오스냅 일시 해제 방지, 텍스트 정상 위치 입력
			   set_var_int(_T("OSMODE"), 0);

               ads_command(RTSTR,_T("pline"), RTPOINT, pre_inters_point, RTSTR, _T("w"),   
				           RTSTR,_T("0.0"), RTSTR,_T("0.0"), RTPOINT ,inters_point, 
						   RTPOINT, tmp3_led_pt3, RTSTR, _T(""), RTNONE);  

			   //-- by iknow... 2007.3.23 --// 동작시 오스냅 일시 해제 방지, 텍스트 정상 위치 입력
			   ads_setvar(_T("OSMODE"), &cu_osm);

			   Cpoint(pre_inters_point, inters_point);
//              led_dist = 0.0;   //blocked by iknow

               Cpoint(led_pt4,tmp2_led_pt2);
               Cpoint(led_pt2,tmp2_led_pt2);
               Cpoint(led_pt3,tmp3_led_pt3);
// MULITY LINE DRAW END

               }
               else
                 loop1 = 0;
            }

// blocked by iknow
/*
// MULITY LINE DRAW
               ads_polar(led_pt4,DTR(270),led_dist+(txt_hight*1.50000),tmp2_led_pt2);
               if (length_mode == 2)
                 ads_polar(tmp2_led_pt2, led_23ang, length_int, tmp3_led_pt3);
               else
                 ads_polar(tmp2_led_pt2, led_23ang, led_23dist, tmp3_led_pt3);

               ads_polar(tmp3_led_pt3,DTR(180),1000000.0,tmpled4);
               ads_inters(led_sp,led_ep,tmpled4,tmp3_led_pt3,0,inters_point);
               Make_Clayer(led_layer);
               set_color(led_color);
               ads_command(RTSTR,"pline", RTPOINT, inters_point, RTSTR, "w", 
				           RTSTR,"0.0", RTSTR,"0.0", RTPOINT, tmp3_led_pt3, 
						   RTSTR, "", RTNONE);
               led_dist = 0.0;
               Cpoint(led_pt4,tmp2_led_pt2);
               Cpoint(led_pt2,tmp2_led_pt2);
               Cpoint(led_pt3,tmp3_led_pt3);
// MULITY LINE DRAW END
*/
        }

//  blocked by ikonw
/*      else  {
            loop = 0;
            ads_command(RTSTR, "erase",RTSTR, "l", RTSTR, "",RTNONE);
        }
*/
    }

/************************   TEXT DRAW ***************************/

}


void point_draw4()
{
    int loop = 1, txt_mode = 1;
    int dcl_txt = 0;
    ads_real angle_int, angle_dis;
    ads_point led_pt1, led_pt2, led_pt3, arrow_point;
    TCHAR txt_str[50];  
    ads_real tmp_size;

    ads_point tmp1_led_pt1,tmp2_led_pt2;

    ads_real  txt_hight, mark_size;

    //ads_command(RTSTR, "orthomode", RTSTR, "0", 0);
	set_var_int(_T("orthomode"), 0);  

    Make_Clayer(led_layer);
    set_color(led_color);
    mark_size= _tstof(led_mark_size);
    //_MSGTable(430);
	//if (ads_getpoint(NULL,MsgBUF/*"\n>> First point : "*/, led_pt1) != RTNORM)
	if (acedGetPoint(NULL,_T("\n시작점 지정: "), led_pt1) != RTNORM) 
            return;
    //_MSGTable(678);
	//if (ads_getpoint(led_pt1,MsgBUF/*"\n>> Second point : "*/, led_pt2) != RTNORM)
	if (acedGetPoint(led_pt1,_T("\n다음점 지정: "), led_pt2) != RTNORM)  
            return;
    //_MSGTable(871);
	//if  (ads_getpoint(led_pt1,MsgBUF/*"\n>>  Rocation  point  : "*/,  led_pt3)  != RTNORM)
	if  (acedGetPoint(led_pt1,_T("\n끝점 지정: "),  led_pt3)  != RTNORM)  
            return;

	//-- by iknow... 2007.3.23 --// 동작시 오스냅 일시 해제 방지, 텍스트 정상 위치 입력
	set_var_int(_T("OSMODE"), 0);

    if (angle_mode == 2)
	{
		angle_int = _tstof(led_line_angle);
    }
    else {
        angle_int = ads_angle(led_pt1, led_pt2);
    }

    angle_dis = ads_distance(led_pt1, led_pt2);
    switch (leader_mode) {
        case 1 :
                    //ads_polar(led_pt1, angle_int, cu_ltscl.resval.rreal*3, arrow_point);
                    ads_polar(led_pt1, angle_int, mark_size*3, arrow_point);
                    tmp_size = mark_size;
                    break;
        case 2 :
                    //ads_polar(led_pt1,       angle_int,      cu_ltscl.resval.rreal*0.75, arrow_point);
                    ads_polar(led_pt1, angle_int, mark_size*0.75, arrow_point);
                    tmp_size = mark_size * 3;
                    break;
    }

    arrow_mode4(led_pt1,led_pt2, led_pt3,arrow_point,tmp_size,mark_size,angle_int);
/************************   TEXT DRAW ***************************/
    ads_polar(led_pt3, DTR(0), dim_txt.resval.rreal * cu_dsc.resval.rreal, tmp1_led_pt1);
    while (loop == 1) {
        Make_Clayer(let_layer);
        set_color(let_color);
        txt_hight = _tstof(led_txt_size);
        ads_polar(led_pt2, DTR(270), txt_hight * 1.500, tmp2_led_pt2);
        if (led_pt1[0] < led_pt2[0])
            ads_polar(led_pt3, DTR(0), dim_txt.resval.rreal * cu_dsc.resval.rreal, tmp1_led_pt1);
        else if (led_pt1[0] > led_pt2[0])
            ads_polar(led_pt3, DTR(180),dim_txt.resval.rreal * cu_dsc.resval.rreal, tmp1_led_pt1);
        
		//_MSGTable(911);
		//ads_printf(MsgBUF/*"\n>> Press <D> to use Leader Text Library : "*/);
		if (ads_getstring(1,_T("\n라이브러리 대화상자(D)/<문자 입력> : "), txt_str) != RTNORM)  
            return;
        if (_tcslen(txt_str) >= 1) {  
            if ((((((txt_str[0] == _T('D'))) || ((txt_str[0] == _T('d')))) &&  
                (_tcslen(txt_str) == 1))) && (_tcslen(txt_str) == 1)){  
                //LTL_A();
                LTLMain();
                _tcscpy(tmp_get_name,ltl_tmp_get_name); 
				while (tmp_get_name[_tcslen(tmp_get_name)-1] &&  
						tmp_get_name[_tcslen(tmp_get_name)-1] == _T(' ')) 
						tmp_get_name[_tcslen(tmp_get_name)-1] = _T('\0'); 
                dcl_txt = 1;
            }
            if (txt_mode == 1) {
                if (dcl_txt == 1) _tcscpy(txt_str, tmp_get_name);  
                if (led_pt1[0] < led_pt2[0]) {
                    ads_command(RTSTR,_T("text"), RTSTR, _T("j"), RTSTR, _T("ML"), RTPOINT,tmp1_led_pt1,   
					            RTSTR,led_txt_size, RTSTR, led_angle, RTSTR,txt_str, RTNONE);
                }
                if (led_pt1[0] > led_pt2[0]) {
                    ads_command(RTSTR,_T("text"), RTSTR, _T("j"), RTSTR, _T("MR"), RTPOINT,tmp1_led_pt1,   
					            RTSTR,led_txt_size, RTSTR, led_angle, RTSTR,txt_str, RTNONE);
                }
                txt_mode = 0; dcl_txt = 0;
            }
            else {
                if (dcl_txt == 1) _tcscpy(txt_str, tmp_get_name);  
                ads_command(RTSTR, _T("text"), RTSTR, _T(""), RTSTR, txt_str, RTNONE);  
                dcl_txt = 0;
            }
        }
        else
          loop = 0;

    }
/************************   TEXT DRAW ***************************/
}

void point_draw5()
{

    int loop = 1, txt_mode = 1;
    int dcl_txt = 0;
    ads_real angle_int, angle_dis;
    ads_point led_pt1, led_pt2, led_pt3, arrow_point;
    TCHAR txt_str[50];  
    ads_real tmp_size;

    ads_point tmp1_led_pt1,tmp2_led_pt2;
    ads_real  txt_hight, mark_size;

    Make_Clayer(led_layer);
    set_color(led_color);
    mark_size= _tstof(led_mark_size);

    set_var_int(_T("orthomode"),0);  

    //_MSGTable(430);
	//if (ads_getpoint(NULL,MsgBUF/*"\n>> First point : "*/, led_pt1) != RTNORM)
	if (acedGetPoint(NULL,_T("\n시작점 지정: "), led_pt1) != RTNORM)  
            return;
    //_MSGTable(678);
	//if (ads_getpoint(led_pt1,MsgBUF/*"\n>> Second point : "*/, led_pt2) != RTNORM)
	if (acedGetPoint(led_pt1,_T("\n다음점 지정: "), led_pt2) != RTNORM)  
            return;
    if (lead_mode != 5)
    //_MSGTable(871);
	//if (ads_getpoint(led_pt1,MsgBUF/*"\n>> Third point : "*/, led_pt3) != RTNORM)
	if (acedGetPoint(led_pt1,_T("\n끝점 지정: "), led_pt3) != RTNORM)  
            return;

	//-- by iknow... 2007.3.23 --// 동작시 오스냅 일시 해제 방지, 텍스트 정상 위치 입력
	set_var_int(_T("OSMODE"), 0);

    if (angle_mode == 2) 
	{
        angle_int = _tstof(led_line_angle);
    }
    else {
        angle_int = ads_angle(led_pt1, led_pt2);
    }

    angle_dis = ads_distance(led_pt1, led_pt2);

    switch (leader_mode) {
        case 1 :
                    //ads_polar(led_pt1, angle_int, cu_ltscl.resval.rreal*3, arrow_point);
                    ads_polar(led_pt1, angle_int, mark_size*3, arrow_point);
                    tmp_size = mark_size;
                    break;
        case 2 :
                    //ads_polar(led_pt1,       angle_int,      cu_ltscl.resval.rreal*0.75, arrow_point);
                    ads_polar(led_pt1, angle_int, mark_size*0.75, arrow_point);
                    tmp_size = mark_size * 3;
                    break;
    }

    arrow_mode5(led_pt1,led_pt2,arrow_point,tmp_size,mark_size,angle_int);
    ads_command(RTSTR, _T("pedit"), RTSTR, _T("l"), RTSTR,_T("s"), RTSTR,_T("x"), RTNONE);  

    // Eun code	----------start
    // ads_command(RTSTR, "explode", RTSTR, "l", RTNONE);
    // Eun code	----------end
/************************   TEXT DRAW ***************************/
    while (loop == 1) {
        Make_Clayer(let_layer);
        set_color(let_color);
        txt_hight = _tstof(led_txt_size);
        ads_polar(led_pt2, DTR(270), txt_hight * 1.500, tmp2_led_pt2);
        if (led_pt1[0] < led_pt2[0])
            ads_polar(led_pt2, DTR(0), dim_txt.resval.rreal * cu_dsc.resval.rreal,tmp1_led_pt1);
        else if (led_pt1[0] > led_pt2[0])
            ads_polar(led_pt2, DTR(180),dim_txt.resval.rreal * cu_dsc.resval.rreal,tmp1_led_pt1);
        
		//_MSGTable(911);
		//ads_printf(MsgBUF/*"\n>> Press <D> to use Leader Text Library : "*/);
		if (ads_getstring(1,_T("\n라이브러리 대화상자(D)/<문자 입력> : "), txt_str) != RTNORM)   
            return;
        if (_tcslen(txt_str) >= 1) {  
            if ((((((txt_str[0] == _T('D'))) || ((txt_str[0] == _T('d')))) &&  
                (_tcslen(txt_str) == 1))) && (_tcslen(txt_str) == 1)){  
                //LTL_A();
                LTLMain();
                _tcscpy(tmp_get_name,ltl_tmp_get_name);  
				while (tmp_get_name[_tcslen(tmp_get_name)-1] &&   
						tmp_get_name[_tcslen(tmp_get_name)-1] == _T(' '))  
						tmp_get_name[_tcslen(tmp_get_name)-1] = _T('\0');  
                dcl_txt = 1;
            }
            if (txt_mode == 1) {
                if (dcl_txt == 1) _tcscpy(txt_str, tmp_get_name);  
                if (led_pt1[0] < led_pt2[0]) {
                    ads_command(RTSTR,_T("text"), RTSTR, _T("j"), RTSTR, _T("ML"), RTPOINT,tmp1_led_pt1,   
					            RTSTR,led_txt_size, RTSTR, led_angle, RTSTR,txt_str, RTNONE);
                }
                if (led_pt1[0] > led_pt2[0]) {
                    ads_command(RTSTR,_T("text"), RTSTR, _T("j"), RTSTR, _T("MR"), RTPOINT,tmp1_led_pt1,   
					            RTSTR,led_txt_size, RTSTR, led_angle, RTSTR,txt_str, RTNONE);
                }
                    txt_mode = 0; dcl_txt= 0;
            }
            else {
                if (dcl_txt == 1) _tcscpy(txt_str, tmp_get_name);  
                ads_command(RTSTR, _T("text"), RTSTR, _T(""), RTSTR, txt_str, RTNONE);  
                dcl_txt = 0;
            }
        }
        else
          loop = 0;
    }
/************************   TEXT DRAW ***************************/
}

void point_draw6()
{
    int loop = 1, loop6 =1, st_int=1, txt_mode = 1, i=1;
    int dcl_txt = 0;
    ads_real length_int;
    ads_real led_dist = 0.0; //added by iknow
    ads_point led_pt1, led_pt2, led_pt3;
    TCHAR txt_str[50]=_T("\0");  
	TCHAR text_LR[4] = _T("\0");	//	added by iknow         

    ads_point tmp1_led_pt1,tmp2_led_pt2;
	ads_point tmp_txt_pt;	//	added by iknow

    ads_real  txt_hight, mark_size;

    Make_Clayer(led_layer);
    set_color(led_color);
	mark_size= _tstof(led_mark_size);
	length_int = _tstof(led_line_length);
    //ads_command(RTSTR, "orthomode", RTSTR, "1", 0);
	set_var_int(_T("orthomode"), 1);  


    //_MSGTable(430);
	//if (ads_getpoint(NULL,MsgBUF/*"\n>> Pick point : "*/, led_pt1) != RTNORM)
	if (acedGetPoint(NULL,_T("\n지시선 시작점 지정: "), led_pt1) != RTNORM)   
            loop6 = 0;
    else {
			//-- by iknow... 2007.3.23 --// 동작시 오스냅 일시 해제 방지, 텍스트 정상 위치 입력
			set_var_int(_T("OSMODE"), 0);

            arrow_mode6(led_pt1, mark_size);
			
			//-- by iknow... 2007.3.23 --// 동작시 오스냅 일시 해제 방지, 텍스트 정상 위치 입력
			ads_setvar(_T("OSMODE"), &cu_osm);

            if (st_int == 1) {
                tmp1_led_pt1[0]=led_pt1[0];
                tmp1_led_pt1[1]=led_pt1[1];
                tmp1_led_pt1[2]=led_pt1[2];
                st_int = 0;
            }
    }
    while (loop6) {
        //_MSGTable(526);
		//if  (ads_getpoint(led_pt1,MsgBUF/*"\n>>  Next  point  : "*/,  led_pt1)  != RTNORM)
		if  (acedGetPoint(led_pt1,_T("\n다음 화살표 삽입점 지정/<삽입종료(Enter)>: "),  led_pt1)  != RTNORM)  
                loop6 = 0;
        else {
			//-- by iknow... 2007.3.23 --// 동작시 오스냅 일시 해제 방지, 텍스트 정상 위치 입력
			set_var_int(_T("OSMODE"), 0);

            arrow_mode6(led_pt1, mark_size);

			//-- by iknow... 2007.3.23 --// 동작시 오스냅 일시 해제 방지, 텍스트 정상 위치 입력
			ads_setvar(_T("OSMODE"), &cu_osm);

        }
        if (loop6 == 0 && st_int == 0) {
            //_MSGTable(678);
			//if  (ads_getpoint(tmp1_led_pt1,MsgBUF/*"\n>>Second  point :  "*/, led_pt2) != RTNORM)
			if  (acedGetPoint(tmp1_led_pt1,_T("\n지시선 꺽인점 지정:  "), led_pt2) != RTNORM)  
                    return;
            else {

				//-- by iknow... 2007.3.23 --// 동작시 오스냅 일시 해제 방지, 텍스트 정상 위치 입력
				set_var_int(_T("OSMODE"), 0);

                ads_command(RTSTR, _T("line"), RTPOINT, tmp1_led_pt1, RTPOINT, led_pt2, RTSTR, _T(""), RTNONE);  

				//-- by iknow... 2007.3.23 --// 동작시 오스냅 일시 해제 방지, 텍스트 정상 위치 입력
				ads_setvar(_T("OSMODE"), &cu_osm);

                //_MSGTable(871);
				//if  (ads_getpoint(led_pt2,MsgBUF/*"\n>>  Rocation   point  :  "*/, led_pt3) != RTNORM)
				if  (acedGetPoint(led_pt2,_T("\n지시선 끝점 지정: "), led_pt3) != RTNORM)  
                        return;
                else {
                    if (length_mode == 2) {
                        ads_polar(led_pt2, 0, length_int, led_pt3);
                    }
					
					//-- by iknow... 2007.3.23 --// 동작시 오스냅 일시 해제 방지, 텍스트 정상 위치 입력
					set_var_int(_T("OSMODE"), 0);

                    ads_command(RTSTR, _T("line"), RTSTR, _T("@"), RTPOINT, led_pt3, 
                        RTSTR, _T(""), RTNONE); 
                }
            }

			//-- by iknow... 2007.3.23 --// 동작시 오스냅 일시 해제 방지, 텍스트 정상 위치 입력
			ads_setvar(_T("OSMODE"), &cu_osm);

/************************   TEXT DRAW ***************************/
            while (loop == 1) {
                Make_Clayer(let_layer);
                set_color(let_color);
                txt_hight = _tstof(led_txt_size);
                ads_polar(led_pt2, DTR(270), txt_hight * 1.500, tmp2_led_pt2);
                if (led_pt1[0] < led_pt3[0])
//	modified by iknow
//                  ads_polar(led_pt3,DTR(0),dim_txt.resval.rreal*cu_dsc.resval.rreal,tmp1_led_pt1);
                    ads_polar(led_pt3,DTR(0),txt_hight * 0.3,tmp_txt_pt);
                else if (led_pt1[0] > led_pt3[0])
//	modified by iknow
//                  ads_polar(led_pt3,DTR(180),dim_txt.resval.rreal*cu_dsc.resval.rreal, tmp1_led_pt1);
					ads_polar(led_pt3,DTR(180),txt_hight * 0.3, tmp_txt_pt);

                //_MSGTable(911);
				//ads_printf(MsgBUF/*"\n>> Press  <D> to  use Leader Text  Library : "*/);
				if (ads_getstring(1,_T("\n라이브러리 대화상자(D)/<문자 입력> : "), txt_str) != RTNORM)  
                    return;
                if (_tcslen(txt_str) >= 1) {  
                    if ((((((txt_str[0] == _T('D'))) || ((txt_str[0] == _T('d')))) &&  
                        (_tcslen(txt_str) == 1))) && (_tcslen(txt_str) == 1)){  
                        //LTL_A();
                        LTLMain();
                        _tcscpy(tmp_get_name,ltl_tmp_get_name); 
						while (tmp_get_name[_tcslen(tmp_get_name)-1] &&  
							tmp_get_name[_tcslen(tmp_get_name)-1] == _T(' ')) 
							tmp_get_name[_tcslen(tmp_get_name)-1] = _T('\0'); 
                        dcl_txt = 1;
                    }
// modified by iknow
/*
                    if (txt_mode == 1) {
                        if (dcl_txt == 1) strcpy(txt_str, tmp_get_name);
                        if (led_pt1[0] < led_pt3[0]) {
                            ads_command(RTSTR, "text", RTSTR, "j", RTSTR, "ML", RTPOINT,tmp1_led_pt1,  
							            RTSTR,led_txt_size, RTSTR,  led_angle, 
                                        RTSTR,txt_str, RTNONE);
                        }
                        if (led_pt1[0] > led_pt3[0]) {
                            ads_command(RTSTR,"text", RTSTR, "j", RTSTR,"MR", RTPOINT,tmp1_led_pt1,  
							            RTSTR,led_txt_size, RTSTR,led_angle, 
                                        RTSTR,txt_str, RTNONE);
                        }

                        txt_mode = 0; dcl_txt = 0;
                        if (i++ == 40) loop = 0;
                    }
                    else {
                        if (dcl_txt == 1) strcpy(txt_str, tmp_get_name);
						ads_command(RTSTR, "text", RTSTR, "", RTSTR, txt_str, RTNONE);
                        if (i++ == 40) loop = 0;
                        dcl_txt = 0;
                    }
*/
                    if (txt_mode == 1) {
//						ads_polar(tmp_txt_pt, DTR(270), txt_hight * 1.5, tmp_txt_pt);//  added by iknow
						if (dcl_txt == 1) _tcscpy(txt_str, tmp_get_name);  
						if (led_pt1[0] <= led_pt3[0]) _tcscpy(text_LR, _T("ML"));  
						else _tcscpy(text_LR, _T("MR"));  
                        ads_command(RTSTR,_T("text"), RTSTR, _T("j"), RTSTR,text_LR, RTPOINT,tmp_txt_pt,    
									RTSTR,led_txt_size,RTSTR,led_angle,RTSTR,txt_str, RTNONE);
						txt_mode = 0; dcl_txt = 0;
                        if (i++ == 40) loop = 0;
					}
                    else {
						led_dist = led_dist + (txt_hight * 1.50000); //	added by iknow
						ads_polar(tmp_txt_pt, DTR(270), led_dist, tmp_txt_pt);//  added by iknow
                        if (dcl_txt == 1) _tcscpy(txt_str, tmp_get_name);  
//	modified by iknow
//						ads_command(RTSTR, "text", RTSTR, "", RTSTR, txt_str, RTNONE);
                        ads_command(RTSTR,_T("text"), RTSTR, _T("j"), RTSTR,text_LR, RTPOINT,tmp_txt_pt,    
									RTSTR,led_txt_size,RTSTR,led_angle,RTSTR,txt_str, RTNONE);
                        if (i++ == 40) loop = 0;
                        dcl_txt = 0;
                    }
                }
                else
                  loop = 0;

            }
/************************   TEXT DRAW ***************************/
        }
    }

}

void point_draw7()
{
    int loop1 = 1, ledcount = 0,ledc = 1;
    ads_real led_dist = 0.0,led_23dist = 0.0,led_23ang = 0.0;
    ads_point led_pt4;
    int loop = 1, loop7 =1, st_int=1;
    ads_real length_int;
    ads_point led_pt1, led_pt2, led_pt3;
    TCHAR txt_str[50]=_T("\0");  
	TCHAR text_LR[4] = _T("\0");	//	added by iknow    

    ads_point tmp1_led_pt1, tmp2_led_pt2, tmp3_led_pt3;
	ads_point tmp_txt_pt; // added by iknow
    ads_point inters_point, pre_inters_point; // added by iknow

    ads_real  txt_hight, mark_size;

    Make_Clayer(led_layer);
    set_color(led_color);
    //ads_command(RTSTR, "orthomode", RTSTR, "1", 0);
	set_var_int(_T("orthomode"), 1);  
	mark_size= _tstof(led_mark_size);
	length_int = _tstof(led_line_length);
    //_MSGTable(430);
	//if (ads_getpoint(NULL,MsgBUF/*"\n>> Pick point : "*/, led_pt1) != RTNORM)
	if (acedGetPoint(NULL,_T("\n지시선 시작점 지정: "), led_pt1) != RTNORM)  
            loop7 = 0;
    else {
			//-- by iknow... 2007.3.23 --// 동작시 오스냅 일시 해제 방지, 텍스트 정상 위치 입력
			set_var_int(_T("OSMODE"), 0);

            arrow_mode6(led_pt1,mark_size);

			//-- by iknow... 2007.3.23 --// 동작시 오스냅 일시 해제 방지, 텍스트 정상 위치 입력
			ads_setvar(_T("OSMODE"), &cu_osm);

            ledcount = ledcount + 1;
            if (st_int == 1) {
                tmp1_led_pt1[0]=led_pt1[0];
                tmp1_led_pt1[1]=led_pt1[1];
                tmp1_led_pt1[2]=led_pt1[2];
                st_int = 0;
            }
    }
    while (loop7)
    {
        //_MSGTable(526);
		//if  (ads_getpoint(led_pt1,MsgBUF/*"\n>>  Next  point  : "*/,  led_pt1)  != RTNORM)
		if  (acedGetPoint(led_pt1,_T("\n다음 화살표 삽입점 지정/<삽입종료(Enter)>: "),  led_pt1)  != RTNORM)   
                loop7 = 0;
        else {
			//-- by iknow... 2007.3.23 --// 동작시 오스냅 일시 해제 방지, 텍스트 정상 위치 입력
			set_var_int(_T("OSMODE"), 0);

            arrow_mode6(led_pt1,mark_size);

			//-- by iknow... 2007.3.23 --// 동작시 오스냅 일시 해제 방지, 텍스트 정상 위치 입력
			ads_setvar(_T("OSMODE"), &cu_osm);

            ledcount = ledcount + 1;
        }
        if (loop7 == 0 && st_int == 0)
        {
            //_MSGTable(678);
			//if  (ads_getpoint(tmp1_led_pt1,MsgBUF/*"\n>>Second  point : "*/, led_pt2) != RTNORM)
			if  (acedGetPoint(tmp1_led_pt1,_T("\n지시선 꺽인점 지정: "), led_pt2) != RTNORM)  
                    return;
            else
            {
				//-- by iknow... 2007.3.23 --// 동작시 오스냅 일시 해제 방지, 텍스트 정상 위치 입력
				set_var_int(_T("OSMODE"), 0);

                ads_command(RTSTR, _T("line"), RTPOINT, tmp1_led_pt1, RTPOINT, led_pt2,  
                    RTSTR, _T(""), RTNONE);

				//-- by iknow... 2007.3.23 --// 동작시 오스냅 일시 해제 방지, 텍스트 정상 위치 입력
				ads_setvar(_T("OSMODE"), &cu_osm);

                //_MSGTable(871);
				//if  (ads_getpoint(led_pt2,MsgBUF/*"\n>>Rocation point : "*/, led_pt3) != RTNORM)
				if  (acedGetPoint(led_pt2,_T("\n지시선 끝점 지정: "), led_pt3) != RTNORM)  
                        return;
                else {
                    if (length_mode == 2) 
					{
                        ads_polar(led_pt2, 0, length_int, led_pt3);
                    }

					//-- by iknow... 2007.3.23 --// 동작시 오스냅 일시 해제 방지, 텍스트 정상 위치 입력
					set_var_int(_T("OSMODE"), 0);

                    ads_command(RTSTR, _T("line"), RTSTR, _T("@"), RTPOINT, led_pt3,  
                        RTSTR, _T(""), RTNONE); 

					//-- by iknow... 2007.3.23 --// 동작시 오스냅 일시 해제 방지, 텍스트 정상 위치 입력
					ads_setvar(_T("OSMODE"), &cu_osm);
                }
            }

			//-- by iknow... 2007.3.23 --// 동작시 오스냅 일시 해제 방지, 텍스트 정상 위치 입력
			set_var_int(_T("OSMODE"), 0);

			led_23dist = ads_distance(led_pt2,led_pt3);
			led_23ang = ads_angle(led_pt2,led_pt3);
			if (length_mode == 2)
				 ads_polar(led_pt2, ads_angle(led_pt2, led_pt3), length_int, led_pt3);
			ads_command(RTSTR, _T("pline"), RTPOINT, led_pt2,RTPOINT, led_pt3, RTSTR, _T(""), RTNONE);  

			//-- by iknow... 2007.3.23 --// 동작시 오스냅 일시 해제 방지, 텍스트 정상 위치 입력
			ads_setvar(_T("OSMODE"), &cu_osm);

/************************   TEXT DRAW ***************************/
    Cpoint(led_pt4,led_pt2);
	Cpoint(pre_inters_point, led_pt2);
    txt_hight = _tstof(led_txt_size);
    while (loop == 1) {
        Make_Clayer(let_layer);
        set_color(let_color);

        if (led_pt1[0] < led_pt3[0])
//	modified by iknow
//          ads_polar(led_pt3, DTR(0), dim_txt.resval.rreal * cu_dsc.resval.rreal,tmp1_led_pt1);
            ads_polar(led_pt3, DTR(0), txt_hight * 0.3,tmp1_led_pt1);
        else if (led_pt1[0] > led_pt3[0])
//	modified by iknow
//          ads_polar(led_pt3, DTR(180), dim_txt.resval.rreal * cu_dsc.resval.rreal,tmp1_led_pt1);
            ads_polar(led_pt3, DTR(180), txt_hight * 0.3,tmp1_led_pt1);
        
		//_MSGTable(911);
		//ads_printf(MsgBUF/*"\n>> Press <D> to use Leader Text Library : "*/);
		if (ads_getstring(1,_T("\n라이브러리 대화상자(D)/<문자 입력> : "), txt_str) != RTNORM)   
            return;
        if (_tcslen(txt_str) >= 1) {  
            if ((((((txt_str[0] == _T('D'))) || ((txt_str[0] == _T('d')))) &&  
                (_tcslen(txt_str) == 1))) && (_tcslen(txt_str) == 1)){  
                //LTL_A();
                LTLMain();
                _tcscpy(tmp_get_name,ltl_tmp_get_name);  
				while (tmp_get_name[_tcslen(tmp_get_name)-1] &&   
						tmp_get_name[_tcslen(tmp_get_name)-1] == _T(' '))   
						tmp_get_name[_tcslen(tmp_get_name)-1] = _T('\0');  
                _tcscpy(txt_str, tmp_get_name);  
            }
// modified by iknow
/*
            if (led_pt1[0] < led_pt3[0]) {
                ads_command(RTSTR,"text", RTSTR, "j", RTSTR,"ML", RTPOINT,tmp1_led_pt1, 
				            RTSTR,led_txt_size, RTSTR,led_angle, RTSTR,txt_str, RTNONE);
            }
*/			
			if (led_pt1[0] <= led_pt3[0]) _tcscpy(text_LR, _T("ML"));  
			else _tcscpy(text_LR, _T("MR"));  
			ads_command(RTSTR,_T("text"), RTSTR, _T("j"), RTSTR,text_LR, RTPOINT,tmp1_led_pt1,    
						RTSTR,led_txt_size,RTSTR,led_angle,RTSTR,txt_str, RTNONE);

            loop1 = 1;
            while (loop1 == 1)
            {
               //_MSGTable(911);
			   //ads_printf(MsgBUF/*"\n>>  Press <D>  to use  Leader Text  Library : "*/);
				if (ads_getstring(1,_T("\n라이브러리 대화상자(D)/<문자 입력> : "), txt_str) != RTNORM)  
                   return;

//added by iknow
			   if(txt_str[0]==_T('\0')) {  
				   loop = 0;
				   loop1 = 0;
			   }


               if (_tcslen(txt_str) >= 1) {  

//	blocked by iknow
//				led_dist = led_dist + (txt_hight * 1.50000);
//              ads_polar(led_pt3,ads_angle(led_pt2,led_pt3),dim_txt.resval.rreal*cu_dsc.resval.rreal, tmp1_led_pt1);

                //ads_polar(led_pt3, DTR(270), txt_hight * 1.5000, tmp3_led_pt3);
                //led_pt3[0] = tmp3_led_pt3[0];
                //led_pt3[1] = tmp3_led_pt3[1];
                //led_pt3[2] = tmp3_led_pt3[2];
                if ((((((txt_str[0] == _T('D'))) || ((txt_str[0] == _T('d')))) &&  
                     (_tcslen(txt_str) == 1))) && (_tcslen(txt_str) == 1)){  
                     //LTL_A();
                     LTLMain();
                     _tcscpy(tmp_get_name,ltl_tmp_get_name);  
					 while (tmp_get_name[_tcslen(tmp_get_name)-1] &&   
						tmp_get_name[_tcslen(tmp_get_name)-1] == _T(' '))  
						tmp_get_name[_tcslen(tmp_get_name)-1] = _T('\0');  
                     _tcscpy(txt_str, tmp_get_name);  
                }

//blocked by iknow
//              ads_command(RTSTR, "text", RTSTR, "", RTSTR, txt_str, RTNONE);

//	added by iknow
// MULITY LINE DRAW
               ads_polar(led_pt4,DTR(270),led_dist+(txt_hight*1.50000),tmp2_led_pt2);
               if (length_mode == 2)
                 ads_polar(tmp2_led_pt2, led_23ang, length_int, tmp3_led_pt3);
               else
                 ads_polar(tmp2_led_pt2, led_23ang, led_23dist, tmp3_led_pt3);

//added by iknow
			   ads_polar(tmp3_led_pt3, ads_angle(tmp2_led_pt2,tmp3_led_pt3), txt_hight * 0.3, tmp_txt_pt);
               ads_inters(led_pt1,led_pt2,tmp2_led_pt2,tmp3_led_pt3,0, inters_point);

		       Make_Clayer(let_layer);
			   set_color(let_color);
			   ads_command(RTSTR, _T("text"), RTSTR, _T("j"), RTSTR,text_LR, RTPOINT,tmp_txt_pt,  
						   RTSTR,led_txt_size, RTSTR,led_angle, RTSTR, txt_str, RTNONE);
			   
               Make_Clayer(led_layer);
               set_color(led_color);

			   //-- by iknow... 2007.3.23 --// 동작시 오스냅 일시 해제 방지, 텍스트 정상 위치 입력
			   set_var_int(_T("OSMODE"), 0);

			   ads_command(RTSTR,_T("pline"), RTPOINT, pre_inters_point, RTSTR, _T("w"),   
				   RTSTR,_T("0.0"), RTSTR,_T("0.0"), RTPOINT ,inters_point, 
				   RTPOINT, tmp3_led_pt3, RTSTR, _T(""), RTNONE);  
				
			   //-- by iknow... 2007.3.23 --// 동작시 오스냅 일시 해제 방지, 텍스트 정상 위치 입력
			   ads_setvar(_T("OSMODE"), &cu_osm);

			   Cpoint(pre_inters_point, inters_point);
               //ledc = ledc + 1;

//	blocked by iknow
/*
            if (ledc > ledcount)
            {
               loop = 0;
               ads_command(RTSTR, "erase",RTSTR, "l", RTSTR, "",RTNONE);
            }
*/
               led_dist = 0.0;
               Cpoint(led_pt4,tmp2_led_pt2);
               Cpoint(led_pt2,tmp2_led_pt2);
               Cpoint(led_pt3,tmp3_led_pt3);
// MULITY LINE DRAW END


               }
               else
                 loop1 = 0;
            }

//	blocked by iknow
/*
// MULITY LINE DRAW
               ads_polar(led_pt4,DTR(270),led_dist+(txt_hight*1.50000),tmp2_led_pt2);
               if (length_mode == 2)
                 ads_polar(tmp2_led_pt2, led_23ang, length_int, tmp3_led_pt3);
               else
                 ads_polar(tmp2_led_pt2, led_23ang, led_23dist, tmp3_led_pt3);

               Make_Clayer(led_layer);
               set_color(led_color);
               ads_command(RTSTR, "pline", RTPOINT, tmp2_led_pt2, RTSTR, "w", 
				           RTSTR,"0.0", RTSTR,"0.0", RTPOINT, tmp3_led_pt3, 
						   RTSTR, "", RTNONE);
               ledc = ledc + 1;
            if (ledc > ledcount)
            {
               loop = 0;
               ads_command(RTSTR, "erase",RTSTR, "l", RTSTR, "",RTNONE);
            }
               led_dist = 0.0;
               Cpoint(led_pt4,tmp2_led_pt2);
               Cpoint(led_pt2,tmp2_led_pt2);
               Cpoint(led_pt3,tmp3_led_pt3);
// MULITY LINE DRAW END
*/
        }

//	blocked by iknow
/*
        else  {
            loop = 0;
            ads_command(RTSTR, "erase",RTSTR, "l", RTSTR, "",RTNONE);
        }
*/

    }
/************************   TEXT DRAW ***************************/

        }
    }
}

/************************  ARROW MODE 1 **********************/
void arrow_mode12(ads_point led_pt1,ads_point led_pt2, ads_point arrow_point,ads_real tmp_size,ads_real mark_size,ads_real angle_int)
{
    ads_point closs_1, closs_2, closs_3, closs_4;
    TCHAR Arrow[_MAX_PATH]=_T("\0"); 

    ads_polar(led_pt1, DTR(135), mark_size*1.05, closs_1);
    ads_polar(led_pt1, DTR(315), mark_size*1.05, closs_2);
    ads_polar(led_pt1, DTR(45),  mark_size*1.05, closs_3);
    ads_polar(led_pt1, DTR(225), mark_size*1.05, closs_4);

    switch (leader_mode) {
        case 1 : case 2 :
			     com_rtstart(0, 0, 0, tmp_size, 0, 0);
                 ads_command(RTSTR,_T("pline"), RTPOINT,led_pt1,     RTSTR,_T("w"),   RTSTR,_T("0.0"),    
					         RTSTR_R,s4,    RTPOINT,arrow_point, RTSTR,  _T("w"),  
							 RTSTR,_T("0.0"),   RTSTR,_T("0.0"),    RTPOINT,led_pt2,  RTSTR,_T(""),  RTNONE); 
				 com_rtsend();
                 break;
        case 3 : _stprintf(Arrow, _T("%s\\symb\\arrow1\0"), acpxDataLocation(8));// modified by iknow  
//      case 3 : sprintf(Arrow, "%s\\libr\\symb\\arrow1\0", acpxDataLocation());

			     ads_command(RTSTR, _T("pline"), RTPOINT, led_pt1, RTPOINT, led_pt2, 
                             RTSTR, _T(""), RTNONE); 
				 com_rtstart(0, 0, 0, mark_size*2, RTD(angle_int), 0 );
                 ads_command(RTSTR, _T("insert"), RTSTR,Arrow, RTPOINT,led_pt1, 
                             RTSTR_R,s4,       RTSTR,_T(""),    RTSTR_R,s5, RTNONE); 
				 com_rtsend();
                 break;
        case 4 : ads_command(RTSTR, _T("pline"), RTPOINT, led_pt1, RTPOINT, led_pt2, 
                             RTSTR, _T(""), RTNONE); 
                 com_rtstart(0, 0, 0, mark_size*2, 0, 0); 
                 ads_command(RTSTR, _T("donut"), RTSTR,_T("0.0"), RTSTR_R, s4, 
                             RTPOINT, led_pt1, RTSTR, _T(""), RTNONE); 
				 com_rtsend();

                 break;
        case 5 : com_rtstart(0, 0, 0, mark_size*1.5, 0, 0);
			     ads_command(RTSTR, _T("circle"), RTPOINT, led_pt1, RTSTR, _T("d"),  
				             RTSTR_R,s4, RTNONE);
			     com_rtsend();
                 ads_command(RTSTR,_T("line"), RTPOINT, closs_1, RTPOINT, closs_2, 
                             RTSTR,_T(""), RTNONE); 
                 ads_command(RTSTR,_T("line"), RTPOINT, closs_3, RTPOINT, closs_4, 
                             RTSTR,_T(""), RTNONE); 
                 ads_command(RTSTR,_T("pline"), RTPOINT, led_pt1, RTSTR, _T("w"), 
                             RTSTR,_T("0.0"), RTSTR,_T("0.0"), RTPOINT, led_pt2, RTSTR, _T(""),RTNONE); 
                 break;
        case 6 : com_rtstart(0, 0, 0, mark_size*0.75, mark_size*1.5, 0);
			     ads_command(RTSTR,_T("circle"), RTPOINT,led_pt1, RTSTR,_T("d"), 
                             RTSTR_R,s4, RTNONE);
                 ads_command(RTSTR, _T("circle"), RTPOINT, led_pt1, RTSTR, _T("d"), 
                             RTSTR_R,s5, RTNONE);
				 com_rtsend();
                 ads_command(RTSTR,_T("pline"), RTPOINT,led_pt1, RTSTR, _T("w"), 
                             RTSTR,_T("0.0"),   RTSTR,_T("0.0"), RTPOINT, led_pt2, RTSTR, _T(""), RTNONE); 
                 break;
        case 7 : com_rtstart(0, 0, 0, mark_size*1.5, 0, 0);
			     ads_command(RTSTR, _T("circle"), RTPOINT, led_pt1, RTSTR, _T("d"), 
                             RTSTR_R,s4,  RTNONE);
				 com_rtsend();
                 ads_command(RTSTR,_T("pline"), RTPOINT, led_pt1, RTSTR, _T("w"), 
                             RTSTR,_T("0.0"),   RTSTR,_T("0.0"), RTPOINT, led_pt2, RTSTR, _T(""), RTNONE); 
                 break;
        case 8 : ads_command(RTSTR,_T("line"), RTPOINT, closs_1, RTPOINT, closs_2, 
                             RTSTR,_T(""), RTNONE); 
                 ads_command(RTSTR,_T("line"), RTPOINT, closs_3, RTPOINT, closs_4, 
                             RTSTR,_T(""), RTNONE); 
                 ads_command(RTSTR,_T("pline"), RTPOINT, led_pt1, RTSTR, _T("w"), 
                             RTSTR,_T("0.0"),   RTSTR,_T("0.0"), RTPOINT, led_pt2, RTSTR, _T(""), RTNONE); 
                 break;
        case 9 : ads_command(RTSTR, _T("line"), RTPOINT, closs_1, RTPOINT, closs_2, 
                             RTSTR, _T(""), RTNONE); 
                 ads_command(RTSTR, _T("pline"), RTPOINT, led_pt1, RTSTR, _T("w"), 
                             RTSTR,_T("0.0"),     RTSTR,_T("0.0"), RTPOINT, led_pt2, RTSTR, _T(""), RTNONE); 
                 break;

    }

}


/************************  ARROW MODE 3 **********************/
void arrow_mode3(ads_point led_pt1,ads_point led_pt2, ads_point arrow_point,ads_real tmp_size,ads_real mark_size,ads_real angle_int)
{
    TCHAR Arrow[_MAX_PATH]=_T("\0"); 
    ads_point closs_1, closs_2, closs_3, closs_4;

    ads_polar(led_pt1, DTR(135), mark_size*1.05, closs_1);
    ads_polar(led_pt1, DTR(315), mark_size*1.05, closs_2);
    ads_polar(led_pt1, DTR(45),  mark_size*1.05, closs_3);
    ads_polar(led_pt1, DTR(225), mark_size*1.05, closs_4);
    switch (leader_mode) {
        case 1 : case 2 :
	             com_rtstart(0, 0, 0, tmp_size, 0, 0);			     
                 ads_command(RTSTR,_T("pline"), RTPOINT, led_pt1,     RTSTR, _T("w"),  RTSTR,_T("0.0"), 
                             RTSTR_R,s4,    RTPOINT, arrow_point, RTSTR,  _T("w"), RTSTR,_T("0.0"),  
                             RTSTR,_T("0.0"),   RTPOINT, led_pt2,     RTSTR, _T(""),   RTNONE); 
				 com_rtsend();
                 break;

        case 3 : _stprintf(Arrow, _T("%s\\symb\\arrow1\0"), acpxDataLocation(8));// modified by iknow     
//      case 3 : sprintf(Arrow, "%s\\libr\\symb\\arrow1\0", acpxDataLocation());
                 ads_command(RTSTR, _T("pline"), RTPOINT, led_pt1, RTPOINT, led_pt2, 
                             RTSTR, _T(""), RTNONE); 
				 com_rtstart(0, 0, 0, mark_size*2, RTD(angle_int), 0);
                 ads_command(RTSTR, _T("insert"),  RTSTR,Arrow, RTPOINT,led_pt1, 
                             RTSTR_R,s4,      RTSTR,_T(""),    RTSTR_R,s5,     RTNONE); 
				 com_rtsend();
                 break;
        case 4 : ads_command(RTSTR, _T("pline"), RTPOINT, led_pt1, RTPOINT, led_pt2, 
                             RTSTR, _T(""), RTNONE); 
                 com_rtstart(0, 0, 0, mark_size*2, 0, 0);  
                 ads_command(RTSTR, _T("donut"),    RTSTR,_T("0.0"), RTSTR_R,s4, 
                             RTPOINT, led_pt1,  RTSTR, _T(""),   RTNONE); 
				 com_rtsend();
                 break;
        case 5 : com_rtstart(0, 0, 0, mark_size*1.5, 0, 0);   
                 ads_command(RTSTR,_T("circle"), RTPOINT, led_pt1, RTSTR, _T("d"), 
                             RTSTR_R,s4, RTNONE);
				 com_rtsend();
                 ads_command(RTSTR,_T("line"), RTPOINT, closs_1, RTPOINT, closs_2, 
                             RTSTR,_T(""), RTNONE); 
                 ads_command(RTSTR,_T("line"), RTPOINT, closs_3, RTPOINT, closs_4, 
                             RTSTR,_T(""), RTNONE); 
                 ads_command(RTSTR,_T("pline"), RTPOINT, led_pt1, RTSTR, _T("w"), 
                             RTSTR,_T("0.0"), RTSTR,_T("0.0"), RTPOINT, led_pt2, RTSTR, _T(""), 
                             RTNONE);
                 break;
        case 6 : com_rtstart(0, 0, 0, mark_size*0.75, mark_size*1.5, 0);
                 ads_command(RTSTR,_T("circle"), RTPOINT, led_pt1, RTSTR, _T("d"), 
                             RTSTR_R,s4,     RTNONE);
                 ads_command(RTSTR,_T("circle"), RTPOINT, led_pt1, RTSTR, _T("d"), 
                             RTSTR_R, s5, RTNONE);
				 com_rtsend();
                 ads_command(RTSTR, _T("pline"), RTPOINT, led_pt1, RTSTR, _T("w"), 
                             RTSTR,_T("0.0"), RTSTR,_T("0.0"), RTPOINT, led_pt2, RTSTR, _T(""), 
                             RTNONE);
                 break;
        case 7 : com_rtstart(0, 0, 0, mark_size*1.5, 0, 0);
                 ads_command(RTSTR,_T("circle"), RTPOINT, led_pt1, RTSTR, _T("d"), 
                             RTSTR_R,s4, RTNONE);
				 com_rtsend();
                 ads_command(RTSTR, _T("pline"), RTPOINT, led_pt1, RTSTR, _T("w"), 
                             RTSTR,_T("0.0"), RTSTR,_T("0.0"), RTPOINT, led_pt2, RTSTR, _T(""), 
                             RTNONE);
                 break;
        case 8 : 
                 ads_command(RTSTR, _T("line"), RTPOINT, closs_1, RTPOINT, closs_2, 
                             RTSTR, _T(""), RTNONE); 
                 ads_command(RTSTR, _T("line"), RTPOINT, closs_3, RTPOINT, closs_4, 
                             RTSTR, _T(""), RTNONE); 
                 ads_command(RTSTR, _T("pline"), RTPOINT, led_pt1, RTSTR, _T("w"), 
                             RTSTR, _T("0.0"), RTSTR,_T("0.0"), RTPOINT, led_pt2, RTSTR, _T(""), 
                             RTNONE);
                 break;
        case 9 :
                 ads_command(RTSTR, _T("line"), RTPOINT, closs_1, RTPOINT, closs_2, 
                              RTSTR, _T(""), RTNONE); 
                 ads_command(RTSTR, _T("pline"), RTPOINT, led_pt1, RTSTR, _T("w"), 
                             RTSTR, _T("0.0"), RTSTR,_T("0.0"), RTPOINT, led_pt2, RTSTR, _T(""), 
                             RTNONE);
                 break;
    }

}
//leader4,arrow7
/************************  ARROW MODE 4 **********************/
void arrow_mode4(ads_point led_pt1,ads_point led_pt2, ads_point led_pt3, ads_point arrow_point,ads_real tmp_size,ads_real mark_size,ads_real angle_int)
{
    TCHAR Arrow[_MAX_PATH]=_T("\0"); 
    ads_point closs_1, closs_2, closs_3, closs_4;

    ads_polar(led_pt1, DTR(135), mark_size*1.05, closs_1);
    ads_polar(led_pt1, DTR(315), mark_size*1.05, closs_2);
    ads_polar(led_pt1, DTR(45),  mark_size*1.05, closs_3);
    ads_polar(led_pt1, DTR(225), mark_size*1.05, closs_4);
    switch (leader_mode) {
        case 1 : case 2 :
			     com_rtstart(0, 0, 0, tmp_size, 0, 0);			     
                 ads_command(RTSTR,_T("pline"), RTPOINT, led_pt1, RTSTR, _T("w"), RTSTR,_T("0.0"), 
                             RTSTR_R,s4,  RTPOINT, arrow_point, RTSTR,  _T("w"), RTSTR,_T("0.0"),  
                             RTSTR,_T("0.0"), RTSTR, _T(""), RTNONE); 
				 com_rtsend();
                 ads_command(RTSTR,_T("pline"), RTSTR,_T("@"), RTSTR,_T("a"), RTSTR,_T("s"), RTPOINT,led_pt2, 
                             RTPOINT, led_pt3, RTSTR, _T(""),RTNONE); 
                 break;
        case 3 : _stprintf(Arrow, _T("%s\\symb\\arrow1\0"), acpxDataLocation(8));// modified by iknow          
//      case 3 : sprintf(Arrow, "%s\\libr\\symb\\arrow1\0", acpxDataLocation());
                 ads_command(RTSTR,_T("pline"),  RTPOINT,led_pt1,  RTSTR,_T("a"),  RTSTR,_T("s"),RTPOINT, led_pt2, 
                              RTPOINT, led_pt3, RTSTR, _T(""),RTNONE); 
				 com_rtstart(0, 0, 0, mark_size*2, RTD(angle_int), 0);
                 ads_command(RTSTR, _T("insert"),   RTSTR,Arrow,  RTPOINT,led_pt1, 
                             RTSTR_R,s4,       RTSTR,_T(""),     RTSTR_R,s5,   RTNONE); 
				 com_rtsend();
                 break;
        case 4 : ads_command(RTSTR,  _T("pline"),  RTPOINT,  led_pt1,  RTSTR,  _T("a"),  RTSTR,_T("s"), 
					         RTPOINT, led_pt2, RTPOINT, led_pt3, RTSTR, _T(""),RTNONE); 
                 com_rtstart(0, 0, 0, mark_size*2, 0, 0);  
                 ads_command(RTSTR, _T("donut"), RTSTR,_T("0.0"), RTSTR_R,s4, 
                             RTPOINT, led_pt1, RTSTR, _T(""), RTNONE); 
				 com_rtsend();
                
                 break;
        case 5 : com_rtstart(0, 0, 0, mark_size*1.5, 0, 0);   
                 ads_command(RTSTR,_T("circle"), RTPOINT, led_pt1, RTSTR, _T("d"), 
                             RTSTR_R,s4, RTNONE);
				 com_rtsend();
                 ads_command(RTSTR, _T("line"), RTPOINT, closs_1, RTPOINT, closs_2, 
						     RTSTR, _T(""), RTNONE); 
                 ads_command(RTSTR, _T("line"), RTPOINT, closs_3, RTPOINT, closs_4, 
                             RTSTR, _T(""), RTNONE); 
                 ads_command(RTSTR,  _T("pline"),  RTPOINT,  led_pt1,  RTSTR,  _T("a"),  RTSTR,_T("s"), 
					         RTPOINT, led_pt2, RTPOINT, led_pt3, RTSTR, _T(""),RTNONE); 
                 break;
        case 6 : com_rtstart(0, 0, 0, mark_size*0.75, mark_size*1.5, 0);
                 ads_command(RTSTR,_T("circle"), RTPOINT, led_pt1, RTSTR, _T("d"), 
                             RTSTR_R,s4, RTNONE);
                 ads_command(RTSTR,_T("circle"), RTPOINT, led_pt1, RTSTR, _T("d"), 
                             RTSTR_R, s5, RTNONE);
				 com_rtsend();
                 ads_command(RTSTR,  _T("pline"),  RTPOINT,  led_pt1,  RTSTR,  _T("a"),  RTSTR, _T("s"), 
					         RTPOINT, led_pt2, RTPOINT, led_pt3, RTSTR, _T(""),RTNONE); 
                 break;
        case 7 : com_rtstart(0, 0, 0, mark_size*1.5, 0, 0);
                 ads_command(RTSTR,_T("circle"), RTPOINT, led_pt1, RTSTR, _T("d"), 
                             RTSTR_R,s4,     RTNONE);
				 com_rtsend();
                 ads_command(RTSTR,  _T("pline"),  RTPOINT,  led_pt1,  RTSTR,  _T("a"),  RTSTR, _T("s"), 
					         RTPOINT, led_pt2, RTPOINT, led_pt3, RTSTR, _T(""),RTNONE);
                 break;
        case 8 : ads_command(RTSTR, _T("line"), RTPOINT, closs_1, RTPOINT, closs_2, 
					         RTSTR, _T(""), RTNONE); 
                 ads_command(RTSTR, _T("line"), RTPOINT, closs_3, RTPOINT, closs_4, 
                             RTSTR, _T(""), RTNONE); 
                 ads_command(RTSTR,  _T("pline"),  RTPOINT,  led_pt1,  RTSTR,  _T("a"),  RTSTR, _T("s"), 
					         RTPOINT, led_pt2, RTPOINT, led_pt3, RTSTR, _T(""),RTNONE); 
                 break;
        case 9 : ads_command(RTSTR, _T("line"), RTPOINT, closs_1, RTPOINT, closs_2, 
                             RTSTR, _T(""), RTNONE); 
                 ads_command(RTSTR,  _T("pline"),  RTPOINT,  led_pt1,  RTSTR,  _T("a"),  RTSTR,_T("s"), 
					         RTPOINT, led_pt2, RTPOINT, led_pt3, RTSTR, _T(""),RTNONE); 
                 break;
    }
}


/************************  ARROW MODE 5 **********************/
void arrow_mode5(ads_point led_pt1,ads_point led_pt2, ads_point arrow_point,ads_real tmp_size,ads_real mark_size,ads_real angle_int)
{
    TCHAR Arrow[_MAX_PATH]=_T("\0"); 
    ads_point closs_1, closs_2, closs_3, closs_4;
    ads_point pol_pt1, pol_pt2, pol_pt3, tmp1_led_pt1;
    ads_real  angle_05, angle_15;
    ads_real angle_dis, angle_dis1;

    ads_polar(led_pt1, DTR(135), mark_size*1.05, closs_1);
    ads_polar(led_pt1, DTR(315), mark_size*1.05, closs_2);
    ads_polar(led_pt1, DTR(45),  mark_size*1.05, closs_3);
    ads_polar(led_pt1, DTR(225), mark_size*1.05, closs_4);
    angle_dis = ads_distance(led_pt1, led_pt2);
    angle_05 = PI * 0.5;
    angle_15 = PI * 1.5;
    angle_dis1 = angle_dis / 5;
    ads_polar(led_pt1, angle_int, angle_dis1 * 4, tmp1_led_pt1);
    ads_polar(tmp1_led_pt1, angle_05, angle_dis1, pol_pt1);
    ads_polar(led_pt1, angle_int, angle_dis1, tmp1_led_pt1);
    ads_polar(tmp1_led_pt1, angle_15, angle_dis1, pol_pt2);
    ads_polar(led_pt1, angle_int, angle_dis1 * 4.5, tmp1_led_pt1);
    ads_polar(tmp1_led_pt1, angle_05, angle_dis1 * 0.25, pol_pt3);
    switch (leader_mode) {
        case 1 : case 2 :
			     com_rtstart(0, 0, 0, tmp_size, 0, 0);			     
                 ads_command(RTSTR,_T("pline"), RTPOINT, led_pt1, RTSTR, _T("w"), RTSTR,_T("0.0"), 
                             RTSTR_R,s4,  RTPOINT, arrow_point, RTSTR,  _T("w"), RTSTR,_T("0.0"),  
                             RTSTR,_T("0.0"), RTSTR, _T(""), RTNONE); 
				 com_rtsend();
                 ads_command(RTSTR, _T("pline"), RTSTR, _T("@"), RTPOINT, pol_pt1, 
                             RTPOINT, pol_pt2, RTPOINT, pol_pt3, RTPOINT, led_pt2,
                             RTSTR, _T(""), RTNONE); 
                 break;
        case 3 : _stprintf(Arrow, _T("%s\\symb\\arrow1\0"), acpxDataLocation(8));//modified by iknow    
//      case 3 : sprintf(Arrow, "%s\\libr\\symb\\arrow1\0", acpxDataLocation());
				 com_rtstart(0, 0, 0, mark_size*2, RTD(angle_int), 0);
                 ads_command(RTSTR, _T("insert"), RTSTR,Arrow, RTPOINT,led_pt1,  
                             RTSTR_R,s4,       RTSTR,_T(""),    RTSTR_R,s5, RTNONE);  
				 com_rtsend();                 
				 ads_command(RTSTR, _T("pline"), RTPOINT, led_pt1, RTPOINT, pol_pt1,  
                             RTPOINT, pol_pt2, RTPOINT, pol_pt3, RTPOINT, led_pt2,
                             RTSTR, _T(""), RTNONE);  
                 break;
        case 4 : com_rtstart(0, 0, 0, mark_size*2, 0, 0);  
                 ads_command(RTSTR, _T("donut"), RTSTR,_T("0.0"), RTSTR_R,s4,  
                             RTPOINT, led_pt1, RTSTR, _T(""), RTNONE);  
				 com_rtsend();
                 ads_command(RTSTR, _T("pline"), RTPOINT, led_pt1, RTPOINT, pol_pt1,  
                             RTPOINT, pol_pt2, RTPOINT, pol_pt3, RTPOINT, led_pt2,
                             RTSTR, _T(""), RTNONE);  
                 break;
        case 5 : com_rtstart(0, 0, 0, mark_size*1.5, 0, 0);   
                 ads_command(RTSTR,_T("circle"), RTPOINT, led_pt1, RTSTR, _T("d"),  
                             RTSTR_R,s4, RTNONE);
				 com_rtsend();    
                 ads_command(RTSTR, _T("line"), RTPOINT, closs_1, RTPOINT, closs_2,  
                             RTSTR, _T(""), RTNONE);  
                 ads_command(RTSTR, _T("line"), RTPOINT, closs_3, RTPOINT, closs_4,  
                     RTSTR, _T(""), RTNONE);  
                 ads_command(RTSTR, _T("pline"), RTPOINT, led_pt1, RTPOINT, pol_pt1,  
                 RTPOINT, pol_pt2, RTPOINT, pol_pt3, RTPOINT, led_pt2,
                 RTSTR, _T(""), RTNONE);  
                 break;
        case 6 : com_rtstart(0, 0, 0, mark_size*0.75, mark_size*1.5, 0);
                 ads_command(RTSTR,_T("circle"), RTPOINT, led_pt1, RTSTR, _T("d"),  
                             RTSTR_R,s4, RTNONE);
                 ads_command(RTSTR,_T("circle"), RTPOINT, led_pt1, RTSTR, _T("d"),  
                             RTSTR_R,s5, RTNONE);
				 com_rtsend();
			     ads_command(RTSTR, _T("pline"), RTPOINT, led_pt1, RTPOINT, pol_pt1,  
                             RTPOINT, pol_pt2, RTPOINT, pol_pt3, RTPOINT, led_pt2,
                             RTSTR, _T(""), RTNONE);  
                 break;
        case 7 : com_rtstart(0, 0, 0, mark_size*1.5, 0, 0);
                 ads_command(RTSTR,_T("circle"), RTPOINT, led_pt1, RTSTR, _T("d"),  
                             RTSTR_R,s4, RTNONE);
				 com_rtsend();     
                 ads_command(RTSTR, _T("pline"), RTPOINT, led_pt1, RTPOINT, pol_pt1,  
                 RTPOINT, pol_pt2, RTPOINT, pol_pt3, RTPOINT, led_pt2,
                 RTSTR, _T(""), RTNONE);  
                 break;
        case 8 :
                 ads_command(RTSTR, _T("line"), RTPOINT, closs_1, RTPOINT, closs_2,  
                     RTSTR, _T(""), RTNONE);  
                 ads_command(RTSTR, _T("line"), RTPOINT, closs_3, RTPOINT, closs_4,  
                     RTSTR, _T(""), RTNONE);  
                 ads_command(RTSTR, _T("pline"), RTPOINT, led_pt1, RTPOINT, pol_pt1,  
                 RTPOINT, pol_pt2, RTPOINT, pol_pt3, RTPOINT, led_pt2,  
                 RTSTR, _T(""), RTNONE);
                 break;
        case 9 :
                 ads_command(RTSTR, _T("line"), RTPOINT, closs_1, RTPOINT, closs_2,  
                     RTSTR, _T(""), RTNONE);  
                 ads_command(RTSTR, _T("pline"), RTPOINT, led_pt1, RTPOINT, pol_pt1,  
                 RTPOINT, pol_pt2, RTPOINT, pol_pt3, RTPOINT, led_pt2,
                 RTSTR, _T(""), RTNONE);  
                 break;
    }
}


/************************  ARROW MODE 6 **********************/
void arrow_mode6(ads_point led_pt1,ads_real mark_size)
{
    ads_point closs_1, closs_2, closs_3, closs_4;

    ads_polar(led_pt1, DTR(135), mark_size*1.05, closs_1);
    ads_polar(led_pt1, DTR(315), mark_size*1.05, closs_2);
    ads_polar(led_pt1, DTR(45),  mark_size*1.05, closs_3);
    ads_polar(led_pt1, DTR(225), mark_size*1.05, closs_4);
    if(leader_mode == 1)
       leader_mode = 4;
    switch (leader_mode) {
        case 4 : com_rtstart(0, 0, 0, mark_size*2, 0, 0 );
			     ads_command(RTSTR, _T("donut"), RTSTR, _T("0.0"), RTSTR_R,s4, 
                             RTPOINT, led_pt1, RTSTR, _T(""), RTNONE); 
				 com_rtsend();
                 break;
        case 5 : com_rtstart(0, 0, 0, mark_size*1.5, 0, 0);
                 ads_command(RTSTR,_T("circle"), RTPOINT, led_pt1, RTSTR, _T("d"), 
                             RTSTR_R,s4, RTNONE);
				 com_rtsend();
                 ads_command(RTSTR, _T("line"), RTPOINT, closs_1, RTPOINT, closs_2, 
                             RTSTR, _T(""), RTNONE); 
                 ads_command(RTSTR, _T("line"), RTPOINT, closs_3, RTPOINT, closs_4, 
                             RTSTR, _T(""), RTNONE); 
                 break;
        case 6 : com_rtstart(0, 0, 0, mark_size*0.75, mark_size*1.5, 0);
                 ads_command(RTSTR,_T("circle"), RTPOINT, led_pt1, RTSTR, _T("d"), 
                             RTSTR_R,s4, RTNONE);
                 ads_command(RTSTR,_T("circle"), RTPOINT, led_pt1, RTSTR, _T("d"), 
                             RTSTR_R,s5, RTNONE);
				 com_rtsend();
                 break;
        case 7 : com_rtstart(0, 0, 0, mark_size*1.5, 0, 0);
                 ads_command(RTSTR, _T("circle"), RTPOINT,led_pt1,  RTSTR, _T("d"), 
                             RTSTR_R,s4,      RTNONE);
				 com_rtsend();
                 break;
        case 8 :
                 ads_command(RTSTR, _T("line"), RTPOINT, closs_1, RTPOINT, closs_2, 
                             RTSTR, _T(""), RTNONE); 
                 ads_command(RTSTR, _T("line"), RTPOINT, closs_3, RTPOINT, closs_4, 
                             RTSTR, _T(""), RTNONE); 
                 break;
        case 9 :
                 ads_command(RTSTR, _T("line"), RTPOINT, closs_1, RTPOINT, closs_2, 
                             RTSTR, _T(""), RTNONE); 
                 break;
    }
}
/*****************************************************************/

struct   ulinelist  *updlineAlloc(void)
{
	return (( struct ulinelist *) malloc(sizeof(struct ulinelist)));
}

struct DIM_STYLE *dimAlloc(void)		//	added by iknow - 2003/01/07
{
    return ((struct DIM_STYLE *) malloc(sizeof(struct DIM_STYLE)));
}


void dimheadset(ads_hdlg HDLG,TCHAR *k_style)  
{
    struct resbuf *ret=NULL, *asso=NULL;
    struct DIM_STYLE *TMP_P=NULL, *TMP_OLD=NULL;
	int cnt=0;

//    if(DIM_HEAD == NULL)
//    {
       //DIM_HEAD = dimAlloc();
       ads_start_list(HDLG, k_style, LIST_NEW, 0);
       ret = ads_tblnext(_T("STYLE"), 1);  
       asso = assoc(ret, 2);
       //_tcscpy(DIM_HEAD->_STYLE_LIST, asso->resval.rstring);  
	   _tcscpy(STYArray[cnt].StyleName, asso->resval.rstring);  
       ads_add_list(asso->resval.rstring);
       //TMP_OLD = DIM_HEAD;
       while (TRUE)
       {
		   ret = ads_tblnext(_T("STYLE"), 0);  
           if (ret == NULL) break;
           cnt++;
           asso = assoc(ret, 2);
           //TMP_P = dimAlloc(); 
           //_tcscpy(TMP_P->_STYLE_LIST, asso->resval.rstring);  
		   _tcscpy(STYArray[cnt].StyleName, asso->resval.rstring);  
           ads_add_list(asso->resval.rstring);
           //TMP_OLD->next = TMP_P;
           //TMP_OLD = TMP_P;
       }
       //TMP_OLD->next = NULL;
       ads_end_list();
       ads_relrb(ret);
}

