#ifndef _SMD_H
#define _SMD_H

//extern char MsgBUF[80];	// Message
//smd.h
int     smd_status;
TCHAR    *smd_path,smd_dir[2048]; 

extern  int dbstatus, dcl_id;  //upd.h

/*void  CALLB  SMD_IC  (ads_callback_packet *cpkt);
void    SMD_IC1_RTN_EXECUTE(void);
void    SMD_IC2_RTN_EXECUTE(void);
void    SMD_IC3_RTN_EXECUTE(void);
void    SMD_IC4_RTN_EXECUTE(void);
void    SMD_IC5_RTN_EXECUTE(void);
void    SMD_IC6_RTN_EXECUTE(void);
void    SMD_IC7_RTN_EXECUTE(void);*/

int  SMD();
void CALLB  SMD_IC (ads_callback_packet  *cpkt);
void SMD_IC1_RTN_EXECUTE();
void SMD_IC2_RTN_EXECUTE();
void SMD_IC3_RTN_EXECUTE();
void SMD_IC4_RTN_EXECUTE();
void SMD_IC5_RTN_EXECUTE();
void SMD_IC6_RTN_EXECUTE();
void SMD_IC7_RTN_EXECUTE();
void clear_draw(ads_hdlg hdlg,TCHAR *act_name); 
void vspointdraw(ads_point pt1,ads_point pt2,ads_real vsx_y,ads_real y,short color);
void vspointcircle(ads_point svspt,ads_real sclx,ads_real vsx_y,ads_real y,short color);
/*
// by merlin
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
			  cu_ost,    // Current TEXTSTYLE
			  cu_lup,    // Current LUP
			  cu_dsc,    // Current DIMSCALE
			  cu_dli,    // Current DIMDLI
			  cu_se1,    // Current DIMSCALE
			  cu_se2;    // Current DIMDLI
*/ // blocked by lado
extern ads_hdlg hdlg;
int dcl_id;
int dbstatus;

#endif



