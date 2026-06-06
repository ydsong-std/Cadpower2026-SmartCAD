#include "stdafx.h"

#include "header.h"


//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpMacro.h"
//#include "common.h"
//#include "cvar.h"
//#include "IsActiveCmd.h"
//#include "swlock.h"


#include "bme.h"



//				 added by iknow.  2003/01/07
int PolyList(ads_name ENAME);
struct resbuf *resbufList;   //--- use by Polylist





extern "C"
void BoxCuttingEraseMove()
{ 
	ads_printf(_T("\n>> Box Cutting Erase & Move")); 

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


    int bem_id, retcode = 3;
	ads_hdlg Nhdlg;	
    cpads_init();


//	char* File;
	TCHAR File[_MAX_PATH]; 
	SearchDCLPath(_T("bem.dcl"), File);	// modify by iknow - 2003/01/07   
//	File = SearchDCLPath("bem.dcl"); 
    if (ads_load_dialog(File, &bem_id) != RTNORM) {
		cpads_reco();
		ads_retvoid();
		return;
	}
        
    if(ads_new_dialog(_T("bem"), bem_id, NULLCB, &Nhdlg) != RTNORM)                       
    {
		ads_unload_dialog(bem_id);
        cpads_reco();
	    ads_retvoid();
        return;
    }

    Bem_ini(Nhdlg);

    ads_start_dialog(Nhdlg, &retcode);

    ads_unload_dialog(bem_id);
        
    if(retcode == 1)  // pressed ok ! 
    {
		set_var_int(_T("osmode"), 0); 
		Bem_func();
		ads_setvar(_T("osmode"), &cu_osm); 
    }

	ads_ssfree(BME_rec);	//  BME_rec	 박스 선택시 그려진 임시 Rectangle????
	ads_ssfree(BME_ssc);	//	BME_ssc  Cross로 선택된 객체???
	ads_ssfree(BME_ssw);	//  BME_ssw  Window로 선택된 객체???

    cpads_reco();
    ads_retvoid();
}

void Bem_ini(ads_hdlg Nhdlg)
{
    ads_action_tile(Nhdlg, _T("bc_m"), BME_CALLB_bc_m); 
    ads_action_tile(Nhdlg, _T("bc_e"), BME_CALLB_bc_e);    
    ads_action_tile(Nhdlg, _T("r_rect"), BME_CALLB_r_rect);  
    ads_action_tile(Nhdlg, _T("r_poly"), BME_CALLB_r_poly);   
    ads_action_tile(Nhdlg, _T("c_lay"), BME_CALLB_c_lay); 
    ads_action_tile(Nhdlg, _T("i_obj"), BME_CALLB_i_obj);    
    ads_action_tile(Nhdlg, _T("i_rect"), BME_CALLB_i_rect);     
    ads_action_tile(Nhdlg, _T("i_poly"), BME_CALLB_i_poly);     
    ads_action_tile(Nhdlg, _T("scale1"), BME_CALLB_scale1);    
    ads_action_tile(Nhdlg, _T("accept"), BME_CALLB_accept);  

	c_sld_image(Nhdlg, _T("i_rect"), _T("CADP2(")_T("i_rect")_T(")")); 	
	c_sld_image(Nhdlg, _T("i_poly"), _T("CADP2(")_T("i_poly")_T(")")); 	

	if(_tcsicmp(BME_bc_e, _T("1")) == 0) 									 
	{
		ads_set_tile(Nhdlg, _T("bc_e"), BME_bc_e); 
	}
	else
	{
		_tcscpy(BME_bc_m, _T("1"));  
		ads_set_tile(Nhdlg, _T("bc_m"), BME_bc_m); 
	}

	if(_tcsicmp(BME_r_poly, _T("1")) == 0) 
	{
		ads_set_tile(Nhdlg, _T("r_poly"), BME_r_poly); 
	}
	else
	{
		_tcscpy(BME_r_rect, _T("1")); 
		ads_set_tile(Nhdlg, _T("r_rect"), BME_r_rect); 
	}

	if(_tcsicmp(BME_c_lay, _T("")) != 0) 
	{
		ads_set_tile(Nhdlg, _T("c_lay"), BME_c_lay); 
	}
	else
	{
		_tcscpy(BME_c_lay, _T("1")); 
		ads_set_tile(Nhdlg, _T("c_lay"), BME_c_lay); 
	}

	if(_tcsicmp(BME_i_obj, _T("")) != 0) 
	{
		ads_set_tile(Nhdlg, _T("i_obj"), BME_i_obj); 
	}
	else
	{
		_tcscpy(BME_i_obj, _T("1")); 
		ads_set_tile(Nhdlg, _T("i_obj"), BME_i_obj); 
	}

   	if(_tcsicmp(BME_bc_m, _T("1")) == 0) 
	{
		TCHAR scale[20]; 
	
		ads_mode_tile(Nhdlg,_T("scale1"),MODE_ENABLE); 
	    _stprintf(scale, _T("%f"), BME_scale); 
		ads_set_tile(Nhdlg, _T("scale1"), scale); 
	}
	else
	{
		ads_mode_tile(Nhdlg,_T("scale1"),MODE_DISABLE); 
	}
}

