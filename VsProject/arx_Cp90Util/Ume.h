////////////////////////////////////////////////////////////////////////////////////
//  UME.H ; Header File
//  Hadez 
/////////////////////////////////////////////////////////////////////////////////////
#ifndef __UME_H
#define __UME_H

///// common
#define RECMAX    100
#define LISTBXLINE 100
#define EDIT   1
#define LIST   2
#define STCNO  0
#define STCYES 1

//extern char MsgBUF[80];	// Message

// load DCL(Dialog Control Language)
  int ume_getDCL(void);
int Chk_EdtLit = LIST;
int stc_new;
int stc_Start;
TCHAR ume_filename[2048] = _T("\0");  

///// CALL BACK function
ads_hdlg hdcl_ume;
int stc_Index;
TCHAR inx_ListSel[10];  
TCHAR stc_ListComd[RECMAX];  
  void CALLB cbf_list_box(ads_callback_packet *cpkt);
  void CALLB cbf_edit_box(ads_callback_packet *cpkt);
TCHAR inx_EditSel[RECMAX];   
  void CALLB cbf_pass_box(ads_callback_packet *cpkt);
TCHAR stc_PassBox[50];  
  void CALLB cbf_bt_update(ads_callback_packet *cpkt);
  void CALLB cbf_bt_insert(ads_callback_packet *cpkt);
  void CALLB cbf_bt_del(ads_callback_packet *cpkt);
  void CALLB cbf_bt_clear(ads_callback_packet *cpkt);
  void CALLB cbf_bt_open(ads_callback_packet *cpkt);
TCHAR stc_Pass[50];  
  void CALLB cbf_bt_save(ads_callback_packet *cpkt);
  void CALLB cbf_bt_ok(ads_callback_packet *cpkt);
  void CALLB cbf_bt_cancel(ads_callback_packet *cpkt);

///// file open function
TCHAR* stc_Comd[LISTBXLINE];   
int su_LisRecd;
  void ftn_file_open(TCHAR *NewFO);   


	
#endif



