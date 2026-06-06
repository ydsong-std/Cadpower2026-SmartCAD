#ifndef _LIBR_H
#define _LIBR_H

//extern char MsgBUF[80];	// Message

extern int ii_list_no, ii_libmode_no; // Last icon action을 위한 변수일 뿐...	// modify by iknow - 2003/1/28
extern int WID_WOT_Flag;
//extern ads_real open_ang;
// libr.h
/********************** GLOBAL VARIABLE DEFINITION   ********************/
int libr_dclid; // DCL 상자의 ID (ads_load_dialog에서 리턴받음)
int libr_get_no;
int librstatus;
int libr_insert_key = 0;
int mode_no = 0; // lib00에서 두번째 숫자에 해당하는 변수...
TCHAR drive[_MAX_DRIVE], dir[_MAX_DIR], fname[_MAX_FNAME], ext[_MAX_EXT];  
struct ReadTable{
    TCHAR Read_Dist[10];  
    TCHAR Read_Size[20];  
    TCHAR Read_Dwg[20];  
    struct ReadTable *pointer;
}; // ReadTable;
struct ReadTable *libr_simple, *libr_detail, *tree_D; // libr.dat에서 읽어들인 data들 (simple, detail, 3D)
int libr_simdet=0; // simple/detail flag...

extern TCHAR libmsgof[3]; // msg on/off flag...    
TCHAR **liblist; // DCL 상자 왼쪽의 combo에 나오는 list. 아래는 그 내용물들...   
// constant list data.. begin
TCHAR *form_list[] = {_T("FORM\0"), _T("\0")};  
TCHAR *door_list[] = {_T("WOOD\0"), _T("STEEL\0"), _T("ELEV-ONE\0"), _T("ELEV-TWO\0"), _T("\0")};  
TCHAR *window_list[] = {_T("ALUMINIUM\0"), _T("WOOD\0"), _T("DOUBLE\0"), _T("ELEV\0"), _T("\0")};  
TCHAR *furn_list[] = {_T("DESK\0"),_T("SOFA\0"), _T("BED\0"), _T("CHAIR\0"), _T("OFFICE\0"), _T("HOUSE\0"),_T("ETC\0"), _T("\0")};  
TCHAR *kitc_list[] = {_T("RANGE-WASH\0"),_T("SINK\0"), _T("\0")};  
TCHAR *wash_list[] = {_T("BASIN\0"),_T("URINAL\0"), _T("BATH\0"), _T("TOIL\0"), _T("\0")};  
TCHAR *ele_list[] = {_T("ELEVATOR\0"), _T("\0")};  
TCHAR *sym_list[] = {_T("SYMBOL\0"), _T("\0")};  
TCHAR *car_list[] = {_T("CAR\0"), _T("\0")};  
TCHAR *tree_list[] = {_T("TREE\0"), _T("\0")};  
TCHAR *man_list[] = {_T("MAN\0"), _T("LANDSCAPE\0"), _T("\0")};  
// constant list data.. end 
TCHAR main_ch[20] =_T("\0"); // 현재 선택되어 있는 범주 이름 (CAR, TREE, MAN...) lib00에서 첫번째 숫자에 대응한다.    
TCHAR lcode[10] =_T("\0");   
TCHAR ltype[20] =_T("\0");TCHAR llay[20] =_T("\0"); // linetype과 layer...    
int  libr_fglobtell, libr_globpage, libr_gimgbut, libr_aglob;
short libr_cl, libr_patvar=0;
TCHAR *Lib_FilNavn, libr_glbch, libr_vok, *lib_size;  
extern ads_hdlg hdlg;

