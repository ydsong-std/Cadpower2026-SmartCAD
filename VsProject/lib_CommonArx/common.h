// This is Common library file for all AutoCAD release
//
//	by dochi 98. 7. 15

#ifndef _COMMON_H
#define _COMMON_H 


//					// Move to CpMacro.h
//
//
//
//// dochi's define
////
//#define RTD(x) ((x * 180.0) / 3.14159265358979323846)
//#define DTR(x) (3.14159265358979323846 * (x / 180.0))
//#define POINT_INIT(pt) (pt[X]=pt[Y]=pt[Z]=0.0)
//
//// imported from 81.h
//#define CANCEL 99
//#define Cpoint(d,s) d[0] = s[0]; d[1] = s[1]; d[2] = s[2];
//#define Cname(d, s) d[0] = s[0]; d[1] = s[1];
//#define max(a,b)    (((a) > (b)) ? (a) : (b))
//#ifndef BLACK
// #define BLACK     0
// #define RED       1
// #define YELLOW    2
// #define GREEN     3
// #define CYAN      4
// #define BLUE      5
// #define MAGENTA   6
// #define WHITE     7
// #define BYBLOCK 255
// #define BYLAYER 256
//#endif
//#define ENTTYPE_GC    0
//#define LAYERNAME_GC  8
//#define STARTPTS_GC  10
//#define OTHERPTS_GC  11
//#define COLORNUM_GC  62
//#define FiniteLine 1
//#define MAXKEY 38
//#define SLD_NUM  50
//#define LTNAME_GC     6
//#define FPTVALUE_GC  40
//
////------------------------------------------imported from 81.h
//
//#define Boolean int
//#define kTrue 1 
//#define kFalse 0
//#define Ads_Name(d,s) d[0] = s[0]; d[1] = s[1]
//
////------------------------------------------imported from 82.h
//
//#define PI  3.14159265358979323846
//#define ON  1
//#define OFF 0
//#define NONE      0
//#define OUTSIDE   1
//#define INSIDE    2
//#define BOTH      3
//
//#define METHOD_1   1
//#define METHOD_2   2
//#define METHOD_3   3
//#define METHOD_4   4
//#define METHOD_5   5
//#define METHOD_6   6
//
////#define NULL 0
////----- User Defined Functione prototype definition -----//
//// A list of HASP services //
//  
//  #define   RTSTR_S  5005   //  = RTSTR(SHORT)
//  #define   RTSTR_R  5005   //  = RTSTR(REAL)
//   #define   com_STRtmp()    char s1[20]="\0",s2[20]="\0",s3[30]="\0",s4[30]="\0", s5[30]="\0", s6[30]="\0"
//   #define   com_strcvt(iv1,iv2,iv3,fv1,fv2,fv3)  itoa((int)iv1,s1,10), \
//                                                  itoa((int)iv2,s2,10), \
//												  itoa((int)iv3,s3,10), \
//				                                  gcvt((float)fv1,25,s4), \
//    									          gcvt((float)fv2,25,s5), \
//											      gcvt((float)fv3,25,s6)
//
//#define   com_rtstart(iv1,iv2,iv3,fv1,fv2,fv3) { com_STRtmp();\
//                                                 com_strcvt(iv1,iv2,iv3,fv1,fv2,fv3)
//#define   com_rtsend()   }
//#define   com_STRend()   }
//////......


//
//void layersearch();           //--- R14 BY HAN	// out of use.
//void StyleSearch();           //--- R14 BY HAN	// SymDraw1 ???
//
//void layer_setting(struct WallDataList *);		// Cp90Hatch
//
//char * _MSGTable (short code);



//-- by iknow... 2006.4.17 --//
#include "adsdlg.h"



/*---- Function Prototype Definition -----*/
void cpads_init (void);
void cpads_reco (void);


void c_sld_image (ads_hdlg HDLG, TCHAR *SLD_KEY, TCHAR *SLD_NAME);
struct resbuf *assoc (struct resbuf *rchain, short gcode);

//-- by iknow... 2006.8.9 --//
struct resbuf *lastrb (struct resbuf *rb);

//  autoscale_xdata ???
//void sline_draw (ads_point spt, ads_point ept);	// move to dimension


//-- by iknow... 2006.8.9 --//
int point_cmp (ads_point pt1, ads_point pt2);

//int autoscale_xdata (char *asc_str);
//int autoscale_erase (char *asc_str);



#define LAYER_CODE_XML_NAME		_T("layercode.dat")
#define INFO_CODE_XML_NAME		_T("infocode.xml")
#define DWG_CODE_XML_NAME		_T("dwgcode.dat")
#define STD_DWT_FILE_NAME		_T("standard.dwt")



