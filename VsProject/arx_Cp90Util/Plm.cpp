#include "stdafx.h"
/************************************************************************
*																	  	*
*																		*
*						- Plot Mannager (PLM) -			  				*
*														  				*
*														  				*
*				    		By Kim Eun Joung 	96 / 6 / 6	  	  	 	*
*																		*
************************************************************************/

/*----- Header file define -----*/
//#include "header.h" // blocked by lado
#include "adslib.h" // added by lado
#include "adsdlg.h" // added by lado
//#include "common.h"
#include "plm.h"
#include "UtilFunc.h" // added by lado

//#include "IsActiveCmd.h"
//#include "CpVersion.h" // added by lado
//#include "swLock.h" // added by lado

void PlotManager()
{
	ads_printf(_T("\nPlot Manager Tool"));  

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

	TCHAR plm_file[2048]; 

	cpads_init();

	getDCL(); 
	
	if ( file_cnt == -1 )
	{
		cpads_reco();
		return;
	}

	if( plm_ok == 1 ) // if push 'OK' button..
	{
		switch(plm_plot)
		{
		case 0:		//ads_printf("HP-GL/2 (7600 mono)");
					hp_gl2(); //HP-GL/2 (7600 mono)
					break;
		case 1:		//ads_printf("HP-GL (7475)");
					hp_gl();  //HP-GL (7475)
					break;
		default:	//ads_printf("user_def");
					user_def(plm_plot-2);
					break;
		}
		ads_command(RTSTR, _T("filedia"), RTSTR, _T("0"), 0);  
		//sprintf(plm_file, "%s\\PLOT_MNG.SCR", acpxDataLocation());
		_stprintf(plm_file, _T("%s\\PLOT_MNG.SCR"), acpxDataLocation(8)); // modified by lado   
		ads_command(RTSTR,_T("script"),RTSTR,plm_file,0);  
		ads_command(RTSTR, _T("filedia"), RTSTR, _T("1"), 0);  
	}
	
	cpads_reco();
}

void plot_lst_reading(int plm_listinx)
{
	TCHAR plm_file[2048],Buf[100];  
	FILE *ff;
	int ii;
	TCHAR *temp, tt1[100];  

	//sprintf(plm_file, "%s\\PLOT_LST.TXT", acpxDataLocation());
	_stprintf(plm_file, _T("%s\\PLOT_LST.TXT"), acpxDataLocation(8)); // modified by lado   
	ff =  _tfopen(plm_file,_T("r"));   
	
	if(ff != NULL)			    
	{
		if(plm_listinx == 999)
		{
			file_cnt = -1;
			while(feof(ff)==0)
			{	
				//fgets(Buf,100,ff);
				if (_fgetts(Buf,100,ff) == NULL) _tcscpy(Buf, _T(""));  
				file_cnt++;
			}
			file_cnt--;	  

			rewind(ff);
			for(ii=0;ii<=file_cnt;ii++)
			{
//				char tt1[100];
				_fgetts(Buf,100,ff);   
		
				//temp = strtok(Buf," ");
				temp = _tcstok(Buf,_T(",")); // modified by lado  
				_tcscpy(file_name[ii],temp);  
			}
			rewind(ff);
			_fgetts(Buf,100,ff);   
		}
		else
		{
			rewind(ff);
			for(ii=0;ii<=plm_listinx;ii++)
					_fgetts(Buf,100,ff);   
		}

		if (_tcsicmp(Buf, _T(""))!=0) { // added by lado  
			temp = _tcstok(Buf,_T(",")); // modified by lado  
			//strcpy(file_name[ii],temp);
			temp = _tcstok(NULL,_T(",\n")); // modified by lado  
			_tcscpy(plm_fs,temp);  
			temp = _tcstok(NULL,_T(",\n")); // modified by lado   
			_tcscpy(plm_xs,temp);  
			temp = _tcstok(NULL,_T(",\n")); // modified by lado   
			_tcscpy(plm_ys,temp);  
			temp = _tcstok(NULL,_T(",\n")); // modified by lado   
			_tcscpy(tt1,temp);  
			switch(tt1[0])
			{
			case _T('0'):	plm_rdo_r = 0;  
						break;
			case _T('9'):	plm_rdo_r = 1;  
						break;
			case _T('1'):	plm_rdo_r = 2;  
						break;
			case _T('2'):	plm_rdo_r = 3;  
						break;
			}
			temp = _tcstok(NULL,_T(",\n")); // modified by lado   
			_tcscpy(plm_ox,temp);  
			temp = _tcstok(NULL,_T(",\n")); // modified by lado   
			_tcscpy(plm_oy,temp);  
			temp = _tcstok(NULL,_T(",\n")); // modified by lado   
			_tcscpy(tt1,temp);  
			switch(tt1[0])
			{
			case _T('D'):	plm_rdo_d = 0;   
						break;
			case _T('E'):	plm_rdo_d = 1;   
						break;
			case _T('L'):	plm_rdo_d = 2;   
						break;
			}
		}
		fclose(ff);
	} // if 
	
	ads_set_tile(hDlg, _T("xs"), plm_xs);   
	ads_set_tile(hDlg, _T("ys"), plm_ys);   
	ads_set_tile(hDlg, _T("ox"), plm_ox);   
	ads_set_tile(hDlg, _T("oy"), plm_oy);   
	ads_set_tile(hDlg, _T("fs"), plm_fs); // check box    
	switch(plm_rdo_r) // radio button (angle)
	{
		case 0:	ads_mode_tile(hDlg, _T("r0"), 2);   
				break;
		case 1:	ads_mode_tile(hDlg, _T("r90"), 2);   
				break;
		case 2:	ads_mode_tile(hDlg, _T("r180"), 2);   
				break;
		case 3:	ads_mode_tile(hDlg, _T("r270"), 2);   
				break;
		default:  break;
	}
	switch(plm_rdo_d) // radio button (disply)
	{
		case 0:	ads_mode_tile(hDlg, _T("d"), 2);  
				break;
		case 1:	ads_mode_tile(hDlg, _T("e"), 2);  
				break;
		case 2:	ads_mode_tile(hDlg, _T("l"), 2);  
				break;
		default:  break;
	} 
}

