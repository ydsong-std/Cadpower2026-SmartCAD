#ifndef _ADS_FUNC_H_
#define _ADS_FUNC_H_

// For ADS ext function...---------------------------------------/
//
#define ELEMENTS(a) (sizeof(a) / sizeof((a)[0]))

// variable definition 
//
//extern char MsgBUF[80];		// Message
extern TCHAR mValue[500];
extern int GetLayerPos;

//-- by iknow... 2004.12.13 --//	refactoring...
//extern struct GetLayerTable {
//   char List[32];
//}GetLayerTable;
//extern struct GetLayerTable CommonTable[50];


extern struct MultiList{
   struct resbuf *rList;
} MultiList;
extern struct MultiList Res_buf[500];		//-- by iknow... 2006.6.12 --// xac.h  와 중복 이름 변경..

extern int  m_bLayerSelectCheck;

// function prototype..
//
//static int loadfuncs(); // blocked by lado
//static int unloadfuncs(); // blocked by lado
//static dofun ();	//-- by iknow... 2005.7.14 --//

int loadfuncs(); // added by lado
int unloadfuncs(); // added by lado
int dofun (); // added by lado

int DDSTART1(void);
//char *setlayer(char *s_code); // common.cpp
bool setlayer(const TCHAR *s_code, TCHAR *layername); // modified by lado
int col_strtonum(TCHAR *ss_col); // common.cpp
int autoscale_xdata(TCHAR *asc_str); // common.cpp
int autoscale_erase(TCHAR *asc_str); // common.cpp
int Make_Clayer(TCHAR *layname); // common.cpp
//char *_MSGTable(short code); // common.cpp
//char *col_numtostr(short ns_col); // common.cpp
int _MSGTable(short code, TCHAR* pszMSG);

//-- by iknow... 2004.12.13 --//	refactoring...
int col_numtostr_(short ns_col, TCHAR* pszCol);

//int LIB(int list_no, int libmode_no);	
void bkin(TCHAR bdir[20], TCHAR bname[50], int flag, TCHAR lcode[20]); // common.cpp
void get_layer(TCHAR *Type, TCHAR *Name, TCHAR *DCL); // common.cpp

int PathSeek(short nType, TCHAR * path); // common.cpp - added by lado

// ext application table
//
typedef struct{
        TCHAR *func_name;
        int (*func)();
} func_entry;

typedef struct{
        TCHAR *app_name2;
		//char *(*app_func2)(char *);
        bool (*app_func2)(const TCHAR *, TCHAR *); // modified by lado
} app_tab2;

typedef struct{
        TCHAR *app_name4;
        int (*app_func4)(TCHAR *); 
} app_tab4;

typedef struct{
        TCHAR *app_name5;
        //char *(*app_func5)(short);
		int (*app_func5)(short, TCHAR*); // modified by lado
} app_tab5;

typedef struct{
        TCHAR *app_name6;
        int (*app_func6)(int, int);
} app_tab6;

typedef struct{
        TCHAR *app_name7;
        void (*app_func7)(TCHAR bdir[20], TCHAR bname[50], int flag, TCHAR lcode[20]);
} app_tab7;

typedef struct{
        TCHAR *app_name8;
        void (*app_func8)(TCHAR *, TCHAR *, TCHAR *);
} app_tab8;

extern int CADP__LOCK();

static func_entry func_table[] =
{
	//{"c:ddstart", DDSTART1},	// 0
	{_T("ddstart"), DDSTART1},	// modified by lado
	{_T("C:CADP__LOCK"), CADP__LOCK} 
};

static app_tab2 exfun2[] = 
{
	{ _T("setlayer"), setlayer },	// 10
};

static app_tab4 exfun4[] = 
{
	{ _T("col_strtonum"), col_strtonum },		// 20
	{ _T("autoscale_xdata"), autoscale_xdata },	// 21
	{ _T("autoscale_erase"), autoscale_erase },	// 22 
	{ _T("Make_Clayer"), Make_Clayer }			// 23
};


//-- by iknow... 2004.12.13 --//	refactoring...
static app_tab5 exfun5[] = 
{
	{ _T("MSGTable"), _MSGTable },			// 30
	{ _T("col_numtostr"), col_numtostr_ },	// 31
	{ _T("PathSeek"), PathSeek }            // 32
};

/*
static app_tab6 exfun6[] = 
{
	{ "LIB", LIB },						// 40
};
*/ // blocked by lado

static app_tab7 exfun7[] = 
{
	{ _T("bkin"), bkin },					// 50
};

static app_tab8 exfun8[] = 
{
	{ _T("get_layer"), get_layer },			// 60
};
// end ----------------------------------------------------------/
/*
// User function definitions...
//
// Draw Commands ------------------------------------------------
void DOD_Main _((void));			// Openning
void WID_Main _((void));

void WALL_Main _((void));	// Wall	
void WRUN _((void));
void WSET _((void));
void WFD _((void));
void WPD _((void));
void WCL _((void));
void WPL _((void));
void WBD _((void));
void WLD _((void));
void WOD _((void));
void WCD _((void));
void WUD _((void));

void COD_Main _((void));		
void FOD_Main _((void));
void DRS_Main _((void));
void PAD_Main _((void));
void ELD_Main _((void));
void HAD_Main _((void));
void WHD_Main _((void));
void STD_Main _((void));
void GWD _((void));
void ULD _((void));
void BCN(void);
void TSD_Main _((void));
void SMD_Main _((void));
void MDD_Main(void);
void iod_start();
void rct();
void hld();

// Setting Commands ---------------------------------------------
void LMA_Main _((void));
void DMA_Main _((void));
void SMA_Main _((void));

void DDSTART _((void));
void CADP__LOCK_Main();

// Modify Commands ----------------------------------------------
void wmod _((void));		// Wall
void WCM _((void));			
void wct _((void));
void wtt _((void));
void WNT _((void));
void wcp _((void));

void DWD(void);				// Openning
void DWM(void);
void WOT_Main _((void));

void CLF _((void));			// CenterLine
void CLE();	

void tsc _((void));			// Scale Change
void dsc_Main _((void));	

void MOD _((void));
void RET_Main _((void));


// Dimension & Text Commands ------------------------------------
void DID_Main _((void));	// DD , Dimension
void PD_Main _((void));
void WD_Main _((void));
void ED_Main _((void));
void SD_Main _((void));
void LD_Main _((void));
void LTL_Main _((void));
void LED _((void));
void LTD_Main _((void));
void TL_Main _((void));
void BDD _((void));
void BUB_Main _((void));

void DIU_Main _((void));	//by merlin
void OD _((void));

// Tools & Library Commands -------------------------------------
void lof();					// Layer
void lon();
void lt();
void lf();
void ls();

// int SID _((void));	// 왜 redifinition 에러가 나는 지 모르겠음.
void RotateRef();
void FONT(void);
void plm_start();
void hot_Main _((void));
void UPD _((void));
void DCT _((void));
void BMT_Main _((void));
void asd _((void));	
void ume() ;
void BME();
void ii_start(void);

void LM_Main _((void));		// Library	
void LIB_Main _((void));	
void SID_Main _((void));	

void VersionInfo();			// Product info
*/ // blocked by lado
#endif _ADS_FUNC_H_