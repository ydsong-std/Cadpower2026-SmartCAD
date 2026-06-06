#include "stdafx.h"
////////////////////////////////////////////////////////////////////////////////////
//  UME.C (User Macro Edit)
//  Hadez ..... JANUARY, 1997
/////////////////////////////////////////////////////////////////////////////////////
//#include "header.h" // blocked by lado
#include "adslib.h" // added by lado
#include "adsdlg.h" // added by lado
//#include "common.h"
#include "ume.h"

#include "UtilFunc.h" // added by lado

//#include "IsActiveCmd.h"
//#include "CpVersion.h" // added by lado
//#include "swLock.h" // added by lado

////////////////////////////////////////////////////////////////////////////////////
// main ftn
void UserMacroEdit() 
{
	ads_printf(_T("\n>> User Macro Edit"));   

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

	int m_Status = 0;

	cpads_init();

	m_Status = ume_getDCL();    //display dialog
	switch (m_Status) {
			case 1 : break;    // ok
			case 0 :           //cancel
			case 2 :           //ume.dcl file fail 
			case 3 :           //file open fail
			default : cpads_reco(); ads_retvoid(); //free(stc_Comd);  						
	       			  return;
	}//switch


	//free(stc_Comd);
	cpads_reco();
	ads_retvoid();

}//main

////////////////////////////////////////////////////////////////////////////
// load DCL(Dialog Control Language)
int ume_getDCL(void)
{
	int i, id_dcl, dbstatus, rtn_Fail = 0 ;
	
	stc_new = STCYES;
	stc_Start = STCYES;
	su_LisRecd = 0;     stc_Index = -1;  
	for(i=0; i<LISTBXLINE; i++)  
	{
		//stc_Comd[i] = malloc(sizeof(char[RECMAX]));		// modified by merlin
		stc_Comd[i] = (TCHAR*)malloc(sizeof(TCHAR[RECMAX]));   
	}

	ads_load_dialog(_T("ume.dcl"), &id_dcl);  
	if (ads_new_dialog(_T("ume"), id_dcl, NULLCB, &hdcl_ume) != RTNORM)  {  
		ads_fail(_T("Unable to initialize dialogue box called ume.dcl \n"));  
		return rtn_Fail = 2;
	}
	//List_Box and Edit_Box..Init 	
	ads_start_list(hdcl_ume, _T("ky_LisBx"), LIST_NEW, 0);  
	ads_add_list(_T("\0"));  
	ads_end_list();
	ads_set_tile(hdcl_ume, _T("ky_EdiBx"), _T("\0"));  
	ads_set_tile(hdcl_ume, _T("ky_Pass"), _T("\0"));  
    //
	ads_action_tile(hdcl_ume, _T("ky_LisBx"),  cbf_list_box);  
	ads_action_tile(hdcl_ume, _T("ky_EdiBx"),  cbf_edit_box);  
	ads_action_tile(hdcl_ume, _T("ky_Pass"),   cbf_pass_box);  
	ads_action_tile(hdcl_ume, _T("ky_Update"), cbf_bt_update);  
	ads_action_tile(hdcl_ume, _T("ky_Insert"), cbf_bt_insert);  
	ads_action_tile(hdcl_ume, _T("ky_Del"),    cbf_bt_del);  
	ads_action_tile(hdcl_ume, _T("ky_Clear"),  cbf_bt_clear);  
	ads_action_tile(hdcl_ume, _T("ky_Open"),   cbf_bt_open);  
	ads_action_tile(hdcl_ume, _T("ky_Save"),   cbf_bt_save);  
	ads_action_tile(hdcl_ume, _T("accept"),    cbf_bt_ok);  
	ads_action_tile(hdcl_ume, _T("cancel"),    cbf_bt_cancel);  
    //
	ads_start_dialog(hdcl_ume, &dbstatus);
	ads_unload_dialog(id_dcl);

	for(i=0; i<LISTBXLINE; i++)  free(stc_Comd[i]);

	return dbstatus;

}

