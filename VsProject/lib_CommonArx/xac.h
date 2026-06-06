#ifndef _XAC_H_
#define _XAC_H_

#include <aced.h>
#include <adsdef.h>
#include <ads.h>
#include <adslib.h>
#include <adsdlg.h>
#include <dbents.h>
#include <dbsymtb.h>
#include <gearc3d.h>
#include <gelnsg3d.h>
#include <geassign.h>
#include <gevptar.h>
#include <dbelipse.h>
#include <geell3d.h>
#include <dbspline.h>
#include <dbhatch.h>
#include <dbpl.h>
#include <gemat3d.h>

#ifndef BYBLOCK
#define BYBLOCK			0
#endif

#ifndef BYLAYER
#define BYLAYER			256
#endif

#define XPI				3.141592653589793238462643383279502884197169399375105820974944
#define XDTR(d)			(XPI/180.0)*d
#define XRTD(r)			(180.0/XPI)*r
#define XPTM(py)		( 3.305778512*py )   // 평 -> m2
#define XMTP(m2)		( 0.302500605*m2 )   // m2 -> 평
#define XMMTM(mm2)		( mm2/1000000.0 )    // mm2-> m2
#define XMTMM(m2)		( m2*1000000.0 )     // m2 -> 1000000

#define	XMTA(m2)		( m2*0.01 )			 // m2 -> 아르
#define XMTHA(m2)		( m2*0.0001 )		 // m2 -> 헥타아르
#define XMTAC(m2)		( m2*0.000247 )		 // m2 -> 에이커
#define XATM(a)			( a/0.01 )		     // 아르 -> m2
#define XHATM(ha)		( ha/0.0001 )		 // 헥타아르 -> m2
#define XACTM(ac)		( ac/0.000247 )		 // 에이커 -> m2

#define XAC_UNKNOWN	   -1
#define XAC_POINT		0
#define	XAC_LINE		1
#define	XAC_CIRCLE		2
#define	XAC_ARC			3
#define	XAC_POLYLINE	4
#define	XAC_2DPOLYLINE	5
#define	XAC_3DPOLYLINE	6
#define	XAC_SPLINE		7
#define	XAC_HATCH		8
#define XAC_TEXT		9
#define XAC_DIMENSION	10
#define XAC_BLOCK		11
#define XAC_IMAGE		12
#define XAC_SOLID       13	// 2007.3.13 hana
#define XAC_MTEXT       14	// 2007.3.13 hana

#define XAC_RIGHT_SIDE	1
#define XAC_LEFT_SIDE	2
#define XAC_ON_SIDE		3

#define XAC_OS_NONE     0
#define XAC_OS_END      1
#define XAC_OS_MID      2
#define XAC_OS_CEN      4
#define XAC_OS_NODE     8
#define XAC_OS_QUA     16
#define XAC_OS_INT     32
#define XAC_OS_INS     64
#define XAC_OS_PER    128
#define XAC_OS_TAN    256
#define XAC_OS_NEA    512
#define XAC_OS_QUICK 1024


#define xacIsLine(pEnt)			AcDbLine::cast(pEnt)!=NULL
#define xacIsCircle(pEnt)		AcDbCircle::cast(pEnt)!=NULL
#define xacIsArc(pEnt)			AcDbArc::cast(pEnt)!=NULL

typedef struct resbuf	Resbuf;
//#define xacIsPolyline(pEnt)		(AcDb2dPolyline::cast(pEnt)!=NULL || AcDb3dPolyline::cast(pEnt)!=NULL)

void			xacPrintf(const TCHAR* str,BOOL bReturn=FALSE);
int				xacGetCorner(AcGePoint3d& pF, TCHAR* pMessage, AcGePoint3d& pT);
int				xacGetPoint(AcGePoint3d& pF, TCHAR* pMessage, AcGePoint3d& pT);
int				xacGetPoint(AcGePoint3d& pF, TCHAR* pMessage, TCHAR* initStr,AcGePoint3d& pT,TCHAR* kwd);
int				xacGetPoint(TCHAR* pMessage, AcGePoint3d& pT);
BOOL			xacSelectEntList(const TCHAR* msg,AcDbObjectIdArray& eidArr);
AcDbEntity*		xacSelectEntity(const TCHAR* message,AcGePoint3d& pt);
AcDbEntity*		xacSelectEntity(const TCHAR* message);
BOOL			xacSelectEntity(const TCHAR* message,AcDbObjectId& eId,AcGePoint3d& pt);
BOOL			xacSelectEntity(const TCHAR* message,AcDbObjectId& eId);
BOOL			xacSelectEntity(const TCHAR* message,AcDbObjectId& eId,AcGePoint3d& pt,short& ret);