//-- by iknow... 2006.6.19 --// 삭제 예정...
void plot_lst_setting(TCHAR *fn)  
{
	TCHAR plm_file[2048];  
	FILE *ff;
	
	_stprintf(plm_file, _T("%s\\PLOT_LST.TXT"), acpxDataLocation(8)); // modified by lado    

	ff =  _tfopen(plm_file,_T("a+"));   
	_ftprintf(ff,fn); // file name
	_ftprintf(ff,_T(",")); // modified by lado    
	_ftprintf(ff,plm_fs);	// fit flag    
	_ftprintf(ff,_T(",")); // modified by lado    
	_ftprintf(ff,plm_xs);	// scale x    
	_ftprintf(ff,_T(",")); // modified by lado    
	_ftprintf(ff,plm_ys);	// scale y    
	_ftprintf(ff,_T(",")); // modified by lado    
	switch(plm_rdo_r) // rotation
	{
		case 0:	_ftprintf(ff,_T("0"));   
				break;  
		case 1:	_ftprintf(ff,_T("90"));   
				break;
		case 2:	_ftprintf(ff,_T("180"));   
				break;
		case 3:	_ftprintf(ff,_T("270"));    
				break;
		default:  break;
	}	  
	_ftprintf(ff,_T(",")); // modified by lado   
	_ftprintf(ff,plm_ox);	 // origin x   
	_ftprintf(ff,_T(",")); // modified by lado   
	_ftprintf(ff,plm_oy);	 // origin y   
	_ftprintf(ff,_T(",")); // modified by lado   
	switch(plm_rdo_d) // plot diaply    
	{
		case 0:	_ftprintf(ff,_T("D"));   
				break;
		case 1:	_ftprintf(ff,_T("E"));     
				break;
		case 2:	_ftprintf(ff,_T("L"));    
				break;	
		default:  break;
	} 
	_ftprintf(ff,_T("\n"));  
	fclose(ff);
}


void plot_lst_delete()
{
	TCHAR plm_file[2048];  
	FILE *ff;
	TCHAR temp[20][100];  
	int i;

	//sprintf(plm_file, "%s\\PLOT_LST.TXT", acpxDataLocation());
	_stprintf(plm_file, _T("%s\\PLOT_LST.TXT"), acpxDataLocation(8)); // modified by lado    
	ff =  _tfopen(plm_file,_T("r"));   
	if(ff == NULL)	return;
	
	for(i=0;i<=file_cnt;i++)
	{
		_fgetts(temp[i],100,ff);   
	}
	for(i=plm_listinx;i<=file_cnt;i++)
		_tcscpy(temp[i], temp[i+1]);   
	file_cnt--;
	
	fclose(ff);
	
	///////////////
	_tfreopen(plm_file,_T("w"),ff);   
	for(i=0;i<=file_cnt;i++)
	{
		_ftprintf(ff,temp[i]);   
	} 	
	fclose(ff);
}

void getDCL()
{
	int dcl_id, dbstatus, i, ii;
	ads_hdlg dbopenmark;
	TCHAR plm_file[2048],Buf[100];  
	FILE *ff;
	TCHAR *temp;  

	ads_load_dialog(_T("plot_mng.dcl"), &dcl_id);   
	if ( ads_new_dialog(_T("plot_mng"), dcl_id, NULLCB, &dbopenmark) != RTNORM)    
	{
		ads_fail(_T("Unable to initialize dialogue box called  plot_mng.dcl\n"));   
		return;
	}
	hDlg = dbopenmark;
	
	// "PLOT_LST.TXT" file open
	plot_lst_reading(999);
	if(	file_cnt == -1 )
	{														 	
		//ads_mode_tile(dbopenmark, "params", 1);
	}
	else											 
	{	 
		// initialize to list box 
		ads_start_list(dbopenmark,_T("dwg"),LIST_APPEND,0);   
		for(i=0;i<=file_cnt;i++)
			ads_add_list(file_name[i]);	
		ads_end_list();	 
		
		// list box
		ads_set_tile(dbopenmark,_T("dwg"),_T("0"));   
	}
	
	
	// "PLOT_INF.TXT" file open
	ads_start_list(dbopenmark,_T("wplt"),LIST_NEW,0);   
	ads_add_list(_T("*HP-GL/2 (7600 mono)"));  	
	ads_add_list(_T("*HP-GL (7475)"));  	
	ads_end_list();	 
	
	//sprintf(plm_file, "%s\\PLOT_INF.TXT", acpxDataLocation());
	_stprintf(plm_file, _T("%s\\PLOT_INF.TXT"), acpxDataLocation(8)); // modified by lado     
	ff =  _tfopen(plm_file,_T("r"));  	
	if( ff != NULL )
	{	
		if(feof(ff)==0)
		{
			plm_def_filecnt = -1;
		
			while(feof(ff)==0)
			{	
				_fgetts(Buf,100,ff);   
				plm_def_filecnt++;
			}

			/*char tmp[10];
			int i = 0;
			do{
				fgets(Buf,100,ff);
				plm_def_filecnt++;	 
				
				int idx = 0; 
				do{
					memcpy(tmp,Buf+idx,1);
					idx++;			   
				} while(strcmpi("\n",tmp) != 0);	
				
				tot[i] = idx-1;
				
				i++; 
			} while(feof(ff)==0);  */
			plm_def_filecnt--;	
			
			rewind(ff);
			for(ii=0;ii<=plm_def_filecnt;ii++)
			{
				//char tmp[2][50],tt1[5];
				_fgetts(Buf,100,ff);   
 
				temp = _tcstok(Buf,_T(" "));  
				_tcscpy(plm_def_plot[ii],temp);  
				temp = _tcstok(NULL,_T(" \n"));    
				_tcscpy(plm_def_file[ii],temp);  
			} 
		
			if(ff != NULL && plm_def_filecnt != -1)	
			{
				ads_start_list(dbopenmark,_T("wplt"),LIST_APPEND,0);  
				for(i=0;i<=plm_def_filecnt;i++)
					ads_add_list(plm_def_plot[i]);	
				ads_end_list();	
				
			}
		} //feof 
		fclose(ff);	
	}
	
	 
	ads_action_tile(dbopenmark, _T("accept"), PLM_accept_OK);  
	ads_action_tile(dbopenmark, _T("cancel"), PLM_accept_CANCEL);  
	ads_action_tile(dbopenmark, _T("sdwg"),file_add);  
	ads_action_tile(dbopenmark, _T("ddwg"),file_del);  
	ads_action_tile(dbopenmark, _T("dwg"),listbox);  
	ads_action_tile(dbopenmark, _T("xs"),x_scale);  
	ads_action_tile(dbopenmark, _T("ys"),y_scale);  
	ads_action_tile(dbopenmark, _T("ox"),x_origin);  
	ads_action_tile(dbopenmark, _T("oy"),y_origin);  

	ads_action_tile(dbopenmark, _T("fs"),chk_fs);  
	ads_action_tile(dbopenmark, _T("r0"),rdo_r0);  
	ads_action_tile(dbopenmark, _T("r90"),rdo_r90);  
	ads_action_tile(dbopenmark, _T("r180"),rdo_r180); 
	ads_action_tile(dbopenmark, _T("r270"),rdo_r270);  
	ads_action_tile(dbopenmark, _T("d"),rdo_dsp);  
	ads_action_tile(dbopenmark, _T("e"),rdo_ext);  
 	ads_action_tile(dbopenmark, _T("l"),rdo_lmt);  
	ads_action_tile(dbopenmark, _T("wplt"),plot_sel); 
	ads_action_tile(dbopenmark, _T("pc"),plot_create); 
	ads_action_tile(dbopenmark, _T("pm"),plot_modify); 
	ads_action_tile(dbopenmark, _T("pd"),plot_delete); 

	ads_start_dialog(dbopenmark, &dbstatus);
	ads_unload_dialog(dcl_id);
}