//////////////////////////////////////////////////////////////////////////
//-- by iknow... 2006.12.7 --// 표준화 폴더 관련...

CString GetCurrentProjectName();
void SetCurrentProjectName(LPCTSTR lpszProject);

CString GetCurrentWorkPath();
void SetCurrentWorkPath(LPCTSTR lpszPath);

CString GetProjectRootPath();
CString GetCurrentProjectPath();

//////////////////////////////////////////////////////////////////////////
//-- by iknow... 2007.1.16 --// 주택공사 레이어 코드 체계..
BOOL	ChLayerMakeProcess();
bool	ChLayerInfo(LPCTSTR lpszLayer, int& nColor, LPTSTR lpszLineType = NULL, LPTSTR lpszTitle = NULL);
int		ChLayerColor(LPCTSTR lpszLayer);
bool	ChSetLayer(LPCTSTR lpszLayer, BOOL bMakeCurrent = FALSE);

// 선택 Entity가 벽체인지..(마감선 포함)
bool	ChIsWalLayer(AcDbObjectId objId);
bool	ChIsWalLayer(ads_name ename);

// 선택 Entity가 마감선인지..
bool	ChIsFinLayer(AcDbObjectId objId);
bool	ChIsFinLayer(ads_name ename);

// 선택 Entity가 중심선인지..
bool	ChIsCenLayer(AcDbObjectId objId);
bool	ChIsCenLayer(ads_name ename);

// 벽, 창, 문 레이어 구하기..
bool	GetWalWinDorLayer(CStringArray& rArr);

// 벽체 선 구하기..
bool	GetWalLayer(CStringArray& rArr);

// 선택 Entity가 창, 문 선인지..
//bool	ChIsWidLayer(AcDbObjectId objId);
//bool	ChIsWidLayer(ads_name ename);




//////////////////////////////////////////////////////////////////////////
//-- by iknow... 2006.12.6 --// Korean Express 레이어 코드 체계..

//-- by iknow... 2006.4.18 --// 레이어 코드 섹션별 리스트를 위한 파라미터용.
typedef enum CHK_SECTION_MODE
{
	CHK_SECTION_CURRENT	=	0x1,	// 현재 설정된 레벨의 항목...
	CHK_SECTION_SUB		=	0x2,	// 하위 항목 리턴...
	CHK_SECTION_ALL		=	0x4,	// 하위 + 설정 항목..

	CHK_SECTION_EXCEPT_CNTL = 0x10,	// 중심선 제외..
	CHK_SECTION_EXCEPT_FINL = 0x20,	// 마감선 제외..
};

//-- by iknow... 2006.4.18 --//		객체가 분류에 속해 있는지 여부 리턴..
BOOL CheckEntity(LPCTSTR lpszSectionCode, UINT unMode, AcDbObjectId objId);
BOOL CheckEntity(LPCTSTR lpszSectionCode, UINT unMode, ads_name ename);
bool CheckEntity(LPCTSTR lpszCode, AcDbObjectId objId);		//  객체가 해당 코드레이어에 해당하는지 여부 리턴..
bool CheckEntity(LPCTSTR lpszCode, ads_name ename);

//-- by iknow... 2006.4.14 --//		섹션의 분류 리스트 얻기..
bool CheckLayer(LPCTSTR lpszSectionCode, UINT unMode, CStringArray& rCodeArray);
bool CheckLayer(LPCTSTR lpszSectionCode, UINT unMode, CStringArray& rCodeArray, CStringArray& rLayerArray);
bool CheckLayer(LPCTSTR lpszCode, LPTSTR lpszLayer, BOOL bUseCodeMap = FALSE);	// 레이어 이름 받아오기..

// 파라미터 추가..레이어 매핑 데이터 사용여부, 현재레이어로 설정여부, 레이어 이름 획득 여부...
bool SetLayer(LPCTSTR lpszCode, BOOL bUseCodeMap = FALSE, BOOL bMakeCurrent = FALSE, LPTSTR lpszLayer = NULL);

//-- by iknow... 2006.10.17 --//
bool CheckLayerInfo(LPCTSTR lpszCode, LPTSTR lpszLayer, int& nColor, LPTSTR lpszLineType, LPTSTR lpszTitle, LPTSTR lpszDesc, BOOL bUseCodeMap = FALSE);
//-- by iknow... 2006.7.27 --// 
bool CheckLayerTitle(LPCTSTR lpszCode, LPTSTR lpszTitle, BOOL bUseCodeMap = FALSE, LPTSTR lpszLayer = NULL);
//-- by iknow... 2006.1.25 --//
bool CheckLayerColor(LPCTSTR lpszCode, int& rnClr, BOOL bUseCodeMap = FALSE, LPTSTR lpszLayer = NULL);


