#ifndef _BMT_H
#define _BMT_H 

//extern char MsgBUF[80];	// Message

//bmt.h
int status;	// 이게 뭐하는 거지?		// modified by merlin
int BMT();
//extern int  status;
int  re_dif_key = 0;
int  b_repl_key = 0;
int  Mode_case = 5;
int  Mode_case_YN = 0;
TCHAR Make_name[20]=_T("\0");
struct resbuf *tbl_search;

int  bmt_main (void);
int  Insert_block (void);
int  mode_block (void);
int  exe_block (void);
int  re_dif (void);
int  b_repl (void);
int  bmk (void);
int  wm  (void);
int  wx  (void);

void CALLB block_name (ads_callback_packet *cpkt);
void CALLB block_ins (ads_callback_packet *cpkt);
void CALLB wblock_ins (ads_callback_packet *cpkt);
void CALLB xref_ins (ads_callback_packet *cpkt);
void CALLB exit_command (ads_callback_packet *cpkt);
void CALLB yes_key (ads_callback_packet *cpkt);
void CALLB no_key (ads_callback_packet *cpkt);

// by merlin
//
//extern char MsgBUF[80];	// Message

//extern char sld_NAME[SLD_NUM][_MAX_PATH];
//extern char sld_TEXT[SLD_NUM][_MAX_PATH];
//extern short sld_NUM;
//int dclID;
//ads_hdlg hdlg;
//extern struct resbuf *rbp,*rbp1;
//extern short pcolor;
/*extern struct resbuf cu_osm,// Current OSNAP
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
/*extern struct GetLayerTable {
   char List[32];
}CommonTable[50];*/
//extern char tmpStr[121];
//extern char DRS_PATH[_MAX_PATH];

#endif