static void CALLB plot_sel(ads_callback_packet *cpkt)
{
	int cnt = 0, kkk;
	TCHAR plm_file[2048];  
  	FILE *ff;
 	int lp = 0;
	TCHAR Buf[100];  
   	TCHAR *token;  

	plm_plot = _ttoi(cpkt->value);  // '0' => HP-GL/2 (7600 mono)   
								   // '1' => HP-GL (7475)
								   // other => user define plotter
	if(plm_plot == 0 ||	plm_plot == 1)	return;

	cnt = plm_plot - 2;
	//sprintf(plm_file, "%s\\%s.PLM", acpxDataLocation(),plm_def_file[cnt]);
	_stprintf(plm_file, _T("%s\\%s.PLM"), acpxDataLocation(8),plm_def_file[cnt]); // modified by lado    
	// read user_define	 
	ff =  _tfopen(plm_file,_T("r"));  
		
	if(ff != NULL)			    
	{
		plm_def_linecnt = -1;
		while(feof(ff)==0)
		{	
			_fgetts(Buf,100,ff);  
			lp++;
		}
		rewind(ff);
		for(kkk=0;kkk<lp-1;kkk++)
		{	
			_fgetts(Buf,100,ff);  
			token = _tcstok( Buf, _T("\n"));	  
			while(token != NULL)
			{
				plm_def_linecnt++;
				_tcscpy(plm_def_line[plm_def_linecnt],token);  
				token = _tcstok( NULL, _T("\n"));	  
			}
		}	
		fclose(ff);
	}
}

static void CALLB x_scale(ads_callback_packet *cpkt)
{
	_tcscpy(plm_xs,cpkt->value); 	 
}

static void CALLB y_scale(ads_callback_packet *cpkt)
{
	_tcscpy(plm_ys,cpkt->value);	 
}

static void CALLB x_origin(ads_callback_packet *cpkt)
{
	_tcscpy(plm_ox,cpkt->value);	 
}

static void CALLB y_origin(ads_callback_packet *cpkt)
{
	_tcscpy(plm_oy,cpkt->value); 	
}

static void CALLB chk_fs(ads_callback_packet *cpkt)
{
	if (cpkt->value == NULL || cpkt->value[0] == EOS) return;

	if(_tcsicmp(plm_fs,_T("0")) == 0)  _tcscpy(plm_fs,_T("1")); 
	else _tcscpy(plm_fs,_T("0")); 
}

static void CALLB rdo_r0(ads_callback_packet *cpkt)
{
	if (cpkt->value == NULL || cpkt->value[0] == EOS) return;

 	plm_rdo_r = 0;
}

static void CALLB rdo_r90(ads_callback_packet *cpkt)
{
	if (cpkt->value == NULL || cpkt->value[0] == EOS) return;

	plm_rdo_r = 1;
}

static void CALLB rdo_r180(ads_callback_packet *cpkt)
{
	if (cpkt->value == NULL || cpkt->value[0] == EOS) return;

	plm_rdo_r = 2;
}

static void CALLB rdo_r270(ads_callback_packet *cpkt)
{
	if (cpkt->value == NULL || cpkt->value[0] == EOS) return;

	plm_rdo_r = 3;
}

static void CALLB rdo_dsp(ads_callback_packet *cpkt)
{
	if (cpkt->value == NULL || cpkt->value[0] == EOS) return;

	plm_rdo_d = 0;
}

static void CALLB rdo_ext(ads_callback_packet *cpkt)
{
	if (cpkt->value == NULL || cpkt->value[0] == EOS) return;

	plm_rdo_d = 1;
}

static void CALLB rdo_lmt(ads_callback_packet *cpkt)
{
	if (cpkt->value == NULL || cpkt->value[0] == EOS) return;

 	plm_rdo_d = 2;
}

static void CALLB listbox(ads_callback_packet *cpkt)
{
	plm_listinx = _ttoi(cpkt->value);  

	if(	cpkt->reason == CBR_SELECT)
	{
		plot_lst_reading(plm_listinx);
	}
}
					 
