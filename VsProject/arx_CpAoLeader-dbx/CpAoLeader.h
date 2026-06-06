//////////////////////////////////////////////////////////////////////////////
// CpAoLeader custom object, created by  [8/30/2002], , 

#if !defined(ARX__CPAOLEADER_H__20020830_195056)
#define ARX__CPAOLEADER_H__20020830_195056

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "dbmain.h"

typedef enum {
		TypeNormal = 0,		// ui resource ¿Í ¿¬°á.
		TypeBreak,
		TypeExtend,
		TypeSpline,
}kLeaderType;

#pragma warning(disable: 4275 4251)

#ifdef _LEADER_
#define DLLIMPEXP __declspec(dllexport)
#else
#define DLLIMPEXP 
#endif


#ifndef CPAOLEADER_DBXSERVICE
#define CPAOLEADER_DBXSERVICE _T("CPAOLEADER_DBXSERVICE") 
#endif

class DLLIMPEXP CpAoLeader : public AcDbCurve
{
public:

	ACRX_DECLARE_MEMBERS(CpAoLeader);

	// Constructor / Destructor
	CpAoLeader();
	CpAoLeader(const CpAoLeader& led);
	virtual ~CpAoLeader();

	CpAoLeader& operator=(const CpAoLeader& leader);
	void		copy(const CpAoLeader& leader);
	void		setData(const CpAoLeader* pLeader);

	Acad::ErrorStatus	set(const AcGePoint3d ptPos,
							const AcGeVector3d vtDir1,
							const AcGeVector3d vtDir2,
							const kLeaderType ltype);

	Acad::ErrorStatus	dimStyleDefaultSet();
	Adesk::UInt16		getRealClr(Adesk::UInt16 clr) const;
	Adesk::UInt16		realDimclrd() const;
	Adesk::UInt16		realDimclrt() const;

	int					getRealIndex(int view) const;
	AcGePoint3dArray	validArrowPtArray() const;
	bool				isValidArrowDist(const double dist) const;
	Acad::ErrorStatus	moveGripArrow(const AcDbIntArray& indices,const AcGeVector3d& offset);
	int					addArrow(const double dist);
	int					addArrow(const AcGePoint3d pnt);
	bool				removeArrow(const double dist);
	bool				removeArrow(const AcGePoint3d pnt);

	AcGeVector3d		getGapVec() const;
	AcGeVector3d		getSpacingVec() const;
	AcGePoint3dArray	getEndPtArray() const;
	AcGePoint3dArray	getIntPtArray() const;
	AcGePoint3dArray	getMidPtArray() const;
	AcGePoint3dArray	getTxtPtArray() const;
//---------------------------------------------------------------------------------
	AcDbObjectId		dimtxsty()	const;
	AcDbObjectId		dimldrblk()	const;
	double				dimscale()	const;
	double				dimgap()	const; 
	double				dimasz()	const;
	double				dimtxt()	const;
	Adesk::UInt16		dimclrd()	const;
	Adesk::UInt16		dimclrt()	const;
//---------------------------------------------------------------------------------
	virtual Acad::ErrorStatus serialIn(CpUtFiler& filer); 
	virtual Acad::ErrorStatus serialOut(CpUtFiler& filer) const;
//---------------------------------------------------------------------------------
	//{{AFX_ARX_METHODS(CpAoLeader)
	virtual Acad::ErrorStatus dxfOutFields(AcDbDxfFiler* pFiler) const;
	virtual Acad::ErrorStatus dxfInFields(AcDbDxfFiler* pFiler);
	virtual Acad::ErrorStatus dwgOutFields(AcDbDwgFiler* pFiler) const;
	virtual Acad::ErrorStatus dwgInFields(AcDbDwgFiler* pFiler);

#if (defined(_ACR18)||defined(_ACR19)||defined(_ACR23))
	virtual Acad::ErrorStatus subGetClassID(CLSID* pClsid) const;

	virtual void subList() const;
	virtual Acad::ErrorStatus	subTransformBy(const AcGeMatrix3d& xform);
	virtual Acad::ErrorStatus   subGetTransformedCopy(const AcGeMatrix3d& xform,
	                                             AcDbEntity*& pEnt) const;
	virtual Adesk::Boolean		subWorldDraw(AcGiWorldDraw* mode);
	virtual void				subViewportDraw(AcGiViewportDraw* mode);
	virtual Acad::ErrorStatus	subExplode(AcDbVoidPtrArray& entitySet) const;

	virtual Acad::ErrorStatus subGetOsnapPoints(AcDb::OsnapMode osnapMode,
	                                         int gsSelectionMark,
	                                         const AcGePoint3d& pickPoint,
	                                         const AcGePoint3d& lastPoint,
	                                         const AcGeMatrix3d& viewXform,
	                                         AcGePoint3dArray& snapPoints,
	                                         AcDbIntArray& geomIds) const;

	virtual Acad::ErrorStatus subGetGripPoints(AcGePoint3dArray& gripPoints,
	                                        AcDbIntArray& osnapModes,
	                                        AcDbIntArray& geomIds) const;

	virtual Acad::ErrorStatus subMoveGripPointsAt(const AcDbIntArray& indices,
	                                           const AcGeVector3d& offset);

