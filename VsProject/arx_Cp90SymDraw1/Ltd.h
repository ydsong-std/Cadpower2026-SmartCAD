#ifndef _LTD_H
#define _LTD_H

//extern char MsgBUF[80];	// Message
//ltd.h
int spl();
int dol();
int offline();
int cdline();
int wrline(TCHAR ch); 
int rib();
int ltd_cl();
int linetype;
ads_real ltd_width,wtf,width;
ads_real ribl,ribr,ribth1,ribth2,ribdistU,ribdistD;

/*void CALLB ltd_icon (ads_callback_packet *cpkt);
void CALLB ltd_help _((void));
void init_list(struct resbuf *appname, char *list_item[],int n);
void mod_pts(struct resbuf *rborg, ads_point pt,int layercode);*/


int LTD();
void CALLB ltd_help();
void CALLB ltd_icon(ads_callback_packet *cpkt);
int spl();
int dol();
int offline();
int cdline();
int wrline(TCHAR ch); 
int rib();
int ltd_cl();
void init_list(struct resbuf *appname,TCHAR *list_item[],int n);  
void mod_pts(struct resbuf *rborg,ads_point pt,int layercode);

// by merlin
//
//extern struct STYTable {     //----------- R14 BY HAN
//    char StyleName[32];
//}STYArray[100];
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
//extern int DMA_TableLen;

//extern char MsgBUF[80];	// Message

//char sld_NAME[SLD_NUM][_MAX_PATH];
//char sld_TEXT[SLD_NUM][_MAX_PATH];
//short sld_NUM;
//extern int dclID;
//extern ads_hdlg hdlg;
//extern struct resbuf *rbp,*rbp1;
//extern short pcolor;

//extern int dimse1, dimse2;
//extern int GetLayerPos;
//extern char mValue[50];
//extern struct GetLayerTable {
//   char List[32];
//}CommonTable[50];
//extern char tmpStr[121];
//extern char DRS_PATH[_MAX_PATH];
#endif