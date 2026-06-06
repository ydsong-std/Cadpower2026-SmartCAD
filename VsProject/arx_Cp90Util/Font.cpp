#include "stdafx.h"
/*----- Header file define -----*/
#include <io.h>
#include <tchar.h>
//#include "header.h" // blocked by lado
#include "adslib.h" // added by lado 
#include "adsdlg.h" // added by lado
//#include "common.h"

#include "font.h"
#include "UtilFunc.h" // added by lado

//#include "IsActiveCmd.h"
//#include "CpVersion.h" // added by lado
//#include "swLock.h" // added by lado

void FontUtility(void)
{
	ads_printf(_T("\n>> Font Utility")); 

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

    cpads_init();
   	font_flag = 0;
	ads_getvar(_T("LTSCALE"),  &cu_ltscl); // cu_ltscl 초기화 - by lado  

	FONT_Dcl();
        
	cpads_reco();
    ads_retvoid();
    return ;
}

void FONT_Dcl()
{
	int status, i;
	FILE *fp;
    TCHAR Tmp[10]=_T("\0"), Tmp1[10]=_T("\0"), File[2048]=_T("\0"), ErrMsg[100]=_T("\0"), tmp_shx[50][50]; 
    TCHAR m_buf[30]=_T("\0");

	short width, height;
  	////////////////////////////////////////
	//sprintf(File, "%s\\FONT.TXT", acpxDataLocation());
	_stprintf(File, _T("%s\\FONT.TXT"), acpxDataLocation(8)); 
	if((fp=_tfopen(File, _T("rt"))) == NULL)
	{
		ads_alert(_T("FONT.TXT file not found.."));
		//fclose(fp);
		return ;
	}
	else
	{		
		//-- by iknow... 2006.6.16 --// unicode 지원, 하위 호환 유지..
		char szBuf1[_MAX_PATH]={0}, szBuf2[_MAX_PATH]={0};
		font_cnt=0;
		while (feof(fp) == 0)
		{ 
			fscanf(fp, "%s %s\n", szBuf1, szBuf2);
			_tcscpy(Font_Name[font_cnt], CA2T(szBuf1));
			_tcscpy(Font_File[font_cnt], CA2T(szBuf2));
			//_ftscanf(fp, _T("%s %s\n"), Font_Name[font_cnt], Font_File[font_cnt]);
			font_cnt++;
		} 
		fclose(fp);
		//font_cnt--;
	}
	//strcpy(Cur_Font_Name, Font_Name[font_index]);
	//strcpy(Cur_Font_File, Font_File[font_index]);
	////////////////////////////////////////


	TCHAR buf[_MAX_PATH];
	SearchDCLPath(_T("FONT.DCL"), buf); // added by lado  
	//if (ads_load_dialog(SearchDCLPath("FONT.DCL"),&dclID) != RTNORM)
	if (ads_load_dialog(buf, &dclID) != RTNORM) // modified by lado
		return;

	if (ads_new_dialog(_T("font"),dclID,(CLIENTFUNC) 0,&hdlg)!=RTNORM) { 
		ads_unload_dialog(dclID);
		return;
	}


	_tcscpy(Tmp, _T("AutoCAD Style"));
	_stprintf(Tmp1, _T("%20s"), Tmp);	//-- by iknow... 2006.6.16 --//	 "%30s"
	ads_set_tile(hdlg, _T("font_acad"), Tmp1);//Font_Name[i]   
	ads_dimensions_tile(hdlg, _T("font_acad"), &width, &height);  
	ads_start_image(hdlg, _T("font_acad"));
	ads_vector_image(0+2, (short)(height-2), (short)(width-2), (short)(height-2), 8);
	ads_vector_image((short)(width-2), (short)(height-2), (short)(width-2), 0-2, 8);
	ads_end_image();

	//
	_tcscpy(Tmp, _T("CADPOWER Style"));
	_stprintf(Tmp1, _T("%20s"), Tmp);	//-- by iknow... 2006.6.16 --//	 "%30s"
	ads_set_tile(hdlg, _T("font_cadp"), Tmp1);//Font_Name[i]    
	ads_dimensions_tile(hdlg, _T("font_cadp"), &width, &height);
	ads_start_image(hdlg, _T("font_cadp"));
	ads_vector_image(0+2, (short)(height-2), (short)(width-2), (short)(height-2), 8);
	ads_vector_image((short)(width-2), (short)(height-2), (short)(width-2), 0-2, 8);
	ads_end_image();
	
	for(i=0;i<font_cnt;i++)
	{
		_stprintf(Tmp, _T("%20s"), Font_Name[i]);	//-- by iknow... 2006.6.16 --//	 "%30s" 
		ads_set_tile(hdlg, font_key[i], Tmp);//Font_Name[i]

		ads_dimensions_tile(hdlg, font_key[i], &width, &height);
		ads_start_image(hdlg, font_key[i]);
		ads_vector_image(0+2, (short)(height-2), (short)(width-2), (short)(height-2), 8);
		ads_vector_image((short)(width-2), (short)(height-2), (short)(width-2), 0-2, 8);
		ads_end_image();
	}
	for(i=font_cnt;i<10;i++)
	{
		ads_mode_tile(hdlg, font_key[i], 1);

		// gray image
		ads_dimensions_tile(hdlg, font_key[i], &width, &height);
		ads_start_image(hdlg, font_key[i]);
		ads_vector_image(0+2, (short)(height-2), (short)(width-2), (short)(height-2), 9);
		ads_vector_image((short)(width-2), (short)(height-2), (short)(width-2), 0-2, 9);
		ads_end_image();
	}
	ads_action_tile(hdlg, _T("font_acad"), FONT_acad);
	ads_action_tile(hdlg, _T("font_cadp"), FONT_cadp);
	for(i=0;i<font_cnt;i++)
	{
	  ads_action_tile(hdlg, font_key[i], FONT_Execution); 
	}
	ads_action_tile(hdlg, _T("accept"), FONT_accept);
	ads_action_tile(hdlg, _T("cancel"), FONT_cancel);

	ads_start_dialog(hdlg,&status);
	ads_unload_dialog(dclID);

	if(status == 1)
	{
	  //if(font_flag == 0)
//		JinhanProcess();
				 
	  for(i=0;i<type_cnt;i++)
	  {
		  _stprintf(tmp_shx[i], _T("%s%s.shx"), type_Dir, Font_type[type_idx[i]]);
		  if(font_flag == 1)
		  {
			  _itot((int)(cu_ltscl.resval.rint*3), m_buf, 20);
			  if(ads_command(RTSTR, _T("-style"), RTSTR, Font_type[type_idx[i]], RTSTR, tmp_shx[i]
				, RTSTR, m_buf 
				, RTSTR, _T(""), RTSTR, _T(""), RTSTR, _T(""), RTSTR, _T(""), RTSTR, _T(""), 0))
			  {
				  //ads_printf("\n Now create %s style.", Font_type[type_idx[i]]);
				  ads_printf(_T("\n%s 문자 유형이 생성되었습니다."), Font_type[type_idx[i]]);
			  }
		  }
		  else //if(font_flag == 2)
		  {
			  _itot((int)(cu_ltscl.resval.rint*3), m_buf, 20);
			  if(ads_command(RTSTR, _T("-style"), RTSTR, Font_type[type_idx[i]], RTSTR, tmp_shx[i]
				, RTSTR, m_buf
				, RTSTR, _T(""), RTSTR, _T(""), RTSTR, _T(""), RTSTR, _T(""), 0))
			  {
				  //ads_printf("\n Now create %s style.", Font_type[type_idx[i]]);
				  ads_printf(_T("\n%s 문자 유형이 생성되었습니다."), Font_type[type_idx[i]]);
			  }
		  }
	  }
	}
}


