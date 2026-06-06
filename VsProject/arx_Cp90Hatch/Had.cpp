#include "stdafx.h"
#include "geassign.h"	//-- by iknow... 2004.04.27 --//

/*----- Header file define -----*/
#include "header.h"


//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpVersion.h"
//#include "CpMacro.h"
//#include "cvar.h"
//#include "common.h"
//#include "IsActiveCmd.h"
//#include "swlock.h"


//-- by iknow... 2007.3.26 --// 사선, 수평 각도 해치 루틴 분할...
double g_dHatchBaseAng = 0.0;




#include "had.h"


#ifdef  WIN 
#define WIN_VER 1
#else
#define WIN_VER 0
#endif


//-- by iknow... 2005.5.17 --// refactoring...
TCHAR PAT_NAME[16] = {0};


/*-------------------------------------------------------------------*/
//	added by iknow... 2003/01/07	from commaonvar.h

short pcolor;
int acadhattype;
TCHAR outstr[200][15];  
int start;

unsigned short StandardWallType;
struct resbuf *rbp,*rbp1;

int Search_Clayer(TCHAR *layname); 
int autoscale_xdata(TCHAR *asc_str); 

//-- by iknow... 2007.4.4 --// CommonArx 사용...
//struct resbuf *lastrb(struct resbuf *rb);

int cadp_help(TCHAR *cmd_name,short sld_exist);	//added by iknow...         



extern "C"
void HatchDraw()
{
    ads_printf(_T("\n>> Hatch Draw")); 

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

//-- by iknow... 2006.6.20 --// autocad lt 2007 지원
	_tcscpy(PAT_NAME, L"SmartCAD");
	//_tcscpy(PAT_NAME, acprIsLT()?_T("aclt"):_T("acad"));

	// ryu code : cpads_init()과, cpads_reco()를 HAD() 내부로 삽입시 phatch()가 호출되고
	//			  두번씩 호출하게 되어 osnap 등 초기화 된다.
	cpads_init();

	HAD();
	
	cpads_reco();
	ads_retvoid();
}

