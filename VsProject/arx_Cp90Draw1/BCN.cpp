#include "stdafx.h"
//#include "header.h" // blocked by lado
#include "adslib.h" // added by lado
#include "adsdlg.h" // added by lado


//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpVersion.h" // added by lado
//#include "CpCoVariable.h" // added by lado
//#include "common.h"
//#include "cvar.h"
//#include "CpMacro.h"
//#include "swlock.h"


#include "bcn.h"

void c_sld_image1(ads_hdlg HDLG, TCHAR *SLD_KEY, TCHAR *SLD_NAME);

void c_sld_image1(ads_hdlg HDLG, TCHAR *SLD_KEY, TCHAR *SLD_NAME)
{
	short x, y;

	ads_dimensions_tile(HDLG, SLD_KEY, &x, &y);
	ads_start_image(HDLG, SLD_KEY);
	if (_tcsicmp(SLD_KEY, _T("logo")) == 0)
		ads_fill_image(0, 0, x, y, 252);
	else
		ads_fill_image(0, 0, x, y, 0);
	int re;
	CString strSldName = SLD_NAME;
	int nFind = strSldName.Find(L"(");
	if (nFind > 0)
	{
		int nFend = strSldName.Find(L")");

		CString strTemp = strSldName.Mid(nFind + 1, nFend - (nFind + 1));
		re = ads_slide_image(0, 0, x, y, strTemp);
	}
	else
		re = ads_slide_image(0, 0, x, y, SLD_NAME);
	ads_end_image();
}


void BCN(void)
{
	ads_printf(_T("\n>> Balcony Draw"));  

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}

	int bcnid;
	cpads_init();

	TCHAR str[_MAX_PATH];  
	SearchDCLPath(_T("bcn.dcl"), str);  
	if (ads_load_dialog(str, &bcnid) != RTNORM) 		// modify by iknow - 2003/01/07
//	if(ads_load_dialog(SearchDCLPath("bcn.dcl"),&bcnid)!=RTNORM)
	{
		//ads_printf("\nCan't find 'BCN.DCL' file\n");
		ads_printf(_T("\n<*ERROR*> 'BCN.DCL' 파일을 찾을 수 없습니다."));  
		cpads_reco();
		ads_retvoid();
		return;
	}

	if(ads_new_dialog(_T("bcn"),bcnid,NULLCB,&hdlg) != RTNORM)  
	{
		//_MSGTable(815);
		//ads_fail(MsgBUF/*"Unable to initialize dialogue box called\n"*/);
		ads_fail(_T("Unable to initialize dialogue box called\n")); // modified by lado - 2002/03/28           
		cpads_reco();
		ads_retvoid();
		return;
	}
	
	bcnInit();
	bcnAction();

	ads_start_dialog(hdlg,&dbstatus);
	ads_unload_dialog(bcnid);

	if(dbstatus != 0)
		test();

	cpads_reco();
	ads_retvoid();
}

