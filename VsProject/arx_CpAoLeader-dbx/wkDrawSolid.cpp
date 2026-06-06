// wkDrawSolid.cpp: implementation of the wkDrawSolid class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "wkDrawSolid.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

wkDrawSolid::wkDrawSolid()
{
	m_ptList = new AcGePoint3d[3];
}

wkDrawSolid::~wkDrawSolid()
{
	if(m_ptList)
		delete m_ptList;
}

void wkDrawSolid::setPoint(const int ptNum, const AcGePoint3d* ptList)
{
	m_ptNum = ptNum;

	m_ptList = new AcGePoint3d[m_ptNum];
	for(int i=0;i<m_ptNum;i++)
		m_ptList[i] = ptList[i];
}

bool wkDrawSolid::draw(const AcGePoint3d& insert)
{
	for(int i=0;i<m_ptNum;i++)
		m_ptList[i]= m_ptList[i].transformBy(m_Mat);

	AcDbSolid* pSol;
	if(!(pSol = new AcDbSolid(m_ptList[0], m_ptList[1], m_ptList[2])))
		return false;

	if (m_pWorldDraw==NULL) {
		pSol->setColorIndex((Adesk::UInt16)m_color);
		pSol->setLayer(m_layerId);
		pSol->setLinetype(m_ltypeId);
		m_arrExplodeEnt.append((void*)pSol);		
	}
	else {
		int nOldColor = m_pWorldDraw->subEntityTraits().color();
		AcDbObjectId idOldLayer = m_pWorldDraw->subEntityTraits().layerId();
		AcDbObjectId idOldLtype = m_pWorldDraw->subEntityTraits().lineTypeId();
		m_pWorldDraw->subEntityTraits().setColor(m_color);
		m_pWorldDraw->subEntityTraits().setLayer(m_layerId);
		m_pWorldDraw->subEntityTraits().setLineType(m_ltypeId);
//		m_pWorldDraw->subEntityTraits().setSelectionMarker(-1);	// 모두 -1

//		2002 API로 사용하면.pSol->worldDraw 가능하나.. 2000에서는 안됌..
		pSol->worldDraw(m_pWorldDraw);	
		delete pSol;
//		AcGiDrawable* pDbl;
//		pDbl = pSol->drawable();
//		m_pWorldDraw->geometry().draw(pDbl);
//		delete pSol;

		m_pWorldDraw->subEntityTraits().setColor(nOldColor);
		m_pWorldDraw->subEntityTraits().setLayer(idOldLayer);		
		m_pWorldDraw->subEntityTraits().setLineType(idOldLtype);
	}
	return true;
}