void Bem_func()
{
	ads_point pt1 = {0,0,0}, pt3 = {0,0,0};
	int re;
	Adesk::Int32 len=0;
	//ads_name pl;

	while(TRUE)
	{
		//_MSGTable(418);
		//re = ads_getpoint(NULL, MsgBUF /*"\n>> First corner[1.P]:"*/, pt1);
		re = GetPoint(NULL, _T("\n시작점: "), pt1);    
		if(re < 0 || re == RTNONE) return;
		else if(re == RTNORM)
		{
			ads_name_clear(BME_ssc);	   			//ads_ssadd(NULL, NULL, BME_ssc);
			if(_tcsicmp(BME_r_rect, _T("1")) == 0)		// 박스로 선택???   
			{
				//_MSGTable(575);
				//re = ads_getcorner(pt1, MsgBUF /*"\n>> Other corner[2.P]:"*/, pt3);
				re = GetCorner(pt1, _T("\n다음점: "), pt3);   
				if(re != RTNORM)	return;
				
				if(Bem_rect(pt1, pt3) == 0)	return;		// BME_rec 에 추가???
				//ads_entlast(pl);
				if(!BME_find_pline_vertex(BME_rec))		// BME_rec 길이가 0아닌지만 확인???
				{
					ads_command(RTSTR, _T("erase"), RTPICKS, BME_rec, RTSTR, _T(""), 0);  
					return;
				}
				ads_command(RTSTR, _T("erase"), RTPICKS, BME_rec, RTSTR, _T(""), 0);  
				ads_ssget(_T("c"), pt1, pt3, NULL, BME_ssc); // --+   
				len=0;
				ads_sslength(BME_ssc, &len);
				if(len == 0)
				{
					//ads_printf("\n Entity not found.");
					ads_printf(_T("\n<*ERROR*> 엔티티를 찾을 수 없습니다."));  
         			ads_ssfree(BME_ssc); // ---kdh insert 98-1-26
					return;
				}
				if(_tcsicmp(BME_c_lay, _T("1")) == 0)		// 중심선 제외???          
				{
					BME_check_cen(&BME_ssc);
				}

//--박스 선택부분 별도 처리 추가.-----------------------------------
				if(!BME_inters_point_break_FORBOX())			// 교차점 BREAK ???
				{
	       			ads_ssfree(BME_ssc); 
					return;
				}
				
//				ads_ssfree(BME_ssc);
//				ads_ssget("W", pt1, pt3, NULL, BME_ssc);
//				len=0;
//				ads_sslength(BME_ssc, &len);			
				
				if(len > 0)
				{
					if(_tcsicmp(BME_bc_m, _T("1")) == 0)	// move     
					{
						BME_bcm();
					}
					else							// erase
					{
						BME_bce();
					}
				}

				ads_relrb(BME_p_list);
				ads_ssfree(BME_ssc);
				return;

//-----------------------------------박스 선택부분 별도 처리 추가.--

//				if(!BME_inters_point_break())							
//				{
//	       			ads_ssfree(BME_ssc); // ---kdh insert 98-1-26
//					return;
//				}

			}
			else								// 폴리곤으로 선택하기..
			{
				if(Bem_poly(pt1) == 0)			// 정점입력
				{
					return;
				}
				ads_entlast(BME_poly);
				//if(!BME_find_pline_vertex(pl)) return;
				
				if(PolyList(BME_poly) < 0)
				{
					//ads_printf("\n This command needed a closing polyline. ");
					ads_printf(_T("\n<*ERROR*> 닫혀진 폴리선이 아닙니다."));  
					ads_command(RTSTR, _T("erase"), RTENAME, BME_poly, RTSTR, _T(""), 0);       
					return;
				}
				ads_command(RTSTR, _T("erase"), RTENAME, BME_poly, RTSTR, _T(""), 0);  

				BME_p_list = resbufList;
				ads_ssget(_T("CP"), BME_p_list, NULL, NULL, BME_ssc);		// 교차된것 구하기.    

				len=0;
				ads_sslength(BME_ssc, &len);
				if(len == 0)
				{
					//ads_printf("\n Entity not found.");
					ads_printf(_T("\n<*ERROR*> 엔티티를 찾을 수 없습니다."));  
         			ads_ssfree(BME_ssc); // ---
					return;
				}
				
				if(_tcsicmp(BME_c_lay, _T("1")) == 0)			// 교차된것 중 중심선 제거...       
				{
					BME_check_cen(&BME_ssc);
				}

				if(!BME_inters_point_break()) return;		// 교차점 BREAK ???
			}

			ads_ssfree(BME_ssc);
			ads_ssget(_T("WP"), BME_p_list2, NULL, NULL, BME_ssc);  // ---+    
			len=0;
			ads_sslength(BME_ssc, &len);

			if(len > 0)
			{
				if(_tcsicmp(BME_bc_m, _T("1")) == 0)	// move     
				{
					BME_bcm();
				}
				else							// erase
				{
					BME_bce();
				}
			}
			else
			{
				//ads_printf("\n Entity is not selected. try again...");
				ads_printf(_T("\n<*ERROR*> 엔티티를 다시 선택하세요."));  
      			ads_ssfree(BME_ssc); // --- kdh insert 98-1-26 
				return;
			}
			ads_relrb(BME_p_list);
			ads_ssfree(BME_ssc); // ---
			return;			
		}
//		else 
//			return;		
	}
}