/*----------------------------------------------------------------
----------------------------------------------------------------*/
void bcnInit(void)
{ 
	//TCHAR ErrMsg[100]=_T("\0"), *Ret = NULL, BUF[80]=_T("\0"),tmp[10]; 
 //   TCHAR Code[4]=_T("\0"), Note[34]=_T("\0"), Name[16]=_T("\0"), Color[13]=_T("\0"), Line[11]=_T("\0");  
 //   FILE *fp;
	//CpCoVariable varLayerFile(_T("StartUp\\LayerFile"));  
	//if (!varLayerFile.Type()) {
	//	ads_printf(_T("\n<*ERROR*> 레이어 파일 이름이 유효하지 않습니다")); 
	//	return;
	//}
	//_stprintf(_DFT_LAYER, _T("%s\\%s.lah"), acpxDataLocation(8), (const TCHAR*)varLayerFile); // added by lado  
	//if ((fp = _tfopen(_DFT_LAYER, _T("rt"))) == NULL) {
	//	ads_printf(_T("\n<*ERROR*> 레이어 정보 파일을 열지 못했습니다")); 
	//	return;
	//}
 //   while (TRUE)
	//{
 //       if (feof(fp)) break;
 //       _fgetts(BUF, 80, fp);  
 //       _tcsncpy(Code, BUF, 3);     _tcsncpy(Note, BUF+3, 33); 
 //       _tcsncpy(Name, BUF+36, 15); _tcsncpy(Color, BUF+51, 12); 
 //       _tcsncpy(Line, BUF+63, 10);
	//	_tcscpy(Name, _tcstok(Name, _T(" "))); 
 //		_tcscpy(Color, _tcstok(Color, _T(" "))); 
 //		_tcscpy(Line, _tcstok(Line, _T(" "))); 
 //       if (_tcsicmp(str_trim(Code), _T("C15")) == 0)	{	break;	}   
 //   }
 //   fclose(fp);
	//_tcscpy(bcnlay, Name);

	Check_Layer(_T("C15"), bcnlay);	//-- by iknow... 2006.6.13 --// commonarx.lib 함수로 대체...	

	_itot(balw,bal_w,10);  
	_itot(bald,bal_d,10);  
	_itot(balt,bal_t,10);  
	_itot(balh,bal_h,10);  

	_itot(handw,hand_w,10);	  
	_itot(handh,hand_h,10);  
	_itot(slabh,slab_h,10);//-- by iknow... 2003.04.01 --//        


	ads_set_tile(hdlg, _T("bd"), bal_d);  
	ads_set_tile(hdlg, _T("bt"), bal_t); 
	ads_set_tile(hdlg, _T("bh"), bal_h); 
	ads_set_tile(hdlg, _T("hw"), hand_w); 
	ads_set_tile(hdlg, _T("hh"), hand_h);	 	  
	ads_set_tile(hdlg, _T("sh"), slab_h);//-- by iknow... 2003.04.01 --//            


	ads_set_tile(hdlg, _T("layer"), bcnlay);  
	TCHAR tmp[10]={0};
	_itot(tile_size, tmp, 10);  
    // Unicode: Leaving as char type
 	ads_set_tile(hdlg, _T("size"), tmp);  


	// 1. slide 띄우기.
	if(!_tcsicmp(imagetype,_T("0")))  
		c_sld_image1(hdlg, _T("sld1"), _T("bcn2"));  
	else if(!_tcsicmp(imagetype,_T("1")))  
		c_sld_image1(hdlg, _T("sld1"), _T("bcn1"));  
													 
	// 2. radio	버튼 처리 하기. 
	if(!_tcsicmp(imagetype,_T("0")))  
	{
		ads_set_tile(hdlg, _T("elv"), _T("1"));  
		ads_set_tile(hdlg, _T("pla"), _T("0"));  
		ads_mode_tile(hdlg, _T("hat"), 1);  
		ads_mode_tile(hdlg, _T("size"), 1);  
	}
	else if(!_tcsicmp(imagetype,_T("1")))  
	{
		ads_set_tile(hdlg, _T("elv"), _T("0"));  
		ads_set_tile(hdlg, _T("pla"), _T("1"));  
		ads_mode_tile(hdlg, _T("hat"), 0);  
		ads_mode_tile(hdlg, _T("size"), 0);  
	}

	// 3. radio	버튼 처리 하기.
	if(_tcsicmp(drawtype,_T("0"))==0)  
	{
		ads_set_tile(hdlg, _T("base"), _T("1"));  
		ads_set_tile(hdlg, _T("auto"), _T("0"));  
	}
	else if(_tcsicmp(drawtype,_T("1"))==0)  
	{
		ads_set_tile(hdlg, _T("base"), _T("0"));  
		ads_set_tile(hdlg, _T("auto"), _T("1"));  
	}

	// 4. check 버튼 처리 하기.
	if(_tcsicmp(hatcheck,_T("0"))==0) 
		ads_set_tile(hdlg, _T("hat"), _T("0")); 
	else if(_tcsicmp(hatcheck,_T("1"))==0) 
		ads_set_tile(hdlg, _T("hat"), _T("1")); 

	// 5. edit box 처리.								  
	ads_set_tile(hdlg, _T("bw"), bal_w);  
	ads_set_tile(hdlg, _T("bd"), bal_d);  
	ads_set_tile(hdlg, _T("bt"), bal_t);  
	ads_set_tile(hdlg, _T("bh"), bal_h);  
	ads_set_tile(hdlg, _T("hw"), hand_w);  
	ads_set_tile(hdlg, _T("hh"), hand_h);  
	ads_set_tile(hdlg, _T("sh"), slab_h);//-- by iknow... 2003.04.01 --//      


	// 6. hatch	toggle check.					 
	if(_tcsicmp(hatcheck,_T("0"))==0)  // && strcmpi(imagetype,"0") == 0    
		ads_mode_tile(hdlg, _T("size"), 1);  
	else
		ads_mode_tile(hdlg, _T("size"), 0);  
}

