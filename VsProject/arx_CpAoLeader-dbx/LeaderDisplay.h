// LeaderDisplay.h: interface for the LeaderDisplay class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_LEADERDISPLAY_H__79699F75_23C3_41AD_8FF0_D4FC8E20FCB1__INCLUDED_)
#define AFX_LEADERDISPLAY_H__79699F75_23C3_41AD_8FF0_D4FC8E20FCB1__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "wkDrawLine.h"
#include "wkDrawBlock.h"
#include "wkDrawSolid.h"
#include "wkDrawText.h"



const AcGePoint3d CLOZFILD[3] = {		//.. ClosedFilled 
	AcGePoint3d(0,0,0),
	AcGePoint3d(-1,-0.166667,0),
	AcGePoint3d(-1,0.166667,0)
};


class LeaderDisplay  
{
public:
	LeaderDisplay();
	virtual ~LeaderDisplay();

	virtual bool	draw();
	virtual void	drawMainLine();
	virtual void	drawAllAnnot();
	virtual void	drawAnnot(const AcGePoint3d& insert, const TCHAR* str,	 	
							  const AcGeVector3d& dir, eTxtAlign Ali);
	virtual void	drawAllArrow();
	virtual void	drawArrow(const AcGePoint3d& insert, const AcGeVector3d& dir);

	virtual void	setDisplayData(const CpAoLeader* pLeader);
	virtual void	setWorldDraw(AcGiWorldDraw* pWd) { m_pWorldDraw = pWd; }
	virtual void	getComputeData(CpAoLeader* pLeader) const;
	virtual	void	getExplodeEnt(AcDbVoidPtrArray& arr);

	AcGePoint3dArray	getMainPtArry();
//---------------------------------------------------------------------------------
	virtual	Acad::ErrorStatus moveGripPointsAt(const AcDbIntArray& indices,
											   const AcGeVector3d& offset);
	virtual	Acad::ErrorStatus getClosestPointTo(const AcGePoint3d& givenPnt,
												AcGePoint3d& pointOnCurve,
                                                Adesk::Boolean extend);
	virtual	Acad::ErrorStatus getClosestPointTo(const AcGePoint3d& givenPnt,
                                                const AcGeVector3d& direction,
                                                AcGePoint3d& pointOnCurve,
                                                Adesk::Boolean extend);

	virtual Acad::ErrorStatus getGripPoints(AcGePoint3dArray& gripPoints,
	                                        AcDbIntArray& osnapModes,
	                                        AcDbIntArray& geomIds);

	virtual Acad::ErrorStatus getOsnapPoints(AcDb::OsnapMode osnapMode,
											 int gsSelectionMark,
											 const AcGePoint3d& pickPoint,
											 const AcGePoint3d& lastPoint,
											 const AcGeMatrix3d& viewXform,
											 AcGePoint3dArray& snapPoints,
											 AcDbIntArray& geomIds);	
	virtual Acad::ErrorStatus intersectWith(const AcDbEntity* pEnt,
											AcDb::Intersect intType,
											AcGePoint3dArray& points,
											int thisGsMarker,
											int otherGsMarker);		
	virtual	Acad::ErrorStatus intersectWith(const AcDbEntity* pEnt,
											AcDb::Intersect intType,
											const AcGePlane& projPlane,
											AcGePoint3dArray& points,
											int thisGsMarker,
											int otherGsMarker);
//---------------------------------------------------------------------------------
	AcDbObjectId	dimtxsty()	const;
	AcDbObjectId	dimldrblk()	const;
	double			dimscale()	const;
	double			dimgap()	const; 
	double			dimasz()	const;
	double			dimtxt()	const;
	Adesk::UInt16	dimclrd()	const;
	Adesk::UInt16	dimclrt()	const;
//---------------------------------------------------------------------------------

protected:
	AcGiWorldDraw*		m_pWorldDraw;
	wkDrawText*			m_pTextDraw;
	wkDrawLine*			m_pLineDraw;
	wkDrawBlock*		m_pBlockDraw;
	wkDrawSolid*		m_pSolidDraw;
	AcDbHardPointerId	m_idDimSty;
	AcGePoint3d			m_ptPos;
	AcGeVector3d		m_normal, m_vtDir1, m_vtDir2;
	CStringArray		m_strArr;
	AcGePoint3dArray	m_tptArr, m_aptArr;
	Adesk::UInt16		m_realDimclrd, m_realDimclrt;	// 보정된 값...
};

extern LeaderDisplay* NewLeaderDisplay(int nType);

#endif // !defined(AFX_LEADERDISPLAY_H__79699F75_23C3_41AD_8FF0_D4FC8E20FCB1__INCLUDED_)