/*-------------------------------------------------------------------*/
int HAD()
{
   int i,status,tmphatdrawif;
   ads_hdlg hdlg;
   TCHAR temp[50]=_T("\0"), slidename[50]=_T("\0"), key[50]=_T("\0"),strhatdrawif[50]=_T("\0");       

   TCHAR *KeyArray1[]={ _T("phat_l_name1"), _T("phat_lay_image"), 
                       _T("phat_n_option"),    _T("phat_o_option"),    _T("phat_i_option"), 
                       _T("phat_exploded"),    _T("hat_pat"),_T("phat_hatscale"),    _T("phat_hatangle"), 
                       _T("phat_hatspacing1"), _T("phat_hatspacing2"), _T("0"), 
                       _T("1"),    _T("2"),   _T("3")}; 

   TCHAR *IconType1[]={_T("CADP1(hatd01)"),_T("CADP1(hatd02)"),_T("CADP1(hatd03)"),_T("CADP1(hatd04)")}; 

   CLIENTFUNC FunType[]={ phat_l_name1,   phat_col_color,
                          phat_n_option,   phat_o_option,    phat_i_option,
                          phat_exploded,   hat_pat,phat_hatscale,    phat_hatangle,
                          phat_hatspacing1,phat_hatspacing2, h_icon,
                          h_icon,   h_icon,   h_icon};
   //if(HAD_Flag == 0)
   //{
	   //cpads_init();
   //   HAD_Flag = 1;
   //}
   //[20120814]JGKang_C13(HATCH)레이어가 없을때 다운되는 현상 수정
   TCHAR temp_hatlayer[20]=_T("");
   if(!Check_Layer(_T("C13"), temp_hatlayer))
	   return RTERROR;
   else
   {
	   if( !isLayerExist(temp_hatlayer) )
		   setLayer(temp_hatlayer);

	     set_var_int(_T("CMDECHO"),0); 
	     setlayer(_T("C13"), temp_hatlayer);
	     set_var_int(_T("CMDECHO"),1);
   }
   _tcscpy(hatlayer, temp_hatlayer);
   //if(_tcscmp(hatlayer,_T("\0"))==0) // by ryu
   //{
	  // TCHAR temp_hatlayer[20]=_T("");
	  // if(!Check_Layer(_T("C13"), temp_hatlayer))
	  // {
		 //  set_var_int(_T("CMDECHO"),0); 
		 //  setlayer(_T("C13"), temp_hatlayer);
		 //  set_var_int(_T("CMDECHO"),1);
	  // }

	  // _tcscpy(hatlayer, temp_hatlayer);
   //}

//	if (strcmpi(hatlayer,"\0") == 0)	//	modified by lado
//		setlayer("C13", hatlayer);
//		strcpy(hatlayer, "0");
//		//strcpy(hatlayer,setlayer("C13"));


	TCHAR str[_MAX_PATH];  
	SearchDCLPath(_T("HATCH.DCL"), str);  
    ::OutputDebugString(str);
    CString strDcl = str;
	if (ads_load_dialog(strDcl, &dclID) != RTNORM)	// modify by iknow - 2003/01/07
//	if(ads_load_dialog(SearchDCLPath("hatch.dcl"), &dclID) != RTNORM)
	{
		//_MSGTable(274);
		//ads_printf(MsgBUF/*"\nCan't find 'hatch.dcl' file!"*/);
		ads_printf(_T("\n<*ERROR*> 'HATCH.DCL' 파일을 찾을 수 없습니다."));  
		cpads_reco();
		ads_retvoid();
		
		return RTERROR;
	}


	if(ads_new_dialog(_T("phatch"),dclID,NULLCB,&hdlg) != RTNORM)  
	{
		//_MSGTable(815);
		//ads_printf(MsgBUF/*"Unable to initialize dialogue box called \n"*/);
		ads_printf(_T("\n<*ERROR*> 대화상자를 초기화 할 수 없습니다."));  
		ads_unload_dialog(dclID);
		cpads_reco();
		ads_retvoid();
		
		return RTERROR;
	}
	
	ads_getvar(_T("acadver"), &AcadVer);  
	if (ads_wcmatch(AcadVer.resval.rstring, _T("13*")) == RTNORM)  
	{
		if (WIN_VER==1)
		{
			ads_mode_tile(hdlg, _T("0"), 1);  
			ads_set_tile(hdlg, _T("1"), _T("1"));  
			hatdrawif=1;
		}
	}

	for(i=0; i<15; i++)
		ads_action_tile(hdlg, KeyArray1[i], FunType[i]);	
	ads_action_tile(hdlg, _T("help"), (CLIENTFUNC)had_help); 

	if(check)
	{
		_stprintf(slidename, _T("CADP1(hat00%d)"), hattype+1); 
		c_sld_image(hdlg, _T("h_image"), slidename); 
	}
	else
	{
		_stprintf(key,_T("%d"),acadhattype); 
		_stprintf(hatname,_T("%s"),outstr[start+acadhattype]); 
		//sprintf(slidename,"acad(%s)",hatname);
		_stprintf(slidename,_T("%s(%s)"),PAT_NAME,hatname); // modified by lado    
		c_sld_image(hdlg,_T("h_image"),slidename); 
	}

	ads_set_tile(hdlg,_T("phat_l_name2"),hatlayer);  
	pcolor = hatcolor;
    if(hatcolor == 256)
    {
		rbp  =ads_tblsearch(_T("layer"), hatlayer, 0);  
		rbp1=assoc(rbp, COLORNUM_GC);
		pcolor=rbp1->resval.rint;		
	}
	col_settile(hdlg, pcolor,_T("phat_lay_image"),_T("lay_text"));  
	if(hatcolor == 256)
		ads_set_tile(hdlg, _T("lay_text"), _T("BYLAYER")); 

	switch(hatnoiif)
	{ 
    case _T('N'): 
		//c_sld_image(hdlg,"phat_icon_noi","acad(h-normal)");
		_stprintf(slidename,_T("%s(h-normal)"),PAT_NAME); // modified by lado         
		c_sld_image(hdlg,_T("phat_icon_noi"),slidename); // modified by lado              
		ads_set_tile(hdlg,_T("phat_n_option"),_T("1")); 
		break;
		
    case _T('O'):    
		//c_sld_image(hdlg,"phat_icon_noi","acad(h-outer)");
		_stprintf(slidename,_T("%s(h-outer)"),PAT_NAME); // modified by lado   
		c_sld_image(hdlg,_T("phat_icon_noi"),slidename); // modified by lado   
		ads_set_tile(hdlg,_T("phat_o_option"),_T("1"));   
		break;
		
    case _T('I'): 
		//c_sld_image(hdlg,"phat_icon_noi","acad(h-ignore)");
		_stprintf(slidename,_T("%s(h-ignore)"),PAT_NAME); // modified by lado  
		c_sld_image(hdlg,_T("phat_icon_noi"),slidename); // modified by lado    
		ads_set_tile(hdlg,_T("phat_i_option"),_T("1"));   
		break;
	}
   
	if(check)
	{
		switch(hattype)
		{
		case 0: _tcscpy(hatname,_T("U"));       _tcscpy(hatscal,_T("\0"));
//-- by iknow... 2007.3.26 --// 사선, 수평 각도 해치 루틴 분할...
				g_dHatchBaseAng = 45.0;
				 //if(!_tcsicmp(hatang,_T("\0")))	//-- by iknow... 2004.04.27 --//	 사용자 요청. 초기화 않도록...
					// ads_rtos(45,2,-1,hatang);
				 _tcscpy(hatdsty,_T("Y"));
                 if(!_tcsicmp(hatspac1,_T("\0")) || (_tstof(hatspac1)==0))
					 ads_rtos(cu_ltscl.resval.rreal,2,-1,hatspac1);
                 _tcscpy(hatspac2,_T("\0"));
                 break;

         case 1: _tcscpy(hatname,_T("U"));      _tcscpy(hatscal,_T("\0"));
//-- by iknow... 2007.3.26 --// 사선, 수평 각도 해치 루틴 분할...
				g_dHatchBaseAng = 45.0;
				 //if(!_tcsicmp(hatang,_T("\0")))	//-- by iknow... 2004.04.27 --//
					// ads_rtos(45,2,-1,hatang);
				 _tcscpy(hatdsty,_T("N"));
                 if(!_tcsicmp(hatspac1,_T("\0")) || (_tstof(hatspac1)==0))
					 ads_rtos(60,2,-1,hatspac1);
                 _tcscpy(hatspac2,_T("\0"));
                 break;

         case 2: _tcscpy(hatname,_T("U"));     _tcscpy(hatscal,_T("\0"));
//-- by iknow... 2007.3.26 --// 사선, 수평 각도 해치 루틴 분할...
				g_dHatchBaseAng = 0.0;
				 //if(!_tcsicmp(hatang,_T("\0")))	//-- by iknow... 2004.04.27 --//
					// ads_rtos(0,2,-1,hatang);
				 _tcscpy(hatdsty,_T("Y"));
                 if(!_tcsicmp(hatspac1,_T("\0")) || (_tstof(hatspac1)==0))
					 ads_rtos(cu_ltscl.resval.rreal,2,-1,hatspac1);
                 _tcscpy(hatspac2,_T("\0"));
                 break;

         case 3: _tcscpy(hatname,_T("RCONC"));
//-- by iknow... 2007.3.26 --// 사선, 수평 각도 해치 루틴 분할...
				g_dHatchBaseAng = 0.0;
				 //if(!_tcsicmp(hatang,_T("\0")))	//-- by iknow... 2004.04.27 --//			 
					// ads_rtos(0,2,-1,hatang);
                 _tcscpy(hatdsty,_T("\0"));    _tcscpy(hatspac,_T("\0"));
                 _tcscpy(hatspac1,_T("\0"));   _tcscpy(hatspac2,_T("\0"));
				 if(!_tcsicmp(hatscal,_T("\0")) || (_tstof(hatscal)==0))
					 ads_rtos(cu_ltscl.resval.rreal,2,-1,hatscal);
                 break;

         case 4: //strcpy(hatname,"U"); 
			     _tcscpy(hatname, _T("GRANI"));
//-- by iknow... 2007.3.26 --// 사선, 수평 각도 해치 루틴 분할...
				 g_dHatchBaseAng = 0.0;
				 //if(!_tcsicmp(hatang,_T("\0")))	//-- by iknow... 2004.04.27 --//
					// ads_rtos(0,2,-1,hatang);//"GRANI"
                 _tcscpy(hatdsty,_T("\0"));    _tcscpy(hatspac,_T("\0"));
                 _tcscpy(hatspac1,_T("\0"));   _tcscpy(hatspac2,_T("\0"));
				 if(!_tcsicmp(hatscal,_T("\0")) || (_tstof(hatscal)==0))
					 ads_rtos(cu_ltscl.resval.rreal,2,-1,hatscal);
                 break;

         case 5: _tcscpy(hatname,_T("U"));  _tcscpy(hatscal,_T("\0"));
//-- by iknow... 2007.3.26 --// 사선, 수평 각도 해치 루틴 분할...
				g_dHatchBaseAng = 0.0;
				 //if(!_tcsicmp(hatang,_T("\0")))	//-- by iknow... 2004.04.27 --//
					// ads_rtos(0,2,-1,hatang);
				 _tcscpy(hatdsty,_T("N"));
                 if(!_tcsicmp(hatspac1,_T("\0")) || (_tstof(hatspac1)==0))
                    ads_rtos(cu_ltscl.resval.rreal,2,-1,hatspac1);
                 _tcscpy(hatspac2,_T("\0"));
                 break;

         case 6: _tcscpy(hatname,_T("U"));  _tcscpy(hatscal,_T("\0"));
//-- by iknow... 2007.3.26 --// 사선, 수평 각도 해치 루틴 분할...
				g_dHatchBaseAng = 0.0;
				 //if(!_tcsicmp(hatang,_T("\0")))	//-- by iknow... 2004.04.27 --//	
					//ads_rtos(0,2,-1,hatang);
				 _tcscpy(hatdsty,_T("N"));
				 if(!_tcsicmp(hatspac1,_T("\0")) || (_tstof(hatspac1)==0))
					 ads_rtos(cu_ltscl.resval.rreal,2,-1,hatspac1);
				 if(!_tcsicmp(hatspac2,_T("\0")) || (_tstof(hatspac2)==0))
					 ads_rtos(cu_ltscl.resval.rreal,2,-1,hatspac2);
                 break;

         case 7: //strcpy(hatname,"U"); 
			     _tcscpy(hatname, _T("BRICK1"));
//-- by iknow... 2007.3.26 --// 사선, 수평 각도 해치 루틴 분할...
				 g_dHatchBaseAng = 0.0;
				 //if(!_tcsicmp(hatang,_T("\0")))	//-- by iknow... 2004.04.27 --//
					//ads_rtos(0,2,-1,hatang);//"BRICK1"
                 _tcscpy(hatdsty,_T("\0"));
				 if(!_tcsicmp(hatscal,_T("\0")) || (_tstof(hatscal)==0))
					 ads_rtos(1,2,-1,hatscal);
                 _tcscpy(hatspac1,_T("\0"));    _tcscpy(hatspac2,_T("\0"));
       }
   }
   else{
//-- by iknow... 2007.3.26 --// 사선, 수평 각도 해치 루틴 분할...
			g_dHatchBaseAng = 0.0;
			//if(!_tcsicmp(hatang,_T("\0")))	//-- by iknow... 2004.04.27 --//
			//	ads_rtos(0,2,-1,hatang);
			_tcscpy(hatdsty,_T("\0"));    _tcscpy(hatspac,_T("\0"));
			_tcscpy(hatspac1,_T("\0"));   _tcscpy(hatspac2,_T("\0"));			 
			if(!_tcsicmp(hatscal,_T("\0")) || (_tstof(hatscal)==0))
				ads_rtos(cu_ltscl.resval.rreal,2,-1,hatscal);	
   }

if(!_tcsicmp(hatexif,_T("1")))  ads_set_tile(hdlg,_T("phat_exploded"),_T("1"));
   if(_tcsicmp(hatscal,_T("\0")))   ads_set_tile(hdlg,_T("phat_hatscale"),hatscal);
   else                       ads_mode_tile(hdlg,_T("phat_hatscale"),MODE_DISABLE);

   ads_set_tile(hdlg,_T("phat_hatangle"),hatang);

   if(_tcsicmp(hatspac1,_T("\0")))  ads_set_tile(hdlg,_T("phat_hatspacing1"),hatspac1);
   else                       ads_mode_tile(hdlg,_T("phat_hatspacing1"),MODE_DISABLE);

   if(_tcsicmp(hatspac2,_T("\0")))  ads_set_tile(hdlg,_T("phat_hatspacing2"),hatspac2);
   else                       ads_mode_tile(hdlg,_T("phat_hatspacing2"),MODE_DISABLE);


   _stprintf(temp,_T("%s,%c"),hatname,hatnoiif);
   ads_set_tile(hdlg,_T("hatch_text"),temp);

	c_sld_image(hdlg,_T("0"),IconType1[0]);
   c_sld_image(hdlg,_T("1"),IconType1[1]);
   c_sld_image(hdlg,_T("2"),IconType1[2]);
   c_sld_image(hdlg,_T("3"),IconType1[3]);
    switch(hatdrawif)
    {
      case 0 : case 1 : case 2 :
           ads_mode_tile(hdlg,_T("phat_n_option"),MODE_DISABLE);
           ads_mode_tile(hdlg,_T("phat_o_option"),MODE_DISABLE);
           break;
      case 3 :
           ads_mode_tile(hdlg,_T("phat_n_option"),MODE_ENABLE);
           ads_mode_tile(hdlg,_T("phat_o_option"),MODE_ENABLE);
           break;
    }
   
	tmphatdrawif=hatdrawif;	// 여기에서 제어가 일단 DCL로
	_itot(tmphatdrawif, strhatdrawif, 10);
	ads_mode_tile(hdlg,strhatdrawif,MODE_SETFOCUS);
	ads_start_dialog(hdlg,&status);
	ads_unload_dialog(dclID);
 
	// Eun code ----------------- 98.2.5
	// 위치를 바꿈.
	if(status == 1)
		phatch1();
	else if(status == 2)
		phatch();
	
	
	
	return RTNORM;
}

void CALLB had_help()
{
    int i;
    /*---------------------------- HAD -------------------------------*/
    TCHAR *had_sld_name[4]={_T("CADP1(hatd01)"),_T("CADP1(hatd02)"),_T("CADP1(hatd03)"), 
                           _T("CADP1(hatd04)")}; 
    TCHAR *had_sld_text[4]={_T("1. Boundary Hatching"),_T("2. Width,Height Hatching"), 
                           _T("3. Point Hatching"),   _T("4. Pline select Hatching")}; 

    sld_NUM=4;

    for(i=0;i<SLD_NUM;i++)
    {
      _stprintf(sld_NAME[i],_T("\0"));
      _stprintf(sld_TEXT[i],_T("\0"));
    }
    for(i=0;i<sld_NUM;i++){
        _stprintf(sld_NAME[i],_T("%s"),had_sld_name[i]); 
        _stprintf(sld_TEXT[i],_T("%s"),had_sld_text[i]); 
    }

    cadp_help(_T("HAD"),1); 
}