/*----------------------------------------------------------------
----------------------------------------------------------------*/
void bcnAction(void)
{
	ads_action_tile(hdlg, _T("elv"),    (CLIENTFUNC)BCN_elv);  
	ads_action_tile(hdlg, _T("pla"),    (CLIENTFUNC)BCN_pla);  
	ads_action_tile(hdlg, _T("base"),   (CLIENTFUNC)BCN_base);  
	ads_action_tile(hdlg, _T("auto"),   (CLIENTFUNC)BCN_auto);  
	ads_action_tile(hdlg, _T("hat"),    (CLIENTFUNC)BCN_hat); 
	ads_action_tile(hdlg, _T("bw"),     (CLIENTFUNC)BCN_bw); 
	ads_action_tile(hdlg, _T("bd"),     (CLIENTFUNC)BCN_bd); 
	ads_action_tile(hdlg, _T("bt"),     (CLIENTFUNC)BCN_bt); 
	ads_action_tile(hdlg, _T("bh"),     (CLIENTFUNC)BCN_bh); 
	ads_action_tile(hdlg, _T("hw"),     (CLIENTFUNC)BCN_hw); 
	ads_action_tile(hdlg, _T("hh"),     (CLIENTFUNC)BCN_hh); 
	ads_action_tile(hdlg, _T("sh"),     (CLIENTFUNC)BCN_sh);//-- by iknow... 2003.04.01 --//        
	ads_action_tile(hdlg, _T("size"),   (CLIENTFUNC)BCN_size); 

	ads_action_tile(hdlg, _T("lay"),    (CLIENTFUNC)BCN_lay); 
	ads_action_tile(hdlg, _T("accept"), (CLIENTFUNC)BCN_ok); 
	ads_action_tile(hdlg, _T("cancel"), (CLIENTFUNC)BCN_cancel); 
}
void CALLB BCN_size(ads_callback_packet *cpkt)
{
	tile_size = _ttoi(cpkt->value); 
}
/*----------------------------------------------------------------
----------------------------------------------------------------*/
void CALLB BCN_elv(ads_callback_packet *cpkt)
{
	if (cpkt->value == NULL || cpkt->value[0] == EOS) return;

	_tcscpy(imagetype,_T("0")); 
	ads_set_tile(hdlg, _T("elv"), _T("1"));  
	ads_set_tile(hdlg, _T("pla"), _T("0"));	  
	c_sld_image(hdlg, _T("sld1"), _T("bcn2"));  

	ads_mode_tile(hdlg, _T("hat"), 1);  
	ads_mode_tile(hdlg, _T("size"), 1);  
	if(_tcsicmp(hatcheck,_T("0"))==0)  
		ads_mode_tile(hdlg, _T("size"), 1); 
	else
		ads_mode_tile(hdlg, _T("size"), 0); 
}

/*----------------------------------------------------------------
----------------------------------------------------------------*/
void CALLB BCN_pla(ads_callback_packet *cpkt)
{
	if (cpkt->value == NULL || cpkt->value[0] == EOS) return;

	_tcscpy(imagetype,_T("1")); 
	ads_set_tile(hdlg, _T("elv"), _T("0")); 
	ads_set_tile(hdlg, _T("pla"), _T("1"));	 
	c_sld_image(hdlg, _T("sld1"), _T("bcn1")); 

	ads_mode_tile(hdlg, _T("hat"), 0); 
	ads_mode_tile(hdlg, _T("size"), 0); 
	if(_tcsicmp(hatcheck,_T("0"))==0)  
		ads_mode_tile(hdlg, _T("size"), 1); 
	else
		ads_mode_tile(hdlg, _T("size"), 0); 
}