void			xacSetEntProp(CString layerName,int color,CString ltypeName=_T("CONTINUOUS"));
void			xacSetLayer(CString layerName);
void			xacSetColor(int color);
void			xacSetLinetype(CString ltypeName);
void			xacSetTextStyle(CString textStyle);
int				xacGetEntityType(AcDbObjectId eid);
int				xacGetEntityType(AcDbEntity* pEnt);
BOOL			xacGetTextStyleId(const TCHAR *styleName, AcDbObjectId &styleId);

void			xacCreateLayer(CString layerName,int colorIndex=7,CString ltypeName=_T("CONTINUOUS"));
AcDbObjectId	xacCreatePoint(AcGePoint3d& pt,BOOL mode);
AcDbObjectId	xacCreateLine(AcGePoint3d& startPt,AcGePoint3d& endPt,BOOL mode=FALSE);
AcDbObjectId	xacCreateCircle(AcGePoint3d& center,double radius,BOOL mode=FALSE);
AcDbObjectId	xacCreateArc(AcGePoint3d& pt1,AcGePoint3d& pt2,AcGePoint3d& pt3,BOOL mode=FALSE);
AcDbObjectId	xacCreateArc(AcGePoint3d& center,double radius,double startAngle,double endAngle,BOOL mode=FALSE);
AcDbObjectId	xacCreateEllipse(AcGeEllipArc3d els,BOOL mode=FALSE);
AcDbObjectId	xacCreateEllipse(AcGePoint3d center,double rx,double ry,double ang,BOOL mode=FALSE);
AcDbObjectId	xacCreatePolyline(AcGeVoidPointerArray& vertexArray,BOOL mode=FALSE,BOOL closed=FALSE);
AcDbObjectId	xacCreatePolyline(AcGePoint3dArray& ptArr,BOOL mode=FALSE,BOOL closed=FALSE);
AcDbObjectId	xacCreatePolyline(AcGePoint3dArray& ptArr,AcGeDoubleArray* da,BOOL mode=FALSE,BOOL closed=FALSE);
AcDbObjectId	xacCreateText(AcGePoint3d& ipt,const TCHAR* text,double height,double ang=0.0,BOOL mode=FALSE,AcDb::TextHorzMode hmode=AcDb::kTextLeft,AcDb::TextVertMode vmode=AcDb::kTextBottom);
void			xacDrawArrow(AcGePoint3d pt,double dang,double size,double iang,BOOL mode=FALSE);
AcDbObjectId	xacCreateSolid(AcGePoint3d pt1,AcGePoint3d pt2,AcGePoint3d pt3,BOOL mode=FALSE);
void			xacEraseEntity(AcDbObjectId entId);
int				xacGetLayerColorIndex(CString& strLayer);
int				xacGetEntityColor(AcDbObjectId eId);
int				xacGetEntityColor(AcDbEntity* pEnt);
CString			xacGetLayerFromId(AcDbObjectId& eID);
CString			xacGetLtypeFromId(AcDbObjectId& eID);
CString			xacGetLayerName(AcDbObjectId& eId);

void			xacInit();
void			xacReset();
void			xacUndoBegin(void);
void			xacUndoEnd(void);
void			xacUndoOne(void);

int				xacGetVarInt(const TCHAR* sym);
double			xacGetVarDouble(const TCHAR* sym);
void			xacSetVarInt(const TCHAR* sym,int val);
CString			xacGetVarStr(const TCHAR* sym);
void			xacSetVarStr(const TCHAR* sym,const TCHAR* val);
void			xacBackupSysVar();
void			xacRestoreSysVar();

void			xacPolar(const AcGePoint3d& pt,double angle,double dist,AcGePoint3d& rpt);
void			xacPolar(const AcGePoint3d& spt,const AcGePoint3d& ept,double dist,AcGePoint3d& rpt);
void			xacDelta(AcGePoint3d& bpt,double ang,double dx,double dy,AcGePoint3d& rpt);
void			xacDelta(AcGePoint3d& bpt,double hang,double vang,double hdist,double vdist,AcGePoint3d& rpt);
double			xacAngle(const AcGePoint3d& pt1,const AcGePoint3d& pt2);
double			xacDistance(const AcGePoint3d& pt1,const AcGePoint3d& pt2);
int				xacInters(const AcGePoint3d& sp1,const AcGePoint3d& ep1, const AcGePoint3d& sp2,
				const AcGePoint3d& ep2,int mode,AcGePoint3d& rp);
void			xacMidPoint(const AcGePoint3d& sp,const AcGePoint3d& ep,AcGePoint3d& mp);
void			xacMidPoint(AcDbObjectId eId,AcGePoint3d& mp);
void			xacArcMidPoint(AcGePoint3d pt1,AcGePoint3d pt2,AcGePoint3d pt3,AcGePoint3d& rpt);
AcGePoint3d		xacCurveMidPoint(AcGeCurve3d& crv);
void			xacCurveMidPoint(AcGeCurve3d& crv,AcGePoint3d& rpt);
AcGePoint3d		xacCurveOnPoint(AcGeCurve3d& crv,double param);
double			xacCurveLength(AcGeCurve3d& crv);
double			xacCurveLength(AcDbCurve* pCurv);
AcGeVector3d	xacNormalVector();