static void CALLB PLM_accept_OK(ads_callback_packet *cpkt)
{
	ads_done_dialog(cpkt->dialog,DLGOK);
	plm_ok = 1;
}

static void CALLB PLM_accept_CANCEL(ads_callback_packet *cpkt)
{
	ads_done_dialog(cpkt->dialog,DLGOK);
	plm_ok = 0;
}

static void CALLB file_del(ads_callback_packet *cpkt)
{
 	int i;
	
	if(file_cnt == -1)	return;
	
	plot_lst_delete();
	
	// to list box
	for(i=plm_listinx;i<=file_cnt;i++)
		_tcscpy(file_name[i],file_name[i+1]); 
	ads_start_list(cpkt->dialog,_T("dwg"),LIST_NEW,0); 
	for(i=0;i<=file_cnt;i++)
		ads_add_list(file_name[i]);
	ads_end_list();
   	
	if(file_cnt == -1)
	{
		//ads_mode_tile(cpkt->dialog, "params", 1);
	}
}

static void CALLB file_add(ads_callback_packet *cpkt)
{
	struct resbuf filename;
	int re,i;
	
//	re = ads_getfiled("1>> Select drawing file","c:\\r13\\win","dwg", 1,&filename);
	re = ads_getfiled(_T("도면 파일 선택"), NULL,_T("dwg;dxb"), 0, &filename);  
		
	if(re ==RTNORM)
	{	
		for(i=0;i<=file_cnt;i++)
		{
			if(_tcsicmp(filename.resval.rstring,file_name[i])==0)  
			{
			//	ads_alert(_MSGTable(335)/*"Drawing name not accepted"*/);
				ads_alert(_T("도면 이름이 올바르지 않습니다.")); // modified by lado  
				return;
			}
		}
		plot_lst_setting(filename.resval.rstring); // 'plot_lst.txt'에 file정보 추가...

		file_cnt++;		 
		_tcscpy(file_name[file_cnt], filename.resval.rstring); 
		
		ads_start_list(cpkt->dialog,_T("dwg"),LIST_APPEND,0); 
			ads_add_list(file_name[file_cnt]);	
		ads_end_list();
		
		ads_set_tile(cpkt->dialog, _T("dwg"), 0); // list box   
		
		//if(file_cnt != -1)	ads_mode_tile(cpkt->dialog, "params", 0);
		return;	
	} 
	else	return;
}

static void CALLB plot_create(ads_callback_packet *cpkt)
{
	if (cpkt->value == NULL || cpkt->value[0] == EOS) return;

	int dcl_id, dbstatus;
	ads_hdlg dbopenmark;

	ads_load_dialog(_T("plot_mng.dcl"), &dcl_id);  
	if ( ads_new_dialog(_T("plot_usr"), dcl_id, NULLCB, &dbopenmark) != RTNORM)   
	{
		ads_fail(_T("Unable to initialize dialogue box called  plot_mng.dcl\n"));  
		return;
	}
	
	plm_def_linecnt = -1;
	plm_def_filecnt++;

	ads_action_tile(dbopenmark, _T("pfn"), def_pfn); // saved file_name  
	ads_action_tile(dbopenmark, _T("pd"), def_pd); // plot name  
	ads_action_tile(dbopenmark, _T("fn"), def_fn); // file name  
	ads_action_tile(dbopenmark, _T("pw"), def_pw); // plot what?  
	ads_action_tile(dbopenmark, _T("or"), def_or); // origin  
	ads_action_tile(dbopenmark, _T("ro"), def_ro); // rotate  
	ads_action_tile(dbopenmark, _T("ff"), def_ff); // fit flag  
	ads_action_tile(dbopenmark, _T("ps"), def_list); // list box  
	ads_action_tile(dbopenmark, _T("ins"), def_ins); // insert key  
	ads_action_tile(dbopenmark, _T("del"), def_del); // delete key  
	ads_action_tile(dbopenmark, _T("accept"), accept);  

	ads_start_dialog(dbopenmark, &dbstatus);
	ads_unload_dialog(dcl_id);	
}

static void CALLB plot_modify(ads_callback_packet *cpkt)
{
	if (cpkt->value == NULL || cpkt->value[0] == EOS) return;

	int dcl_id, dbstatus, kkk;
	ads_hdlg dbopenmark;
	TCHAR plm_file[2048];  
	FILE *ff;
	int lp = 0, cnt=0;
	TCHAR Buf[100], *token;  

	if(plm_plot == 0 || plm_plot == 1) return;
 
	ads_load_dialog(_T("plot_mng.dcl"), &dcl_id);  
	if ( ads_new_dialog(_T("plot_usr"), dcl_id, NULLCB, &dbopenmark) != RTNORM)   
	{
		ads_fail(_T("Unable to initialize dialogue box called  plot_mng.dcl\n"));  
		return;
	}
	
	cnt = plm_plot - 2;
	if(plm_def_filecnt != -1)
	{
		ads_set_tile(dbopenmark, _T("pd"), plm_def_plot[cnt]);  
		ads_set_tile(dbopenmark, _T("pfn"), plm_def_file[cnt]);  
		
		ads_mode_tile(dbopenmark, _T("pd"), 1); 
		ads_mode_tile(dbopenmark, _T("pfn"), 1); 
		ads_mode_tile(dbopenmark, _T("cpd"), 1); 
		ads_mode_tile(dbopenmark, _T("cpfn"), 1); 
		
		// plot's info.
		//sprintf(plm_file, "%s\\%s.PLM", acpxDataLocation(),plm_def_file[cnt]);
		_stprintf(plm_file, _T("%s\\%s.PLM"), acpxDataLocation(8),plm_def_file[cnt]); // modified by lado   
		// read user_define	 
		ff =  _tfopen(plm_file,_T("r")); 
		
		if(ff != NULL)			    
		{ 
			ads_start_list(dbopenmark,_T("ps"),LIST_NEW,0);	 
			while(feof(ff)==0)
			{	
				_fgetts(Buf,100,ff); 
				lp++;
			}
			
			rewind(ff);
			for(kkk=0;kkk<lp-1;kkk++)
			{	
				_fgetts(Buf,100,ff); 
				token = _tcstok( Buf, _T("\n"));	 
				while(token != NULL)
				{
					ads_add_list(token);
					token = _tcstok( NULL, _T("\n"));	 
				}
			}	
			ads_end_list(); 
			fclose(ff);
		}
	}

	ads_action_tile(dbopenmark, _T("pfn"), def_pfn1); // saved file_name   
	ads_action_tile(dbopenmark, _T("pd"), def_pd1); // plot name  
	ads_action_tile(dbopenmark, _T("fn"), def_fn); // file name  
	ads_action_tile(dbopenmark, _T("pw"), def_pw); // plot what?  
	ads_action_tile(dbopenmark, _T("or"), def_or); // origin  
	ads_action_tile(dbopenmark, _T("ro"), def_ro); // rotate  
	ads_action_tile(dbopenmark, _T("ff"), def_ff); // fit flag  
	ads_action_tile(dbopenmark, _T("ps"), def_list); // list box  
	ads_action_tile(dbopenmark, _T("ins"), def_ins); // insert key  
	ads_action_tile(dbopenmark, _T("del"), def_del); // delete key  
	ads_action_tile(dbopenmark, _T("accept"), accept1);  
	ads_action_tile(dbopenmark, _T("cancel"), cancel1);  
	
	ads_start_dialog(dbopenmark, &dbstatus);
	ads_unload_dialog(dcl_id);	
}