int Bem_rect(ads_point pt1, ads_point pt3)
{
	ads_point pt2, pt4;	 
	ads_name en;
	Adesk::Int32 len = 0;

	ads_getvar(_T("CELTYPE"),   &cu_oli);
	ads_command(RTSTR,_T("-linetype"),RTSTR,_T("s"),RTSTR,_T("hidden"),RTSTR,_T(""),0);  

	pt2[0] = pt3[0];
    pt2[1] = pt1[1];
    pt2[2] = 0.0;
    pt4[0] = pt1[0];
    pt4[1] = pt3[1];
    pt4[2] = 0.0;
	
	ads_name_clear(BME_rec);
	ads_ssadd(NULL, NULL, BME_rec);

	ads_command(RTSTR, _T("LINE"), RTPOINT, pt1, RTPOINT, pt2, RTSTR, _T(""), RTNONE);  
	ads_name_clear(en);	ads_entlast(en);
	ads_ssadd(en, BME_rec, BME_rec);
	ads_command(RTSTR, _T("LINE"), RTPOINT, pt2, RTPOINT, pt3, RTSTR, _T(""), RTNONE);  
	ads_name_clear(en);	ads_entlast(en);
	ads_ssadd(en, BME_rec, BME_rec);
	ads_command(RTSTR, _T("LINE"), RTPOINT, pt3, RTPOINT, pt4, RTSTR, _T(""), RTNONE);  
	ads_name_clear(en);	ads_entlast(en);
	ads_ssadd(en, BME_rec, BME_rec);
	ads_command(RTSTR, _T("LINE"), RTPOINT, pt4, RTPOINT, pt1, RTSTR, _T(""), RTNONE);  
	ads_name_clear(en);	ads_entlast(en);
	ads_ssadd(en, BME_rec, BME_rec);
	len=0;
	ads_sslength(BME_rec, &len);

	ads_ssfree(en);

	ads_command(RTSTR,_T("-linetype"),RTSTR,_T("s"),RTSTR, cu_oli.resval.rstring,RTSTR,_T(""),0);  
	return 1;
}

int Bem_poly(ads_point pt1)
{
	ads_point pt, ptc;//, pt2
	int retCode;
    TCHAR optionSelect[10];  
	//ads_real d1, d2;	 //, scale, dist
	ads_name e;

	ads_point_set(pt1, pt);
    //optionSelect = (char *) malloc(10);

	ads_getvar(_T("CELTYPE"),   &cu_oli);  
	ads_command(RTSTR,_T("-linetype"),RTSTR,_T("s"),RTSTR,_T("hidden"),RTSTR,_T(""),0);  
//	ads_getvar("ltscale", &cu_ltscl);
//	scale = cu_ltscl.resval.rreal*5;
//	set_var_real("ltscale", scale);
	ads_command(RTSTR, _T("PLINE"), RTPOINT, pt, RTNONE);  

	while(ptc)
	{
		ads_initget(0, _T("C "));  
		//_MSGTable(531);
		//retCode = ads_getpoint(pt, MsgBUF/*"\n>> Next point [Close]:"*/, ptc);
		retCode = GetPoint(pt, _T("\n>> 닫기(C)/<다음점>: "), ptc);  
		if(retCode == RTNONE ||retCode == RTCAN || retCode == RTERROR) // 
		{
			ads_command(RTSTR, _T(""), RTNONE);  
			ads_command(RTSTR, _T("erase"), RTSTR, _T("l"), RTSTR, _T(""), RTNONE);  
			ads_command(RTSTR, _T("redraw"), RTNONE);  

			ads_setvar(_T("ltscale"), &cu_ltscl);	 // added by iknow ->           
			ads_setvar(_T("CELTYPE"), &cu_oli);   
			ads_ssfree(e); 
			return 0;							 // added by iknow <-
		}
		if(retCode == RTNORM)
		{
			ads_command(RTPOINT, ptc, RTNONE);
			ads_entlast(e);
		}
        else if (retCode == RTKWORD && ads_getinput(optionSelect) == RTNORM)
        {
            if (_tcsicmp(_tcsupr(optionSelect), _T("C")) == 0)  
            {
				ads_command(RTSTR, _T("c"), RTNONE);  
				ads_entlast(e);
				retCode = RTNORM;
				break;
			}
		}
		else
		{
			ads_command(RTSTR, _T(""), RTNONE);  
		//	ads_command(RTSTR, "erase", RTSTR, "l", RTSTR, "", RTNONE);
		//	ads_command(RTSTR, "redraw", RTNONE);
			break;
		}
		ads_point_set(ptc, pt);
	}

//
// Eun code --------------------- 98.1.26
// 의미를 못찾아서 리마크 처리..
/*	d2 = ads_distance(pt1, pt2);
	if(d1 < d2)
	{
		dist = d2;
		ads_point_set(pt2, pt);
	}
	d1 = d2;


	ads_polar(pt1, ads_angle(pt1, pt), (dist/2), pt);
*/
	//free(optionSelect); 

	ads_setvar(_T("ltscale"), &cu_ltscl);  
	ads_setvar(_T("CELTYPE"), &cu_oli);  

	ads_ssfree(e); 
	return 1;	
}


Boolean BME_i_obj_del(ads_name *ssw)   //  select inside object 
{
	ads_name  en, tmp_en;
	Adesk::Int32 len=0;
	int i;
	
	Inside_rect_select();

	ads_name_clear(en);			
	if(_tcsicmp(BME_r_rect, _T("1")) == 0)   
	{
		ads_point tmp_pt[2];
		int tt;
		struct resbuf* List1 = NULL;

		set_var_int(_T("OSMODE"),0);  
		List1 = BME_p_list1;
		ads_point_set(List1->resval.rpoint, tmp_pt[0]);

		for(tt=0;tt<2;tt++)
			List1 = List1->rbnext;
		ads_point_set(List1->resval.rpoint, tmp_pt[1]);

		ads_ssget(_T("W"), tmp_pt[0], tmp_pt[1], NULL, en);  
	
		len = 0;
		ads_sslength(en, &len);
		
	}
	else
	{ 
		ads_ssget(_T("WP"), BME_p_list1, NULL, NULL, en);  
	}

	if(_tcsicmp(BME_c_lay, _T("1")) == 0)  
	{
		BME_check_cen(&en);
	}

	len = 0;
	ads_sslength(en, &len);

		
	// break된 전체 entity에서 독립 object delete
	for(i=0;i<len;i++)
	{
		ads_ssname(en, i, tmp_en);

		if(ads_ssmemb(tmp_en, *ssw) == RTNORM)
		{
			ads_ssdel(tmp_en, *ssw);
			//ads_alert("Delete");
		}
	}
	ads_ssfree(en);
	ads_ssfree(tmp_en);
	return TRUE;
}