/*----------------------------------------------------------------
----------------------------------------------------------------*/
void CALLB BCN_base(ads_callback_packet *cpkt)
{
	if (cpkt->value == NULL || cpkt->value[0] == EOS) return;

	_tcscpy(drawtype,_T("0")); 
	ads_set_tile(hdlg, _T("base"), _T("1")); 
	ads_set_tile(hdlg, _T("auto"), _T("0")); 
}

/*----------------------------------------------------------------
----------------------------------------------------------------*/
void CALLB BCN_auto(ads_callback_packet *cpkt)
{
	if (cpkt->value == NULL || cpkt->value[0] == EOS) return;

	_tcscpy(drawtype,_T("1")); 
	ads_set_tile(hdlg, _T("base"), _T("0")); 
	ads_set_tile(hdlg, _T("auto"), _T("1")); 
}

/*----------------------------------------------------------------
----------------------------------------------------------------*/
void CALLB BCN_hat(ads_callback_packet *cpkt)
{
	_tcscpy(hatcheck,cpkt->value);	 
	ads_set_tile(hdlg, _T("hat"), hatcheck); 

	if(_tcsicmp(hatcheck,_T("0"))==0)  
		ads_mode_tile(hdlg, _T("size"), 1); 
	else
		ads_mode_tile(hdlg, _T("size"), 0); 
}

/*----------------------------------------------------------------
----------------------------------------------------------------*/
void CALLB BCN_bw(ads_callback_packet *cpkt)
{
	_tcscpy(bal_w,cpkt->value); 
	balw = _ttoi(bal_w); 
}

/*----------------------------------------------------------------
----------------------------------------------------------------*/
void CALLB BCN_bd(ads_callback_packet *cpkt)
{
	_tcscpy(bal_d,cpkt->value); 
	bald = _ttoi(bal_d); 
}

/*----------------------------------------------------------------
----------------------------------------------------------------*/
void CALLB BCN_bt(ads_callback_packet *cpkt)
{
    _tcscpy(bal_t,cpkt->value); 
	balt = _ttoi(bal_t); 
}

/*----------------------------------------------------------------
----------------------------------------------------------------*/
void CALLB BCN_bh(ads_callback_packet *cpkt)
{
	_tcscpy(bal_h,cpkt->value); 
	balh = _ttoi(bal_h); 
}

/*----------------------------------------------------------------
----------------------------------------------------------------*/
void CALLB BCN_hw(ads_callback_packet *cpkt)
{
	_tcscpy(hand_w,cpkt->value); 
	handw = _ttoi(hand_w); 
}

/*----------------------------------------------------------------
----------------------------------------------------------------*/
void CALLB BCN_hh(ads_callback_packet *cpkt)
{
	_tcscpy(hand_h,cpkt->value); 
	handh = _ttoi(hand_h); 
}


void CALLB BCN_sh(ads_callback_packet *cpkt) //-- by iknow... 2003.04.01 --//
{
	_tcscpy(slab_h,cpkt->value); 
	slabh = _ttoi(slab_h); 
}

/*----------------------------------------------------------------
----------------------------------------------------------------*/
void CALLB BCN_lay(ads_callback_packet *cpkt)
{
	get_layer(_T("LAYER"),bcnlay,_T("S")); 
    
    _tcscpy(bcnlay, CommonTable[GetLayerPos].List); 

    ads_set_tile(cpkt->dialog, _T("layer"), bcnlay); 
}

/*----------------------------------------------------------------
----------------------------------------------------------------*/
void CALLB BCN_ok(ads_callback_packet *cpkt)
{
	ads_done_dialog(cpkt->dialog, DLGOK);	
}

/*----------------------------------------------------------------
----------------------------------------------------------------*/
void CALLB BCN_cancel(ads_callback_packet *cpkt)
{
	ads_done_dialog(cpkt->dialog, DLGCANCEL);	
}