static void CALLB plot_delete(ads_callback_packet *cpkt)
{
	int cnt=0, i;
	TCHAR del_file[2048]; 
	TCHAR plm_file[2048]; 
	FILE *ff;

	if(plm_plot == 0 || plm_plot == 1) 	return;
	
	cnt = plm_plot-2;

// file delete!!
	//sprintf(del_file,"%s\\%s.PLM", acpxDataLocation(), plm_def_file[cnt]);
	_stprintf(del_file,_T("%s\\%s.PLM"), acpxDataLocation(8), plm_def_file[cnt]); // modified by lado   
	if(_tremove(del_file) == -1)  
	{
		//ads_printf("\n Can't delete file %s",del_file);
		ads_printf(_T("\n<*ERROR*> '%s' 파일을 삭제할 수 없습니다."), del_file);  
		return;
	}
	
	for(i=cnt;i<plm_def_filecnt;i++)
	{
		_tcscpy(plm_def_plot[i], plm_def_plot[i+1]); 
		_tcscpy(plm_def_file[i], plm_def_file[i+1]); 
	}
	plm_def_filecnt--;	
	
	// popup_list setting
	ads_start_list(cpkt->dialog,_T("wplt"),LIST_NEW,0); 
	ads_add_list(_T("*HP-GL/2 (7600 mono)"));	 
	ads_add_list(_T("*HP-GL (7475)")); 
	for(i=0;i<=plm_def_filecnt;i++)
		ads_add_list(plm_def_plot[i]);		
	ads_end_list();	
	ads_set_tile(cpkt->dialog, _T("wplt"), _T("0")); 
	plm_plot = 0;

	// update to 'PLOT_INF.TXT'
	if(plm_def_filecnt == -1)
	{
		cnt = plm_plot-2;
		// file delete!!
		//sprintf(del_file,"%s\\PLOT_INF.TXT", acpxDataLocation());
		_stprintf(del_file,_T("%s\\PLOT_INF.TXT"), acpxDataLocation(8)); // modified by lado 
		if(_tremove(del_file) == -1)  
		{
			//ads_printf("\n can't delete file %s",del_file);
			ads_printf(_T("\n<*ERROR*> '%s' 파일을 삭제할 수 없습니다."), del_file);  
			return;
		}
		return;
	}

	//sprintf(plm_file, "%s\\PLOT_INF.TXT", acpxDataLocation());
	_stprintf(plm_file, _T("%s\\PLOT_INF.TXT"), acpxDataLocation(8)); // modified by lado   
	// read user_define	 
	ff =  _tfopen(plm_file,_T("w")); 
	for(i=0;i<=plm_def_filecnt;i++)
	{		  
		_ftprintf(ff,plm_def_plot[i]); 
		_ftprintf(ff,_T(" ")); 
		_ftprintf(ff,plm_def_file[i]); 
		_ftprintf(ff,_T("\n")); 
	}
	fclose(ff);
}
// for plot_create
static void CALLB def_pfn(ads_callback_packet *cpkt)
{
	_tcscpy(plm_def_file[plm_def_filecnt],cpkt->value);  
}
static void CALLB def_pd(ads_callback_packet *cpkt)
{
	_tcscpy(plm_def_plot[plm_def_filecnt],cpkt->value); 
}
static void CALLB accept(ads_callback_packet *cpkt)	 // for plot_create
{
	TCHAR NO[3] = _T("\0");	   
	TCHAR plm_file[2048],Buf[100]; 
	FILE *ff;
	int i, ii;

	if(_tcsicmp(plm_def_plot[plm_def_filecnt],_T(""))==0) // exist plot_name?  
	{
		ads_alert(_T("Nothing Plot name!!")); 
		//plm_def_filecnt--;
		return;
	}
	for(ii=0;ii<plm_def_filecnt-1;ii++)
	{
		if(_tcsicmp(plm_def_plot[ii],plm_def_plot[plm_def_filecnt])==0)  
			ads_alert(_T("Alreay exsist Plot name!!"));  
	}
	if(_tcsicmp(plm_def_file[plm_def_filecnt],_T(""))==0)	 // exist save_file_name?
	{
		ads_alert(_T("Nothing Plotting file name!!"));  
		//plm_def_filecnt--;
		return;
	}  
	
	// adding in plotter popup_list
	ads_start_list(hDlg,_T("wplt"),LIST_APPEND,0); 
		ads_add_list(plm_def_plot[plm_def_filecnt]);	
	ads_end_list();
	plm_plot = plm_def_filecnt+2;
	_itot(plm_plot,NO,10); 
	ads_set_tile(hDlg,_T("wplt"),NO); 
	
	// save user_define	 
	//sprintf(plm_file, "%s\\%s.PLM", acpxDataLocation(),plm_def_file[plm_def_filecnt]);
	_stprintf(plm_file, _T("%s\\%s.PLM"), acpxDataLocation(8),plm_def_file[plm_def_filecnt]); // modified by lado   
	if(ads_findfile(plm_file,Buf) == RTNORM) //  already exists?
	{
		ads_alert(_T("This file already exists.\nReplace existing file?"));  
		return;
	}  
	
	ff =  _tfopen(plm_file,_T("w"));  
	for(i=0;i<=plm_def_linecnt;i++)
	{
		_ftprintf(ff,plm_def_line[i]);  
		_ftprintf(ff,_T("\n"));  
	}
	fclose(ff);	

	// add to 'PLOT_INF.TXT' 
	//sprintf(plm_file, "%s\\PLOT_INF.TXT", acpxDataLocation());
	_stprintf(plm_file, _T("%s\\PLOT_INF.TXT"), acpxDataLocation(8)); // modified by lado 
	// read user_define	 
	ff =  _tfopen(plm_file,_T("a")); 
	_ftprintf(ff,plm_def_plot[plm_def_filecnt]); 
	_ftprintf(ff,_T(" ")); 
	_ftprintf(ff,plm_def_file[plm_def_filecnt]); 
	_ftprintf(ff,_T("\n")); 
	fclose(ff);
	ads_done_dialog(cpkt->dialog,DLGOK);
}