//-------------------------------------------------------------------
void CALLB phat_l_name1(ads_callback_packet *cpkt)
{
	TCHAR tmp[10] = _T("LAYER");		// modified by iknow         
	get_layer(tmp, hatlayer, _T("S")); 
//get_layer("LAYER",hatlayer,"S");

  //strcpy(hatlayer,RET_HEAD->name);
  _tcscpy(hatlayer, CommonTable[GetLayerPos].List); 
  ads_set_tile(cpkt->dialog,_T("phat_l_name2"),hatlayer); 
  hatcolor = 256;
  rbp=ads_tblsearch(_T("layer"),hatlayer,0); 
  rbp1=assoc(rbp,COLORNUM_GC);
  pcolor=rbp1->resval.rint;
  //col_settile(hdlg, pcolor, "phat_lay_image", "lay_text");
  //ads_set_tile(hdlg, "lay_text", "BYLAYER");
  col_settile(cpkt->dialog, pcolor, _T("phat_lay_image"), _T("lay_text")); 
  ads_set_tile(cpkt->dialog, _T("lay_text"), _T("BYLAYER")); 
}

//-------------------------------------------------------------------
void CALLB phat_n_option(ads_callback_packet *cpkt)
{
    TCHAR temp[32]; 
    hatnoiif=_T('N'); 
	//c_sld_image(cpkt->dialog,"phat_icon_noi","acad(h-normal)");
	_stprintf(temp,_T("%s(h-normal)"),PAT_NAME); // modified by lado    
	c_sld_image(cpkt->dialog,_T("phat_icon_noi"),temp); // modified by lado    
    ads_set_tile(cpkt->dialog,_T("hatch_text"),_T(" "));  
    _stprintf(temp,_T("%s,%c"),hatname,hatnoiif); 
    ads_set_tile(cpkt->dialog,_T("hatch_text"),temp);  
}


/*-------------------------------------------------------------------*/
void CALLB phat_o_option(ads_callback_packet *cpkt)
{
    TCHAR temp[32]; 
    hatnoiif=_T('O'); 

	//c_sld_image(cpkt->dialog,"phat_icon_noi","acad(h-outer)");
	_stprintf(temp,_T("%s(h-outer)"),PAT_NAME); // modified by lado    
	c_sld_image(cpkt->dialog,_T("phat_icon_noi"),temp); // modified by lado    
    ads_set_tile(cpkt->dialog,_T("hatch_text"),_T(" "));   
    _stprintf(temp,_T("%s,%c"),hatname,hatnoiif);  
    ads_set_tile(cpkt->dialog,_T("hatch_text"),temp);  
} 

/*-------------------------------------------------------------------*/
void CALLB phat_i_option(ads_callback_packet *cpkt)
{ 
    TCHAR temp[32]; 
    hatnoiif=_T('I'); 

	//c_sld_image(cpkt->dialog,"phat_icon_noi","acad(h-ignore)");
	_stprintf(temp,_T("%s(h-ignore)"),PAT_NAME); // modified by lado        
    // Unicode: Leaving as char type
	c_sld_image(cpkt->dialog,_T("phat_icon_noi"),temp); // modified by lado        
    ads_set_tile(cpkt->dialog,_T("hatch_text"),_T(" ")); 
    _stprintf(temp,_T("%s,%c"),hatname,hatnoiif); 
    ads_set_tile(cpkt->dialog,_T("hatch_text"),temp); 
}

/*-------------------------------------------------------------------*/
void CALLB phat_exploded(ads_callback_packet *cpkt)
{
    _tcscpy(hatexif,cpkt->value); 
}
void CALLB hat_pat(ads_callback_packet *cpkt)
{
    ads_done_dialog(cpkt->dialog, 2);
}

/*-------------------------------------------------------------------*/
void CALLB phat_hatscale(ads_callback_packet *cpkt)
{
    if(_ttoi(cpkt->value)==0) ads_rtos(1,2,-1,hatscal); 
    else                      _tcscpy(hatscal,cpkt->value); 

    ads_set_tile(cpkt->dialog,_T("phat_hatscale"),hatscal); 
}

/*-------------------------------------------------------------------*/
void CALLB phat_hatangle(ads_callback_packet *cpkt)
{
    _tcscpy(hatang,cpkt->value);
    ads_set_tile(cpkt->dialog,_T("phat_hatangle"),hatang);
}

/*-------------------------------------------------------------------*/
void CALLB phat_hatspacing1(ads_callback_packet *cpkt)
{
    if(_ttoi(cpkt->value)==0) ads_rtos(1,2,-1,hatspac1); 
    else                      _tcscpy(hatspac1,cpkt->value); 

    ads_set_tile(cpkt->dialog,_T("phat_hatspacing1"),hatspac1); 
}

/*-------------------------------------------------------------------*/
void CALLB phat_hatspacing2(ads_callback_packet *cpkt)
{ 
    if(_ttoi(cpkt->value)==0) ads_rtos(1,2,-1,hatspac2); 
    else                      _tcscpy(hatspac2,cpkt->value); 

    ads_set_tile(cpkt->dialog,_T("phat_hatspacing2"),hatspac2); 
}

/*-------------------------------------------------------------------*/
void CALLB h_icon(ads_callback_packet *cpkt)

{
    TCHAR h_i[TILE_STR_LIMIT]; 
    ads_get_attr_string(cpkt->tile, _T("key"), h_i, TILE_STR_LIMIT); 
    hatdrawif = _ttoi(h_i); 
        switch(hatdrawif)
    {
      case 0 : case 1 : case 2 : 
           ads_mode_tile(hdlg,_T("phat_n_option"),MODE_DISABLE); 
           ads_mode_tile(hdlg,_T("phat_o_option"),MODE_DISABLE); 
           break;
      case 3 :
           ads_mode_tile(hdlg,_T("phat_n_option"),MODE_ENABLE); 
           ads_mode_tile(hdlg,_T("phat_o_option"),MODE_ENABLE); 
           break;
    }

}
void CALLB h_icon1(ads_callback_packet *cpkt)

{
    TCHAR h_i[TILE_STR_LIMIT]; 
    ads_get_attr_string(cpkt->tile, _T("key"), h_i, TILE_STR_LIMIT); 
    hattype = _ttoi(h_i); 
    ads_done_dialog(cpkt->dialog,DLGOK);
}
void CALLB h_icon2(ads_callback_packet *cpkt)

{
    TCHAR h_i[TILE_STR_LIMIT]; 
    ads_get_attr_string(cpkt->tile, _T("key"), h_i, TILE_STR_LIMIT); 
    acadhattype = _ttoi(h_i); 
    ads_done_dialog(cpkt->dialog,DLGOK);
}
/*-------------------------------------------------------------------*/
//-- by iknow... 2004.04.27 --// 다중 실행 가능 하도록 수정.
void pnt2HatchCmd(const AcGePoint3dArray& points, struct resbuf* cmdList) // 함수 내부에서 resbuf 해제함.
{
	struct resbuf* tmp = NULL;
	struct resbuf* lastInList = NULL;
	lastInList = lastrb(cmdList);

	for(int i= 0;i<points.length();i++)
	{
		tmp = ads_newrb(RTPOINT);
		tmp->resval.rpoint[0] = points[i].x;
		tmp->resval.rpoint[1] = points[i].y;
		tmp->resval.rpoint[2] = points[i].z;
		tmp->rbnext = NULL;
		lastInList->rbnext = tmp;	
		lastInList = tmp;
	}

	tmp = ads_buildlist(RTSTR,_T(""),0); // end of point selection   
	lastInList->rbnext = tmp;
	lastInList = tmp;
	if(ads_cmd(cmdList) != RTNORM)      //End-of-cmd.- hatch will be generated on detection of any valid boundary
		acedAlert( _T("Error! in command")); 
	if (cmdList)
		ads_relrb(cmdList);
}