BOOL LayerMakeProcess(void);	//-- by iknow... 2006.4.11 --//

//////////////////////////////////////////////////////////////////////////
//-- by iknow... 2006.12.6 --// 기존 캐드파워 레이어 코드 체계..
bool Check_Layer_Color(const TCHAR *s_code, int& rnClr);
bool Check_Layer(LPCTSTR lpszCode, LPTSTR lpszLayer = NULL);
//int Search_Clayer (char *layname);

bool setlayer(const TCHAR *s_code, TCHAR *layername = NULL);
//char *setlayer (char *s_code);

int LayerProcess (void);


////////////////////////////////////////////////////////////////////////
//-- by iknow... 2006.12.6 --// 공통 레이어 함수...
int Make_Clayer (TCHAR *layname);

//-- by iknow... 2006.8.10 --// 엔티티 레이어 이름 얻기
bool GetLayerName(AcDbObjectId objId, LPTSTR szLayer);
bool GetLayerName(ads_name ename, LPTSTR szLayer);

//-- by iknow... 2006.4.10 --// 레이어 생성함수...
Acad::ErrorStatus CreateLayer(LPCTSTR lpszLayer, LPCTSTR lpszLinetype, int nColor, BOOL bUpdateIfExist = TRUE);


void col_settile (ads_hdlg colhdlg, short s_col, TCHAR *k_col, TCHAR *t_col);
TCHAR *col_numtostr (short ns_col);
int col_strtonum (TCHAR *ss_col);

//void currentImage (ads_hdlg HDLG, char *ACT_NAME, int TIF);	// move to Cp90Hatch
//void dimheadset (ads_hdlg HDLG, char *k_style);		// move to Cp90Draw1

//ads_real DTR1 (ads_real a);
//ads_real RTD1 (ads_real a);

//extern void bkin (char bdir[20], char bname[50], int flag, char lcode[20]);	// move to Cp90Main

//int igetsym  (char *lvar);		// out of use.
//ads_real rgetsym  (char *lvar);
//char *sgetsym (char *lvar);

void set_color (short set_color);

void get_layer (TCHAR *Type, TCHAR *Name, TCHAR *DCL);

//Boolean get_layer_for_LON(char *Type, char *Name, char *DCL, int ltORlf);	// out of use.

void GetLayerSort (void);
void GetLayerInit (ads_hdlg InitHdlg, TCHAR *Name);
void GetLayerActionTile (ads_hdlg ActionHdlg);
void CALLB GetLayerList (ads_callback_packet *cpkt);
void CALLB GetLayerName (ads_callback_packet *cpkt);

//void CALLB done_dialog (ads_callback_packet *cpkt);			// out of use.
/*
void set_var_int (char *var, int value);
void set_var_real (char *var, ads_real value);
void set_var_char (char *var, char *value);
inline void CmdEchoOnOff(int value)	{ set_var_int("CMDECHO", value); }
inline void BlipModeOnOff(int value)	{ set_var_int("BLIPMODE", value); }
inline void PickBoxSet(int value)		{ set_var_int("PICKBOX", value); }
inline void OsModeSet(int value)		{ set_var_int("OSMODE", value); }
*/
//void Cadp_Box(char *, struct resbuf *);				// out of use.
//char *ads_substr (char *string, int location, int length);


//-- by iknow... 2006.5.23 --// data 파일 관련은 아스키로 유지...
char *str_ltrim(char *s);			
char *str_rtrim(char *s);
char *str_trim(char *s);


TCHAR *ComStrTrim(TCHAR *s);
TCHAR *ComStrLTrim(TCHAR *s);
TCHAR *ComStrRTrim(TCHAR *s);


int acolordlg(int a_col);
//int WOT();
//void sel_ename(ads_name bename);		// move to Cp90Draw1.
//int cadp_help(char *cmd_name,short sld_exist);	// out of use.
//void set_help_list(ads_hdlg hdlg,char *cmd_name);
//static void CALLB help_next(ads_callback_packet *cpkt);
//static void CALLB help_previous(ads_callback_packet *cpkt);
//char* DCT_ad_comma_ins(char*, char*);
//char* DCT_ad_comma_ins_pt(ads_point, ads_point, char sym);


void SearchDCLPath (const TCHAR* NAME, TCHAR* str);
//char *SearchDCLPath (char *NAME);

