#ifndef __RG_DEFINE_H__
#define __RG_DEFINE_H__

#define rg_LockEnable() acDocManager->lockDocument(acDocManager->document(acdbHostApplicationServices()->workingDatabase()))
#define rg_LockDisable() acDocManager->unlockDocument(acDocManager->document(acdbHostApplicationServices()->workingDatabase()))

#define M_PI 3.14159265358979323384626433832795
#define	DTR(angle)	(M_PI * (angle) / 180.0)
#define	RTD(theta)	(180.0 * (theta) / M_PI)
#define __Abs(val)  (((val) > 0 ) ? (val) : -(val))
#define __isEqual(a, b, tol) (__Abs(a-b)<tol)
#define __isRange(p,a,b) (p > __min(a,b) && p < __max(a,b))
#define __isRangeGap(p,a,b,g) (p > __min(a,b)-g && p < __max(a,b)+g)
#define ENTS(array) (sizeof(array)/sizeof(array[0]))

#define ROUND(a)    ((a>0)? floor(a+0.5): ceil(a-0.5))
#define ROUNDN(a,n) (n ? ROUND(a*pow((double)10,(double)n))/pow((double)10,(double)n) : ROUND(a))		// 0.57 -> 0.6  소수점 반올림
#define FLOORN(a,n) (n ? ROUND(a/pow((double)10,(double)n))*pow((double)10,(double)n) : ROUND(a))		// (12345.78,2) -> 12300.0

#define ENTS(array) (sizeof(array)/sizeof(array[0]))
#define _CLEAR_LIST_ while(GetCount()) { delete RemoveHead(); }

#define Spoint(pt, x, y, z)  pt[X] = (x);  pt[Y] = (y);  pt[Z] = (z)
#define Cpoint(d, s)   d[X] = s[X];  d[Y] = s[Y];  d[Z] = s[Z]
#define Gpoint(p, a)   p.x = a.m_x;  p.y = a.m_y;  p.z = a.m_z
#define Upoint(p, a)   p[X] = a.m_x;  p[Y] = a.m_y;  p[Z] = a.m_z
#define Apoint(a, p)   p[X] = a.x;    p[Y] = a.y;    p[Z] = m_z

#define	CpointArray(ptArr, apt) {	AcGePoint3d pt; \
									long CNT = apt.Length(); \
									for (long in=0; in<CNT; in++){ \
										Gpoint(pt, apt[in]); \
										ptArr.append(pt); \
									} \
								}

#define InvalidAdsName(nam) (nam[0] < 0 && nam[1] < 0)

#define ENT_TYPE -1
#define PNT_TYPE 1
#define LIN_TYPE 2
#define ARC_TYPE 3
#define CIR_TYPE 4
#define PLN_TYPE 5    // POLYLINE
#define PLW_TYPE 6    // LWPOLYLINE
#define SPL_TYPE 7
#define TXT_TYPE 8
#define BLK_TYPE 9
#define HAT_TYPE 10 
#define GRP_TYPE 11

#define GEO_TYPE 100   // 1,2,3,4,5,6

#define CURRENT		   -1
#define BLACK			0
#define RED				1
#define YELLOW			2
#define GREEN			3
#define CYAN			4
#define BLUE			5
#define MAGENTA			6
#define WHITE			7

typedef struct
{
	double	rtxsz;
	double	angle;
	double	vscale;
	BOOL	underline;
	BOOL	bold;
	CFont	*font;
	int		iExtData;
} RFONTS;

//---- Dimension Style
typedef struct  
{
	CString	sName;		// style명
	int		color;		// 색상
	int		colorT;		// 문자색상
	CString	sBlock;     // 화살블럭(DOT)
	CString sStyle;		// Text Style
	double	scale;		// 축척

	double	rTxsz;		// 문자크기
	double	rArowSz;	// 화살크기
	double	rTxtDist;	// 문자띄움
	int		iTxtJust;	// 문자 justify
	BOOL	bTxtRotate;	// 문자 Aligns
	BOOL	bExtLine;	// 보조선 작도여부
	double	rEXE;		// 보조선 뻗음길이
	double	rEXO;		// 보조선 간격띄움
	int		ndigit;		// 소수점
	int		iExtData;
} RDIM_STYLE;

typedef struct
{
	CString	sName;
	CString descName;
	short	color;
	CString	linetype;
	BOOL	bDisplay;
	BOOL	bFrozen;
	BOOL	bLock;
	BOOL	bPrint;
	CString	LineWeight;
	int		type;
	int		iExtData;
} RLAYER;

typedef struct
{
	CString sName;
	CString sDescription;
} RLINE_TYPE;

typedef struct
{
	CString  sName;
	CString	 engFont;
	CString	 korFont;
	double	 txsz;
	double   txWidth;	
	BOOL	 bBold;
	BOOL	 bItalic;
	BOOL	 bUnderLine;
	BOOL	 bStrikeOut;
	int		 type;
	double	 scale;
	int		 iExtData;
} RTXT_STYLE;		

#endif