Boolean BME_check_cen(ads_name* ss)
{
	Adesk::Int32 len = 0;
	TCHAR L[20];   
	struct resbuf* LL; 
	Boolean status = kFalse;
	ads_name k;
	int i, cnt=0;

	TCHAR tmp[20];  
	Check_Layer(_T("C01"), tmp);	// modified by iknow        
//	strcpy(tmp, Check_Layer("C01"));
	
	if(_tcsicmp(tmp, _T("")) == 0)   
	{
		//ads_printf("\n CEN layer does not loaded");
		ads_printf(_T("\n<*ERROR*> 중심선(CEN) 레이어가 올려지지 않았습니다."));   
		return kFalse;	   // CEN layer does not exist
	}
	_tcscpy(L, tmp);	 // CEN layer;    
	
	ads_sslength(*ss, &len);
	for(i=0; i<len; i++)
	{
		ads_ssname(*ss, i, k);
		LL = assoc(ads_entget(k), 8);   
		if(_tcsicmp(LL->resval.rstring, L) == 0)	 // CEN layer is not apply 	    	 
		{
			ads_ssdel(k, *ss); 
			len=0;
			ads_sslength(*ss,&len);
			i--;
		}
	}
	ads_ssfree(k);
	return kTrue;	//status;
} // end BME_check_cen

Boolean BME_find_pline_vertex(ads_name NAME)
{
    ads_name ent;
    struct resbuf *OpenGroup = NULL, *OpenPT = NULL, *pPos=NULL, *List = NULL;
	ads_point tmp_pt;
	//ads_point pt1[5];
	Adesk::Int32 len = 0;
	int i;

	ads_sslength(NAME, &len);
	if(len == 0)	return 0;

	for(i=0; i<len; i++)
	{
		ads_ssname(NAME, i, ent);
		OpenGroup = ads_entget(ent);
		
		OpenPT = assoc(OpenGroup, 10);

		if(i)
		{
			pPos = BME_p_list;
			while(pPos->rbnext != NULL)
				pPos = pPos->rbnext;
			//List = (struct resbuf *) malloc(sizeof(struct resbuf));
			//Cpoint(List->resval.rpoint, OpenPT->resval.rpoint);
			//List->rbnext = NULL;
			//pPos->rbnext = List;
			pPos->rbnext = ads_buildlist(RTPOINT, OpenPT->resval.rpoint, RTNONE);
		}
		else
		{
			//List = (struct resbuf *) malloc(sizeof(struct resbuf));
			//Cpoint(List->resval.rpoint, OpenPT->resval.rpoint);
			//List->rbnext = NULL;
			pPos = ads_buildlist(RTPOINT, OpenPT->resval.rpoint, RTNONE);

			BME_p_list = pPos; // = List;
		}
    }

	
//	ads_ssname(NAME, 0, ent);
//	OpenGroup = ads_entget(ent);
//	OpenPT = assoc(OpenGroup, 10);

	pPos = BME_p_list;
	Cpoint(tmp_pt, pPos->resval.rpoint);

	pPos = BME_p_list;
	while(pPos->rbnext != NULL)
		pPos = pPos->rbnext;
	//List = (struct resbuf *) malloc(sizeof(struct resbuf));
	//Cpoint(List->resval.rpoint, tmp_pt);
	//List->rbnext = NULL;
	//pPos->rbnext = List;   //
	pPos->rbnext = ads_buildlist(RTPOINT, tmp_pt, RTNONE);

	
/*	
{
	ads_point pt[5];

	List = BME_p_list; i=0;
	while(List != NULL)
	{
		Cpoint(pt[i], List->resval.rpoint);
		List = List->rbnext;
		i++;
	} 

	set_color(4);
	ads_command(RTSTR, "line", RTPOINT, pt[0], RTPOINT, pt[1], RTSTR, "", 0);
	set_color(6);
	ads_command(RTSTR, "line", RTPOINT, pt[1], RTPOINT, pt[2], RTPOINT, pt[3], RTPOINT, pt[4], RTSTR, "", 0);
	set_color(256);
}
*/	
	ads_ssfree(ent);
	return 1;
}