	virtual Acad::ErrorStatus subIntersectWith(const AcDbEntity* pEnt,
	                                        AcDb::Intersect intType,
	                                        const AcGePlane& projPlane,
	                                        AcGePoint3dArray& points,
	                                        int thisGsMarker = 0,
	                                        int otherGsMarker = 0) const;
	virtual Acad::ErrorStatus subIntersectWith(const AcDbEntity* pEnt,
	                                        AcDb::Intersect intType,
	                                        AcGePoint3dArray& points,
	                                        int thisGsMarker = 0,
	                                        int otherGsMarker = 0) const;

	virtual Acad::ErrorStatus subGetClosestPointTo(const AcGePoint3d& givenPnt,
	                                            const AcGeVector3d& direction,
	                                            AcGePoint3d& pointOnCurve,
	                                            Adesk::Boolean extend = Adesk::kFalse) const;
	virtual Acad::ErrorStatus subGetClosestPointTo(const AcGePoint3d& givenPnt,
	                                            AcGePoint3d& pointOnCurve,
	                                            Adesk::Boolean extend = Adesk::kFalse) const;
#else
	virtual void list() const;
	virtual Acad::ErrorStatus	transformBy(const AcGeMatrix3d& xform);
	virtual Adesk::Boolean		worldDraw(AcGiWorldDraw* mode);
	virtual void				viewportDraw(AcGiViewportDraw* mode);
	virtual Acad::ErrorStatus	explode(AcDbVoidPtrArray& entitySet) const;

	virtual Acad::ErrorStatus getOsnapPoints(AcDb::OsnapMode osnapMode,
	                                         int gsSelectionMark,
	                                         const AcGePoint3d& pickPoint,
	                                         const AcGePoint3d& lastPoint,
	                                         const AcGeMatrix3d& viewXform,
	                                         AcGePoint3dArray& snapPoints,
	                                         AcDbIntArray& geomIds) const;

	virtual Acad::ErrorStatus getGripPoints(AcGePoint3dArray& gripPoints,
	                                        AcDbIntArray& osnapModes,
	                                        AcDbIntArray& geomIds) const;

	virtual Acad::ErrorStatus moveGripPointsAt(const AcDbIntArray& indices,
	                                           const AcGeVector3d& offset);

	virtual Acad::ErrorStatus intersectWith(const AcDbEntity* pEnt,
	                                        AcDb::Intersect intType,
	                                        const AcGePlane& projPlane,
	                                        AcGePoint3dArray& points,
	                                        int thisGsMarker = 0,
	                                        int otherGsMarker = 0) const;
	virtual Acad::ErrorStatus intersectWith(const AcDbEntity* pEnt,
	                                        AcDb::Intersect intType,
	                                        AcGePoint3dArray& points,
	                                        int thisGsMarker = 0,
	                                        int otherGsMarker = 0) const;

	virtual Acad::ErrorStatus getClosestPointTo(const AcGePoint3d& givenPnt,
	                                            const AcGeVector3d& direction,
	                                            AcGePoint3d& pointOnCurve,
	                                            Adesk::Boolean extend = Adesk::kFalse) const;
	virtual Acad::ErrorStatus getClosestPointTo(const AcGePoint3d& givenPnt,
	                                            AcGePoint3d& pointOnCurve,
	                                            Adesk::Boolean extend = Adesk::kFalse) const;
	virtual Acad::ErrorStatus getTransformedCopy(const AcGeMatrix3d& xform,
	                                             AcDbEntity*& pEnt) const;
	virtual Acad::ErrorStatus getClassID(CLSID* pClsid) const;
#endif
	
	//}}AFX_ARX_METHODS

	//{{AFX_ARX_DATA_ACCESS(CpAoLeader)
	AcDbHardPointerId	dimensionStyle() const;
	Acad::ErrorStatus	setDimensionStyle(const AcDbHardPointerId dimStyId);
	Adesk::UInt8		ldrType()	const;
	Acad::ErrorStatus	setLdrType(Adesk::UInt8 ltype);	
	AcGeVector3d		normal() const;
	Acad::ErrorStatus	setNormal(const AcGeVector3d normal);
	AcGePoint3d			ptPos() const;
	Acad::ErrorStatus	setPtPos(const AcGePoint3d ptPos);
	AcGeVector3d		vtDir1() const;
	Acad::ErrorStatus	setVtDir1(const AcGeVector3d vtDir1);
	AcGeVector3d		vtDir2() const;
	Acad::ErrorStatus	setVtDir2(const AcGeVector3d vtDir2);
	TCHAR*				annotation() const;   
	Acad::ErrorStatus	setAnnotation(const TCHAR* annotation);  

	AcGeDoubleArray		arrowArray() const;
	Acad::ErrorStatus	setArrowArray(const AcGeDoubleArray& arr);
	void				remInvalidArrowArray();
	void				removeArrowArray() { m_Array.setLogicalLength(0); }
	//}}AFX_ARX_DATA_ACCESS

private:
	//{{AFX_ARX_DATA(CpAoLeader)
	AcDbHardPointerId	m_idDimSty;
	Adesk::UInt8		m_type;
	AcGePoint3d			m_ptPos;
	AcGeVector3d		m_normal, m_vtDir1, m_vtDir2;
	TCHAR*				m_annotation;  
	AcGeDoubleArray		m_Array;
	//}}AFX_ARX_DATA
private:

	//void *operator new[](unsigned nSize) { return 0; } 
	void operator delete[](void *p) {};  
	//void *operator new[](unsigned nSize, const TCHAR *file, int line) { return 0; }    

};

#undef DLLIMPEXP

#endif // !defined(ARX__CPAOLEADER_H__20020830_195056)