#ifndef _MOD_H
#define _MOD_H



#define Boolean int
#define kTrue 1 
#define kFalse 0
#define Cpoint(d,s) d[0] = s[0]; d[1] = s[1]; d[2] = s[2];


extern TCHAR MsgBUF[80];	// Message   

/* --------------------------------------------------------------------------*/
/*           MOD Command's Prototype by PARK CHONG SUK   96. 4. 25.          */
/* --------------------------------------------------------------------------*/
//void MOD();

TCHAR MOD_LName[20];	// get current layer name    

ads_real	MOD_clm_ext;
ads_real 	MOD_dw = 1200.0;
ads_name 	MOD_sobj;
ads_point 	MOD_opl_pnt;

TCHAR MOD_motool_key[5];  
TCHAR MOD_cen_lay[2];  
int chk_ChkBt = 0;       ////Hadez
int chk_Slide = 0;        ////Hadez




//extern struct GetLayerTable {
//   char List[32];
//}CommonTable[50];
//extern struct GetLayerTable CommonTable[50];
//extern int GetLayerPos;

void MOD (void);
Boolean MOD_Modify();
Boolean MOD_Modify1();  //segmented by iknow
Boolean MOD_Modify2();
Boolean MOD_Modify3();

void MOD_mod_ini(ads_hdlg);
void MOD_get_motool();  //segmented by iknow
void MOD_get_motool1();
void MOD_get_motool2();
void MOD_get_motool3();


Boolean MOD_check_cen(ads_name*);
int  MOD_chk_pt(ads_point);
void MOD_cfi_line(ads_point, ads_point, struct resbuf*);
void MOD_opl_point(ads_point);
void MOD_SelectionTrim(ads_name line1, ads_name line2, ads_point middle1, ads_point middle2);

// 순서로 정렬...
void MOD_cor();		
void MOD_bx();
void MOD_clf();
void MOD_pint();
void MOD_tee();
void MOD_opl();
void MOD_fo();
void MOD_op();
void MOD_wc();

static void CALLB MOD_com1(ads_callback_packet* cpkt);
static void CALLB MOD_com2(ads_callback_packet* cpkt);
static void CALLB MOD_com3(ads_callback_packet* cpkt);
static void CALLB MOD_com4(ads_callback_packet* cpkt);
static void CALLB MOD_com5(ads_callback_packet* cpkt);
static void CALLB MOD_com6(ads_callback_packet* cpkt);
static void CALLB MOD_com7(ads_callback_packet* cpkt);
static void CALLB MOD_com8(ads_callback_packet* cpkt);
static void CALLB MOD_com9(ads_callback_packet* cpkt);
static void CALLB MOD_set_cen_lay(ads_callback_packet* cpkt); 
static void CALLB MOD_accept_OK(ads_callback_packet *cpkt);

#endif