Boolean BME_inters_point_break()
{
	struct resbuf* List = NULL, *etype = NULL;
	ads_point frompt, topt, frompt2, topt2, intpt, firstpt, rt, rt2;
	ads_name en, ss, e, ssw, ssc, tmp_en;
	Adesk::Int32 len=0,len1=0;
	int i, j;
	Boolean flag = TRUE, flag1 = TRUE;
	
	ads_name_clear(ssw);	
	List = BME_p_list;
	if(List->rbnext != NULL)
	{
		ads_point_set(List->resval.rpoint, frompt);
		ads_point_set(frompt, firstpt);
	
		List = List->rbnext;
	}
	else
		return FALSE;

	ads_sslength(BME_ssc, &len);
	   
	while(flag)
	{
		if(flag != 2) // if it is not a last point
		{
			ads_point_set(List->resval.rpoint, topt);
		}
		else
		{
			ads_point_set(firstpt, topt);
			flag = FALSE;
		}

		if(flag)
		{
			if(List->rbnext == NULL)
			{
				flag = 2;
			}
		}
		for(i=0; i<len; i++)
		{
			//ads_name_clear(ss);
			//ads_ssadd(NULL, NULL, ss); // initialize

			ads_ssname(BME_ssc, i, en);
			
			etype = assoc(ads_entget(en), 0);
			if(etype == NULL)	{	return FALSE;	}

			if(_tcsicmp(etype->resval.rstring, _T("LINE")) == 0)   
			{
				ads_point_set(assoc(ads_entget(en), 10)->resval.rpoint, frompt2); 
				ads_point_set(assoc(ads_entget(en), 11)->resval.rpoint, topt2);   
			
				if(ads_inters(frompt, topt, frompt2, topt2, 1, intpt) == RTNORM) 		 
				{
					ads_polar(intpt, ads_angle(frompt2, topt2), 1, rt);
					ads_polar(intpt, ads_angle(topt2, frompt2), 1,rt2);					
							
					ads_ssget(_T("c"), rt, rt2, NULL, tmp_en);  
					len1 = 0;
					ads_sslength(tmp_en, &len1);
					if(ads_ssname(tmp_en, 0, en) != RTNORM)	{	return FALSE;	}
					
					ads_command(RTSTR, _T("BREAK"), RTENAME, en, RTPOINT, rt, RTPOINT, rt2, RTNONE);   
				}
				else
				{
		
					/*
					if(strcmpi(BME_r_rect, "1") == 0)
					{
						ads_point tmp_pt[2];
						int tt;
						struct resbuf* List1 = NULL;

						Inside_rect_select1();

						List1 = BME_p_list2;
						ads_point_set(List1->resval.rpoint, tmp_pt[0]);

						for(tt=0;tt<2;tt++)
							List1 = List1->rbnext;
						ads_point_set(List1->resval.rpoint, tmp_pt[1]);

						ads_ssget("W", tmp_pt[0], tmp_pt[1], NULL, ssw);
						if(strcmpi(BME_c_lay, "1") == 0)
						{
							BME_check_cen(&ssw);
						}

					}
					else
						ads_ssget("WP", BME_p_list2, NULL, NULL, ssw);

					len1 = 0;
					ads_sslength(ssw, &len1);
					for(j=0; j<len1 ; j++)
					{
						ads_ssname(ssw, j, e);
						ads_ssadd(e, BME_ssw, BME_ssw);
					}

					*/

				}	
				
			}
			else
			{
				//ads_printf("\n>> Select only line entity!");
				ads_printf(_T("\n<*ERROR*> 선만 선택하세요."));   
			}
		}

//----------------------------------------------------------------------------------------------------	   	
		//Inside_rect_select();
		Inside_rect_select1();
		
		ads_name_clear(BME_ssc);			
		if(_tcsicmp(BME_r_rect, _T("1")) == 0)  
		{
			ads_point tmp_pt[2];
			int tt;
			struct resbuf* List1 = NULL;

			set_var_int(_T("OSMODE"),0);  
			List1 = BME_p_list;
			ads_point_set(List1->resval.rpoint, tmp_pt[0]);

			for(tt=0;tt<2;tt++)
				List1 = List1->rbnext;
			ads_point_set(List1->resval.rpoint, tmp_pt[1]);

			ads_ssget(_T("C"), tmp_pt[0], tmp_pt[1], NULL, BME_ssc);  
		
		}
		else
		{ 
			ads_ssget(_T("CP"), BME_p_list, NULL, NULL, BME_ssc);  
		}
		if(_tcsicmp(BME_c_lay, _T("1")) == 0)  
		{
			BME_check_cen(&BME_ssc);
		}

		len1 = 0;
		ads_sslength(BME_ssc, &len1);

		ads_name_clear(ssw);  
		if(_tcsicmp(BME_r_rect, _T("1")) == 0)	// 박스 선택.   
		{
			ads_point tmp_pt[2];
			int tt;
			struct resbuf* List1 = NULL;

			set_var_int(_T("OSMODE"),0);  
			List1 = BME_p_list2;
			ads_point_set(List1->resval.rpoint, tmp_pt[0]);

			for(tt=0;tt<2;tt++)
				List1 = List1->rbnext;
			ads_point_set(List1->resval.rpoint, tmp_pt[1]);
			ads_ssget(_T("W"), tmp_pt[0], tmp_pt[1], NULL, ssw);   

		}
		else	// 폴리곤 선택..
		{
			ads_ssget(_T("WP"), BME_p_list2, NULL, NULL, ssw);  
		}
		if(_tcsicmp(BME_c_lay, _T("1")) == 0)  
		{
			BME_check_cen(&ssw);
		}
		len1 = 0;
		ads_sslength(ssw, &len1);	 //	ads_sslength(ssw, &l2);
		
		// break된 entity로 update
		for(j=0;j<len1;j++)
		{
			ads_ssname(ssw, j, tmp_en);

			if(ads_ssmemb(tmp_en, BME_ssc) == RTNORM)
			{
				ads_ssdel(tmp_en, BME_ssc);
			
				i=0;
			}
		}

		len = 0;
		ads_sslength(BME_ssc, &len);
//----------------------------------------------------------------------------------------------------


		ads_point_set(topt, frompt); 
		if(flag != 2)
		{
			List = List->rbnext;
		}

	}  //while		 

    ads_ssfree(en);
	ads_ssfree(ss);
	ads_ssfree(e);
	ads_ssfree(ssw);
	ads_ssfree(ssc);
	ads_ssfree(tmp_en); 
		
	return TRUE;
}


