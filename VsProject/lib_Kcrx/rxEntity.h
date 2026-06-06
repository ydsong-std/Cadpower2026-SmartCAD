//----------------------------------------------------------------
//
//  rxEntity.h
// 
//  Author		: Lim seok woo
//  Description : rxLib entity handling module header file
//
//----------------------------------------------------------------

#ifndef __RX_ENTITY_H_INCLUDED__
#define __RX_ENTITY_H_INCLUDED__

#include "rxConst.h"

struct rxEntity {
//----------------------------------------------------------------
// 점(Point) 엔티티를 생성한다.
//----------------------------------------------------------------
static Acad::ErrorStatus
createPoint(const AcGePoint3d pt, 
		    const TCHAR* szLayer = _T("0"), const Adesk::UInt16 nColor = rxDefs::kByLayer);

static Acad::ErrorStatus
createPoint(AcDbObjectId& ptId, const AcGePoint3d pt,
		    const TCHAR* szLayer = _T("0"), const Adesk::UInt16 nColor = rxDefs::kByLayer);

static Acad::ErrorStatus
createPoint(AcDbBlockTableRecord*& pRecord,
			const AcGePoint3d pt,
			const TCHAR* szLayer = _T("0"), const Adesk::UInt16 nColor = rxDefs::kByLayer);

static Acad::ErrorStatus
createPoint(AcDbBlockTableRecord*& pRecord,
			AcDbObjectId& ptId, const AcGePoint3d pt,
			const TCHAR* szLayer = _T("0"), const Adesk::UInt16 nColor = rxDefs::kByLayer);

//----------------------------------------------------------------
// 라인(Line) 엔티티를 생성한다.
//----------------------------------------------------------------
static Acad::ErrorStatus
createLine(const AcGePoint3d spt, const AcGePoint3d ept,
		   const TCHAR* szLayer = _T("0"), const Adesk::UInt16 nColor = rxDefs::kByLayer);

static Acad::ErrorStatus
createLine(AcDbObjectId& lineId,
		   const AcGePoint3d spt, const AcGePoint3d ept,
		   const TCHAR* szLayer = _T("0"), const Adesk::UInt16 nColor = rxDefs::kByLayer);

static Acad::ErrorStatus
createLine(AcDbBlockTableRecord*& pReocrd,
		   const AcGePoint3d spt, const AcGePoint3d ept,
		   const TCHAR* szLayer = _T("0"), const Adesk::UInt16 nColor = rxDefs::kByLayer);

static Acad::ErrorStatus
createLine(AcDbBlockTableRecord*& pRecord,
		   AcDbObjectId& lineId,
		   const AcGePoint3d spt, const AcGePoint3d ept,
		   const TCHAR* szLayer = _T("0"), const Adesk::UInt16 nColor = rxDefs::kByLayer);

//----------------------------------------------------------------
// 원(Circle) 엔티티를 생성한다.
//----------------------------------------------------------------
static Acad::ErrorStatus
createCircle(const AcGePoint3d cpt, const double radius,
			 const TCHAR* szLayer = _T("0"), const Adesk::UInt16 nColor = rxDefs::kByLayer);

static Acad::ErrorStatus
createCircle(AcDbObjectId& circleId,
			 const AcGePoint3d cpt, const double radius,
			 const TCHAR* szLayer = _T("0"), const Adesk::UInt16 nColor = rxDefs::kByLayer);

static Acad::ErrorStatus
createCircle(AcDbBlockTableRecord*& pRecord,
			 const AcGePoint3d cpt, const double radius,
			 const TCHAR* szLayer = _T("0"), const Adesk::UInt16 nColor = rxDefs::kByLayer);

static Acad::ErrorStatus
createCircle(AcDbBlockTableRecord*& pRecord,
			 AcDbObjectId& circleId,
			 const AcGePoint3d cpt, const double radius,
			 const TCHAR* szLayer = _T("0"), const Adesk::UInt16 nColor = rxDefs::kByLayer);

//----------------------------------------------------------------
// 호(Arc) 엔티티를 생성한다.
//----------------------------------------------------------------
static Acad::ErrorStatus
createArc(const AcGePoint3d cpt, const double radius,
		  const double sang, const double eang,
		  const TCHAR* szLayer = _T("0"), const Adesk::UInt16 nColor = rxDefs::kByLayer);

static Acad::ErrorStatus
createArc(AcDbObjectId& arcId,
		  const AcGePoint3d cpt, const double radius,
		  const double sang, const double eang,
		  const TCHAR* szLayer = _T("0"), const Adesk::UInt16 nColor = rxDefs::kByLayer);

static Acad::ErrorStatus
createArc(const AcGePoint3d pt1, const AcGePoint3d pt2, const AcGePoint3d pt3,
		  const TCHAR* szLayer = _T("0"), const Adesk::UInt16 nColor = rxDefs::kByLayer); 

static Acad::ErrorStatus
createArc(AcDbObjectId& arcId,
		  const AcGePoint3d pt1, const AcGePoint3d pt2, const AcGePoint3d pt3,
		  const TCHAR* szLayer = _T("0"), const Adesk::UInt16 nColor = rxDefs::kByLayer);

static Acad::ErrorStatus
createArc(AcDbBlockTableRecord*& pRecord,
		  const AcGePoint3d cpt, const double radius,
		  const double sang, const double eang,
		  const TCHAR* szLayer = _T("0"), const Adesk::UInt16 nColor = rxDefs::kByLayer);

static Acad::ErrorStatus
createArc(AcDbBlockTableRecord*& pRecord,
		  AcDbObjectId& arcId,
		  const AcGePoint3d cpt, const double radius,
		  const double sang, const double eang,
		  const TCHAR* szLayer = _T("0"), const Adesk::UInt16 nColor = rxDefs::kByLayer);

static Acad::ErrorStatus
createArc(AcDbBlockTableRecord*& pRecord,
		  const AcGePoint3d pt1, const AcGePoint3d pt2, const AcGePoint3d pt3,
		  const TCHAR* szLayer = _T("0"), const Adesk::UInt16 nColor = rxDefs::kByLayer); 

static Acad::ErrorStatus
createArc(AcDbBlockTableRecord*& pRecord,
		  AcDbObjectId& arcId,
		  const AcGePoint3d pt1, const AcGePoint3d pt2, const AcGePoint3d pt3,
		  const TCHAR* szLayer = _T("0"), const Adesk::UInt16 nColor = rxDefs::kByLayer);

//----------------------------------------------------------------
// 폴리선(Polyline) 엔티티를 생성한다.
//----------------------------------------------------------------
static Acad::ErrorStatus
createPolyline(const AcGePoint2dArray& vertex, const Adesk::Boolean bClosed = Adesk::kFalse,
			   const double width = 0.0, const double thick = 0.0, const double elev = 0.0,
			   const TCHAR* szLayer = _T("0"), const Adesk::UInt16 nColor = rxDefs::kByLayer);

static Acad::ErrorStatus
createPolyline(AcDbObjectId& polyId,
			   const AcGePoint2dArray& vertex, const Adesk::Boolean bClosed = Adesk::kFalse,
			   const double width = 0.0, const double thick = 0.0, const double elev = 0.0,
			   const TCHAR* szLayer = _T("0"), const Adesk::UInt16 nColor = rxDefs::kByLayer);

static Acad::ErrorStatus
createPolyline(AcDbBlockTableRecord*& pRecord,
			   const AcGePoint2dArray& vertex, const Adesk::Boolean bClosed = Adesk::kFalse,
			   const double width = 0.0, const double thick = 0.0, const double elev = 0.0,
			   const TCHAR* szLayer = _T("0"), const Adesk::UInt16 nColor = rxDefs::kByLayer);

static Acad::ErrorStatus
createPolyline(AcDbBlockTableRecord*& pRecord,
			   AcDbObjectId& polyId,
			   const AcGePoint2dArray& vertex, const Adesk::Boolean bClosed = Adesk::kFalse,
			   const double width = 0.0, const double thick = 0.0, const double elev = 0.0,
			   const TCHAR* szLayer = _T("0"), const Adesk::UInt16 nColor = rxDefs::kByLayer);

//----------------------------------------------------------------
// 문자(Text) 엔티티를 생성한다.
//----------------------------------------------------------------
static Acad::ErrorStatus
createText(const TCHAR* szStyle, const TCHAR* szString, const AcGePoint3d bpt,
		   const double height, const double ang, const rxDefs::TextJustify mode,
		   const TCHAR* szLayer = _T("0"), const Adesk::UInt16 nColor = rxDefs::kByLayer);

static Acad::ErrorStatus
createText(AcDbObjectId& textId,
		   const TCHAR* szStyle, const TCHAR* szString, const AcGePoint3d bpt,
		   const double height, const double ang, const rxDefs::TextJustify mode,
		   const TCHAR* szLayer = _T("0"), const Adesk::UInt16 nColor = rxDefs::kByLayer);

static Acad::ErrorStatus
createText(AcDbBlockTableRecord*& pRecord,
		   const TCHAR* szStyle, const TCHAR* szString, const AcGePoint3d bpt,
		   const double height, const double ang, const rxDefs::TextJustify mode,
		   const TCHAR* szLayer = _T("0"), const Adesk::UInt16 nColor = rxDefs::kByLayer);

static Acad::ErrorStatus
createText(AcDbBlockTableRecord*& pRecord,
		   AcDbObjectId& textId,
		   const TCHAR* szStyle, const TCHAR* szString, const AcGePoint3d bpt,
		   const double height, const double ang, const rxDefs::TextJustify mode,
		   const TCHAR* szLayer = _T("0"), const Adesk::UInt16 nColor = rxDefs::kByLayer);

//----------------------------------------------------------------
// 라인(Line) 엔티티를 수정한다.
//----------------------------------------------------------------
static Acad::ErrorStatus
modifyLine(const AcDbObjectId objId, 
		   const AcGePoint3d newSpt, const AcGePoint3d newEpt);

static Acad::ErrorStatus
modifyLine(AcDbLine* pLine,
		   const AcGePoint3d newSpt, const AcGePoint3d newEpt);

//----------------------------------------------------------------
// 호(Arc) 엔티티를 수정한다.
//----------------------------------------------------------------
static Acad::ErrorStatus
modifyArc(const AcDbObjectId objId, 
		  const AcGePoint3d newSpt, const AcGePoint3d newMpt, const AcGePoint3d newEpt);

static Acad::ErrorStatus
modifyArc(AcDbArc* pArc,
		  const AcGePoint3d newSpt, const AcGePoint3d newMpt, const AcGePoint3d newEpt);

//----------------------------------------------------------------
// 라인(Line) 엔티티를 절단한다.
//----------------------------------------------------------------
static Acad::ErrorStatus
breakLine(const AcDbObjectId objId, 
		  const AcGePoint3d pt1, const AcGePoint3d pt2,
		  AcDbObjectId& objId1, AcDbObjectId& objId2);

static Acad::ErrorStatus
breakLine(AcDbLine* pLine,
		  const AcGePoint3d pt1, const AcGePoint3d pt2,
		  AcDbObjectId& objId1, AcDbObjectId& objId2);

static Acad::ErrorStatus
breakLine(const AcDbObjectId objId, 
		  const AcGePoint3d pt1, const AcGePoint3d pt2, const AcGePoint3d pt3, const AcGePoint3d pt4,
		  AcDbObjectId& objId1, AcDbObjectId& objId2, AcDbObjectId& objId3);

static Acad::ErrorStatus
breakLine(AcDbLine* pLine,
		  const AcGePoint3d pt1, const AcGePoint3d pt2, const AcGePoint3d pt3, const AcGePoint3d pt4,
		  AcDbObjectId& objId1, AcDbObjectId& objId2, AcDbObjectId& objId3);

};

#endif // __RX_ENTITY_H_INCLUDED__