int phatch1()
{
    int temp1,retcode,chkcode;
    ads_name hatchsobj,hatli,hatentity,lastent,hatentity1,hatentity2;
    ads_point pt,pt1,pt2,pt3,pt4,hatbpt;
    ads_real hatbx, hatby, wid, ang, f_hatang;
    TCHAR temp[50], str[50], strbx[50], strby[50], msg[60];  
    struct resbuf rbwid, *selhb=NULL, *arglist=NULL;
	ads_getvar(_T("acadver"), &AcadVer);  

//-- by iknow... 2004.04.27 --// 다중 실행 가능 하도록 수정.
	int ret;
	struct resbuf *cmd = NULL;
	AcGePoint3d pTmp;
	AcGePoint3dArray IpArr;


//-- by iknow... 2007.3.26 --// 사선, 수평 각도 해치 루틴 분할...
	double dAngVal =  _tstof(hatang) + g_dHatchBaseAng;

    switch(hatdrawif)
	{
	case  0:
//-- by iknow... 2004.04.27 --//
		while(1) {
			ret = GetPoint(0,_T("\n 내부점을 지정하세요 : "),asDblArray(pTmp));  
			if (ret==RTNORM)		IpArr.append(pTmp);
			else if (ret==RTCAN)	return 0;
			else if (ret==RTNONE)	break;
 		}
		if(IpArr.length() < 1)		return 0;

		set_var_int(_T("OSMODE"),0);  
		Make_Clayer(hatlayer);
		set_color(hatcolor);
		//_stprintf(temp, _T("%s,%c"), hatname, hatnoiif); 
		switch (hattype) {
		case 3 :
		case 4 :
		case 7 :
		case 8 :	// 축척 지정 방식.
//-- by iknow... 2004.04.27 --//
			ads_command(RTSTR, _T("-bhatch"), RTSTR, _T("P"), RTSTR, _T("S"), RTPOINT, asDblArray(IpArr[0]), RTSTR, _T(""), RTNONE);  
			ads_name lastent;
			if(ads_entlast(lastent)==RTNORM)
				ads_entdel(lastent);	//	미봉책 - Solid 의 경우... 이전 영역이 해치에 포함 되는 현상이 발생

//-- by iknow... 2007.3.26 --// 사선, 수평 각도 해치 루틴 분할...
			cmd = ads_buildlist(RTSTR, _T("-bhatch"), RTSTR, _T("P"), RTSTR, hatname, RTSTR, hatscal, RTREAL, dAngVal, RTNONE);
			//cmd = ads_buildlist(RTSTR, _T("-bhatch"), RTSTR, _T("P"), RTSTR, hatname, RTSTR, hatscal, RTSTR, hatang, RTNONE);
			pnt2HatchCmd(IpArr, cmd);

            // Unicode: Leaving as char type
			if(!_tcsicmp(hatexif,_T("1"))) { // explode  
				if(ads_entlast(lastent) != RTNORM){
					ads_printf(_T("\n<*ERROR*> 마지막으로 그려진 엔티티가 없습니다."));  
					retcode=RTERROR;
					break;
				}
				layer_explode(lastent);
			}
			break;
		case 0 :
		case 1 :
		case 2 :
		case 5 :		// 간격 지정 방식.
//-- by iknow... 2007.3.26 --// 사선, 수평 각도 해치 루틴 분할...
			cmd = ads_buildlist(RTSTR, _T("-bhatch"), RTSTR, _T("P"), RTSTR, hatname/*temp*/, RTREAL, dAngVal, RTSTR, hatspac1, RTSTR, hatdsty, RTNONE);
			//cmd = ads_buildlist(RTSTR, _T("-bhatch"), RTSTR, _T("P"), RTSTR, temp, RTSTR, hatang, RTSTR, hatspac1, RTSTR, hatdsty, RTNONE);
			pnt2HatchCmd(IpArr, cmd);

			if(!_tcsicmp(hatexif,_T("1"))) { // explode  
				if(ads_entlast(lastent) != RTNORM){
					ads_printf(_T("\n<*ERROR*> 마지막으로 그려진 엔티티가 없습니다."));  
					retcode=RTERROR;
					break;
				}
				layer_explode(lastent);
			}
			break;
		case 6 :		// 가로 세로 간격 지정 
			//-- by iknow... 2007.3.26 --// 사선, 수평 각도 해치 루틴 분할...
			cmd = ads_buildlist(RTSTR, _T("-bhatch"), RTSTR, _T("P"), RTSTR, hatname/*temp*/, RTREAL, dAngVal, RTSTR, hatspac1, RTSTR, hatdsty, RTNONE);  
			//cmd = ads_buildlist(RTSTR, _T("-bhatch"), RTSTR, _T("P"), RTSTR, temp, RTSTR, hatang, RTSTR, hatspac1, RTSTR, hatdsty, RTNONE);  
			pnt2HatchCmd(IpArr, cmd);

            if(ads_entlast(hatentity1) != RTNORM){
				ads_printf(_T("\n<*ERROR*> 마지막으로 그려진 엔티티가 없습니다."));  
				retcode=RTERROR;
				break;
			}               

			//-- by iknow... 2007.3.26 --// 사선, 수평 각도 해치 루틴 분할...
			f_hatang =  dAngVal + 90.0;			//f_hatang =  _tstof(hatang) + 90.0;
			com_rtstart(0, 0, 0, f_hatang, 0, 0);
			cmd = ads_buildlist(RTSTR, _T("-bhatch"), RTSTR, _T("P"), RTSTR, hatname/*temp*/, RTSTR_R, s4, RTSTR, hatspac2, RTSTR, hatdsty, RTNONE); 
			pnt2HatchCmd(IpArr, cmd);

			com_rtsend();			
			if(ads_entlast(hatentity2) != RTNORM){
				ads_printf(_T("\n<*ERROR*> 마지막으로 그려진 엔티티가 없습니다.")); 
				retcode=RTERROR;
				break;
			}
			break;
		}
		break;

	case 1: 
		ads_getvar(_T("tracewid"),&rbwid);  
		wid=rbwid.resval.rreal;
		ads_initget(1,NULL);
		set_var_int(_T("OSMODE"),39);  

                //_MSGTable(431);
				//if((retcode=ads_getpoint(NULL,MsgBUF/*"\n>> First point [1,P]<*INT*>:"*/,pt1))!=RTNORM) break;
		if((retcode=GetPoint(NULL,_T("\n첫번째 점: "),pt1))!=RTNORM) break;  
                ads_initget(1,NULL);

                //_MSGTable(679);
				//if((retcode=ads_getpoint(pt1,MsgBUF/*"\n>>Second point[2,P]<*INT*>:"*/,pt2))!=RTNORM) break;
				if((retcode=GetPoint(pt1,_T("\n두번째 점: "),pt2))!=RTNORM) break;  

                ads_rtos(wid,2,0,str);
                //_MSGTable(842);
				//sprintf(msg,MsgBUF/*"\n>>Width < %s > Or third point [3.P] <*INT*> : "*/,str);
				_stprintf(msg,_T("\n폭 <%s>: "),str); 
                if((retcode=GetDist(pt2,msg,&wid))<0) break;
                if(retcode==RTNORM)
                   set_var_real(_T("tracewid"),wid); 
                else{
                   ads_getvar(_T("tracewid"),&rbwid); 
                   wid=rbwid.resval.rreal;
                }
                set_var_int(_T("OSMODE"),0); 

                ang=ads_angle(pt1,pt2);
                ads_polar(pt1,ang+PI/2,wid,pt4);
                ads_polar(pt2,ang+PI/2,wid,pt3);

                Make_Clayer(hatlayer);
                set_color(hatcolor);

                ads_command(RTSTR,_T("pline"),RTPOINT,pt1,RTSTR,_T("w"),RTSTR,_T("0.0"),RTSTR,_T("0.0"), 
                            RTPOINT,pt2,RTPOINT,pt3,RTPOINT,pt4,RTSTR,_T("c"),RTNONE);  

                if(ads_entlast(hatli) != RTNORM){
                    //_MSGTable(539);
					//ads_printf(MsgBUF/*"No entities in drawing\n"*/);
					ads_printf(_T("\n<*ERROR*> 마지막으로 그려진 엔티티가 없습니다.")); 
                    retcode=RTERROR;
                    break;
                }

                set_var_int(_T("OSMODE"),0); 

               // _stprintf(temp,_T("%s,%c"),hatname,hatnoiif); 
               if(!_tcsicmp(hatspac1,_T("\0"))){ 
                   if(hattype!=6)
				   {
//-- by iknow... 2007.3.26 --// 사선, 수평 각도 해치 루틴 분할...
					   ads_command(RTSTR,_T("hatch"),RTSTR,hatname/*temp*/,RTSTR,hatscal,RTREAL,dAngVal,RTENAME,hatli,RTSTR,_T(""),RTNONE);  
					   //ads_command(RTSTR,_T("hatch"),RTSTR,temp,RTSTR,hatscal,RTSTR,hatang,RTENAME,hatli,RTSTR,_T(""),RTNONE);  
                       autoscale_xdata(_T("ASC_HATCH"));  
                      if(!_tcsicmp(hatexif,_T("1"))){  
                         if(ads_entlast(lastent) != RTNORM){
                            //_MSGTable(539);
							//ads_printf(MsgBUF/*"No entities in drawing\n"*/);
							ads_printf(_T("\n<*ERROR*> 마지막으로 그려진 엔티티가 없습니다."));  
                            retcode=RTERROR;
                            break;
                         }
                         layer_explode(lastent);
                      }
                   }
                   else
				   {
//-- by iknow... 2007.3.26 --// 사선, 수평 각도 해치 루틴 분할...
						ads_command(RTSTR,_T("hatch"), RTSTR,hatname/*temp*/,RTREAL,dAngVal,RTSTR,hatspac1,RTSTR,hatdsty,RTENAME,hatli,RTSTR,_T(""),RTNONE);
						//ads_command(RTSTR,_T("hatch"), RTSTR,temp,RTSTR,hatang,RTSTR,hatspac1,RTSTR,hatdsty,RTENAME,hatli,RTSTR,_T(""),RTNONE);
                       if(ads_entlast(hatentity1) != RTNORM){
                          //_MSGTable(539);
						  //ads_printf(MsgBUF/*"No entities in drawing\n"*/);
						  ads_printf(_T("\n<*ERROR*> 마지막으로 그려진 엔티티가 없습니다."));  
                          retcode=RTERROR;
                          break;
                       }
                       
//-- by iknow... 2007.3.26 --// 사선, 수평 각도 해치 루틴 분할...
					   f_hatang =  dAngVal + 90.0;			//f_hatang =  _tstof(hatang) + 90.0;
					   com_rtstart(0, 0, 0, f_hatang, 0, 0);
					   ads_command(RTSTR,_T("hatch"),RTSTR,hatname/*temp*/,RTSTR_R,s4,RTSTR,hatspac2,RTSTR,hatdsty,RTENAME,hatli,RTSTR,_T(""),RTNONE);  
					   com_rtsend();

                       if(ads_entlast(hatentity2) != RTNORM){
                          //_MSGTable(539);
						  //ads_printf(MsgBUF/*"No entities in drawing\n"*/);
						  ads_printf(_T("\n<*ERROR*> 마지막으로 그려진 엔티티가 없습니다."));  
                          retcode=RTERROR;
                          break;
                       }

                       autoscale_xdata(_T("ASC_HATCH"));  
                       if(!_tcsicmp(hatexif,_T("1")))  layer_explode(hatentity1);  

                       autoscale_xdata(_T("ASC_HATCH"));  
                       if(!_tcsicmp(hatexif,_T("1")))  layer_explode(hatentity2);  
                   }
                }
                else{
                   set_var_int(_T("OSMODE"),39);  

                   //_MSGTable(436);
				   //if((chkcode=ads_getpoint(NULL,MsgBUF/*"\n>>  Hatch  base  point [2.P] <*INT*> : "*/,hatbpt)) < 0){
				   if((chkcode=GetPoint(NULL,_T("\n해치 기준점: "),hatbpt)) < 0){  
                       retcode=chkcode;
                       break;
                   }
                   set_var_int(_T("OSMODE"),0);  

                   if(chkcode !=RTNONE){
                      temp1=(int)(hatbpt[0]/_tstof(hatspac1)); 
                      hatbx=hatbpt[0]-_tstof(hatspac1)*temp1; 

                      temp1=(int)(hatbpt[1]/_tstof(hatspac1)); 
                      hatby=hatbpt[1]-_tstof(hatspac1)*temp1; 

                      ads_rtos(hatbx,2,8,strbx);
                      ads_rtos(hatby,2,8,strby);
					  // [20121115]JGKang_마이너스 좌표영역에서 해치가 그려지지 않는 문제 수정
                      ////_stprintf(str,_T("@-%s,-%s"),strbx,strby);
					  _stprintf(str,_T("@%f,%f"),abs(hatbx)*-1,abs(hatby)*-1);
                      ads_command(RTSTR,_T("move"),RTENAME,hatli,RTSTR,_T(""),RTPOINT,hatbpt,RTSTR,str,RTNONE);
                   }
				   // [20121115]JGKang_마이너스 좌표영역에서 해치가 그려지지 않는 문제 수정
                   //_stprintf(str,_T("@+%s,+%s"),strbx,strby); 
				   _stprintf(str,_T("@%f,%f"),abs(hatbx),abs(hatby)); 
                   if(hattype!=6){
//-- by iknow... 2007.3.26 --// 사선, 수평 각도 해치 루틴 분할...
					  ads_command(RTSTR,_T("hatch"), RTSTR,hatname/*temp*/,RTREAL,dAngVal,RTSTR,hatspac1,RTSTR,hatdsty,RTENAME,hatli,RTSTR,_T(""),RTNONE);
                      //ads_command(RTSTR,_T("hatch"), RTSTR,temp,RTSTR,hatang,RTSTR,hatspac1,RTSTR,hatdsty,RTENAME,hatli,RTSTR,_T(""),RTNONE);
//
                      if(chkcode!=RTNONE)
                           ads_command(RTSTR,_T("move"),RTSTR,_T("L"),RTENAME,hatli,RTSTR,_T(""),RTPOINT,hatbpt,RTSTR,str,RTNONE); 

                      autoscale_xdata(_T("ASC_HATCH")); 

                      if(!_tcsicmp(hatexif,_T("1"))){ 
                          if(ads_entlast(lastent) != RTNORM){
                             //_MSGTable(539);
							 //ads_printf(MsgBUF/*"No entities in drawing\n"*/);
							 ads_printf(_T("\n<*ERROR*> 마지막으로 그려진 엔티티가 없습니다.")); 
                             retcode=RTERROR;
                             break;
                          }
                          layer_explode(lastent);
                      }
                    }
                    else{
//-- by iknow... 2007.3.26 --// 사선, 수평 각도 해치 루틴 분할...
						ads_command(RTSTR,_T("hatch"), RTSTR,hatname/*temp*/,RTREAL,dAngVal,RTSTR,hatspac1,RTSTR,hatdsty, RTENAME,hatli, RTSTR,_T(""), RTNONE); 
						//ads_command(RTSTR,_T("hatch"), RTSTR,temp,RTSTR,hatang,RTSTR,hatspac1,RTSTR,hatdsty, RTENAME,hatli, RTSTR,_T(""), RTNONE); 

                       if(ads_entlast(hatentity1) != RTNORM){
                          //_MSGTable(539);
						  //ads_printf(MsgBUF/*"No entities in drawing\n"*/);
						  ads_printf(_T("\n<*ERROR*> 마지막으로 그려진 엔티티가 없습니다.")); 
                          retcode=RTERROR;
                          break;
                       }                       
//-- by iknow... 2007.3.26 --// 사선, 수평 각도 해치 루틴 분할...
						f_hatang =  dAngVal + 90.0;			//f_hatang =  _tstof(hatang) + 90.0;
						com_rtstart(0, 0, 0, f_hatang, 0, 0);
						ads_command(RTSTR,_T("hatch"),RTSTR,hatname/*temp*/,RTSTR_R,s4,RTSTR,hatspac2,RTSTR,hatdsty,RTENAME,hatli,RTSTR,_T(""), RTNONE);
						com_rtsend();

                       if(ads_entlast(hatentity2) != RTNORM){
                          //_MSGTable(539);
						  //ads_printf(MsgBUF/*"No entities in drawing\n"*/);
						  ads_printf(_T("\n<*ERROR*> 마지막으로 그려진 엔티티가 없습니다.")); 
                          retcode=RTERROR;
                          break;
                       }
                       if(chkcode!=RTNONE)
                          
						ads_command(RTSTR,_T("move"),RTSTR,_T("L"),RTENAME,hatentity1,RTENAME,hatli,  
                                      RTSTR,_T(""),RTPOINT,hatbpt,RTSTR,str,RTNONE); 

                       autoscale_xdata(_T("ASC_HATCH")); 
                       if(!_tcsicmp(hatexif,_T("1")))  layer_explode(hatentity1); 

                       autoscale_xdata(_T("ASC_HATCH")); 
                       if(!_tcsicmp(hatexif,_T("1")))  layer_explode(hatentity2); 
                    }
                }
                ads_entdel(hatli);
                break;

        case 2: Make_Clayer(hatlayer);
                set_color(hatcolor);

                set_var_int(_T("OSMODE"),39); 
                set_var_int(_T("ORTHOMODE"),0); 

                //_MSGTable(782);
				//if((retcode=ads_getpoint(NULL,MsgBUF/*"\n>> Start point [1,P] <*INT*> : "*/,pt))!=RTNORM) break;
				if((retcode=GetPoint(NULL,_T("\n시작점: "),pt))!=RTNORM) break;  
                ads_command(RTSTR,_T("pline"), RTPOINT,pt,RTSTR,_T("w"),  
					        RTSTR,_T("0"),     RTSTR,_T("0"), 0); 

                while(retcode==RTNORM){
                   //_MSGTable(533);
				   //if((retcode=ads_getpoint(pt,MsgBUF/*"\n>> Next point [N,P] <*INT*> : "*/,pt))!=RTNORM) break;
					if((retcode=GetPoint(pt,_T("\n다음점: "),pt))!=RTNORM) break;  
                   ads_command(RTPOINT,pt,0);
                }
                //if(retcode<0)break;
				if (retcode == RTCAN) {
					ads_command(RTSTR,_T("c"),RTNONE);  
					if(ads_entlast(hatli) == RTNORM) ads_entdel(hatli);
					return 1;
				}

                ads_command(RTSTR,_T("c"),RTNONE);  

                if(ads_entlast(hatli) != RTNORM){
                    //_MSGTable(539);
					//ads_printf(MsgBUF/*"No entities in drawing\n"*/);
					ads_printf(_T("\n<*ERROR*> 마지막으로 그려진 엔티티가 없습니다."));  
                    retcode=RTERROR;
                    break;
                }

               // _stprintf(temp,_T("%s,%c"),hatname,hatnoiif);  
                if(!_tcsicmp(hatspac1,_T("\0"))){  
                   if(hattype!=6){
//-- by iknow... 2007.3.26 --// 사선, 수평 각도 해치 루틴 분할...                      
					  ads_command(RTSTR,_T("hatch"),RTSTR,hatname/*temp*/,RTSTR,hatscal,RTREAL,dAngVal,RTENAME,hatli, RTSTR,_T(""),RTNONE);  
					  //ads_command(RTSTR,_T("hatch"),RTSTR,temp,RTSTR,hatscal,RTSTR,hatang,RTENAME,hatli, RTSTR,_T(""),RTNONE);
                      autoscale_xdata(_T("ASC_HATCH"));  
                      if(!_tcsicmp(hatexif,_T("1"))){  
                          if(ads_entlast(lastent) != RTNORM){
                             //_MSGTable(539);
							 //ads_printf(MsgBUF/*"No entities in drawing\n"*/);
							 ads_printf(_T("\n<*ERROR*> 마지막으로 그려진 엔티티가 없습니다."));  
                             retcode=RTERROR;
                             break;
                         }
                         layer_explode(lastent);
                      }
                   }
                   else{
//-- by iknow... 2007.3.26 --// 사선, 수평 각도 해치 루틴 분할...
					   ads_command(RTSTR,_T("hatch"),RTSTR,hatname/*temp*/,RTREAL,dAngVal,RTSTR,hatspac1,RTSTR,hatdsty,RTENAME,hatli,RTSTR,_T(""),RTNONE);
					   //ads_command(RTSTR,_T("hatch"),RTSTR,temp,RTSTR,hatang,RTSTR,hatspac1,RTSTR,hatdsty,RTENAME,hatli,RTSTR,_T(""),RTNONE);
//
                       if(ads_entlast(hatentity1) != RTNORM){
                          //_MSGTable(539);
						  //ads_printf(MsgBUF/*"No entities in drawing\n"*/);
						  ads_printf(_T("\n<*ERROR*> 마지막으로 그려진 엔티티가 없습니다."));  
                          retcode=RTERROR;
                          break;
                       }                       
//-- by iknow... 2007.3.26 --// 사선, 수평 각도 해치 루틴 분할...
					   f_hatang =  dAngVal + 90.0;			//f_hatang =  _tstof(hatang) + 90.0;
					   com_rtstart(0, 0, 0, f_hatang, 0, 0);
					   ads_command(RTSTR,_T("hatch"),  RTSTR,hatname/*temp*/, 
							        RTSTR_R,s4,     RTSTR,hatspac2,
                                    RTSTR,hatdsty,  RTENAME,hatli,  RTSTR,_T(""),  RTNONE); 
						com_rtsend();

                       if(ads_entlast(hatentity2) != RTNORM){
                          //_MSGTable(539);
						  //ads_printf(MsgBUF/*"No entities in drawing\n"*/);
						  ads_printf(_T("\n<*ERROR*> 마지막으로 그려진 엔티티가 없습니다.")); 
                          retcode=RTERROR;
                          break;
                       }
                       autoscale_xdata(_T("ASC_HATCH")); 
                       if(!_tcsicmp(hatexif,_T("1")))  layer_explode(hatentity1); 

                       autoscale_xdata(_T("ASC_HATCH")); 
                       if(!_tcsicmp(hatexif,_T("1")))  layer_explode(hatentity2); 
                   }
                }
                else{
                   set_var_int(_T("OSMODE"),39); 

                   //_MSGTable(436);
				   //if((chkcode=ads_getpoint(NULL,MsgBUF/*"\n>>  Hatch  base  point [2.P] <*INT*> : "*/,hatbpt)) < 0){
				   if((chkcode=GetPoint(NULL,_T("\n해치 기준점: "),hatbpt)) < 0){
                       retcode=chkcode;
                       break;
                   }
                   set_var_int(_T("OSMODE"),0);

                   if(chkcode !=RTNONE){
                      temp1=(int)(hatbpt[0]/_tstof(hatspac1));
                      hatbx=hatbpt[0]-_tstof(hatspac1)*temp1;

                      temp1=(int)(hatbpt[1]/_tstof(hatspac1));
                      hatby=hatbpt[1]-_tstof(hatspac1)*temp1;

                      ads_rtos(hatbx,2,8,strbx);
                      ads_rtos(hatby,2,8,strby);
					  // [20121115]JGKang_마이너스 좌표 영역에서 해치가 그려지지 않는 문제 수정
                      //_stprintf(str,_T("@-%s,-%s"),strbx,strby);
					  _stprintf(str,_T("@%f,%f"),abs(hatbx)*-1,abs(hatby)*-1);
                      ads_command(RTSTR,_T("move"),RTENAME,hatli,RTSTR,_T(""), 
                                  RTPOINT,hatbpt,RTSTR,str,RTNONE);
                   }
				   // [20121115]JGKang_마이너스 좌표 영역에서 해치가 그려지지 않는 문제 수정
                   //_stprintf(str,_T("@+%s,+%s"),strbx,strby);
				   _stprintf(str,_T("@%f,%f"),abs(hatbx),abs(hatby));
                   if(hattype!=6)
				   {
//-- by iknow... 2007.3.26 --// 사선, 수평 각도 해치 루틴 분할...
					  ads_command(RTSTR,_T("hatch"),RTSTR,hatname/*temp*/,RTREAL,dAngVal,RTSTR,hatspac1,RTSTR,hatdsty,RTENAME,hatli,RTSTR,_T(""),RTNONE);
                      //ads_command(RTSTR,_T("hatch"),RTSTR,temp,RTSTR,hatang,RTSTR,hatspac1,RTSTR,hatdsty,RTENAME,hatli,RTSTR,_T(""),RTNONE);
                      if(chkcode!=RTNONE)
                           ads_command(RTSTR,_T("move"),RTSTR,_T("L"),RTENAME,hatli, 
                                       RTSTR,_T(""),RTPOINT,hatbpt,RTSTR,str,RTNONE); 

                      autoscale_xdata(_T("ASC_HATCH")); 
                      if(!_tcsicmp(hatexif,_T("1"))){ 
                         if(ads_entlast(lastent) != RTNORM){
                            //_MSGTable(539);
							//ads_printf(MsgBUF/*"No entities in drawing\n"*/);
							ads_printf(_T("\n<*ERROR*> 마지막으로 그려진 엔티티가 없습니다.")); 
                            retcode=RTERROR;
                            break;
                         }
                         layer_explode(lastent);
                      }
                    }
                    else{
//-- by iknow... 2007.3.26 --// 사선, 수평 각도 해치 루틴 분할...
						ads_command(RTSTR,_T("hatch"),RTSTR,hatname/*temp*/,RTREAL,dAngVal,RTSTR,hatspac1,RTSTR,hatdsty, RTENAME,hatli, RTSTR,_T(""), RTNONE);
						//ads_command(RTSTR,_T("hatch"),RTSTR,temp,RTSTR,hatang,RTSTR,hatspac1,RTSTR,hatdsty, RTENAME,hatli, RTSTR,_T(""), RTNONE);

                       if(ads_entlast(hatentity1) != RTNORM){
                          //_MSGTable(539);
						  //ads_printf(MsgBUF/*"No entities in drawing\n"*/);
						  ads_printf(_T("\n<*ERROR*> 마지막으로 그려진 엔티티가 없습니다."));
                          retcode=RTERROR;
                          break;
                       }                       
//-- by iknow... 2007.3.26 --// 사선, 수평 각도 해치 루틴 분할...
					   f_hatang =  dAngVal + 90.0;			//f_hatang =  _tstof(hatang) + 90.0;
   					   com_rtstart(0, 0, 0, f_hatang, 0, 0);
						ads_command(RTSTR,_T("hatch"),   RTSTR,hatname/*temp*/,  
							        RTSTR_R,s4,      RTSTR,hatspac2,
                                    RTSTR,hatdsty,   RTENAME,hatli,   RTSTR,_T(""), RTNONE);  
						com_rtsend();

                       if(ads_entlast(hatentity2) != RTNORM){
                          //_MSGTable(539);
						  //ads_printf(MsgBUF/*"No entities in drawing\n"*/);
						  ads_printf(_T("\n<*ERROR*> 마지막으로 그려진 엔티티가 없습니다.")); 
                          retcode=RTERROR;
                          break;
                       }
                       if(chkcode!=RTNONE)
                          
						ads_command(RTSTR,_T("move"),RTSTR,_T("L"),RTENAME,hatentity1,RTENAME,hatli, 
                                      RTSTR,_T(""),RTPOINT,hatbpt,RTSTR,str,RTNONE); 

                       autoscale_xdata(_T("ASC_HATCH")); 
                       if(!_tcsicmp(hatexif,_T("1")))  layer_explode(hatentity1); 

                       autoscale_xdata(_T("ASC_HATCH")); 
                       if(!_tcsicmp(hatexif,_T("1")))  layer_explode(hatentity2); 
                    }
                }
                ads_entdel(hatli);
                break;

        case 3: 
			     //_MSGTable(437);
				//ads_printf(MsgBUF/*"\n>> Hatch object select"*/);
			ads_printf(_T("\n해치 선택: ")); 
                if((retcode=ads_ssget(NULL,NULL,NULL,NULL,hatchsobj))!=RTNORM)
                {
                    //_MSGTable(851);
					//ads_printf(MsgBUF/*"\nYou must select object!!!"*/);
					ads_printf(_T("\n<*ERROR*> 해치 엔티티를 선택하세요.")); 
                    retcode=RTERROR;
                }
                else
                {
                   Make_Clayer(hatlayer);
                   set_color(hatcolor);

 
                   //_stprintf(temp,_T("%s,%c"),hatname,hatnoiif); 
                   if(!_tcsicmp(hatspac1,_T("\0"))){ 
                      if(hattype!=6){
//-- by iknow... 2007.3.26 --// 사선, 수평 각도 해치 루틴 분할...
						 ads_command(RTSTR,_T("hatch"),RTSTR,hatname/*temp*/,RTSTR,hatscal,RTREAL,dAngVal,RTPICKS,hatchsobj,RTSTR,_T(""),RTNONE);
                         //ads_command(RTSTR,_T("hatch"),RTSTR,temp,RTSTR,hatscal,RTSTR,hatang,RTPICKS,hatchsobj,RTSTR,_T(""),RTNONE);
                         autoscale_xdata(_T("ASC_HATCH")); 
                         if(!_tcsicmp(hatexif,_T("1"))){ 
                            if(ads_entlast(lastent) != RTNORM){
                               //_MSGTable(539);
							   //ads_printf(MsgBUF/*"No entities in drawing\n"*/);
							   ads_printf(_T("\n<*ERROR*> 마지막으로 그려진 엔티티가 없습니다.")); 
                               retcode=RTERROR;
                               break;
                            }
                            layer_explode(lastent);
                         }
                      }
                      else{
//-- by iknow... 2007.3.26 --// 사선, 수평 각도 해치 루틴 분할...
						 ads_command(RTSTR,_T("hatch"),RTSTR,hatname/*temp*/,RTSTR,hatscal,RTREAL,dAngVal,RTPICKS,hatchsobj,RTSTR,_T(""),RTNONE);
                         //ads_command(RTSTR,_T("hatch"),RTSTR,temp,RTSTR,hatscal,RTSTR,hatang,RTPICKS,hatchsobj,RTSTR,_T(""),RTNONE);
//
                          if(ads_entlast(hatentity1) != RTNORM){
                             //_MSGTable(539);
							 //ads_printf(MsgBUF/*"No entities in drawing\n"*/);
							 ads_printf(_T("\n<*ERROR*> 마지막으로 그려진 엔티티가 없습니다.")); 
                             retcode=RTERROR;
                             break;
                          }

//-- by iknow... 2007.3.26 --// 사선, 수평 각도 해치 루틴 분할...
						  f_hatang =  dAngVal + 90.0;			//f_hatang =  _tstof(hatang) + 90.0;
						 com_rtstart(0, 0, 0, f_hatang, 0, 0);
                         ads_command(RTSTR,_T("hatch"),     RTSTR,hatname/*temp*/, 
							         RTSTR,hatscal,     RTSTR_R,s4,
									 RTPICKS,hatchsobj, RTSTR,_T(""),   RTNONE); 
						 com_rtsend();

                          if(ads_entlast(hatentity2) != RTNORM){
                             //_MSGTable(539);
							 //ads_printf(MsgBUF/*"No entities in drawing\n"*/);
							 ads_printf(_T("\n<*ERROR*> 마지막으로 그려진 엔티티가 없습니다.")); 
                             retcode=RTERROR;
                             break;
                          }
                          autoscale_xdata(_T("ASC_HATCH")); 
                          if(!_tcsicmp(hatexif,_T("1"))) layer_explode(hatentity1); 

                          autoscale_xdata(_T("ASC_HATCH")); 
                          if(!_tcsicmp(hatexif,_T("1"))) layer_explode(hatentity2); 
                       }
                   }
                   else{
                      set_var_int(_T("OSMODE"),39); 

                      //_MSGTable(436);
					  //if((chkcode=ads_getpoint(NULL,MsgBUF/*"\n>> Hatch base point [2.P] <*INT*> : "*/,hatbpt)) < 0){
					  if((chkcode=GetPoint(NULL,_T("\n해치 기준점: "),hatbpt)) < 0){ 
                          retcode=chkcode;
                          break;
                      }
                      set_var_int(_T("OSMODE"),0); 

                      if(chkcode !=RTNONE){
                         temp1=(int)(hatbpt[0]/_tstof(hatspac1)); 
                         hatbx=hatbpt[0]-_tstof(hatspac1)*temp1; 

                         temp1=(int)(hatbpt[1]/_tstof(hatspac1)); 
                         hatby=hatbpt[1]-_tstof(hatspac1)*temp1; 

                         ads_rtos(hatbx,2,8,strbx);
                         ads_rtos(hatby,2,8,strby);
						 // [20121115]JGKang_마이너스 좌표영역에서 해치가 그려지지 않는 문제 수정
                         //_stprintf(str,_T("@-%s,-%s"),strbx,strby); 
						 _stprintf(str,_T("@%f,%f"),abs(hatbx)*-1, abs(hatby)*-1);
                         ads_command(RTSTR,_T("move"),RTPICKS,hatchsobj,RTSTR,_T(""),RTPOINT,hatbpt,RTSTR,str,RTNONE); 
                      }
					  // [20121115]JGKang_마이너스 좌표영역에서 해치가 그려지지 않는 문제 수정
                      //_stprintf(str,_T("@+%s,+%s"),strbx,strby);
					  _stprintf(str,_T("@%f,%f"),abs(hatbx),abs(hatby));
                      if(hattype!=6){
//-- by iknow... 2007.3.26 --// 사선, 수평 각도 해치 루틴 분할...
						 ads_command(RTSTR,_T("hatch"), RTSTR,hatname/*temp*/,RTREAL,dAngVal,RTSTR,hatspac1,RTSTR,hatdsty, RTPICKS,hatchsobj,RTSTR,_T(""),RTNONE);
                         //ads_command(RTSTR,_T("hatch"), RTSTR,temp,RTSTR,hatang,RTSTR,hatspac1,RTSTR,hatdsty, RTPICKS,hatchsobj,RTSTR,_T(""),RTNONE);

                         if(chkcode!=RTNONE)
                              ads_command(RTSTR,_T("move"),RTSTR,_T("L"),RTPICKS,hatchsobj, 
                                          RTSTR,_T(""),RTPOINT,hatbpt,RTSTR,str,RTNONE); 

                         autoscale_xdata(_T("ASC_HATCH")); 
                         if(!_tcsicmp(hatexif,_T("1"))){ 
                            if(ads_entlast(lastent) != RTNORM){
                               //_MSGTable(539);
							   //ads_printf(MsgBUF/*"No entities in drawing\n"*/);
							   ads_printf(_T("\n<*ERROR*> 마지막으로 그려진 엔티티가 없습니다.")); 
                               retcode=RTERROR;
                               break;
                            }
                            layer_explode(lastent);
                          }
                       }
                       else{
//-- by iknow... 2007.3.26 --// 사선, 수평 각도 해치 루틴 분할...
						 ads_command(RTSTR,_T("hatch"),RTSTR,hatname/*temp*/,RTSTR,hatscal,RTREAL,dAngVal,RTPICKS,hatchsobj,RTSTR,_T(""),RTNONE);
                         //ads_command(RTSTR,_T("hatch"),RTSTR,temp,RTSTR,hatscal,RTSTR,hatang,RTPICKS,hatchsobj,RTSTR,_T(""),RTNONE);
                          if(ads_entlast(hatentity1) != RTNORM){
                             //_MSGTable(539);
							 //ads_printf(MsgBUF/*"No entities in drawing\n"*/);
							 ads_printf(_T("\n<*ERROR*> 마지막으로 그려진 엔티티가 없습니다.")); 
                             retcode=RTERROR;
                             break;
                          }

//-- by iknow... 2007.3.26 --// 사선, 수평 각도 해치 루틴 분할...
						  f_hatang =  dAngVal + 90.0;			//f_hatang =  _tstof(hatang) + 90.0;
						 com_rtstart(0, 0, 0, f_hatang, 0, 0);
                         ads_command(RTSTR,_T("hatch"),     RTSTR,hatname/*temp*/, 
							         RTSTR,hatscal,     RTSTR_R,s4 ,
									 RTPICKS,hatchsobj, RTSTR,_T(""),    RTNONE); 
						 com_rtsend();

                          if(ads_entlast(hatentity2) != RTNORM){
                             //_MSGTable(539);
							 //ads_printf(MsgBUF/*"No entities in drawing\n"*/);
							 ads_printf(_T("\n<*ERROR*> 마지막으로 그려진 엔티티가 없습니다.")); 
                             retcode=RTERROR;
                             break;
                          }

                          if(chkcode!=RTNONE)
                             ads_command(RTSTR,_T("move"),RTSTR,_T("L"),RTENAME,hatentity1,RTENAME,hatentity,
                                         RTSTR,_T(""),RTPOINT,hatbpt,RTSTR,str,RTNONE); 

                           autoscale_xdata(_T("ASC_HATCH")); 
                           if(!_tcsicmp(hatexif,_T("1"))) layer_explode(hatentity1); 

                           autoscale_xdata(_T("ASC_HATCH")); 
                           if(!_tcsicmp(hatexif,_T("1"))) layer_explode(hatentity2); 
                       }
                   }
                }
                break;
    }
	// Eun code  ---------------------- 98.2.10
	// for R12
	ads_redraw(NULL, 0);

    return retcode;
}