Boolean BME_inters_point_break_FORBOX()	// 상자선택부 분리..
{

	struct resbuf* List = NULL, *etype = NULL;
	ads_point frompt, topt, frompt2, topt2, intpt, firstpt;
	ads_name en;
	Adesk::Int32 len=0;
	int i;
	Boolean flag = TRUE;
	
	List = BME_p_list;
	if(List->rbnext != NULL)
	{
		ads_point_set(List->resval.rpoint, frompt);
		ads_point_set(frompt, firstpt);
	
		List = List->rbnext;
	}
	else
		return FALSE;

	ads_sslength(BME_ssc, &len);
	   
	while(flag)
	{
		if(flag != 2) // if it is not a last point
		{
			ads_point_set(List->resval.rpoint, topt);
		}
		else
		{
			ads_point_set(firstpt, topt);
			flag = FALSE;
		}

		if(flag)
		{
			if(List->rbnext == NULL)
			{
				flag = 2;
			}
		}
		for(i=0; i<len; i++)
		{
			ads_ssname(BME_ssc, i, en);
			
			etype = assoc(ads_entget(en), 0);
			if(etype == NULL)	{	return FALSE;	}

			if(_tcsicmp(etype->resval.rstring, _T("LINE")) == 0)  
			{
				ads_point_set(assoc(ads_entget(en), 10)->resval.rpoint, frompt2); 
				ads_point_set(assoc(ads_entget(en), 11)->resval.rpoint, topt2);   
			
				if(ads_inters(frompt, topt, frompt2, topt2, 1, intpt) == RTNORM) 		 
				{
					ads_command(RTSTR, _T("BREAK"), RTPOINT, intpt, RTPOINT, intpt, RTNONE);  
				}				
			}
			else
			{
				ads_printf(_T("\n<*ERROR*> 선만 선택하세요."));  
			}
		}

		ads_point_set(topt, frompt); 
		if(flag != 2)
		{
			List = List->rbnext;
		}

	}  //while		 

    ads_ssfree(en);
	return TRUE;

}



void BME_bcm()
{
	int re;
	ads_point bp, sbp;
	Adesk::Int32 len1=0;
	ads_name ssw;

	ads_name_clear(ssw);

	//_MSGTable(502);
	//re = ads_getpoint(NULL, MsgBUF /*"\n>> Move base point[1.p]:"*/, bp);
	re = GetPoint(NULL, _T("\n이동 기준점: "), bp);  
	if(re == RTNORM)
	{
		Inside_rect_select1();
		if(_tcsicmp(BME_r_rect, _T("1")) == 0)  
		{
			ads_point tmp_pt[2];
			int tt;
			struct resbuf* List1 = NULL;

			set_var_int(_T("OSMODE"),0);  
			List1 = BME_p_list2;
			ads_point_set(List1->resval.rpoint, tmp_pt[0]);

			for(tt=0;tt<2;tt++)
				List1 = List1->rbnext;
			ads_point_set(List1->resval.rpoint, tmp_pt[1]);

			ads_ssget(_T("W"), tmp_pt[0], tmp_pt[1], NULL, ssw);  

		}
		else
		{
			ads_ssget(_T("WP"), BME_p_list2, NULL, NULL, ssw);  
		}
		if(_tcsicmp(BME_c_lay, _T("1")) == 0)  
		{
			BME_check_cen(&ssw);
		}

		len1 = 0;
		ads_sslength(ssw, &len1);	 //	ads_sslength(ssw, &l2);

		// select inside object
		if(_tcsicmp(BME_i_obj, _T("0")) == 0)  
		{
			BME_i_obj_del(&ssw);
		}

  		if(len1 == 0)	return;
		ads_command(RTSTR, _T("move"), RTPICKS, ssw, RTSTR, _T(""), RTPOINT, bp, RTSTR, PAUSE, RTNONE);  
		if(BME_scale != 1)
		{	
			//re = ads_getpoint(NULL, "\n>> Scale base point[1.p]:", sbp);
			re = GetPoint(NULL, _T("\n축척 기준점: "), sbp);  
			if(re == RTNORM)
			{
				com_rtstart(0, 0, 0, BME_scale, 0, 0);
				ads_command(RTSTR,_T("scale"), RTSTR,_T("p"),  RTSTR, _T(""),   
					        RTPOINT,sbp,   RTSTR_R,s4,   RTNONE);
				com_rtsend();
			}
		}
	}
	ads_ssfree(ssw);
}

void BME_bce()
{
	//int re;
	//ads_point bp, sbp;
	long len1=0;
	ads_name ssw;

	ads_name_clear(ssw);

	Inside_rect_select1();
	if(_tcsicmp(BME_r_rect, _T("1")) == 0)		// 박스로 선택???    
	{
		ads_point tmp_pt[2];
		int tt;
		struct resbuf* List1 = NULL;

		set_var_int(_T("OSMODE"),0);  
		List1 = BME_p_list2;
		ads_point_set(List1->resval.rpoint, tmp_pt[0]);

		for(tt=0;tt<2;tt++)
			List1 = List1->rbnext;
		ads_point_set(List1->resval.rpoint, tmp_pt[1]);

		ads_ssget(_T("W"), tmp_pt[0], tmp_pt[1], NULL, ssw);  

	} 
	else									// 폴리곤선택???
		ads_ssget(_T("WP"), BME_p_list2, NULL, NULL, ssw);  


	if(_tcsicmp(BME_c_lay, _T("1")) == 0)	// 중심선 제외 이면???.. 중심선인것 제외..         
	{
		BME_check_cen(&ssw);
	}

	// select inside object
	if(_tcsicmp(BME_i_obj, _T("0")) == 0)	// 폴리곤 내부객체 제외 이면???.. 목록서 제외...    
	{
		BME_i_obj_del(&ssw);
	}


	ads_command(RTSTR, _T("ERASE"), RTPICKS, ssw, RTSTR, _T(""), RTNONE);  
}

static void CALLB BME_CALLB_bc_m(ads_callback_packet* cpkt)
{
    TCHAR scale[20];  

	_tcscpy(BME_bc_m, cpkt->value);  
    _tcscpy(BME_bc_e, _T(""));  

	ads_mode_tile(cpkt->dialog,_T("scale1"),MODE_ENABLE);  
    _stprintf(scale, _T("%f"), BME_scale);  
	ads_set_tile(cpkt->dialog, _T("scale1"), scale);  
}