void CALLB FONT_acad(ads_callback_packet *cpkt)
{
	if (cpkt->value == NULL || cpkt->value[0] == EOS) return;

    TCHAR TMP[100], *tok, *idx_ch;   
	int idx = 0, cnt=0, result; 
	struct _tfinddata_t file; 
	long rt=0;
	struct resbuf buf;
	
	font_flag = 1; font_cnt = 0;
	ads_getvar(_T("ACADPREFIX"), &buf); 
	if(_tcscmp(buf.resval.rstring, _T("")) == 0)  
	{ 
		return ;
	}
	tok = _tcstok(buf.resval.rstring, _T(";")); 
	while(tok != NULL)
	{
		if((idx_ch = _tcsstr( tok, _T("\\FONTS\\"))) != NULL || 
		   (idx_ch = _tcsstr( tok, _T("\\fonts\\"))) != NULL ||
		   (idx_ch = _tcsstr( tok, _T("\\FONTS"))) != NULL ||
		   (idx_ch = _tcsstr( tok, _T("\\fonts"))) != NULL
		   ) 
		{
			result = idx_ch - tok + 1;
			_tcsncpy(type_Dir, tok, result+6); 
			break;
		}
		tok = _tcstok(NULL, _T(";"));				   
	}
	
	if(type_Dir[_tcslen(type_Dir)-1] == _T('\\'))
		_stprintf(TMP, _T("%s*.shx"), type_Dir);    
	else
		_stprintf(TMP, _T("%s\\*.shx"), type_Dir);    

	rt = _tfindfirst(TMP, &file); 
	if(rt != -1) 
	{
		while(1)
		{
			_tcscpy(Font_type[font_cnt], _tcstok(file.name, _T("."))); 
			font_cnt++;
			result = _tfindnext(rt, &file); 
			if(result == -1)	break;
		}
	}
	Font_type_Dcl();
}
void CALLB FONT_cadp(ads_callback_packet *cpkt)
{
	if (cpkt->value == NULL || cpkt->value[0] == EOS) return;
 
    TCHAR TMP[2048];  
	int idx = 0, cnt=0, result; 
	struct _tfinddata_t file; 
	long rt=0;

	font_flag = 2;	 font_cnt = 0;
	//sprintf(type_Dir, "%s\\", acpxLocation());
	_stprintf(type_Dir, _T("%s\\"), acpxLocation(4)); // modified by lado   
	//sprintf(TMP, "%s\\*.shx", acpxLocation());
	_stprintf(TMP, _T("%s\\*.shx"), acpxLocation(4)); // modified by lado   
	rt = _tfindfirst(TMP, &file);  
	if(rt != -1)
	{
		while(1)
		{
			_tcscpy(Font_type[font_cnt], _tcstok(file.name, _T(".")));  
			font_cnt++;
			result = _tfindnext(rt, &file); 
			if(result == -1)	break;
		}
	}

	Font_type_Dcl();

}
void CALLB FONT_Execution(ads_callback_packet *cpkt)
{
	TCHAR newtile[TILE_STR_LIMIT]; 
    TCHAR TMP[100], *buf, aaa[100]; 
	int idx = 0, i , cnt=0, result;
	struct _tfinddata_t file; 
	long rt=0;
	
	font_cnt = 0;
	for(i=0;i<50;i++)
	{
		_tcscpy(Font_type[i], _T("")); 
	}

	ads_get_attr_string(cpkt->tile, _T("key"), newtile, TILE_STR_LIMIT); 
	idx = _ttoi(newtile+4);  

	_tcscpy(Cur_Font_Name, Font_Name[idx-1]); 
	_tcscpy(Cur_Font_File, Font_File[idx-1]); 

	if ((ads_findfile(Cur_Font_File, TMP)) != RTNORM)
	{
		//ads_printf("\n>> Font file %s not found .", Cur_Font_File);	 
		ads_printf(_T("\n%s 폰트 파일을 찾을 수 없습니다."), Cur_Font_File); 
		return;
	}
	else
	{
		_tcscpy(aaa, TMP); 
		cnt=0; 
		_tcscpy(type_Dir, _T("")); 
		buf = _tcstok(TMP, _T("\\")); 
		while(buf != NULL)
		{
			_tcscat(type_Dir, buf); 
			_tcscat(type_Dir, _T("\\")); 
			buf = _tcstok(NULL, _T("\\")); 
			cnt++;
		}

		_tcscpy(TMP, aaa); 
		_tcscpy(type_Dir, _T("")); 
		buf = _tcstok(TMP, _T("\\")); 
		if((buf == NULL) || (_tcsicmp(buf, _T("")) == 0))	return;   
	    for(i=0;i<cnt-2;i++)
		{
			_tcscat(type_Dir, buf);  
			_tcscat(type_Dir, _T("\\")); 
			buf = _tcstok(NULL, _T("\\")); 
		}
		_tcscat(type_Dir, buf); 
		_tcscat(type_Dir, _T("\\")); 

		_stprintf(TMP, _T("%s*.shx"), type_Dir); 
		rt = _tfindfirst(TMP, &file); 
		if(rt != -1)
		{
			while(1)
			{
				_tcscpy(Font_type[font_cnt], _tcstok(file.name, _T("."))); 
				font_cnt++;
				result = _tfindnext(rt, &file);  
				if(result == -1)	break;
			}
		}
	}
	Font_type_Dcl();

	/////////////////////////////////////////////////////////////////////////
}