/*-------------------------------------------------------------------*/
void layer_explode(ads_name sname)
{
    struct resbuf *textent,*e1;

    textent = ads_entget(sname);
    e1 = assoc(textent, LAYERNAME_GC);

    ads_command(RTSTR,_T("explode"),RTENAME,sname,RTNONE);
    if(hatcolor==0 || hatcolor==256)
        ads_command(RTSTR,_T("change"), RTSTR,_T("p"), RTSTR,_T(""),  RTSTR,_T("p"), RTSTR,_T("la"), 
                    RTSTR,e1->resval.rstring,   RTSTR,_T("c"), RTSTR,_T("bylayer"), RTSTR,_T(""),0); 
    else
		com_rtstart(hatcolor, 0, 0, 0, 0, 0);
        ads_command(RTSTR,_T("change"),  RTSTR,_T("p"), RTSTR,_T(""),  RTSTR,_T("p"),  RTSTR,_T("la"), 
                    RTSTR,e1->resval.rstring,   RTSTR,_T("c"), RTSTR_S,s1, RTSTR,_T(""),0); 
		com_rtsend();
}

/*----------------------------------------------------------------------------*/
void CALLB phat_col_color(ads_callback_packet *cpkt)
{
//-- by iknow... 2007.3.22 --// acolordlg 에러 문제로 대체..
	int nColor = hatcolor;
	if (acedSetColorDialog(nColor, Adesk::kTrue, hatcolor))
	{
		hatcolor = nColor;
		if (hatcolor==256)
		{
			pcolor = getLayerColor(hatlayer);
			col_settile(cpkt->dialog, pcolor, _T("pkdr_lay_image"), _T("lay_text")); 
			ads_set_tile(cpkt->dialog, _T("lay_text"), _T("BYLAYER")); 
		}
		else
			col_settile(cpkt->dialog, hatcolor,_T("phat_lay_image"),_T("lay_text")); 
	}
    //hatcolor = (short)acolordlg(hatcolor);
    //if(hatcolor == 256)                                                  
    //{ 
    //   rbp=ads_tblsearch(_T("layer"),hatlayer,0); 
    //   rbp1=assoc(rbp,COLORNUM_GC);
    //   pcolor=rbp1->resval.rint;
    //   col_settile(cpkt->dialog, pcolor, _T("pkdr_lay_image"), _T("lay_text")); 
    //   ads_set_tile(cpkt->dialog, _T("lay_text"), _T("BYLAYER")); 
    //}
    //else
    //   col_settile(cpkt->dialog, hatcolor,_T("phat_lay_image"),_T("lay_text")); 
}