static void CALLB BME_CALLB_bc_e(ads_callback_packet* cpkt)
{
    _tcscpy(BME_bc_e, cpkt->value);  
    _tcscpy(BME_bc_m, _T(""));  

	ads_mode_tile(cpkt->dialog,_T("scale1"),MODE_DISABLE);  
}

static void CALLB BME_CALLB_r_rect(ads_callback_packet* cpkt)
{
    _tcscpy(BME_r_rect, cpkt->value);  
    _tcscpy(BME_r_poly, _T(""));  
}

static void CALLB BME_CALLB_r_poly(ads_callback_packet* cpkt)
{
    _tcscpy(BME_r_poly, cpkt->value);  
    _tcscpy(BME_r_rect, _T(""));  
}

static void CALLB BME_CALLB_c_lay(ads_callback_packet* cpkt)
{
    _tcscpy(BME_c_lay, cpkt->value);  
}

static void CALLB BME_CALLB_i_obj(ads_callback_packet* cpkt)
{
	_tcscpy(BME_i_obj, cpkt->value);  
}

static void CALLB BME_CALLB_i_rect(ads_callback_packet* cpkt)
{
    _tcscpy(BME_r_rect, _T("1"));  
    _tcscpy(BME_r_poly, _T("0"));  
    ads_set_tile(cpkt->dialog, _T("r_rect"), _T("1"));  
}

static void CALLB BME_CALLB_i_poly(ads_callback_packet* cpkt)
{
    _tcscpy(BME_r_poly, _T("1"));  
    _tcscpy(BME_r_rect, _T("0"));  
    ads_set_tile(cpkt->dialog, _T("r_poly"), _T("1"));  
}

static void CALLB BME_CALLB_accept(ads_callback_packet* cpkt)
{
    ads_done_dialog(cpkt->dialog, 1);
}

static void CALLB BME_CALLB_scale1(ads_callback_packet* cpkt)
{
	BME_scale = _tstof(cpkt->value);   
}


void  Inside_rect_select()
{
	ads_point tmp_pt, pt1, pt2;
	int f=0;
	long len=0;
	struct resbuf *List = NULL, *pPos = NULL, *pPos1 = NULL;
	ads_real scale;

	if(_tcsicmp(BME_r_rect, _T("1")) != 0)	BME_p_list = resbufList;  

	pPos = BME_p_list;
	if(pPos == NULL)	return;

	ads_getvar(_T("ltscale"), &cu_ltscl);  
	scale = cu_ltscl.resval.rreal*5;

	
	ads_point_set(pPos->resval.rpoint, pt1);
	//ads_polar(pt1, ads_angle(pt1, pt2)+DTR(45), scale, tmp_pt);
 	//ads_point_set(tmp_pt, first_pt);
	pPos = pPos->rbnext;

	while(pPos != NULL)
	{	 
		ads_point_set(pPos->resval.rpoint, pt2);
		ads_polar(pt1, ads_angle(pt1, pt2)+DTR(45), scale, tmp_pt);

		if(f)
		{
			pPos1 = BME_p_list1;
			while(pPos1->rbnext != NULL)
				pPos1 = pPos1->rbnext;
			//List = (struct resbuf *) malloc(sizeof(struct resbuf));
			//Cpoint(List->resval.rpoint, tmp_pt);
			//List->rbnext = NULL;
			//pPos1->rbnext = List;
			pPos1->rbnext = ads_buildlist(RTPOINT, tmp_pt, RTNONE);
		}
		else
		{
			//List = (struct resbuf *) malloc(sizeof(struct resbuf));
			//Cpoint(List->resval.rpoint, tmp_pt);
			//List->rbnext = NULL;
			pPos1 = ads_buildlist(RTPOINT, tmp_pt, RTNONE);
			BME_p_list1 = pPos1; // = List;
			f=1;
		}
 		ads_point_set(pt2, pt1);
		pPos = pPos->rbnext;
    }
	pPos = BME_p_list;
	ads_point_set(pPos->resval.rpoint, pt2);
	ads_polar(pt1, ads_angle(pt1, pt2)+DTR(45), scale, tmp_pt);

	pPos1 = BME_p_list1;
	while(pPos1->rbnext != NULL)
		pPos1 = pPos1->rbnext;
	//List = (struct resbuf *) malloc(sizeof(struct resbuf));
	//Cpoint(List->resval.rpoint, tmp_pt);
	//List->rbnext = NULL;
	//pPos1->rbnext = List;  
	pPos1->rbnext = ads_buildlist(RTPOINT, tmp_pt, RTNONE);

	pPos = BME_p_list1;
	ads_point_set(pPos->resval.rpoint, tmp_pt);
	pPos1 = BME_p_list1;
	while(pPos1->rbnext != NULL)
		pPos1 = pPos1->rbnext;
	//List = (struct resbuf *) malloc(sizeof(struct resbuf));
	//Cpoint(List->resval.rpoint, tmp_pt);
	//List->rbnext = NULL;
	//pPos1->rbnext = List;  
	pPos1->rbnext = ads_buildlist(RTPOINT, tmp_pt, RTNONE);

	/*
	{
		int i;
		ads_point pt[5];

	List = BME_p_list1; i=0;
//	for(i=0; i<=len; i++)
	while(List != NULL)
	{
		Cpoint(pt[i], List->resval.rpoint);
		List = List->rbnext;
		i++;
	} 
	set_var_int("OSMODE",0);
	set_color(4);
	ads_command(RTSTR, "line", RTPOINT, pt[0], RTPOINT, pt[1], RTSTR, "", 0);
	set_color(6);
	ads_command(RTSTR, "line", RTPOINT, pt[1], RTPOINT, pt[2], RTPOINT, pt[3], RTPOINT, pt[4], RTSTR, "", 0);	//
	set_color(256);
	}
	*/

}