/*----------------------------------------------------------------
----------------------------------------------------------------*/
void test(void)
{
	ads_real dist;
	ads_name lattr;
	struct resbuf *rsp,*rep,*lines;
	ads_real ang,sang,eang;
	ads_point sp,ep,pt,base;
	ads_name ssname;

	sang = 0.0;
	eang = 0.0;

	// 선을 선택한다.
	set_var_int(_T("OSMODE"),512); 
	//if(ads_getpoint(NULL,"\n>> Select line .", base) != RTNORM)
	if(GetPoint(NULL,_T("\n선 선택: "), base) != RTNORM) 
	{
		//ads_printf("\n Pick point fail!!!\n");
		return;
	}

	// 선에 대한 구조체를 얻음.
	if(ads_ssget(NULL,base,NULL,NULL,ssname) != RTNORM)
	{
		//ads_printf("\n BCN ERROR # 1!!!\n");
		return;
	}
	
	if(ads_ssname(ssname,0,lattr) != RTNORM)
	{
		//ads_printf("\n BCN ERROR # 2!!!\n");
		return;
	}

	lines = ads_entget(lattr);

	if(_tcsicmp(imagetype,_T("1")) == 0) 
	{
		// 그릴 포인트를 찍는다.
		//set_var_int("OSMODE",0);
		set_var_int(_T("OSMODE"), 67); // End,Mid,Intersection - modified by lado  
		//if(ads_getpoint(NULL,"\n>> Input location point......",pt) != RTNORM)
		if(GetPoint(NULL,_T("\n위치: "),pt) != RTNORM)   
		{
			//ads_printf("\n location point failed!!!\n");
			return;
		}
	}

	// 시작점, 끝점 구하기.
	rsp = assoc(lines,10);
	if(rsp == NULL)
		return;
	rep = assoc(lines,11);
	if(rep == NULL)
		return;
	Cpoint(sp, rsp->resval.rpoint);
	Cpoint(ep, rep->resval.rpoint);

	// 그릴 방향의 각도를 구한다.
	if(imagetype == 0)
	{
		ads_polar(base,DTR(270.0),100,pt);
		finder(sp,ep,pt,&sang);
	}
	else
		finder(sp,ep,pt,&sang);

//	ads_printf("\nstart angle<%2d> ",(int)(RTD(sang)));

	// 그릴 점을 구한다.
	ang = ads_angle(sp,ep);

	if(_tcsicmp(drawtype,_T("1"))==0) 
	{
		dist = ads_distance(sp,ep);
		ads_polar(sp,ang,dist/2,base);
	}
	// begin-lado
	else if (_tcsicmp(drawtype, _T("0"))==0) { 
		ads_point pt1, ptRet;
		dist = ads_distance(sp,ep);
		ads_polar(pt, ang+PI*0.5, dist, pt1);
		ads_inters(pt, pt1, sp, ep, 0, ptRet);
		Cpoint(base, ptRet);
	}
	// end-lado - added by lado

	findpoints(base,ang,sang);

	// 그린다.
	if(_tcsicmp(imagetype,_T("0"))==0) 
	{
		balcony1();
	}
	if(_tcsicmp(imagetype,_T("1"))==0)  
	{
		balcony2(sang,base);
	}
}


int finder(ads_point sp,ads_point ep,ads_point pt,ads_real* retang)
{
	int check;
	ads_real tang;
	ads_point tpt,tmp;

	tang = ads_angle(sp,ep);

	if(tang >= DTR(180.0))
		tang = tang - DTR(180.0);// lado가 고친 데.. 원래는 tang - DTR(180.0);

	tang = tang+DTR(90.0);

	ads_polar(pt,tang,10000000.0,tpt);

	check = ads_inters(sp,ep,pt,tpt,1,tmp);
	if(check == RTNORM)
	{
		if(tang >= DTR(360.0))
			tang = tang - DTR(360.0);

		if(tang >= DTR(180.0))
			*retang = tang - DTR(180.0);
		else 
			*retang = tang + DTR(180.0);

		return 1;
	}
	
	tang = tang+DTR(180.0);

	ads_polar(pt,tang,10000000.0,tpt);

	check = ads_inters(sp,ep,pt,tpt,1,tmp);
	if(check == RTNORM)
	{
		if(tang >= DTR(360.0))
			tang = tang - DTR(360.0);

		if(tang >= DTR(180.0))
			*retang = tang - DTR(180.0);
		else 
			*retang = tang + DTR(180.0);

		return 1;
	}
		
	return 0;
}