/*-------------------------------------------------------------------*/
int phatch()
{
	int dbstatus,i,tmphattype;
	TCHAR strhattype[50]; 
	ads_hdlg hdlg;

	TCHAR *KeyArray[] = {_T("0"),_T("1"),_T("2"),_T("3"),_T("4"),_T("5"),_T("6"),_T("7"),_T("8")}; 

	TCHAR *IconType[] = {_T("CADP1(hat001)"),_T("CADP1(hat002)"),_T("CADP1(hat003)"), 
						_T("CADP1(hat004)"),_T("CADP1(hat005)"),_T("CADP1(hat006)"), 
						_T("CADP1(hat007)"),_T("CADP1(hat008)"),_T("CADP1(hat009)")}; 

	TCHAR str[_MAX_PATH]; 
	SearchDCLPath(_T("hatch.dcl"), str); 
	if (ads_load_dialog(str, &dclID) != RTNORM)	// modify by iknow - 2003/01/07
//	if(ads_load_dialog(SearchDCLPath("hatch.dcl"),&dclID)!=RTNORM)
	{
		//_MSGTable(274);
		//ads_printf(MsgBUF/*"\nCan't find 'hatch.dcl' file!"*/);
		ads_printf(_T("\n<*ERROR*> 'HATCH.DCL' 파일을 찾을 수 없습니다.")); 
		
		return RTERROR;       
	}


	if(ads_new_dialog(_T("acad_hatch_name"),dclID,NULLCB,&hdlg) != RTNORM) 
	{
		//_MSGTable(815);
		//ads_printf(MsgBUF/*"Unable to initialize dialogue box called \n"*/);
		ads_printf(_T("\n<*ERROR*> 대화상자를 초기화 할 수 없습니다.")); 
		ads_unload_dialog(dclID);
       
		return RTERROR;
       
	}

	for(i=0;i<9;i++)
	{
		ads_action_tile(hdlg,KeyArray[i],(CLIENTFUNC)h_icon1);
		c_sld_image(hdlg,KeyArray[i],IconType[i]);
	}

	tmphattype=hattype;
	_itot(tmphattype, strhattype, 10);  
	ads_mode_tile(hdlg,strhattype,MODE_SETFOCUS);
	ads_start_dialog(hdlg,&dbstatus);

	check=1;
	if(dbstatus)
	{
		if(hattype==8)  phat_pat_name();
		else  HAD();
	}
	ads_unload_dialog(dclID);
	
	return RTNORM;
}


