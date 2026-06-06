#ifndef __SITEDRAW_H_INCLUDED
#define __SITEDRAW_H_INCLUDED

#define  ENTITY_TYPE     0

#define  ENT_3DFACE      1
#define  ENT_ATTDEF      2
#define  ENT_ATTRIB      3
#define  ENT_ARC         4
#define  ENT_CIRCLE      5
#define  ENT_DIMENSION   6
#define  ENT_INSERT      7
#define  ENT_LINE        8
#define  ENT_POINT       9
#define  ENT_POLYLINE   10
#define  ENT_SEQEND     11
#define  ENT_SHAPE      12
#define  ENT_SOLID      13
#define  ENT_TEXT       14
#define  ENT_TRACE      15
#define  ENT_VERTEX     16
#define  ENT_VIEWPORT   17
#define  ENT_LWPOLYLINE 18

#define  OS_NONE     0
#define  OS_END      1
#define  OS_MID      2
#define  OS_CEN      4
#define  OS_NODE     8
#define  OS_QUA     16
#define  OS_INT     32
#define  OS_INS     64
#define  OS_PER    128
#define  OS_TAN    256
#define  OS_NEA    512
#define  OS_QUICK 1024

#define ERROR_LIMIT 0.0001

#define CROUND(a)    ((a>0)? floor(a+0.5): ceil(a-0.5))

//-- by ryu... 2008.3.14 --//
#define CROUNDN(a,n) ((a>0) ? RoundUp(a, n) : RoundDn(a, n))
////-- by iknow... 2006.5.9 --//
//#define CROUNDN(a,n) (ROUND(a*pow((double)10,n))/pow((double)10,n))
//#define CROUNDN(a,n) (CROUND(a*pow(10,n))/pow(10,n))

#define NSIDE   0
#define LSIDE   1
#define RSIDE   2

#define PTM(py)  ( 3.305778512*py )
#define MTP(m2)  ( 0.302500605*m2 )
#define MTJ(m)   ( 3.300330033*m  )
#define JTM(j)   ( 0.303*j )

typedef struct{
   ads_point pt;
   short flag;
} SITE_PT;

typedef struct{
   double base;
   double height;
   double area;
   int    shape; //--> ryu code 2008-1-3 : 모양을 결정하기위한 변수 추가
} CAL_DATA;

typedef struct{	
   double height;
   double width;
   short  digit;
   double len1;
   double len2;
   double len3;
   ads_point cpt1;
   ads_point cpt2;
   ads_point cpt3;
   ads_point cpt4;
} TBL_DATA;

CAL_DATA siteAREA[200];
short siteANUM=0;
ads_name siteENT,siteOBJ;
ads_point siteIPT;

void SiteDrawRun(void);

void   SITE_SiteDraw(void); 
short  SITE_IntPoint(SITE_PT *pa,short *num,short mode);
short  SITE_SelObject(SITE_PT *pa,short *num,short mode);
short  SITE_GetVertex(ads_point *spt,ads_point *ept,long en,SITE_PT *pa,short *n);
short  SITE_CheckVertex(SITE_PT *pa,short num);
void   SITE_DivideArea(SITE_PT *pta,short num,short mode);
void   SITE_GetOutAngle(SITE_PT *pa,short num,short *out);
short  SITE_CheckCross(SITE_PT *pa,short num,short s,short e);
void   SITE_GetTriArea(ads_point ap,ads_point bp,ads_point cp,short flag,short mode);
double SITE_GetAngle(ads_point ap,ads_point bp,ads_point cp);
void   SITE_CalArea(ads_point ap,ads_point p,ads_point bp,short mode);
void   SITE_CalRectangleArea(ads_point p1,ads_point p2,ads_point p3,ads_point p4);
double SITE_GetSum(void);
void   SITE_DrawTable(void);
void   SITE_GetTableData(ads_point spt,TBL_DATA *table);
void   SITE_DisTable(TBL_DATA table,short n);
void   SITE_DrawResult(TBL_DATA table,short s,short e);
void   SITE_AreaSum(TBL_DATA table,short n);
short  SITE_GetDigit(short a);
double SITE_GetTotal(void);
short  SITE_CompPoint(ads_point p1,ads_point p2);

void StrFtos(double value,short ndigit,TCHAR *str);  

BOOL VarOsMode(short mode);
BOOL VarSetReal(TCHAR *sym,ads_real r);  
BOOL VarSetPoint(TCHAR *sym,ads_point pt);  
BOOL VarSetShort(TCHAR *sym,short s);  
BOOL VarSetString(TCHAR *sym,TCHAR *str);  
BOOL VarSetLong(TCHAR *sym,long l);  
BOOL VarSetName(TCHAR *sym,ads_name name);  

short EntGetType(struct resbuf *rb);
short getcode(TCHAR *str);  

short GeoCheckSide(ads_point spt,ads_point ept,ads_point pt);
BOOL GeoOneLine(ads_point p1,ads_point p2,ads_point p3);

#endif // __SITEDRAW_H_INCLUDED