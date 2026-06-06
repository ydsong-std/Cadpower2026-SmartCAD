///////////////////////////////////////////////////////////////////////
//  IOD(Insulation, Open Mark Draw)
//  ; Header File
///////////////////////////////////////////////////////////////////////
#ifndef	_IOD_H_
#define _IOD_H_

#define Cpoint(d,s) d[0] = s[0]; d[1] = s[1]; d[2] = s[2];
// Hadez //////////////////////////////
#define PI 3.14159265358979323846
#define SCA_VAL 10

extern void Getch(void);

//extern char MsgBUF[80];	// Message

extern int dbstatus;
int SLD_Flag1=-1;
int SLD_Flag=0;// 0 if set, silde 'hline1'
		// 1 if set, silde 'hline2'
		// 2 if set, silde 'hline3'
		// 3 if set, silde 'hline4'
		// 4 if set, silde 'hline5'
		// 5 if set, silde 'hline6'


//extern struct GetLayerTable {
//   char List[32];
//}GetLayerTable;
//extern struct GetLayerTable CommonTable[50];

extern int GetLayerPos;


int RA_Flag;	// -1 is cancel
				// 0-4 is insert block
				// 6 is openMark_leftV
				// 7 is openMark_underV			
				// 8 is openMark_cross
TCHAR  RA_Layer[100] = _T("\0");  
TCHAR RA_Explode[2] = _T("0");  

TCHAR iod_Key_Name[9][5] = {_T("ins0"),_T("ins1"),_T("ins2"),_T("ins3"),_T("ins4"),_T("ins5"),_T("ins6"),_T("ins7"),_T("ins8")};  

int iod_thick = 50, scale = 50, angle = 0;

ads_real m_CurSca;
// Eun code --------------------- 98.2.2
// iod hatch pattern을 ansi37로 고정하였다.
TCHAR hatch_name[20] = _T("ANSI37");  

///////////////////////////////////////////////////////////////////
extern int Compare_Point_Empty(ads_point pt);

////////////////////////////////
void iod_start();
void insertblock(TCHAR *name , double figure); 
void box_hatch();
void openMark_cross();
void openMark_underV();
void openMark_leftV();
//[20120813]JGKANG_IOD 명령 리뉴얼을 위해 새로운 그리기 기능에 사용할 함수들을 추가함
void   IODPatternDraw(int nPattern);
void   DrawPattern1(int nOption, ads_point startPT, ads_point endPT, int nThick);
void   DrawPattern2(int nOption, ads_point startPT, ads_point endPT, int nThick);
void   DrawPattern3(int nOption, ads_point startPT, ads_point endPT, int nThick);
void   DrawPattern4(int nOption, ads_point startPT, ads_point endPT, int nThick);
void   DrawPattern5(int nOption, ads_point startPT, ads_point endPT, int nThick);
int   PatternBroker(AcDbPolyline* pLine, int vertextNum, ads_point startPT,ads_real dist, ads_real angle, ads_real dBulge, ads_point lastPT, ads_point beginPT = NULL, ads_real dLen = 0.0);
int    CalcPatternCount(double dLineLen, double nThick, double dFigure);
int    CalcPatternWidth(double dLineLen, double nThick, double dFigure);

// dcl prototype
void iod_getDCL();
static void CALLB iod_accept_CANCEL(ads_callback_packet* cpkt);
static void CALLB dcl_expande(ads_callback_packet *cpkt);
static void CALLB dcl_insertblock_0(ads_callback_packet *cpkt);
static void CALLB dcl_insertblock_1(ads_callback_packet *cpkt);
static void CALLB dcl_insertblock_2(ads_callback_packet *cpkt);
static void CALLB dcl_insertblock_3(ads_callback_packet *cpkt);
static void CALLB dcl_insertblock_4(ads_callback_packet *cpkt);
static void CALLB dcl_box_hatch(ads_callback_packet *cpkt);
static void CALLB dcl_openMark_leftV(ads_callback_packet *cpkt);
static void CALLB dcl_openMark_underV(ads_callback_packet *cpkt);
static void CALLB dcl_openMark_cross(ads_callback_packet *cpkt);
static void CALLB iod_dcl_getLayer(ads_callback_packet* cpkt);
//void c_sld_image(ads_hdlg HDLG, char *SLD_KEY, char *SLD_NAME); // blocked by lado  // 2007.1 x64 Migration

#define NOSIDE	1
#define LSIDE	2
#define RSIDE	3

#define ERROR_LIMIT	0.0001

short ComCheckSide(ads_point spt,ads_point ept,ads_point bpt);
short ComOneLine(ads_point pt1,ads_point pt2,ads_point pt3);

#endif //_IOD_H_