void			xacPerPoint(const AcGePoint3d& sp,const AcGePoint3d& ep,const AcGePoint3d& pt, AcGePoint3d& rp);
AcGePoint3d		xacGetArcCenter(AcGePoint3d pt1,AcGePoint3d pt2,AcGePoint3d pt3);
BOOL			xacInLine(const AcGePoint3d& sp,const AcGePoint3d& ep,const AcGePoint3d& pt);
BOOL			xacOneLine(const AcGePoint3d& sp,const AcGePoint3d& ep,const AcGePoint3d& pt);
int				xacCheckSide(AcGePoint3d& spt,AcGePoint3d& ept,AcGePoint3d& pt);
double			xacGetBulge(AcGePoint3d& pt1,AcGePoint3d& pt2,AcGePoint3d& pt3);
COLORREF		xacGetLayerColor(CString& strLayer);
AcDbObjectId	xacOffsetEntity(AcDbObjectId eId,double offset,AcGePoint3d& pt);
void			xacChangeEntProp(AcDbObjectId entId, CString newLayer,int newColor=BYLAYER,CString newLtype=_T("Bylayer"));
void			xacChangeColor(AcDbObjectId entId, int newColor);
void			xacChangeLayer(AcDbObjectId entId, CString newLayer);
void			xacChangeLinetype(AcDbObjectId entId, CString newLtype);
AcDbObjectId	xacInsertBlock(const TCHAR* bname,AcGePoint3d& ipt,double xs,double ys,double rang,BOOL explode=FALSE,BOOL mode=FALSE);
void			xacXrefBlock(const TCHAR* bname,AcGePoint3d& ipt,double xs,double ys,double rang);
AcDbObjectId	xacHatch(const TCHAR* hStyle,AcDbObjectId eId,double scale,double ang,BOOL mode=FALSE);
AcDbObjectId	xacHatch(const TCHAR* hStyle,AcGePoint3d ipt,double scale,double ang,BOOL mode=FALSE);
AcDbObjectId	xacHatch(const TCHAR* hStyle,AcDbObjectIdArray idArr,double scale,double ang,BOOL mode);
AcDbObjectId	xacSolidHatch(AcGePoint3d ipt,BOOL mode=FALSE);
AcDbObjectId	xacSolidHatch(AcGePoint3dArray pa,BOOL mode=FALSE);
AcDbObjectId	xacSolidHatch(const TCHAR* hStyle,AcDbObjectId eId,BOOL mode=FALSE);
BOOL			xacIsExistLayer(CString layerName);
BOOL			xacIsExistLineType(CString szName);
BOOL			xacGetInPoint(AcGePoint3dArray& pa,AcGePoint3d& ipt);
void			xacZoomExtent();
void			xacZoomAll();
void			xacZoomPrevious();
void			xacZoomWindow(AcGePoint3d pt1,AcGePoint3d pt2);
void			xacStrFtos(double value,int ndigit,CString& str);
void			xacStrFtos(double value,CString& str);
CString			xacStrFtos(double value);
void			xacStrDelZero(CString& str);

COLORREF		xacGetAcadRGB(CString strLayer,int color);
BOOL			xacHasBlock(const TCHAR* name);
void			xacGrLine(AcGePoint3d pt1,AcGePoint3d pt2,int color);
void			xacGrPolyline(AcGePoint3dArray pa,int color,BOOL bClosed);
Resbuf*			xacAssoc(Resbuf *rchain,short code);
AcGePoint3d		xacGePoint3d(ads_point pt);
BOOL			xacGetTextBox(AcDbObjectId eId,AcGePoint3dArray& pa);
double			xacModAngle(double ang);
int				xacIsInner(AcGePoint3dArray& pa,AcGePoint3d pt);
void			xacCalBox(AcGePoint3d cpt,double dx,double dy,AcGePoint3dArray& pa);
CString			xacGetVersion();
double			xacGetVirScale();
void			xacDecreaseBox(AcGePoint3dArray& pa,double nDist);
void			xacIncreaseBox(AcGePoint3dArray& pa,double nDist);
void			xacGetBoxData(AcGePoint3d bpt,double ang,double width,double height,AcGePoint3dArray& pa);
void			xacLoadLineType(const TCHAR* ltype);
void			xacResetPointArray(AcGePoint3dArray& pa);
void			xacSetEntityVisibility(AcDbEntity* pEnt,BOOL bVisible);
void			xacSetEntityVisibility(AcDbObjectId eId,BOOL bVisible);
void			xacSetEntityVisibility(AcDbObjectIdArray idArr,BOOL bVisible);
int				xacIndexOfKeyWord(const TCHAR* keyWord, const TCHAR* initList);

#endif
