#ifndef _ULD_H
#define _ULD_H


#define Cpoint(d,s) d[0] = s[0]; d[1] = s[1]; d[2] = s[2];

//extern char MsgBUF[80];	// Message

//
//extern struct GetLayerTable {
//   char List[32];
//}GetLayerTable;
//extern struct GetLayerTable CommonTable[50];
//

extern int GetLayerPos;

// Command ULD ----------------------------------------------------------------------//
int cubicle_flag=0;

TCHAR editThick[10] = _T("30");  
TCHAR uldtmp[20];
TCHAR dt_Layer[20] = _T("\0"); 
int Dcl_ID;
ads_hdlg db_Dtoil;
int cubicFlag = 1;
int uld_Flag = 1;
int uld_Flag_s = 1;
int uld_Flag_s1=1, uld_Flag_s2, uld_Flag_s3, uld_Flag_s4, uld_Flag_s5, uld_Flag_s6, uld_Flag_s7,
    uld_Flag_s8, uld_Flag_s9, uld_Flag_s10, uld_Flag_s11, uld_Flag_s12, uld_Flag_s13, uld_Flag_s14,
    uld_Flag_s15;
TCHAR bl_list[16][10] = {_T(""), _T("s0"), _T("s1"), _T("s2"), _T("s3"), _T("s4"), _T("s5"),  
			_T("d0"), _T("d1"), _T("d2"), _T("d3"), _T("d4"), _T("d5"), _T("e0"), _T("e1"), _T("e2")};  
TCHAR dtoil_key[3] = _T("s0");  
TCHAR bname[20];  
//extern ads_real thk;
//extern int uldcheck;
//extern char uldimage[20];
//extern int UldMainFlag;
//extern int UldSubFlag;
//extern char cubic_key;


void ULD();
int Rx_Uld();
void cubic_sld();
void Init_UldSld(ads_hdlg db_Dtoil);
void Draw_urin(TCHAR *name);  
void Draw_cubc(TCHAR *name);  
int get_dtoil(int dtoil_key);
void cubicle(TCHAR *File, ads_point pt1, ads_point pt2);  
void toilet(TCHAR *File, ads_point pt1, ads_point pt2);  
void cubic_simple(TCHAR *File, ads_point pt1, ads_point pt2, ads_point pt3,   
                  int nf, ads_real ds, ads_real ang, ads_real ang1, ads_real ang4, 
                  ads_real ang5, ads_real dis2);
void cubic_detail(TCHAR *File, ads_point pt1, ads_point pt3, int nf, ads_real ds,  
             ads_real ang, ads_real ang1, ads_real ang2, ads_real ang3,
             ads_real ang4, ads_real ang5, ads_real dis2, ads_point pt2,
             ads_real ang6);

void ewash(ads_point pt1, ads_point pt2, ads_real ang1);
ads_real pwash(ads_point pt1, ads_point pt2, ads_real ang, ads_real ang1);

void dtoil_set_washbol();
void dtoil_set_urinal();
void dtoil_set_cubicle();
int dtoil_set_old (void);
void dtoil_set_new (int type);
void dtoil_set_type (void);
void dtoil_off_current_sld (int sbu_type);
void dtoil_current_sld(int sub_type);
void set_switch(int);
void set_main_sld(int);


void CALLB dtoil_select_sld_s0 (ads_callback_packet* cpkt);
void CALLB dtoil_select_sld_s1 (ads_callback_packet* cpkt);
void CALLB dtoil_select_sld_s2 (ads_callback_packet* cpkt);
void CALLB dtoil_select_sld_s3 (ads_callback_packet* cpkt);
void CALLB dtoil_select_sld_s4 (ads_callback_packet* cpkt);
void CALLB dtoil_select_sld_s5 (ads_callback_packet* cpkt);
void CALLB dtoil_select_sld_d0 (ads_callback_packet* cpkt);
void CALLB dtoil_select_sld_d1 (ads_callback_packet* cpkt);
void CALLB dtoil_select_sld_d2 (ads_callback_packet* cpkt);
void CALLB dtoil_select_sld_d3 (ads_callback_packet* cpkt);
void CALLB dtoil_select_sld_d4 (ads_callback_packet* cpkt);
void CALLB dtoil_select_sld_d5 (ads_callback_packet* cpkt);
void CALLB dtoil_select_sld_e0 (ads_callback_packet* cpkt);
void CALLB dtoil_select_sld_e1 (ads_callback_packet* cpkt);
void CALLB dtoil_select_sld_e2 (ads_callback_packet* cpkt);
void CALLB dtoil_style(ads_callback_packet* cpkt); 


static void CALLB Sub_accept_Cancel(ads_callback_packet* cpkt);
static void CALLB Sub_accept_OK(ads_callback_packet* cpkt);
static void CALLB uld_accept_OK(ads_callback_packet* cpkt);
static void CALLB uld_accept_CANCEL(ads_callback_packet* cpkt);
static void CALLB dtoil_washbowl(ads_callback_packet* cpkt);
static void CALLB dtoil_urinal(ads_callback_packet* cpkt);
static void CALLB dtoil_cubicle(ads_callback_packet* cpkt);
static void CALLB dtoil_layer(ads_callback_packet* cpkt);
static void CALLB cub_one(ads_callback_packet* cpkt);
static void CALLB cub_two(ads_callback_packet* cpkt);
static void CALLB cub_all(ads_callback_packet* cpkt);
static void CALLB cub_non(ads_callback_packet* cpkt);
void CALLB p_thk(ads_callback_packet *cpkt);

#endif //_ULD_H