/************************** USER DEFINED FUNCTION ***************************/
int LIB(int list_no, int libmode_no);
int  lib_main(void);
int  blist_dfs(void);
void lib_disp(void);
void dwg_disp(struct ReadTable *dwg_mode);
int  libr_insert_block(void);
void LIB_read_data(TCHAR *mode_ch,int mode_no);  
void cls_image(void);
/*
void b_vmny_cb _((void));
int  lib_main     _((void));
int  blist_dfs    _((void));
void lib_disp     _((void));
void dwg_disp     _((struct ReadTable *dwg_mode));
int  libr_insert_block _((void));
void LIB_read_data    _((char *mode_ch,int mode_no));
void cls_image    _((void));
*/

/*************************      LIBR DCL      ****************************/
void CALLB lib_msgonoff (ads_callback_packet *cpkt);
void CALLB libr_list_files (ads_callback_packet *cpkt);
void CALLB simple_dis (void);
void CALLB detail_dis (void);
void CALLB treeD_dis  (void);
void CALLB mode_sel   (ads_callback_packet *cpkt);
void CALLB exit_dcl   (void);
void CALLB lib_vmnyprev_cb    (ads_callback_packet *cpkt);
void CALLB lib_vmnynext_cb    (ads_callback_packet *cpkt);
void CALLB lib_grknp01_cb     (ads_callback_packet *cpkt);
void CALLB lib_grknp02_cb     (ads_callback_packet *cpkt);
void CALLB lib_grknp03_cb     (ads_callback_packet *cpkt);
void CALLB lib_grknp04_cb     (ads_callback_packet *cpkt);
void CALLB lib_grknp05_cb     (ads_callback_packet *cpkt);
void CALLB lib_grknp06_cb     (ads_callback_packet *cpkt);
void CALLB lib_grknp07_cb     (ads_callback_packet *cpkt);
void CALLB lib_grknp08_cb     (ads_callback_packet *cpkt);
void CALLB lib_grknp09_cb     (ads_callback_packet *cpkt);
void CALLB lib_grknp10_cb     (ads_callback_packet *cpkt);
void CALLB lib_grknp11_cb     (ads_callback_packet *cpkt);
void CALLB lib_grknp12_cb     (ads_callback_packet *cpkt);
void CALLB lib_grknp13_cb     (ads_callback_packet *cpkt);
void CALLB lib_grknp14_cb     (ads_callback_packet *cpkt);
void CALLB lib_grknp15_cb     (ads_callback_packet *cpkt);
void CALLB lib_grknp16_cb     (ads_callback_packet *cpkt);

extern  double  wot_o_wid ;

// by merlin
//
//extern char MsgBUF[80];	// Message

//extern char sld_NAME[SLD_NUM][_MAX_PATH];
//extern char sld_TEXT[SLD_NUM][_MAX_PATH];
//extern short sld_NUM;
//int cadp_help(char *cmd_name,short sld_exist);
/*
extern struct resbuf cu_osm,    // Current OSNAP
          cu_oco,    // Current COLOR
          cu_oli,    // Current LINETYPE
          cu_ola,    // Current LAYER
          cu_oor,    // Current ORTHOMODE
          cu_osa,    // Current SNAP ANGLE
          cu_ohl,    // Current HIGHLIGHT
          cu_osb,    // Current SNAP BASE
          cu_obi,    // Current BLIPMODE
          cu_pic,    // Current PICKBOX
          cu_pwid,   // Current PLINE WIDTH
          cu_sunit,  // Current SNAP UNIT
          cu_smode,  // Current SNAP MODE
          cu_ltscl,  // Current LTSCALE
          cu_ost,  // Current TEXTSTYLE
          cu_lup,  // Current LUP
          cu_dsc,  // Current DIMSCALE
          cu_dli;  // Current DIMDLI
*/
//extern int GetLayerPos;
//extern char mValue[50];
//extern struct resbuf cu_dsc;

//-- by iknow... 2006.6.12 --// commonarx 로 통합..
//TCHAR *StrTrim(TCHAR *s);  
//TCHAR *StrLtrim(TCHAR *s);  
//TCHAR *StrRtrim(TCHAR *s);  

#endif