void Font_type_Dcl()
{
	int dclID1, status, i;
	ads_hdlg hdlg1;

	TCHAR buf[_MAX_PATH]; 
	SearchDCLPath(_T("FONT.DCL"), buf); // added by lado    
	//if (ads_load_dialog(SearchDCLPath("FONT.DCL"),&dclID1) != RTNORM)
	if (ads_load_dialog(buf, &dclID1) != RTNORM) // modified by lado
		return;

    if (ads_new_dialog(_T("font_sub"),dclID1,(CLIENTFUNC) 0,&hdlg1)!=RTNORM) 
	{
		ads_unload_dialog(dclID1);
		return;
	}
	ads_start_list(hdlg1, _T("list"), LIST_NEW, 0); 
	for(i=0;i<font_cnt;i++)
	{
		ads_add_list(Font_type[i]);
	}
    ads_end_list();
	ads_action_tile(hdlg1, _T("list"), FONT_Listbox);  

	ads_start_dialog(hdlg1,&status);
	ads_unload_dialog(dclID1);

}


void CALLB FONT_Listbox(ads_callback_packet *cpkt)
{
	TCHAR tmp[50]=_T("\0"), *buf;  

	_tcscpy(tmp, cpkt->value);  
	type_cnt=0;
	buf = _tcstok(cpkt->value, _T(" "));  
	while(buf != NULL)
	{
		type_idx[type_cnt] = _ttoi(buf); 
		buf = _tcstok(NULL, _T(" ")); 
		type_cnt++;
	}
}

void CALLB FONT_accept(ads_callback_packet *cpkt)
{
	ads_done_dialog(cpkt->dialog,1);
}
void CALLB FONT_cancel(ads_callback_packet *cpkt)
{
	ads_done_dialog(cpkt->dialog,0);
}