////////////////////////////////////////////////////////////////////////////
// CALL BACK function
void CALLB cbf_list_box(ads_callback_packet *cpkt)
{
	if(stc_Index < 0)	return;
	_tcscpy(inx_ListSel, cpkt->value);                  //get index       
	stc_Index = _ttoi(inx_ListSel);    
 
	if (stc_new == STCNO) {
		_tcscpy(stc_ListComd, stc_Comd[stc_Index]);		   //select record -> Edit Box      
		ads_set_tile(cpkt->dialog, _T("ky_EdiBx"), stc_Comd[stc_Index]);  
		//Chk_EdtLit = LIST;
	}
	stc_new = STCNO;
	Chk_EdtLit = LIST;
}

void CALLB cbf_edit_box(ads_callback_packet *cpkt)
{
	Chk_EdtLit = EDIT;
	_tcscpy(inx_EditSel, cpkt->value);  
}

void CALLB cbf_pass_box(ads_callback_packet *cpkt)
{
	_tcscpy(stc_PassBox, cpkt->value);  
}

void CALLB cbf_bt_update(ads_callback_packet *cpkt)
{
	TCHAR tmp[5]=_T("\0");  


	if(stc_Index < 0)
	{
		ads_alert(_T("Data is empty."));  
		return;
	}
	_tcscpy(stc_Comd[stc_Index], inx_EditSel);  
	//renew List_Box 
	ads_start_list(hdcl_ume, _T("ky_LisBx"), LIST_CHANGE, (short)stc_Index);  
	if(_tcsicmp(stc_Comd[stc_Index], _T("")) == 0)  
		ads_add_list(_T("Enter"));  
	else
		ads_add_list(stc_Comd[stc_Index]);
	ads_end_list();

	_itot(stc_Index,	tmp, 10);  
	ads_set_tile(cpkt->dialog, _T("ky_LisBx"), tmp);  
}

void CALLB cbf_bt_insert(ads_callback_packet *cpkt)
{
	int i, j;
	int	ins_Index;
	TCHAR buffer[10];  
	TCHAR* new_ListIns[LISTBXLINE];   

	for(i=0; i<LISTBXLINE; i++)  
	{
		//new_ListIns[i] = malloc(sizeof(char[RECMAX]));	//modified by merlin
		new_ListIns[i] = (TCHAR*)malloc(sizeof(TCHAR[RECMAX]));  
	}

	//현재 까지의 data를 new_ListIns에 저장
	if (stc_Start == STCNO ) {
		for (i = 0; i <= stc_Index; i++)   _tcscpy(new_ListIns[i], stc_Comd[i]);  
		if ( stc_Index != su_LisRecd) {     //현재의 포커스가 맨 마지막에 위치할 경우 
			ins_Index = stc_Index+1;
			for (j = ins_Index; j < su_LisRecd+1;j++) _tcscpy(new_ListIns[j+1], stc_Comd[j]);  
		} 
		else if ( stc_Index == su_LisRecd) ins_Index = stc_Index + 1;
		if ( Chk_EdtLit == EDIT )
		{
			if(inx_EditSel == NULL)
			{
				ads_alert(_T("Data empty!!"));  
				return;
			}
			else	_tcscpy(new_ListIns[ins_Index], inx_EditSel);  
		}
		if ( Chk_EdtLit == LIST )
		{
			if(stc_Index < 0)
			{
				ads_alert(_T("Data empty!!"));  
				return;
			}
			else	_tcscpy(new_ListIns[ins_Index], stc_Comd[stc_Index]);  
		}
	} else if (stc_Start == STCYES) {     //List_Box in nothing data
			ins_Index = stc_Index = 0;
			ads_start_list(hdcl_ume, _T("ky_LisBx"), LIST_NEW, 0);  //init    
			ads_add_list(_T("\0"));  
			ads_end_list();
			ads_set_tile(cpkt->dialog, _T("ky_EdiBx"), _T("\0"));  
			//sprintf(ume_filename, "%s\\default.scr", acpxDataLocation()); 
			_stprintf(ume_filename, _T("%s\\default.scr"), acpxDataLocation(8)); // modified by lado     
			ads_set_tile(cpkt->dialog, _T("ky_Pass"), ume_filename);  
			if ( Chk_EdtLit == EDIT )  _tcscpy(new_ListIns[ins_Index], inx_EditSel);  
			  else _tcscpy(new_ListIns[ins_Index], _T("\0"));    //Chk_EdtLit == LIST        
   	}

	++su_LisRecd;

	//list_box를 갱신  
	if ( stc_Start == STCNO ) {
		ads_start_list(hdcl_ume, _T("ky_LisBx"), LIST_NEW, 0);  
		for (i = 0; i < su_LisRecd; i++)
		{
			if(_tcsicmp(new_ListIns[i], _T("")) == 0)  
				ads_add_list(_T("Enter"));  
			else
				ads_add_list(new_ListIns[i]);
		}
		ads_end_list();
	} else if ( stc_Start == STCYES) {
		ads_start_list(hdcl_ume, _T("ky_LisBx"), LIST_CHANGE, (short)stc_Index);  
		if(_tcsicmp(new_ListIns[stc_Index], _T("")) == 0)  
			ads_add_list(_T("Enter"));  
		else
			ads_add_list(new_ListIns[stc_Index]);
		ads_end_list();
	}

	if ( stc_Start == STCNO )  for (i=0; i<su_LisRecd; i++) _tcscpy(stc_Comd[i], new_ListIns[i]);  
	  else if ( stc_Start == STCYES)   _tcscpy(stc_Comd[stc_Index], new_ListIns[stc_Index]);  

	_itot(ins_Index, buffer, 10);
	ads_set_tile(hdcl_ume, _T("ky_LisBx"), buffer);  
	ads_set_tile(cpkt->dialog, _T("ky_EdiBx"), stc_Comd[ins_Index]);  

	stc_Index = ins_Index;
	stc_Start = STCNO;

	for(i=0; i<LISTBXLINE; i++)  free(new_ListIns[i]);
	
}