/*-------------------------------------------------------------------*/
int phat_pat_name()
{
    int dbstatus,i,j=0;
    ads_hdlg hdlg;

	TCHAR cadp_path[_MAX_PATH],fname[_MAX_PATH],instr[_MAX_PATH], 
			ch,key1[_MAX_PATH],sldname[_MAX_PATH];
	_stprintf(cadp_path, _T("%s.pat"), PAT_NAME); // added by lado   

    FILE *fp;
    TCHAR *KeyArray[]={_T("0"),_T("1"),_T("2"),_T("3"),_T("4"),_T("5"),_T("6"),_T("7"),_T("8"),_T("9"),_T("10"),_T("11")};  

    start=0;
    if(!item)
	{
		_stprintf(fname, _T("%s\\%s\0"), acpxLocation(4), cadp_path); 
		fp=_tfopen(fname,_T("r")); 
		if(!fp) 
		{
			CString msg;
			msg.Format(_T("해치 패턴 파일이 유효하지 않습니다!\n(%s)"), fname); 
			AfxMessageBox(msg, MB_ICONSTOP);
			return 0;
		}

		while(!feof(fp))
		{
			_ftscanf(fp,_T("%s"), instr);
			if(instr[0]==_T('*'))
			{
				ch=instr[1];
				while(ch!=_T(',') && ch!=_T(' '))
				{
					outstr[item][j++]=ch;
					ch=instr[j+1];
				}
				outstr[item][j]=_T('\0'); 
				item++;
				j=0;
			}
		}
       fclose(fp);
   }

   if(ads_new_dialog(_T("acad_hatch_name1"),dclID,NULLCB,&hdlg) != RTNORM){ 
       //_MSGTable(815);
	   //ads_printf(MsgBUF/*"Unable to initialize dialogue box called \n"*/);
	   ads_printf(_T("\n<*ERROR*> 대화상자를 초기화 할 수 없습니다.")); 
       ads_unload_dialog(dclID);
       return 0;
       //ads_exit(1);
   }
   for(i=0;i<12;i++){
      _stprintf(key1,_T("il%d"),i); 
      ads_action_tile(hdlg,KeyArray[i], (CLIENTFUNC)h_icon2);
	  //sprintf(sldname,"acad(%s)",outstr[start+i]);
	  _stprintf(sldname,_T("%s(%s)"),PAT_NAME,outstr[start+i]); // modified by lado  
      c_sld_image(hdlg,KeyArray[i],sldname);
      ads_set_tile(hdlg,key1,outstr[start+i]);
   }
   ads_action_tile(hdlg,_T("next"),phat_next); 
   ads_action_tile(hdlg,_T("previous"),phat_previous); 

   ads_mode_tile(hdlg,_T("previous"),MODE_DISABLE); 
   ads_start_dialog(hdlg,&dbstatus);

   switch(dbstatus)
   {
   case 0:	return 0;
   case 1:	   
			if(StandardWallType != USER_WallType)
			{
				check=0;
				HAD();
			}
			break;
   default:	break;
   }

   ads_unload_dialog(dclID);
   return 1;
}

