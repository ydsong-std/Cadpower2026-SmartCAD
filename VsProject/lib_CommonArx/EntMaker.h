#pragma once

#include "dbsymutl.h"


//  이후.. 추가 작성할 만한 기능....
//////////////////////////////////////////////////////////////////////////

//  블록 참조(외부 참조) 부착.

//  이미지 부착.

//	해치 작성

//  그라데이션 부착..

//  와이프 아웃.

//  스플라인...

//	테이블 부착.


class EntMaker
{
public:
	EntMaker(void);
	~EntMaker(void);

	void			SetDatabase(LPCTSTR lpszBTR = NULL, AcDbDatabase* pDb = NULL);
	void			SSAdd(ads_name ssname);

	inline	void	SetLayer(LPCTSTR lpszLayer)			{ AcDbSymbolUtilities::getLayerId(m_idLayer, lpszLayer, m_pDb); }
	inline	void	SetLineType(LPCTSTR lpszLineType)	{ AcDbSymbolUtilities::getLinetypeId(m_idLineType, lpszLineType, m_pDb); }
	inline	void	SetColor(Adesk::UInt16 nColor)		{ m_nColor = nColor; }

	inline	void	SetTextStyle(LPCTSTR lpszTextStyle)	{ AcDbSymbolUtilities::getTextStyleId(m_idTextStyle, lpszTextStyle, m_pDb); }
	inline	void	SetTextHeight(double dVal)			{ m_dTextHeight = dVal; }
	inline	void	SetTextWFactor(double dVal)			{ m_dTextWFactor = dVal; }
	inline	void	SetTextAngle(double dVal)			{ m_dTextAngle = dVal; }

	inline	void	SetDimStyle(LPCTSTR lpszDimStyle)	{ AcDbSymbolUtilities::getDimStyleId(m_idDimStyle, lpszDimStyle, m_pDb); }
	inline	void	SetDimstyleOverride(bool bVal)		{ m_bDimstyleOverride = bVal; }
	inline	void	SetDimscale(double dVal)			{ m_dDimscale = dVal; }

	inline			AcDbObjectIdArray&	GetIdArray()	{ return m_idArray; }
	inline	void	InitCount()							{ m_idArray.setLogicalLength(0); }

//////////////////////////////////////////////////////////////////////////

	AcDbObjectId	Point(const AcGePoint3d& pt);

	AcDbObjectId	Line(const AcGePoint3d& spt, const AcGePoint3d& ept);

	AcDbObjectId	Circle(const AcGePoint3d& cpt, double dRadius);

	AcDbObjectId	Arc(const AcGePoint3d& pt1, const AcGePoint3d& pt2, const AcGePoint3d& pt3);
	AcDbObjectId	Arc(const AcGePoint3d& cpt, double dRadius, double dStartAngle, double dEndAngle);

	AcDbObjectId	Ellipse(AcGeEllipArc3d els);
	AcDbObjectId	Ellipse(const AcGePoint3d& cpt, double dRx, double dRy, double dAngle);
	AcDbObjectId	Ellipse(const AcGePoint3d& cpt, const AcGeVector3d& vNor, const AcGeVector3d& vMajor, 
					double dRratio, double dSAng = 0.0, double dEAng = 6.28318530717958647692);

	AcDbObjectId	Polyline(const AcGeVoidPointerArray& vertexArray, 
					AcDb::Poly2dType polyType = AcDb::k2dSimplePoly,
					BOOL bIsClosed = FALSE, double dWidth = 0.0);
	AcDbObjectId	Polyline(BOOL bIsClosed, double dWidth, int nNum, AcGePoint3d pt, ...);  // 가변인수 형
	AcDbObjectId	Polyline(const AcGePoint3dArray& ptArray, BOOL bIsClosed = FALSE, double dWidth = 0.0);
	AcDbObjectId	Polyline(const AcGePoint3dArray& ptArray, AcGeDoubleArray* pdBulgeArray, 
					BOOL bIsClosed = FALSE, double dWidth = 0.0);

	AcDbObjectId	Solid(const AcGePoint3d& pt1, const AcGePoint3d& pt2, const AcGePoint3d& pt3);

	AcDbObjectId	Text(const AcGePoint3d& ipt, LPCTSTR lpszText, 
					AcDb::TextHorzMode hmode = AcDb::kTextLeft, AcDb::TextVertMode vmode = AcDb::kTextBottom);

//AcDbRotatedDimension
	// 연속작성을 위한 기능.. bpt 는 다음 치수선 시작점으로 사용.. 
	AcDbObjectId	Dimension(AcGePoint3d& bpt, const AcGePoint3d& dpt, 
					double dRotate, double dAng, double dDist, double dDimlineangle);
	AcDbObjectId	Dimension(const AcGePoint3d& bpt, const AcGePoint3d& npt, const AcGePoint3d& dpt,
					double dRotate);
//AcDbAlignedDimension
	// 연속작성을 위한 기능.. bpt 는 다음 치수선 시작점으로 사용.. 
	AcDbObjectId	Dimension(AcGePoint3d& bpt, const AcGePoint3d& dpt,
					double dAng, double dDist, double dDimlineangle);
	AcDbObjectId	Dimension(const AcGePoint3d& bpt, const AcGePoint3d& npt, const AcGePoint3d& dpt);

//저장...
	Acad::ErrorStatus	PostToDb(AcDbObjectId& idObj, AcDbEntity* pEnt);
	Acad::ErrorStatus	PostToDb(AcDbEntity* pEnt);

	AcDbDatabase*	m_pDb;
	CString			m_strBTR;

//////////////////////////////////////////////////////////////////////////
// 유틸리티 함수...

	static void			GetZUcs(const AcDbDatabase* pDb, AcGeVector3d& v);
	static void			GetArcInfo(const AcGePoint3d& pt1, const AcGePoint3d& pt2, const AcGePoint3d& pt3, 
						AcGePoint3d& cpt, double& radius);

	static void			GetExtents(ads_name ssname, AcDbExtents& rExtents);
	static void			GetExtents(const AcDbObjectIdArray& idArray, AcDbExtents& rExtents);

	static void			TransFormBy(ads_name ssname, AcGeMatrix3d& rMat);
	static void			TransFormBy(const AcDbObjectIdArray& idArray, AcGeMatrix3d& rMat);

private:

	AcDbObjectId		m_idLayer;		// 도면층
	AcDbObjectId		m_idLineType;	// 라인타입
	Adesk::UInt16		m_nColor;		// 색상

	AcDbObjectId		m_idTextStyle;	// 문자유형
	double				m_dTextHeight;	// 문자 높이

	// 추후 고려할 사항...
	// 재정의 된 현재 스타일을 사용할지..... + ltscale 맞춰서.. 재정의...
	// 특정 지정 스타일을 사용할지...
	AcDbObjectId		m_idDimStyle;			// 치수유형
	bool				m_bDimstyleOverride;	// 치수 축척 재정의.
	double				m_dDimscale;			// 치수 축척(재정의시???)

	double				m_dTextWFactor; // 장평..
	double				m_dTextAngle;	// 회전 각도

	AcDbObjectIdArray	m_idArray;	// 생성한 idArray..
};