void CALLB cbf_bt_del(ads_callback_packet *cpkt)
{
	int i;
	//char c_Index[10];

	if(stc_Index < 0)
	{
		ads_alert(_T("Data is empty."));  
		return;
	}

	//delete index
	if (su_LisRecd == 0) _tcscpy(stc_Comd[0], _T("\0"));  
	  else if ( su_LisRecd > 0 ) {
		  for (i = stc_Index+1; i < su_LisRecd; i++) _tcscpy(stc_Comd[i-1], stc_Comd[i]);  
	  }
	/*
	//last line -> init
	m_test = su_LisRecd +1;
	strcpy(stc_Comd[m_test], "\0");
	ads_start_list(hdcl_ume, "ky_LisBx", LIST_CHANGE, (short)m_test);
	ads_add_list(stc_Comd[m_test]);
	ads_end_list();
	*/
    --su_LisRecd;

	if ( su_LisRecd <= -1) {
		ads_alert(_T("\n Data not found "));   
		su_LisRecd = 0;
		_tcscpy(stc_Comd[0], _T("\0"));  
		return;  
	} 

	if ( stc_Index == su_LisRecd ) 
		_itot(--stc_Index, inx_ListSel, 10);   //선택바가 마지막에 위치할 경우    
	
	_itot(stc_Index, inx_ListSel, 10);  

	//renew List_Box
	ads_start_list(hdcl_ume, _T("ky_LisBx"), LIST_NEW, 0);  
	for (i = 0; i < su_LisRecd; i++)
	{
		if(_tcsicmp(stc_Comd[i], _T("")) == 0)  
			ads_add_list(_T("Enter"));  
		else
			ads_add_list(stc_Comd[i]);
	}
	ads_end_list();

	ads_set_tile(hdcl_ume, _T("ky_LisBx"), inx_ListSel);  
	//ads_set_tile(cpkt->dialog, "ky_EdiBx", stc_Comd[stc_Index]);
	// begin-lado
	if (stc_Index>=0)
		ads_set_tile(cpkt->dialog, _T("ky_EdiBx"), stc_Comd[stc_Index]);  
	else 
		ads_set_tile(cpkt->dialog, _T("ky_EdiBx"), _T(""));  
	// end-lado - modified by lado
}