// for plot_modify
static void CALLB def_pfn1(ads_callback_packet *cpkt)
{
	_tcscpy(plm_def_file[plm_plot-2],cpkt->value);  
}

static void CALLB def_pd1(ads_callback_packet *cpkt)
{
	_tcscpy(plm_def_plot[plm_plot-2],cpkt->value);  
}

static void CALLB accept1(ads_callback_packet *cpkt) 
{
	int cnt=0, i;
	TCHAR plm_file[2048]; 
	FILE *ff;

	cnt = plm_plot - 2;
	//sprintf(plm_file, "%s\\%s.PLM", acpxDataLocation(),plm_def_file[cnt]);
	_stprintf(plm_file, _T("%s\\%s.PLM"), acpxDataLocation(8),plm_def_file[cnt]); // modified by lado   
	// save user_define	   
	ff =  _tfopen(plm_file,_T("w"));  
	for(i=0;i<=plm_def_linecnt;i++)
	{
		_ftprintf(ff,plm_def_line[i]);  
		_ftprintf(ff,_T("\n"));  
	}
	fclose(ff);	
	ads_done_dialog(cpkt->dialog,DLGOK);
}

static void CALLB cancel1(ads_callback_packet *cpkt)
{
	if (cpkt->value == NULL || cpkt->value[0] == EOS) return;

	TCHAR plm_file[2048];  
	FILE *ff;
	int lp = 0, cnt = 0, kkk;
	TCHAR Buf[100]; 
	TCHAR *token; 

	cnt = plm_plot - 2;
	//sprintf(plm_file, "%s\\%s.PLM", acpxDataLocation(),plm_def_file[cnt]);
	_stprintf(plm_file, _T("%s\\%s.PLM"), acpxDataLocation(8),plm_def_file[cnt]); // modified by lado        
	// read user_define	 
	ff =  _tfopen(plm_file,_T("r")); 
		
	if(ff != NULL)			    
	{
		plm_def_linecnt = -1;
		while(feof(ff)==0)
		{	
			_fgetts(Buf,100,ff); 
			lp++;
		}
		rewind(ff);
		for(kkk=0;kkk<lp-1;kkk++)
		{	
			_fgetts(Buf,100,ff);  
			token = _tcstok( Buf, _T("\n"));  	
			while(token != NULL)
			{
				plm_def_linecnt++;
				_tcscpy(plm_def_line[plm_def_linecnt],token); 
				token = _tcstok( NULL, _T("\n"));	 
			}
		}	
		fclose(ff);
	}
}

static void CALLB def_ff(ads_callback_packet *cpkt)
{
	ads_start_list(cpkt->dialog,_T("ps"),LIST_APPEND,0); 
		ads_add_list(_T("<fit_flag>"));	 
	ads_end_list();  
	plm_def_linecnt++;
	_tcscpy(plm_def_line[plm_def_linecnt],_T("<fit_flag>"));  
}

static void CALLB def_fn(ads_callback_packet *cpkt)
{
	ads_start_list(cpkt->dialog,_T("ps"),LIST_APPEND,0); 
		ads_add_list(_T("<file_name>")); 	
	ads_end_list();  
	plm_def_linecnt++;
	_tcscpy(plm_def_line[plm_def_linecnt],_T("<file_name>"));  
}

static void CALLB def_pw(ads_callback_packet *cpkt)
{
	ads_start_list(cpkt->dialog,_T("ps"),LIST_APPEND,0); 
		ads_add_list(_T("<plot_what>")); 	
	ads_end_list(); 
	plm_def_linecnt++;
	_tcscpy(plm_def_line[plm_def_linecnt],_T("<plot_what>"));  
}

static void CALLB def_or(ads_callback_packet *cpkt)
{
	ads_start_list(cpkt->dialog,_T("ps"),LIST_APPEND,0); 
		ads_add_list(_T("<origin>"));	 
	ads_end_list();
	plm_def_linecnt++;
	_tcscpy(plm_def_line[plm_def_linecnt],_T("<origin>"));   
}

static void CALLB def_ro(ads_callback_packet *cpkt)
{
	ads_start_list(cpkt->dialog,_T("ps"),LIST_APPEND,0); 
		ads_add_list(_T("<rotate>"));	 
	ads_end_list();    
	plm_def_linecnt++;
	_tcscpy(plm_def_line[plm_def_linecnt],_T("<rotate>"));  
}