void findpoints(ads_point base,ads_real ang,ads_real sang)
{
	if(_tcsicmp(imagetype,_T("1"))==0)  
	{
		// 0.
		ads_polar(base,ang,(balw/2)-balt,bal[0]);
		// 1.
		ads_polar(bal[0],sang,bald-balt,bal[1]);
		// 2.
		ads_polar(base,ang+DTR(180.0),(balw/2)-balt,bal[2]);
		// 3.
		ads_polar(bal[2],sang,bald-balt,bal[3]);


		// 4.
		ads_polar(base,ang,balw/2,bal[4]);
		// 5.						
		ads_polar(bal[4],sang,bald,bal[5]);
		// 6.
		ads_polar(base,ang+DTR(180.0),balw/2,bal[6]);
		// 7.
		ads_polar(bal[6],sang,bald,bal[7]);


		// 8.
		ads_polar(base,ang,handw/2,bal[8]);
		ads_polar(bal[8],sang,bald-balt,bal[8]);
	
		// Eun code ------- start 97.6.19
		/*
		// 9.	
		ads_printf("\n balt %d", balt);
		if(balt > 600)
			ads_polar(bal[8],sang,(balt-600)/2,bal[9]);
		else 
			ads_polar(bal[8],sang,balt/3,bal[9]);

		set_color(1);
		ads_command(RTSTR,"line",RTPOINT,bal[8],RTPOINT,bal[9],RTSTR,"",RTNONE);
		set_color(256);
		// 10.
		if(balt > 600)
			ads_polar(bal[9],sang,600,bal[10]);
		else 
			ads_polar(bal[9],sang,balt/3,bal[10]);
		*/
		{
			ads_point tmp_pt;
			ads_polar(bal[8],sang,balt/2,tmp_pt);
			// 9.
			ads_polar(tmp_pt,sang-PI,25,bal[9]);
			// 10.
			ads_polar(tmp_pt,sang,25,bal[10]);
		}
		

		/*
		// 11.
		if(balt > 600)
			ads_polar(bal[10],sang,(balt-600)/2,bal[11]);
		else 
			ads_polar(bal[10],sang,balt/3,bal[11]);
		*/
		// 11.
		ads_polar(bal[8],sang,balt,bal[11]);
		
		// Eun code ------- end 97.6.19
	
		// 12.
		ads_polar(base,ang+DTR(180.0),handw/2,bal[12]);
		ads_polar(bal[12],sang,bald-balt,bal[12]);
		
		// Eun code ------- start 97.6.19
		/*
		// 13.				
		if(balt > 600)
			ads_polar(bal[12],sang,(balt-600)/2,bal[13]);
		else 
			ads_polar(bal[12],sang,balt/3,bal[13]);
		// 14.
		if(balt > 600)
			ads_polar(bal[13],sang,600,bal[14]);
		else 
			ads_polar(bal[13],sang,balt/3,bal[14]);
		
		*/
		{
			ads_point tmp_pt;
			ads_polar(bal[12],sang,balt/2,tmp_pt);
			// 13.
			ads_polar(tmp_pt,sang-PI,25,bal[13]);
			// 14.
			ads_polar(tmp_pt,sang,25,bal[14]);
		}
		
		/*
		// 15.
		if(balt > 600)
			ads_polar(bal[14],sang,(balt-600)/2,bal[15]);
		else 
			ads_polar(bal[14],sang,balt/3,bal[15]);
		*/
		// 15.
		ads_polar(bal[12],sang,balt,bal[15]);

		// Eun code ------- end 97.6.19
	}
	
	if(_tcsicmp(imagetype,_T("0"))==0)  
	{
		// 0.
		ads_polar(base,DTR(0.0),handw/2,bal[0]);	
		// 1.
		ads_polar(bal[0],DTR(270.0),100,bal[1]);
		// 2.
		ads_polar(bal[1],DTR(270.0),50,bal[2]);
		// 3.
//-- by iknow... 2003.04.01 --// 발코니 높이산정변경, 슬라브 두께 추가...
		ads_polar(bal[0],DTR(270.0),handh,bal[3]);
//		ads_polar(bal[2],DTR(270.0),balh-handh,bal[3]);		

		// 4.
		ads_polar(base,DTR(180.0),handw/2,bal[4]);
		// 5.
		ads_polar(bal[4],DTR(270.0),100,bal[5]);
		// 6.
		ads_polar(bal[5],DTR(270.0),50,bal[6]);
		// 7.
//-- by iknow... 2003.04.01 --//
		ads_polar(bal[4],DTR(270.0),handh,bal[7]);
//		ads_polar(bal[6],DTR(270.0),balh-handh,bal[7]);

		// 8.
		ads_polar(base,DTR(0.0),balw/2,bal[8]);
		// 9.
//-- by iknow... 2003.04.01 --//
		ads_polar(bal[8],DTR(270.0),balh+slabh,bal[9]);
//		ads_polar(bal[8],DTR(270.0),balh,bal[9]);
		// 10.
		ads_polar(base,DTR(180.0),balw/2,bal[10]);
		// 11.
//-- by iknow... 2003.04.01 --//
		ads_polar(bal[10],DTR(270.0),balh+slabh,bal[11]);
//		ads_polar(bal[10],DTR(270.0),balh,bal[11]);

//-- by iknow... 2003.04.01 --//	슬라브 표시선.추가...
		ads_polar(bal[8],DTR(270.0),balh,bal[12]);
		ads_polar(bal[10],DTR(270.0),balh,bal[13]);
	}
}