void CALLB cbf_bt_clear(ads_callback_packet *cpkt)
{
	int i;
	su_LisRecd = 0;   stc_Index = 0;  
	//stc_ListComd[RECMAX];
	stc_Comd[LISTBXLINE] = NULL;
	stc_Start = STCYES;     stc_new = STCYES;
	for(i=0; i<LISTBXLINE; i++)  free(stc_Comd[i]);
	for(i=0; i<LISTBXLINE; i++)  
	{
		//stc_Comd[i] = malloc(sizeof(char[RECMAX]));		//modified by merlin
		stc_Comd[i] = (TCHAR*)malloc(sizeof(TCHAR[RECMAX]));  
	}
	
	// List_Box
	ads_start_list(hdcl_ume, _T("ky_LisBx"), LIST_NEW, 0);  
	ads_add_list(_T("\0"));  
	ads_end_list();
    // Edit_Box 
	ads_set_tile(cpkt->dialog, _T("ky_EdiBx"), _T("\0"));     
	ads_set_tile(cpkt->dialog, _T("ky_Pass"), _T("\0"));  
	ads_set_tile(cpkt->dialog, _T("ky_LisBx"), _T("0"));  

    //new기능 
}

void CALLB cbf_bt_open(ads_callback_packet *cpkt)
{
	int rst_FOpen, rst_FindFO;
	TCHAR FindFO[2048]=_T("\0"), tmp[10]=_T("\0");  
	struct resbuf *FOpen = NULL;
	TCHAR filename[2048];  
	
	stc_Start = STCNO;    //stc_new = STCNO;

	FOpen = ads_newrb(RTSTR);         //(FOpen->resval.rstring ;passname)->"d:\cadp8\???.scr"        
    FOpen->resval.rstring = (TCHAR *) malloc(sizeof(TCHAR[50]));           
	
	if(_tcsicmp(ume_filename, _T("")) == 0)  
			//sprintf(filename, "%s\\default.scr", acpxDataLocation());
			_stprintf(filename, _T("%s\\default.scr"), acpxDataLocation(8)); // modified by lado    
	else	_tcscpy(filename, ume_filename);  
	//if ( chk_FO 
	rst_FOpen = ads_getfiled(_T("Select File to open"), filename, _T("SCR"), 2, FOpen);  


    if (rst_FOpen == RTNORM) {   
		if ((rst_FindFO = ads_findfile(FOpen->resval.rstring, FindFO)) == RTNORM) {
			_tcscpy(ume_filename, FOpen->resval.rstring);  
			ftn_file_open(FOpen->resval.rstring);			
			ads_set_tile(cpkt->dialog, _T("ky_EdiBx"), _T(""));   // clear Edit_Box    
		}
	}else if (rst_FOpen != RTNORM)
	{
		free(FOpen->resval.rstring);
		return;
	}

	if(su_LisRecd == 0)
	{
		free(FOpen->resval.rstring);
		return;
	}

	_itot(stc_Index, tmp, 10);   
	ads_set_tile(cpkt->dialog, _T("ky_LisBx"), tmp);  
	ads_set_tile(cpkt->dialog, _T("ky_EdiBx"), stc_Comd[stc_Index]);  
	ads_set_tile(cpkt->dialog, _T("ky_Pass"), FOpen->resval.rstring);  
	_tcscpy(stc_Pass, FOpen->resval.rstring);  
	
	free(FOpen->resval.rstring);
}

