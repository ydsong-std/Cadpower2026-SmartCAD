#ifndef _TSC_H
#define _TSC_H





//extern char MsgBUF[80];	// Message
//extern struct resbuf AcadVer;

// tsd.h
struct  resbuf   ILAY,  ISTYLE;
int     tsd_status;
TCHAR    *tsd_path,tsd_dir[2048];  
short   which_radio  =  1;

int Flag;			//modified by iknow
extern int dcl_id,dbstatus, Flag, FT,  SUM;
//extern int dcl_id,dbstatus, Flag, FT,  SUM;




struct  pt_list {	// modified by iknow -- extern Á¦°Å.
	ads_point   pt;
	struct pt_list  *next;
}*PT_HEAD;
//extern struct  pt_list  *PT_HEAD;

int    TSD();
void   Clear_image_RTN (void);
void   sld_disp1();
void   sld_disp2();
void   CALLB  RADIO_KEY1_RTN();
void   CALLB  RADIO_KEY2_RTN();
void   CALLB  TSD_IC (ads_callback_packet  *cpkt);
void   IC1_RTN_EXECUTE();
void   IC2_RTN_EXECUTE();
void   IC3_RTN_EXECUTE();
void   IC4_RTN_EXECUTE();
void   IC5_RTN_EXECUTE();
void   IC6_RTN_EXECUTE();
void   IC7_RTN_EXECUTE();
void   IC8_RTN_EXECUTE();
void   IC9_RTN_EXECUTE();
void   IC10_RTN_EXECUTE();
void   IC11_RTN_EXECUTE();
void   IC12_RTN_EXECUTE();
void   IC13_RTN_EXECUTE();
void   IC14_RTN_EXECUTE();
void   IC15_RTN_EXECUTE();
void   IC16_RTN_EXECUTE();
void   IC17_RTN_EXECUTE();
void   IC18_RTN_EXECUTE();
void   IC19_RTN_EXECUTE();


struct  pt_list   *ptAlloc(void);	//	blocked by iknow
//extern  struct  pt_list   *ptAlloc(void);


//extern char MsgBUF[80];	// Message

//extern char sld_NAME[SLD_NUM][_MAX_PATH];
//extern char sld_TEXT[SLD_NUM][_MAX_PATH];
//extern short sld_NUM;
//extern int dclID;
//ads_hdlg hdlg;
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
//extern int GetLayerPos;
//extern char mValue[50];
//extern struct GetLayerTable {
//   char List[32];
//}CommonTable[50];
//extern char tmpStr[121];
//extern char DRS_PATH[_MAX_PATH];



extern int DMA_TableLen;
extern struct STYTable {  
    TCHAR StyleName[32];  
}STYArray[100];





#endif