void balcony1(void)
{
	TCHAR base_layer[20];  
	ads_real width,extra;
	ads_point pt,pt2,pt3,pt4;
	
	set_var_int(_T("OSMODE"), 0);   
	_tcsicmp(base_layer,cu_ola.resval.rstring);  
	Make_Clayer(bcnlay);	

	ads_command(RTSTR,_T("pline"),RTPOINT,bal[0],RTPOINT,bal[3], RTPOINT,bal[7],  
							  RTPOINT,bal[4],RTPOINT,bal[10],RTPOINT,bal[11],
							  RTPOINT,bal[9],RTPOINT,bal[8],
							  RTSTR,_T("c"),RTNONE);  

	ads_command(RTSTR,_T("line"),RTPOINT,bal[1],RTPOINT,bal[5],RTSTR,_T(""),RTNONE); 
	ads_command(RTSTR,_T("line"),RTPOINT,bal[2],RTPOINT,bal[6],RTSTR,_T(""),RTNONE); 
//-- by iknow... 2003.04.01 --//	슬라브 선 추가.
	ads_command(RTSTR,_T("line"),RTPOINT,bal[12],RTPOINT,bal[13],RTSTR,_T(""),RTNONE); 

	width = handw/140;
	extra = handw%140;
	extra = (140+extra)/2;

	ads_polar(bal[6],DTR(0.0),extra-25,pt);
	ads_polar(bal[6],DTR(0.0),extra+25,pt2);
	ads_polar(bal[7],DTR(0.0),extra-25,pt3);
	ads_polar(bal[7],DTR(0.0),extra+25,pt4);
	ads_command(RTSTR,_T("pline"),RTPOINT,pt,RTPOINT,pt2, 
				RTPOINT,pt4,RTPOINT,pt3,RTSTR,_T("c"),RTNONE); 

	ads_polar(pt, DTR(270.0), 50.0, pt);

	r_val = 140.0;
	{
		TCHAR buf[10], buf1[10]; 
	_itot((int)width,buf,10); 
	_itot((int)r_val,buf1,10); 
	//com_rtstart(width, r_val,0, 0, 0,   0);
		//		RTSTR,"R",      RTSTR_R,s1, RTSTR_R,s1,        //RTSTR,"",  
//				RTSTR_R,s4, RTSTR_R,s4,   RTNONE);
	ads_command(RTSTR,_T("array"), RTSTR,_T("l"), RTSTR,_T(""), 
				RTSTR,_T("R"), RTSTR,_T("1"), RTSTR, buf, RTSTR, buf1, RTNONE);//, RTSTR_R, s1,     
				//RTSTR_R, s2,   RTNONE);
	//com_rtsend();	
	}
	setlayer(base_layer);
}