static void CALLB def_ins(ads_callback_packet *cpkt)
{
	TCHAR temp[20]; 
	int i;

	ads_get_tile(cpkt->dialog,_T("in"),temp,20); 
	if(_tcsicmp(temp,_T(""))==0)	_tcscpy(temp,_T("<Enter>")); 
	if(plm_Flag == 0)
	{
	for(i=plm_def_linecnt;i>=plm_def_listinx;i--)
		_tcscpy(plm_def_line[i+1], plm_def_line[i]); 
	_tcscpy(plm_def_line[plm_def_listinx],temp); 
	
	plm_def_linecnt++;
	ads_start_list(cpkt->dialog,_T("ps"),LIST_NEW,0);
	for(i=0;i<=plm_def_linecnt;i++)
		ads_add_list(plm_def_line[i]);	
	ads_end_list(); 
	}
	else
	{
	plm_def_linecnt++;
	_tcscpy(plm_def_line[plm_def_linecnt],temp);
	ads_start_list(cpkt->dialog,_T("ps"),LIST_APPEND,0); 
		ads_add_list(temp);	
	ads_end_list(); 
	}
	plm_Flag = 1;
}

static void CALLB def_list(ads_callback_packet *cpkt)
{  
	plm_def_listinx = _ttoi(cpkt->value); 
	plm_Flag = 0;
}

static void CALLB def_del(ads_callback_packet *cpkt)
{
	int i;

	if(plm_def_linecnt == -1) 	return; 
	for(i=plm_def_listinx;i<plm_def_linecnt;i++)
		_tcscpy(plm_def_line[i], plm_def_line[i+1]); 
	plm_def_linecnt--;
	ads_start_list(cpkt->dialog,_T("ps"),LIST_NEW,0); 
	for(i=0;i<=plm_def_linecnt;i++)
		ads_add_list(plm_def_line[i]);	
	ads_end_list(); 
}

// Created & tested on HP-GL/2 or HP-Laserjet ADI 4.2 printer
void read_data(int cnt)
{
	TCHAR plm_file[2048],Buf[100]; 
	FILE *ff;
	TCHAR tt1[5]; 
	TCHAR *temp; 
	int i;

	//sprintf(plm_file, "%s\\PLOT_LST.TXT", acpxDataLocation());
	_stprintf(plm_file, _T("%s\\PLOT_LST.TXT"), acpxDataLocation(8)); // modified by lado  
	ff =  _tfopen(plm_file,_T("r"));  
	
	if(ff != NULL)
	{
		if(feof(ff)!=0)	return;
		
		for(i=0;i<=cnt;i++)
			_fgetts(Buf,100,ff);  
		
		//temp = strtok(Buf," ");
		temp = _tcstok(Buf,_T(","));	// modified by lado     
		
		temp = _tcstok(NULL,_T(",\n")); // modified by lado    
		_tcscpy(plm_fs,temp); 
		temp = _tcstok(NULL,_T(",\n")); // modified by lado    
		_tcscpy(plm_xs,temp); 
		temp = _tcstok(NULL,_T(",\n")); // modified by lado    
		_tcscpy(plm_ys,temp); 

		temp = _tcstok(NULL,_T(",\n")); // modified by lado
		_tcscpy(tt1,temp);  
		switch(tt1[0])
		{
		case _T('0'):	plm_rdo_r = 0; 
					break;
		case _T('9'):	plm_rdo_r = 1; 
					break;
		case _T('1'):	plm_rdo_r = 2; 
					break; 
		case _T('2'):	plm_rdo_r = 3; 
					break;
		}
		temp = _tcstok(NULL,_T(",\n")); // modified by lado   
		_tcscpy(plm_ox,temp); 
		temp = _tcstok(NULL,_T(",\n")); // modified by lado   
		_tcscpy(plm_oy,temp); 
		
		temp = _tcstok(NULL,_T(",\n")); // modified by lado   
		_tcscpy(tt1,temp); 
		switch(tt1[0])
		{
		case _T('D'):	plm_rdo_d = 0; 
					break;
		case _T('E'):	plm_rdo_d = 1; 
					break;
		case _T('L'):	plm_rdo_d = 2; 
					break;
		}
	} // if
}

// Created & tested on HP-GL/2 (7600 mono) printer
void hp_gl2()
{
	TCHAR plm_file[2048];  
	FILE *ff;
	int i;

	//sprintf(plm_file, "%s\\PLOT_MNG.SCR", acpxDataLocation());
	_stprintf(plm_file, _T("%s\\PLOT_MNG.SCR"), acpxDataLocation(8)); // modified by lado   
	ff =  _tfopen(plm_file,_T("w"));  	  
	
	for(i=0;i<=file_cnt;i++)
	{
		read_data(i);
		_ftprintf(ff,_T("qsave\n"));  
		_ftprintf(ff,_T("open\n"));  
		//fprintf(ff,file_name[i]); 
		_ftprintf(ff, _T("\"%s\""), file_name[i]); // modified by lado    
		_ftprintf(ff,_T("\n"));  
		_ftprintf(ff,_T("plot\n"));  
		switch(plm_rdo_d) // radio button (disply)
		{
		case 0:	_ftprintf(ff,_T("D\n"));  
				break;
		case 1:	_ftprintf(ff,_T("E\n"));  
				break;
		case 2:	_ftprintf(ff,_T("L\n"));  
				break;
		default:  break;
		} 
		_ftprintf(ff,_T("y\n"));  
		_ftprintf(ff,_T("\n"));  
		_ftprintf(ff,_T("\n")); 
		_ftprintf(ff,_T("\n")); 
		_ftprintf(ff,_T("\n")); 
		_ftprintf(ff,_T("M\n"));  
		_ftprintf(ff,plm_ox); 
		_ftprintf(ff,_T(",")); 
		_ftprintf(ff,plm_oy); 
		_ftprintf(ff,_T("\n")); 
		_ftprintf(ff,_T("\n"));
		switch(plm_rdo_r) // rotation
		{
			case 0:	_ftprintf(ff,_T("0\n")); 
					break;
			case 1:	_ftprintf(ff,_T("90\n")); 
					break;
			case 2:	_ftprintf(ff,_T("180\n")); 
					break;
			case 3:	_ftprintf(ff,_T("270\n")); 
					break;
			default:  break;
		}
		_ftprintf(ff,_T("\n")); 
		if(_tcsicmp(plm_fs,_T("1"))==0) 
			_ftprintf(ff,_T("f\n")); 
		else 
		{
			_ftprintf(ff,plm_xs); 
			_ftprintf(ff,_T("=")); 
			_ftprintf(ff,plm_ys); 
			_ftprintf(ff,_T("\n")); 
		}
		//fprintf(ff,"\n");
	}
	fclose(ff);
}

