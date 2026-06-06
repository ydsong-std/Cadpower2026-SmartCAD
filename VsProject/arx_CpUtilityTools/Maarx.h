#ifndef MANIA_ACDB_UTIL_H
#define MANIA_ACDB_UTIL_H

//
// UTIL.H
//
// -DATE
// 06/07/00
//
//
// -DESCRIPTION: 
// Made By MANIA
//
// 현재는 명령이 많이 만들어 지지 않아서 maarx에 모든 명령을 모은다.
// 향후 Arx 관련 명령중 Database에 관련된 명령 위주로 구성한다.
// maAcGeUtil -- > Pointing..
// maAcSel --> Selection 
// maAcEntMake --> Entity Make
// 위와 같은 형태로 클래스화 시킬 계획이다.
//
// Database Open / Close
// Dictionary
// 
// 


#include "acgi.h"


// ADS input options

#define INP_NNULL     0x01
#define INP_NZERO     0x02
#define INP_NNEG      0x04
#define INP_NLIM      0x08
#define INP_DASH      0x20
#define INP_NZCOORD   0x40

// ADS redraw types

#define RD_DRAW       1
#define RD_ERASE      2
#define RD_HILITE     3
#define RD_UNHI       4

#define MESSAGE(x) acadErrorStatusText(x)

#define INTERNAL_STATUS_ERROR(x) \
	acrx_abort(_T("!%s@%d: %s"), _T(__FILE__), __LINE__, MESSAGE(x)) 

#define AOK(what) { Acad::ErrorStatus stat = what; \
if (stat != Acad::eOk) INTERNAL_STATUS_ERROR(stat); }


//-- by iknow... 2007.5.2 --// CpMacro.h 사용..
//#define PI 3.14159265358979323846
//#define DTR(x) (3.14159265358979323846 * ((x) / 180.0))
//#define RTD(x) (((x) * 180.0) / 3.14159265358979323846)

#define SIN45  0.7071067811865

#define HALFPI 3.14159265358979323846/2.0

//void set_var_char(char *var, char *value);
//void set_var_int(char *var, int value);
//void set_color(short set_color);


class AFX_EXT_CLASS maarx
{
public:
	static void RedrawObjIdArr(const AcDbObjectIdArray &idArr, int mode);
	static bool GetBlockRecordId(const CString &stBlockName, AcDbObjectId &objId);
	static CString GetBlockName(const AcDbObjectId &objId);
	static bool IsInsertedBlockReference(const CString &stBlockName);
	static bool IsInsertedBlockTable(const CString &stBlockName);

	maarx();
	virtual ~maarx();


	// Layer And Color
	//
	static void set_color(short set_color);


	// Set Variable
	//
	static void set_var_int(TCHAR *var, int value); 
	static void set_var_char(TCHAR *var, TCHAR *value); 
	static void GetVarStr(const CString &var, CString &value);
	static CString getDwgName();


	// Database 
	//
	static Acad::ErrorStatus postToDb(AcDbEntity* ent);
	static Acad::ErrorStatus postToDb(AcDbEntity* ent, AcDbObjectId& objId);
	static Acad::ErrorStatus errorPrint(Acad::ErrorStatus es, CString msg);

	static void markPrint(AcGePoint3d pt, double width);
	static void rx_fixindex(int& index, int maxIndex);
	static double aint(double x);
	static double  rx_fixangle(double angle);


	// UCS
	//
	static Adesk::Boolean rx_wc2uc(ads_point p, ads_point q, Adesk::Boolean vec);
	static Adesk::Boolean rx_wc2ec(ads_point p, ads_point q, ads_point norm, Adesk::Boolean vec);
	static Adesk::Boolean rx_uc2wc(ads_point p, ads_point q, Adesk::Boolean vec);
	static Adesk::Boolean rx_uc2ec(ads_point p, ads_point q, ads_point norm, Adesk::Boolean vec);
	static Adesk::Boolean rx_ec2wc(ads_point p, ads_point q, ads_point norm, Adesk::Boolean vec);
	static Adesk::Boolean rx_ec2uc(ads_point p, ads_point q, ads_point norm, Adesk::Boolean vec);
	static Adesk::Boolean rx_ucsmat(AcGeMatrix3d& mat);


	// 
	//
	static Acad::ErrorStatus rx_scanPline(AcDb2dPolyline*    pline,
								   AcGePoint3dArray&  points,
								   AcGeDoubleArray&   bulges);

	static Acad::ErrorStatus rx_scanPline(AcDb3dPolyline*    pline,
								   AcGePoint3dArray&  points);


	// Make
	//
	static Acad::ErrorStatus rx_makeArc(const AcGePoint3d    pt1, 
								const AcGePoint3d    pt2, 
								double         bulge,
								AcGeCircArc3d& arc);

	static Acad::ErrorStatus rx_makeArc(const AcGePoint3d    pt1, 
								const AcGePoint3d    pt2, 
								double         bulge,
								const AcGeVector3d   entNorm,
								AcGeCircArc3d& arc);

	static Acad::ErrorStatus rx_makeSpline(const AcGePoint3dArray& pts,
									AcDbSpline*& pSpline);


	// Style
	//

	// Given the name of a text style, see if it can be found
	// in the current database and get its db id if so.
	//
	static Acad::ErrorStatus rx_getTextStyleId(const TCHAR* styleName, 
											  AcDbDatabase* db,
											  AcDbObjectId& styleId);

	// Given the db id of an AcDbTextStyleTableRecord, construct
	// an AcGiTextStyle structure out of that text style.
	//
	static Acad::ErrorStatus rx_getTextStyle(AcGiTextStyle &ts, AcDbObjectId  styleId);
	static Acad::ErrorStatus getUniformKnots(int numCtrlPts, int degree, int form, AcGeDoubleArray& knots);




	//// 991130 from Estimate Main Project
	////

	// Selection 
	static bool selectCrossingPolygon(const AcGePoint3dArray& ptArray,
											  const resbuf* filter,
											  AcDbObjectIdArray &objArr);
	static bool selectOneEnt(const CString &propmt, AcDbObjectId &objId);

	// Object Id
	static bool enameToObjectIdArray(const ads_name &ss, long &lLeng, AcDbObjectIdArray &arrId);

	// Point Exchange
	static void copyAdsPt(ads_point pt1, ads_point pt2);
	static resbuf* ptArrayToResbuf(const AcGePoint3dArray& ptArray);

	// 00-03-08, mania
	// Entity의 Object ID를 주면 ByLayer의 Color값을 반환한다.
	static bool GetObjectColorByLayer(int &nCol, const AcDbObjectId &layerId);
	static bool GetObjectColor(int &nCol, int &nFlagCol, const AcDbObjectId &entObjId);
};
#endif /*POLYSAMP_UTIL_H*/