void balcony2(ads_real ang,ads_point base)
{
	TCHAR base_layer[20]; 
	ads_real ret,rem,dist,dia;
	ads_point pt,hatpt;
	ads_real ag,dist2,angs;
	
	set_var_int(_T("OSMODE"), 0);  
	_tcsicmp(base_layer,cu_ola.resval.rstring); 
	
	Make_Clayer(bcnlay);
	
	ads_command(RTSTR,_T("pline"),RTPOINT,bal[0],RTPOINT,bal[1],RTPOINT,bal[3], 
							  RTPOINT,bal[2],RTPOINT,bal[6],RTPOINT,bal[7],
							  RTPOINT,bal[5],RTPOINT,bal[4],
							  RTSTR,_T("c"),RTNONE); 
	
	ads_command(RTSTR,_T("pline"),RTPOINT,bal[0],RTPOINT,bal[1],RTPOINT,bal[3], 
							  RTPOINT,bal[2],RTSTR,_T("c"),RTNONE); 
 
	// Eun code --------- start 97/6/18

	ads_command(RTSTR,_T("line"),RTPOINT,bal[12],RTPOINT,bal[15],RTSTR,_T(""),RTNONE); 
	ads_command(RTSTR,_T("line"),RTPOINT,bal[8], RTPOINT,bal[11],RTSTR,_T(""),RTNONE); 
	//ads_command(RTSTR,"line",RTPOINT,bal[11],RTPOINT,bal[15],RTSTR,"",RTNONE);

	ads_command(RTSTR,_T("line"),RTPOINT,bal[10],RTPOINT,bal[14],RTSTR,_T(""),RTNONE); 
	ads_command(RTSTR,_T("line"),RTPOINT,bal[9], RTPOINT,bal[13],RTSTR,_T(""),RTNONE); 
  
	ag = ads_angle(bal[13],bal[9]);
	dist = ads_distance(bal[12],bal[15]);
	ads_polar(bal[12],ang,balt/2.0,pt);

	// Eun code --------- end 97/6/18


	// 간격을 구한다.
	ret = handw/140;
	rem = handw%140;
	rem = 140+rem;
	rem = rem/2.0;

	ads_polar(pt,ag,rem,pt);

	dia = 25;
	
	//com_rtstart(0, 0, 0, dia, 0, 0);
	ads_command(RTSTR,_T("circle"), RTPOINT,pt, RTREAL, dia, RTNONE); 
		//RTSTR_R,s4, RTNONE);
	//com_rtsend();

	ads_polar(pt,ag,dia,pt);

	ag = ads_angle(bal[2],bal[0]);

	r_val = 140.0;
	//com_rtstart((short)ret, 0, 0, RTD(ag), r_val,0);
	ads_command(RTSTR, _T("snapang"), RTREAL, RTD(ag), 0); 
	ads_command(RTSTR,_T("array"), RTSTR, _T("LAST"), RTSTR,_T(""), 
				RTSTR,_T("R"),     RTSTR,_T(""),   RTSHORT, (int)ret, RTREAL, r_val, RTNONE); 
				//RTSTR, buf,
				//RTSTR, buf1,    RTNONE);
	//com_rtsend();

	angs = ads_angle(bal[0],bal[2]);
	dist2 = ads_distance(bal[0],bal[2]);

	ads_polar(bal[0],angs,dist/2.0,hatpt);


	Make_Clayer(_T("HAT")); 
	if(_tcsicmp(hatcheck,_T("1")) == 0) 
	{
	 	r_val = tile_size;
		//com_rtstart(0, 0, 0, r_val, RTD(ang), 0);
		//ads_command(RTSTR,"hatch", RTSTR,"net", RTSTR_R,s4, 
		//	        RTSTR_R,s5,    RTPOINT,hatpt, RTSTR,"",  RTNONE);

//-- by iknow... 2003.04.01 --//
		ads_command(RTSTR, _T("-bhatch"), RTSTR, _T("P"), RTSTR, _T("U,N"), RTREAL, 0.0, RTREAL, r_val, 
			RTSTR, _T("Y"), RTSTR, _T("S"), RTPOINT, hatpt, RTSTR, _T(""), RTSTR, _T(""), RTNONE); 
//		ads_command(RTSTR,"hatch", RTSTR,"net", RTREAL, r_val, 
//			        RTREAL, RTD(ang),  RTPOINT, hatpt, RTSTR,"",  RTNONE);

	    //com_rtsend();
	}

    //com_rtstart(0, 0, 0, RTD(0.0),0, 0);	
	ads_command(RTSTR , _T("snapang"), RTSHORT, 0, 0); 
	//com_rtsend();

	setlayer(base_layer);
}
