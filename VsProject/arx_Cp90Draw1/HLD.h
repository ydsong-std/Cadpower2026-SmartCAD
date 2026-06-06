#ifndef _HLD_H
#define _HLD_H 

#define Cpoint(d,s) d[0] = s[0]; d[1] = s[1]; d[2] = s[2];
#define PI 3.14159265358979323846

extern void Getch(void);
extern void Debug(ads_point pt);

//extern char MsgBUF[80];	// Message

// Command HLD ----------------------------------------------------------------------//
// dcl prototype
int hld_getDCL();
static void CALLB dcl_hline1(ads_callback_packet *cpkt);
static void CALLB dcl_hline2(ads_callback_packet *cpkt);
static void CALLB dcl_hline3(ads_callback_packet *cpkt);
static void CALLB dcl_hline4(ads_callback_packet *cpkt);
static void CALLB dcl_hline5(ads_callback_packet *cpkt);
static void CALLB dcl_hline6(ads_callback_packet *cpkt);
static void CALLB dcl_edit(ads_callback_packet *cpkt);
static void CALLB dcl_layer(ads_callback_packet *cpkt);
static void CALLB accept_OK(ads_callback_packet* cpkt);
static void CALLB hld_CANCEL(ads_callback_packet* cpkt);

void hline1();
void hline2();
void hline3();
void hline4();
void hline5();
void hline6();

void ChangeLinetypeScale(void);

// global value    
TCHAR hld_LtScale[5] = _T("5\0"), Tmp_LtScale[5] = _T("5\0");  
TCHAR hld_layer[10] = _T("\0");  
TCHAR Key_Name[6][10] = {_T("hline1"),_T("hline2"),_T("hline3"),_T("hline4"),_T("hline5"),_T("hline6")} ;  
int HLD_Flag1=0;
double hld_width = 200;
int HLD_Flag=0;			// 0 if set, silde 'hline1'
						// 1 if set, silde 'hline2'
						// 2 if set, silde 'hline3'
						// 3 if set, silde 'hline4'
						// 4 if set, silde 'hline5'
						// 5 if set, silde 'hline6'

extern int GetLayerPos;

//extern struct GetLayerTable {
//   char List[32];
//}CommonTable[50];
//extern struct GetLayerTable CommonTable[50];


extern int dbstatus;	//-- by iknow... 2006.5.22 --// extern dbstatus;

#endif //_HLD_H