// outside line
void  Inside_rect_select1()
{
	ads_point tmp_pt, pt1, pt2;	  //, first_pt
	int f=0;
	long len=0;
	struct resbuf *List = NULL, *pPos = NULL, *pPos1 = NULL;
	ads_real scale;

	pPos = BME_p_list;
	if(pPos == NULL)	return;							 

	ads_getvar(_T("ltscale"), &cu_ltscl);  
	scale = cu_ltscl.resval.rreal*5;

	ads_point_set(pPos->resval.rpoint, pt1);
	//ads_polar(pt1, ads_angle(pt1, pt2)-DTR(135), scale, tmp_pt);
 	//ads_point_set(tmp_pt, first_pt);
	pPos = pPos->rbnext;

	while(pPos != NULL)
	{	 
		ads_point_set(pPos->resval.rpoint, pt2);
		ads_polar(pt1, ads_angle(pt1, pt2)-DTR(135), scale, tmp_pt);
		if(f)
		{
			pPos1 = BME_p_list2;
			while(pPos1->rbnext != NULL)
				pPos1 = pPos1->rbnext;
			//List = (struct resbuf *) malloc(sizeof(struct resbuf));
			//Cpoint(List->resval.rpoint, tmp_pt);
			//List->rbnext = NULL;
			//pPos1->rbnext = List;
			pPos1->rbnext = ads_buildlist(RTPOINT, tmp_pt, RTNONE);
		}
		else
		{
			//List = (struct resbuf *) malloc(sizeof(struct resbuf));
			//Cpoint(List->resval.rpoint, tmp_pt);
			//List->rbnext = NULL;
			pPos1 = ads_buildlist(RTPOINT, tmp_pt, RTNONE);
			BME_p_list2 = pPos1;
			f=1;
		}
 		ads_point_set(pt2, pt1);
		pPos = pPos->rbnext;
    }
	
	pPos = BME_p_list;
	ads_point_set(pPos->resval.rpoint, pt2);
	ads_polar(pt1, ads_angle(pt1, pt2)-DTR(135), scale, tmp_pt);
	pPos1 = BME_p_list2;
	while(pPos1->rbnext != NULL)
		pPos1 = pPos1->rbnext;
	//List = (struct resbuf *) malloc(sizeof(struct resbuf));
	//List->rbnext = NULL;
	//pPos1->rbnext = List;  
	//Cpoint(List->resval.rpoint, tmp_pt);
	pPos1->rbnext = ads_buildlist(RTPOINT, tmp_pt, RTNONE);
	

	pPos = BME_p_list2;
	ads_point_set(pPos->resval.rpoint, tmp_pt);
	pPos1 = BME_p_list2;
	while(pPos1->rbnext != NULL)
		pPos1 = pPos1->rbnext;
	//List = (struct resbuf *) malloc(sizeof(struct resbuf));
	//Cpoint(List->resval.rpoint, tmp_pt);
	//List->rbnext = NULL;
	//pPos1->rbnext = List;  
	pPos1->rbnext = ads_buildlist(RTPOINT, tmp_pt, RTNONE);
  	
	


/*	
	{
		int i;
		ads_point pt[5];

	List = BME_p_list2; i=0;
//	for(i=0; i<=len; i++)
	while(List != NULL)
	{
		Cpoint(pt[i], List->resval.rpoint);
		List = List->rbnext;
		i++;
	} 
	
	set_color(6);
	ads_command(RTSTR, "line", RTPOINT, pt[0], RTPOINT, pt[1], RTPOINT, pt[2], RTPOINT, pt[3], RTPOINT, pt[4], RTSTR, "", 0);  
	set_color(256);
	}
*/	
}





int PolyList(ads_name ENAME)
{
    ads_name NEXTN;
    struct resbuf *hpt1, *hpt2;
    struct resbuf *list= ads_entget(ENAME);
    int    closechk;

    if (_tcscmp((assoc(list,0))->resval.rstring, _T("LWPOLYLINE")) == 0) {  
       closechk= (assoc(list, 70))->resval.rint;
       while (list != NULL){
       if (list->restype ==10){
           resbufList = ads_buildlist(RTPOINT, list->resval.rpoint, RTNONE);
           list = list->rbnext;
           break;
           }
       list = list->rbnext;
       }
       hpt1 = resbufList;
   
       while (list != NULL){
           ads_printf(_T("\n"));  
           if (list->restype ==10){
               hpt2 = ads_buildlist(RTPOINT, list->resval.rpoint, RTNONE);
               hpt1->rbnext = hpt2;
               hpt1 = hpt2;
               }
           list = list->rbnext;
           }
       return closechk;
       }
    else if (_tcscmp((assoc(list,0))->resval.rstring, _T("POLYLINE")) == 0) {  
       closechk= (assoc(list, 70))->resval.rint;
       ads_entnext(ENAME, NEXTN);
       list = ads_entget(NEXTN);
       resbufList = ads_buildlist(RTPOINT, (assoc(list,10))->resval.rpoint, RTNONE);
       hpt1 = resbufList;

       ads_entnext(NEXTN, NEXTN);
       list = ads_entget(NEXTN);
       while (_tcscmp((assoc(list,0))->resval.rstring, _T("SEQEND"))!=0) {  
           hpt2 = ads_buildlist(RTPOINT, (assoc(list,10))->resval.rpoint, RTNONE);
           hpt1->rbnext = hpt2;
           hpt1 = hpt2;

           ads_entnext(NEXTN, NEXTN);
           list = ads_entget(NEXTN);
           }

           if (closechk==8) return 0;   //--- not close
           else return 1;               //--- close
       }
    else {
       return -1;   //---  not polyline
       }
}





