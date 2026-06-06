#ifndef _DWM_H
#define _DWM_H 

extern TCHAR MsgBUF[80];	// Message   

//int LayerLength;			modified by merlin
//char* ComTable[32];		
extern TCHAR* ComTable[32];   
extern int LayerLength;

// by merlin
//
extern TCHAR MsgBUF[80];	// Message    

//extern char sld_NAME[SLD_NUM][_MAX_PATH];
//extern char sld_TEXT[SLD_NUM][_MAX_PATH];
extern short sld_NUM;
extern int dclID;
extern ads_hdlg hdlg;
extern struct resbuf *rbp,*rbp1;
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
*/

//extern int dimse1, dimse2;
//extern int GetLayerPos;
//extern char mValue[50];


//extern struct GetLayerTable {
//   char List[32];
//}CommonTable[50];


//extern char tmpStr[121];
//extern char DRS_PATH[_MAX_PATH];

#endif //_DWM_H