void CALLB cbf_bt_save(ads_callback_packet *cpkt)
{
	FILE* fs;
	int i, rst_FSave;
	struct resbuf *FSave = NULL;
	TCHAR filename[2048];  

    FSave = ads_newrb(RTSTR);
    FSave->resval.rstring = (TCHAR *) malloc(sizeof(TCHAR[50]));  

	if(_tcsicmp(ume_filename, _T("")) == 0) 
			//sprintf(filename, "%s\\default.scr", acpxDataLocation());
			_stprintf(filename, _T("%s\\default.scr"), acpxDataLocation(8)); // modified by lado    
	else	_tcscpy(filename, ume_filename);   
	rst_FSave = ads_getfiled(_T("File to Save"), filename, _T("SCR"), 1, FSave);  
	if (rst_FSave == RTNORM) {
		if( (fs=_tfopen(FSave->resval.rstring, _T("wt"))) == NULL) {   
			_tprintf(_T("\n>> Error : file not reading.."));  
			free(FSave->resval.rstring);
			return;
		}
		_tcscpy(ume_filename, FSave->resval.rstring);    
    	ads_set_tile(cpkt->dialog, _T("ky_Pass"), FSave->resval.rstring);   
		for (i = 0; i < su_LisRecd; i++)  {
			_fputts(stc_Comd[i], fs);  
			_fputts(_T("\n"), fs);  
		} 
		fclose(fs);
	}
	free(FSave->resval.rstring);
}

void CALLB cbf_bt_ok(ads_callback_packet *cpkt)
{
	FILE* fok;
	int i;

	if (_tcsicmp(stc_PassBox, _T("")) == 0) {   //nothing filename    
		if( (fok=_tfopen(_T("default.scr"), _T("wt"))) == NULL) {  
			_tprintf(_T("\n>> Error : file not reading.."));  
			return;
		}
	}else if( (fok=_tfopen(stc_PassBox, _T("wt"))) == NULL) {  
		_tprintf(_T("\n>> Error : file not reading.."));  
		return;
	}
	for (i = 0; i < su_LisRecd; i++)   _fputts(stc_Comd[i], fok);  

	fclose(fok);

	ads_done_dialog(cpkt->dialog, 1);  

}

void CALLB cbf_bt_cancel(ads_callback_packet *cpkt)
{
	ads_done_dialog(cpkt->dialog, 0);
}

////////////////////////////////////////////////////////////////////////////
// file open & read function
void ftn_file_open(TCHAR *NewFO)  
{
	TCHAR erm_FO[RECMAX], buf_FO[RECMAX];    
	TCHAR* str_Token;  
	int i, str_Len;
	FILE* fp;
	
	//Open file in text mode
	if ((fp = _tfopen(NewFO, _T("r"))) != NULL) {    
		su_LisRecd = 0;
		while ( !feof(fp) ) {
			if ( _fgetts(buf_FO, RECMAX, fp) == NULL )  {  
				fclose(fp);
				break;
			}
			if (_tcsicmp(buf_FO, _T("")) == 0) continue; // added by lado   
			_tcscpy(stc_Comd[su_LisRecd], buf_FO);  
			++su_LisRecd;
		}
		fclose(fp);
	}
	else { //error
		//sprintf(erm_FO, "\n>>%s ; File open failed", NewFO); 
		_stprintf(erm_FO, _T("\n<*ERROR*> '%s' 파일을 찾을 수 없습니다."), NewFO);   
		if (ads_alert(erm_FO) == RTERROR) {  //경고 메세지 dialog
			return;
		}
	}

	//list_box에 data 채우기 
    ads_start_list(hdcl_ume, _T("ky_LisBx"), LIST_NEW, 0);     
	for ( i = 0; i < su_LisRecd; i++){
		str_Token = _tcstok(stc_Comd[i], _T("\n"));     //end of string ; "\n" -> "\0"    
		while ( str_Token != NULL )  {
			_tcscat(str_Token, _T("\0"));   	
			_tcscpy(stc_Comd[i], str_Token);  
			str_Token = _tcstok( NULL, _T("\n"));       //Get next token:    
		}
		if ((str_Len = _tcslen(stc_Comd[i])) == 1)    
			_tcscpy(stc_Comd[i], _T("\0"));  
		if(_tcsicmp(stc_Comd[i], _T("")) == 0)  
			ads_add_list(_T("Enter"));  
		else
			ads_add_list(stc_Comd[i]);
	}
	ads_end_list();

	stc_Index = 0;
	
}//main

////////////////////////////////////////////////////////////////////////////
// file open function