/*------------------------------------------------------------------------------*/
/* 				New Commom Function      96.6.5    By Park Chong Suk			*/
/*------------------------------------------------------------------------------*/

//char* Get_Current_LayerName(void);	 	// out of use.
//char* Check_Layer(char *s_code); 		// bool	Check_Layer(const char *s_code, char *layername = NULL);

//int Get_Layer_Color(char* lname, int* recolor);	// out of use.

BOOL get_layer_plus(TCHAR *Type, TCHAR *Name, TCHAR *DCL);

void CALLB dlg_OK(ads_callback_packet *cpkt);
void CALLB dlg_CANCEL(ads_callback_packet *cpkt);


// WALL
//				// move to Cp90Hatch
//void init_data();		
//int STR_CHECK (char *CheckString);
//int whd_dcl(int dclid);
//struct SelectGroup *LastSelectGroup (struct SelectGroup *HEAD);
//void Hatch_Process(int type);
//void Hatch_Drawing(ads_real ang, int scale, ads_point pt);
//void Hatch_Point();
// 
//void Check_Layer_Name(char *s_code);
//void UserWall_Setting();
//
//void CALLB whd_type(ads_callback_packet *cpkt);
//int wmod_unbreak_wall_check(ads_name entname);


//int  IntersPoint();		// Modified by Merlin
int IntersPoint(ads_point, ads_point, ads_point, ads_point, int, ads_point);

/*----------------------------------------------------------------------------*/
//					// move to set_var_int	
//void CmdEchoOnOff(int value);
//void BlipModeOnOff(int value);
//void PickBoxSet(int value);
//void OsModeSet(int osModeValue);

//int re_dif();				// move to Cp90Util.

short _ROUND(double a);

//				// out of use.
//int CADP_LOCK (void);
//extern char *ad_comma_ins(ads_point pt1, ads_point pt2);
//
//int Check_Integer(char *str);
//int Check_Real(char *str);
//
//void str_cpy(char *str,char data[]);

short ROUND(double a);

// rct
//int ftn_ap_compare(ads_point ap_first, ads_point ap_second) ;

//int PolyList(ads_name);	// out of use.
//struct resbuf *resbufList;   //--- use by Polylist		// modofied by merlin

//void InsertDIMDOT();		// out of use.
//int CADP__LOCK();


//void perpendicular(ads_point spt, ads_point ept, ads_point& rpt);

/*
// added by merlin
//
Acad::ErrorStatus CreateNewLayer(char*, char*, char*);
Acad::ErrorStatus ThawLayer(char*);
AcDbObjectId SetCurrentLayer(char*);
Acad::ErrorStatus ChgLayerColor(char*);
Acad::ErrorStatus ChgLayerLinetype(char*);
*/

/////////////////////////DRAG//////////////////////////////
#define NORMAL_CURSOR  0
#define NO_CROSSHAIR   1
#define SELECT_CURSOR  2

#define DRAG_MOVE     1
#define DRAG_SCALE    2
#define DRAG_ROTATEX  3
#define DRAG_ROTATEY  4
#define DRAG_ROTATEZ  5

extern ads_point __basept;
extern ads_point __nextpt;
extern ads_matrix __matrix;

int ComUtilDrag(ads_name ssname,int cursor,int mode);
void LayerOFF(TCHAR *LayerName);
void LayerON(TCHAR *LayerName);


// commonvar.h에 정의된 변수들..

#define SLD_NUM  50

extern TCHAR sld_NAME[SLD_NUM][_MAX_PATH];
extern TCHAR sld_TEXT[SLD_NUM][_MAX_PATH];

extern short sld_NUM;

extern TCHAR MsgBUF[80];	// Message
extern struct resbuf AcadVer;	// AutoCAD Version

extern int dclID;
extern ads_hdlg hdlg;

struct DIM_STYLE {			
       TCHAR _STYLE_LIST[32];
       struct DIM_STYLE *next;
};
extern struct DIM_STYLE *DIM_HEAD;

extern int GetLayerPos;	
extern TCHAR mValue[500];

struct GetLayerTable {
   TCHAR List[100];
};
extern struct GetLayerTable CommonTable[3000];

struct LINETYPE {
    TCHAR Line[9];
    struct LINETYPE *next;
};
extern struct LINETYPE *LineTypeHead;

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
					 cu_se2,    // Current DIMDLI
					 cu_dunit;		// dimunit


//////////////////////////////////////////////////////////////////////////

BOOL acprIsLT();

bool isModuleLoaded(const TCHAR* str);

CStringW getMACAddress();
CStringW getIPAddress();
CStringA CheckLicenseByServer();

#endif  /* !_COMMON_H */



