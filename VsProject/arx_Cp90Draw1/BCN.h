#ifndef _BCN_H
#define _BCN_H 


//extern char MsgBUF[80];	// Message

extern TCHAR _DFT_LAYER[MAX_PATH];  


//ads_hdlg hdlg;		// Modified by Merlin
ads_point bal[16];
ads_real r_val;

int dbstatus = 0;
int balw = 4000;
int bald = 1500;
int balt = 300;
int balh = 1400;
int handw = 2600;
//-- by iknow... 2003.04.01 --// 
int slabh = 150;	// 슬라브 두께.
int handh = 1200;	// 난간 높이..
//int handh = 300;
int tile_size=150;

TCHAR viewtype[10];  
//-- by iknow... 2003.04.01 --// 
TCHAR bal_w[10],bal_d[10],bal_t[10],bal_h[10],hand_w[10],hand_h[10],slab_h[10];  
//char bal_w[10],bal_d[10],bal_t[10],bal_h[10],hand_w[10],hand_h[10];
TCHAR imagetype[10] = _T("1");  
TCHAR drawtype[10] = _T("1");  
TCHAR hatcheck[10] = _T("1");  
TCHAR bcnlay[20] = _T("\0");  

// by merlin
//
//extern char MsgBUF[80];	// Message

//extern char sld_NAME[SLD_NUM][_MAX_PATH];
//extern char sld_TEXT[SLD_NUM][_MAX_PATH];
//extern short sld_NUM;
//extern int dclID;
//extern ads_hdlg hdlg;
//extern struct resbuf *rbp,*rbp1;
//extern short pcolor;
/*
extern struct resbuf cu_osm,// Current OSNAP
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
					 cu_ost,    // Current TEXTSTYLE
					 cu_lup,    // Current LUP
					 cu_dsc,    // Current DIMSCALE
					 cu_dli,    // Current DIMDLI
					 cu_se1,    // Current DIMSCALE
					 cu_se2;    // Current DIMDLI
*/ // blocked by lado

//extern int dimse1, dimse2;
extern int GetLayerPos;
//extern char mValue[50];

//extern struct GetLayerTable {		// blocked by iknow.
//   char List[32];
//}CommonTable[50];

//char tmpStr[121];		modified by merlin
//extern char tmpStr[121];
//extern char DRS_PATH[_MAX_PATH];

void bcnInit(void);
void bcnAction(void);
void test(void);
void findpoints(ads_point,ads_real,ads_real);
void balcony1(void);
void balcony2(ads_real,ads_point);
int finder(ads_point sp,ads_point ep,ads_point pt,ads_real* sang);
void CALLB BCN_elv(ads_callback_packet *cpkt);
void CALLB BCN_pla(ads_callback_packet *cpkt);
void CALLB BCN_base(ads_callback_packet *cpkt);
void CALLB BCN_auto(ads_callback_packet *cpkt);
void CALLB BCN_hat(ads_callback_packet *cpkt);
void CALLB BCN_bw(ads_callback_packet *cpkt);
void CALLB BCN_bd(ads_callback_packet *cpkt);
void CALLB BCN_bt(ads_callback_packet *cpkt);
void CALLB BCN_bh(ads_callback_packet *cpkt);
void CALLB BCN_hw(ads_callback_packet *cpkt);
void CALLB BCN_hh(ads_callback_packet *cpkt);
void CALLB BCN_sh(ads_callback_packet *cpkt);	//-- by iknow... 2003.04.01 --//
void CALLB BCN_lay(ads_callback_packet *cpkt);
void CALLB BCN_ok(ads_callback_packet *cpkt);
void CALLB BCN_cancel(ads_callback_packet *cpkt);
void CALLB BCN_size(ads_callback_packet *cpkt);
#endif //_BCN_H
