// (C) Copyright 1996 by Autodesk, Inc. 
//
// Permission to use, copy, modify, and distribute this software in
// object code form for any purpose and without fee is hereby granted, 
// provided that the above copyright notice appears in all copies and 
// that both that copyright notice and the limited warranty and
// restricted rights notice below appear in all supporting 
// documentation.
//
// AUTODESK PROVIDES THIS PROGRAM "AS IS" AND WITH ALL FAULTS. 
// AUTODESK SPECIFICALLY DISCLAIMS ANY IMPLIED WARRANTY OF
// MERCHANTABILITY OR FITNESS FOR A PARTICULAR USE.  AUTODESK, INC. 
// DOES NOT WARRANT THAT THE OPERATION OF THE PROGRAM WILL BE
// UNINTERRUPTED OR ERROR FREE.
//
// Use, duplication, or disclosure by the U.S. Government is subject to 
// restrictions set forth in FAR 52.227-19 (Commercial Computer
// Software - Restricted Rights) and DFAR 252.227-7013(c)(1)(ii)
// (Rights in Technical Data and Computer Software), as applicable.
//
//
#ifndef _CUSTOM_WALL_H
#define _CUSTOM_WALL_H

#include "dbents.h"
#include "acgi.h"
#include "geassign.h"
#include <afxtempl.h>

////////PolyLine 형태의 점 하나하나의 정보를 담는 Class
////////각종 환경 상태 & 생성된 개체들의 정보까지 들어있다.
class CVertex {
public :
	CVertex();
	
	BOOL isArc();
	void setArc(BOOL V);
	AcGePoint3d point();
	double userPos();
	void setUserPos(double userpos);
	void setPoint(AcGePoint3d pt);
	void setAlignment(int align);
	int alignment();
	double lastAngle();
	void setLastAngle(double LA);
	void setObjectId(AcDbObjectId objId);
	AcDbObjectId objectId();
	void appendObjectId(AcDbObjectId objId);
	void insertAtObjectId(int index, AcDbObjectId objId);
	AcDbObjectId objectId(int index);
	int countObjectId();
	void initObjectId();

public : //data member
	AcGePoint3d m_pt;
	BOOL m_isArc;
	AcDbObjectId m_objId;
	AcDbObjectIdArray m_objIdArray;
	int m_alignment;
	double m_LastAngle, m_UserPos;
};

//////Wall Line 하나하나의 정보를 담는 Class
class CWallInfo {
public:
	//color 256 ByLayer
	CWallInfo(double dist=0.0, CString layer=_T("0"), int color=256) { 
		m_dist = dist;
		m_layer = layer;
		m_color = color;
	}
	void setDistance(double dist) {
		m_dist = dist;
	}
	void setLayer(CString layer) {
		m_layer = layer;
	}
	void setColor(int color) {
		m_color = color;
	}
	double distance() {
		return m_dist;
	}
	CString layer() {
		return m_layer;
	}
	int color() {
		return m_color;
	}
private:
	CString m_layer;
	int m_color;
	double m_dist;
};

//벽체 유형을 담기 위한 Class
class CWallTypeInfo {
public :
	CWallTypeInfo(CString type=_T("")) { 
		m_Type = type;
	}
	~CWallTypeInfo() {
		RemoveAll();
	}
	void Append(double D, CString L, int C) {
		CWallInfo *WI = new CWallInfo(D, L, C);
		m_WallInfoList.AddTail(WI);
	}
	void RemoveAll() {
		CWallInfo *WI = NULL;
		while (m_WallInfoList.GetCount()) {
			WI = m_WallInfoList.RemoveHead();
			delete WI;
		}
	}
	POSITION GetHeadPosition() {
		return m_WallInfoList.GetHeadPosition();
	}
	CWallInfo *GetNext(POSITION& POS) {
		return m_WallInfoList.GetNext(POS);
	}
	CWallInfo *GetTail() {
		return m_WallInfoList.GetTail();
	}
	INT_PTR Count() {  // 2007.1 x64 Migration
		return m_WallInfoList.GetCount();
	}
	double Width() {
		POSITION POS = m_WallInfoList.GetHeadPosition();
		CWallInfo *WI = NULL;
		double w = 0;
		while (POS) {
			WI = m_WallInfoList.GetNext(POS);
			w += WI->distance(); //fabs(WI->distance()); 음수값 허용 안함..
		}
		return w;
	}
	CString Name() {
		return m_Type;
	}
	void SetName(CString name) {
		m_Type = name;
	}
private :
	CString m_Type;
	CList<CWallInfo*, CWallInfo*> m_WallInfoList;
};
	


//// Jig상에서 쓸 Custom Entity Class
class CCusWall : public  AcDbEntity
{
	//-- by iknow... 2006.6.15 --// 임시 객체이므로 사용하지 않음.. 추가시 2007 계열에서 다운..
	//	ACRX_DECLARE_MEMBERS(CCusWall);			

public:
	void vertexSetUserPos(double userPos);
	CCusWall();
	virtual ~CCusWall();

	// AcDbObject overrides
	//
	//virtual Acad::ErrorStatus dwgInFields(AcDbDwgFiler* filer);
	virtual Acad::ErrorStatus dwgOutFields(AcDbDwgFiler* filer) const;

	// AcDbEntity overrides
	//
	virtual Adesk::Boolean    subWorldDraw(AcGiWorldDraw* mode);
	virtual Acad::ErrorStatus subTransformBy(const AcGeMatrix3d& xform);


	//virtual Acad::ErrorStatus getGripPoints(AcGePoint3dArray& gripPoints,
	//	AcDbIntArray& osnapModes,
	//	AcDbIntArray& geomIds) const;

	// CCusWall specific protocol
	//
	AcGeVector3d normal() {
		assertReadEnabled();
		return mNormal;
	}
	void setNormal(const AcGeVector3d& v) {
		assertWriteEnabled();
		mNormal = v;
	}
	void setLastAngle(double angle) {
		assertReadEnabled();
		mLastAngle = angle;
	}
	double lastAngle() {
		return mLastAngle;
	}

	//-- by iknow... 2006.2.20 --//		프리뷰를 위한 절점 추가...
	void Addvertex(AcGePoint3d pt, BOOL V=FALSE, int align=0, double userPos=0.0);

	void vertexAppend(AcGePoint3d pt, BOOL V=FALSE, int align=0, double userPos=0.0);
	void vertexRemoveLast(AcGePoint3d& pt, BOOL& V, int& align);
	int vertexCount();
	void vertexClose(BOOL V=FALSE);
	void vertexSetArcLast(BOOL V);
	void vertexSetAlignment(int align);

	void setPoint(AcGePoint3d pt);
	AcDbObjectId createArc(AcGePoint3d spt, AcGePoint3d ept);

	void cancel();

	// Wall Information functions
	//
	void appendWallInfo(double dist, CString layer, int color);
	double width();
	void reinitWallInfo();
	void makeWall(CVertex* CV, AcGePoint3d PT);
	void modifyWall(CVertex* CV, AcGePoint3d PT);


	BOOL m_bIsPreview;	//-- by iknow... 2006.2.14 --// 프리뷰 위해 추가..

private:
	//Wall Information
	CList<CWallInfo*, CWallInfo*> mWallInfoList;
	//Wall Data Members
	CList<CVertex*, CVertex*> mVertexList;
	AcGeVector3d mNormal;

	//Jig 동작 중 필요한 변수들
	double mLastAngle;
	AcGePoint3d mPt; 
};


#endif 