// Created & tested on HP-GL (7475) ADI 4.2 printer
void hp_gl()
{
	TCHAR plm_file[2048]; 
	FILE *ff;
	int i;

	//sprintf(plm_file, "%s\\PLOT_MNG.SCR", acpxDataLocation());
	_stprintf(plm_file, _T("%s\\PLOT_MNG.SCR"), acpxDataLocation(8)); // modified by lado   
	ff =  _tfopen(plm_file,_T("w")); 
	//if(ff == NULL)	return;	 
	 
	for(i=0;i<=file_cnt;i++)
	{
		read_data(i);
		_ftprintf(ff,_T("qsave\n")); 
		_ftprintf(ff,_T("open\n"));  
		//fprintf(ff,file_name[i]); 
		_ftprintf(ff, _T("\"%s\""), file_name[i]); // modified by lado   
		_ftprintf(ff,_T("\n"));  
		_ftprintf(ff,_T("plot\n"));  
		switch(plm_rdo_d) // radio button (disply)
		{
		case 0:	_ftprintf(ff,_T("D\n"));  
				break;
		case 1:	_ftprintf(ff,_T("E\n"));  
				break;
		case 2:	_ftprintf(ff,_T("L\n"));  
				break;
		default:  break;
		} 
		_ftprintf(ff,_T("y\n"));  
		_ftprintf(ff,_T("\n"));  
		_ftprintf(ff,_T("\n")); 
		_ftprintf(ff,_T("\n")); 
		_ftprintf(ff,_T("M\n"));  
		_ftprintf(ff,plm_ox); 
		_ftprintf(ff,_T(",")); 
		_ftprintf(ff,plm_oy); 
		_ftprintf(ff,_T("\n")); 
		_ftprintf(ff,_T("\n")); 
		_ftprintf(ff,_T("\n")); 
		switch(plm_rdo_r) // rotation
		{
			case 0:	_ftprintf(ff,_T("0\n")); 
					break;
			case 1:	_ftprintf(ff,_T("90\n")); 
					break;
			case 2:	_ftprintf(ff,_T("180\n")); 
					break;
			case 3:	_ftprintf(ff,_T("270\n")); 
					break;
			default:  break;
		}
		_ftprintf(ff,_T("\n")); 
		_ftprintf(ff,_T("\n")); 
		if(_tcsicmp(plm_fs,_T("1"))==0) 
			_ftprintf(ff,_T("f\n")); 
		else
		{
			_ftprintf(ff,plm_xs); 
			_ftprintf(ff,_T("=")); 
			_ftprintf(ff,plm_ys); 
			_ftprintf(ff,_T("\n")); 
		}
		//fprintf(ff,"\n");									 
	}
	fclose(ff);
}

// user define
void user_def(int cnt)
{
	TCHAR plm_file[2048]; 
	FILE *ff;
	int i, j;

	//sprintf(plm_file, "%s\\PLOT_MNG.SCR", acpxDataLocation());
	_stprintf(plm_file, _T("%s\\PLOT_MNG.SCR"), acpxDataLocation(8)); // modified by lado    
	ff =  _tfopen(plm_file,_T("w"));  
	//if(ff == NULL)	return;
	
	for(i=0;i<=file_cnt;i++)
	{
		read_data(i);
		for(j=0;j<=plm_def_linecnt;j++)
		{
			if(_tcsicmp(plm_def_line[j],_T("<file_name>"))==0)   
			{
				//fprintf(ff,file_name[i]);
				_ftprintf(ff, _T("\"%s\""), file_name[i]); // modified by lado      
				_ftprintf(ff,_T("\n")); 
			}
			else if(_tcsicmp(plm_def_line[j],_T("<plot_what>"))==0) 
			{
			 	switch(plm_rdo_d) // radio button (disply)
				{
				case 0:	_ftprintf(ff,_T("D\n")); 
						break;
				case 1:	_ftprintf(ff,_T("E\n")); 
						break;
				case 2:	_ftprintf(ff,_T("L\n")); 
						break;
				default:  break;
				} 
			}
			else if(_tcsicmp(plm_def_line[j],_T("<origin>"))==0) 
			{
				_ftprintf(ff,plm_ox); 
				_ftprintf(ff,_T(",")); 
				_ftprintf(ff,plm_oy); 
				_ftprintf(ff,_T("\n"));  
			}
			else if(_tcsicmp(plm_def_line[j],_T("<rotate>"))==0) 
			{
				switch(plm_rdo_r) // radio button (angle)
				{
				case 0:	_ftprintf(ff,_T("0\n")); 
						break; 
				case 1:	_ftprintf(ff,_T("90\n")); 
						break;
				case 2:	_ftprintf(ff,_T("180\n")); 
						break;
				case 3:	_ftprintf(ff,_T("270\n")); 
						break;
				default:  break;
				}
			}
			else if(_tcsicmp(plm_def_line[j],_T("<Enter>"))==0)
			{
				_ftprintf(ff,_T("\n"));
			}
			else if(_tcsicmp(plm_def_line[j],_T("<fit_flag>"))==0)
			{
				if(_tcsicmp(plm_fs,_T("1"))==0)
					_ftprintf(ff,_T("f\n"));
				else
				{
					_ftprintf(ff,plm_xs); 
					_ftprintf(ff,_T("=")); 
					_ftprintf(ff,plm_ys); 
					_ftprintf(ff,_T("\n")); 
				}
			}
			else
			{
			   	_ftprintf(ff,plm_def_line[j]); 
				_ftprintf(ff,_T("\n")); 
			}
		} // for (line)
	} //for (file)
	fclose(ff);
}




