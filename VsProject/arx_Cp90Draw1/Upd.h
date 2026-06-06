#ifndef _UPD_H
#define _UPD_H

#ifndef _WINDOWS
	#define	DCL _T("unit1") 
#else
	#define	DCL _T("unit") 
#endif

extern TCHAR MsgBUF[80];	// Message    
//upd.h


int F_area = 0;
//-- by iknow... 2006.6.16 --// unicode 지원 및 하위 호환을 위해 아스키로 유지..
TCHAR Room_name[20]={0}, Area_1[20]={0}, Area_2[20]={0};



//-- by iknow... 2006.6.16 --// unicode 지원 및 하위 호환을 위해 아스키로 유지..
struct ulinelist {
	char  LINE_DATA[80];
	struct ulinelist  *next;
}*LINE_HEAD1, *LINE_HEAD2;


extern struct  ulinelist *updlineAlloc (void);
struct  pt_list   {
                   ads_point   pt;
                   struct pt_list  *next;
                  };
struct  pt_list  *PT_HEAD;
//int     dcl_id,dbstatus, Flag, FT;	//,  SUM	modified by merlin
int Flag, FT;
extern int dcl_id, dbstatus;


TCHAR unit_sw,  hg_sw, layer_item[5], k_layer_txt[50], k_akey[50];
TCHAR ks_unit_key[9]={0}, unit_tlay[20]={0}, unit_slay[20]={0}, ADD_ITEM[20]={0}, k_un_blayer[9]={0};
TCHAR _UPD_TSTYLE[20]=_T("HGTXT"), UPD_STNO[2]=_T("1");

short   kk_un_size, kk_un_row, kk_un_col,kk_un_pre;
short   isrt_yes          =  0;
short   UPD_LIST_NO       =  0;
short   UPD_LIST_NO1      =  0;

//
//extern struct DIM_STYLE {
//       char _STYLE_LIST[32];
//       struct DIM_STYLE *next;
//}*DIM_HEAD;
//

//extern struct DIM_STYLE *DIM_HEAD;

extern ads_hdlg hdlg1; //led.h
extern ads_name sename;
extern ads_hdlg  hdlg;


void  UPD(void);
void  open_unit_tmp_dat(void);
void  init_lst1_box(void);
void  open_unit_dat(void);
void  init_lst2_box(void);
void  init_default(void);
void  delete_unit_dat(void);
void  delete_unit_tmp_dat(void);
void  disp_style(void);
void  check_isrt_unit_tmp_dat(void);
void  disp_warning();

void  compute_area(void);
void  draw_box(void);
void  draw_box2(void);
void  k_mid(ads_point pt,double col,double row,ads_point respt);
void  upd_ACCEPT_OK();
struct  pt_list  *ptAlloc(void);

void  CALLB  k_un_st1 (ads_callback_packet  *cpkt);
void  CALLB  k_un_st2 (ads_callback_packet  *cpkt);
void  CALLB  k_un_row (ads_callback_packet  *cpkt);
void  CALLB  k_un_size (ads_callback_packet  *cpkt);
void  CALLB  k_un_col (ads_callback_packet  *cpkt);
void  CALLB  k_un_pre (ads_callback_packet  *cpkt);
//void  CALLB  k_un_sum ();
void  CALLB  k_un_del ();
void  CALLB  k_un_add ();
void  CALLB  k_un_akey (ads_callback_packet  *cpkt);
void  CALLB unit_tlayer (ads_callback_packet  *cpkt);
void  CALLB accept_OK2(ads_callback_packet  *cpkt);
void  CALLB  unit_slayer(ads_callback_packet  *cpkt);
void  CALLB u_style(ads_callback_packet  *cpkt);
void  CALLB  unit_01 (ads_callback_packet  *cpkt);
void  CALLB  unit_02  (ads_callback_packet  *cpkt);

void  CALLB  k_un_akey1(ads_callback_packet  *cpkt);
void  CALLB  k_un_akey2(ads_callback_packet  *cpkt);
void  CALLB  k_un_akey3(ads_callback_packet  *cpkt);
void  CALLB  k_un_add1(ads_callback_packet  *cpkt);
void  CALLB  k_un_del1(ads_callback_packet  *cpkt);

void  CALLB  accept_OK3(ads_callback_packet  *cpkt);
void  CALLB  cancel_NO3(ads_callback_packet  *cpkt);
void  CALLB  accept_CANCEL(ads_callback_packet  *cpkt);

void  CALLB  k_un_up(ads_callback_packet  *cpkt);
void  CALLB  k_un_up1(ads_callback_packet  *cpkt);
void  CALLB  k_un_area1(ads_callback_packet  *cpkt);


//extern void sel_ename(ads_name bename); // blocked by lado
void  room_set();
void  room_set1();

extern TCHAR MsgBUF[80];	// Message   

extern TCHAR sld_NAME[SLD_NUM][_MAX_PATH];  
extern TCHAR sld_TEXT[SLD_NUM][_MAX_PATH];  
extern short sld_NUM;
extern int dclID;
extern ads_hdlg hdlg;
extern struct resbuf *rbp,*rbp1;
extern short pcolor;

extern int dimse1, dimse2;
extern int GetLayerPos;
extern TCHAR mValue[500];  


//extern struct GetLayerTable {
//   char List[32];
//}CommonTable[50];


extern TCHAR tmpStr[121]; 
extern TCHAR DRS_PATH[_MAX_PATH]; 
extern struct STYTable {     
    TCHAR StyleName[32]; 
}STYArray[100];

#endif // _UPD_H