/*-------------------------------------------------------------------*/
void CALLB phat_next(ads_callback_packet *cpkt)
{
	TCHAR sldname[50],key[50],key1[50];  
    int i;

    start=start+12;
    if(start>0) ads_mode_tile(cpkt->dialog,_T("previous"),MODE_ENABLE); 
    if(start>=item){
        ads_mode_tile(cpkt->dialog,_T("next"),MODE_DISABLE); 
        start=start-12;
    }
    else{
        for(i=0;i<12;i++){ 
           _stprintf(key,_T("%d"),i); 
           _stprintf(key1,_T("il%d"),i);  
		   //sprintf(sldname,"acad(%s)",outstr[start+i]);
		   _stprintf(sldname,_T("%s(%s)"),PAT_NAME,outstr[start+i]); // modified by lado   
		   c_sld_image(cpkt->dialog, key, _T(" "));  
		   c_sld_image(cpkt->dialog, key, sldname);
		   ads_set_tile(cpkt->dialog, key1, _T(" "));  
		   ads_set_tile(cpkt->dialog, key1, outstr[start+i]);
        }
    }
}

/*-------------------------------------------------------------------*/
void CALLB phat_previous(ads_callback_packet *cpkt)
{
	TCHAR sldname[50],key[50],key1[50];  
    int i;

    start=start-12;
    if(start<item) ads_mode_tile(cpkt->dialog,_T("next"),MODE_ENABLE);  
    if(start<0){
        ads_mode_tile(cpkt->dialog,_T("previous"),MODE_DISABLE);  
        start=0;
    }
    else{
        ads_mode_tile(cpkt->dialog,_T("previous"),MODE_ENABLE);  

        for(i=0;i<12;i++){
           _stprintf(key,_T("%d"),i);  
           _stprintf(key1,_T("il%d"),i);  
		   //sprintf(sldname,"acad(%s)",outstr[start+i]);
		   _stprintf(sldname,_T("%s(%s)"),PAT_NAME,outstr[start+i]); // modified by lado    
           c_sld_image(cpkt->dialog,key,_T(" ")); 
           c_sld_image(cpkt->dialog,key,sldname); 
           ads_set_tile(cpkt->dialog,key1,_T(" ")); 
           ads_set_tile(cpkt->dialog,key1,outstr[start+i]);
        }
    }
    if(start==0) ads_mode_tile(cpkt->dialog,_T("previous"),MODE_DISABLE); 
}


int Search_Clayer(TCHAR *layname)  
{
    struct resbuf *lay_item;
    
    if ( (lay_item = ads_tblsearch(_T("LAYER"), layname, 0)) == NULL ) 
    {
        return RTERROR;
    }
    
    ads_relrb(lay_item);
    return RTNORM;
}


int autoscale_xdata(TCHAR *asc_str) 
{
    ads_name ssGet, ssName;
    struct resbuf *rbList = NULL, *rbtail = NULL, *xdata = NULL;

    if (ads_ssget(_T("L"), NULL, NULL, NULL, ssGet) != RTNORM) 
        return FALSE;
    ads_ssname(ssGet, 0L, ssName);
    if ((rbList = ads_entget(ssName)) != NULL)
    {
        if (ads_tblsearch(_T("APPID"), asc_str, 0) == NULL) 
            ads_regapp(asc_str);

        xdata = ads_buildlist(-3,1001,asc_str,1000,_T("AUTOSCALE"),0); 
        rbtail = lastrb(rbList);
        rbtail->rbnext = xdata;

        if (ads_entmod(rbList) != RTNORM)
        {
            ads_relrb(xdata);
            ads_relrb(rbList);
            ads_ssfree(ssGet);
            return FALSE;
        }
    }
    ads_ssfree(ssGet);
    return TRUE;
}


//-- by iknow... 2007.4.4 --// CommonArx 사용...
//struct resbuf *lastrb(struct resbuf *rb)
//{
//    while (rb->rbnext != NULL)
//        rb = rb->rbnext;
//    return rb;
//}

/*------------------------------------------------------------------------*/

int cadp_help(TCHAR *cmd_name,short sld_exist) 
{
	return 0;
/*

   int dbstatus,dclid;
   ads_hdlg hdlg;

   sld_START=0;

	char str[_MAX_PATH];
	SearchDCLPath("CADPHLP.DCL", str);
	if (ads_load_dialog(str, &dclid) == RTNORM) {	// modify by iknow - 2003/01/07
//	if(ads_load_dialog(SearchDCLPath("CADPHLP.DCL"),&dclid)!=RTNORM){
       //ads_printf("\nCan't find 'CADPHLP.DCL' file\n");
	   ads_printf("\n<*ERROR*> 'CADPHLP.DCL' 파일을 찾을 수 없습니다.");
       return RTERROR;
   }
   if(!sld_exist){
      if(ads_new_dialog("no_slide_help",dclid,NULLCB,&hdlg) != RTNORM){
          ads_fail("Unable to initialize dialogue box called!\n");
          ads_unload_dialog(dclid);
          return RTERROR;
      }
   }
   else{
      if(ads_new_dialog("slide_help",dclid,NULLCB,&hdlg) != RTNORM){
          ads_fail("Unable to initialize dialogue box called!\n");
          ads_unload_dialog(dclid);
          return RTERROR;
      }
   }

   if(sld_exist){
       ads_action_tile(hdlg,"next",help_next);
       ads_action_tile(hdlg,"prev",help_previous);
       ads_set_tile(hdlg,"text1",sld_TEXT[sld_START]);
       ads_set_tile(hdlg,"text2",sld_TEXT[sld_START+1]);
       ads_set_tile(hdlg,"help_list","1");

       c_sld_image(hdlg,"help_image1",sld_NAME[sld_START]);
       c_sld_image(hdlg,"help_image2",sld_NAME[sld_START+1]);

       if(sld_NUM > 2)
          ads_mode_tile(hdlg,"prev",MODE_DISABLE);
       else
       {
          ads_mode_tile(hdlg,"prev",MODE_DISABLE);
          ads_mode_tile(hdlg,"next",MODE_DISABLE);
       }
   }

   set_help_list(hdlg,cmd_name);

   ads_start_dialog(hdlg,&dbstatus);
   ads_unload_dialog(dclid);

   return RTNORM;
*/
}

