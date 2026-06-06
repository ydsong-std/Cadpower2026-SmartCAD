// wkDrawLine.cpp: implementation of the wkDrawLine class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "wkDrawLine.h"




#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

wkDrawLine::wkDrawLine()
{
	m_pWorldDraw = NULL;
	m_layerId = AcDbObjectId::kNull;
	m_ltypeId = AcDbObjectId::kNull;
	m_normal = AcGeVector3d(0,0,1);
	m_color = 7;
}

wkDrawLine::~wkDrawLine()
{

}

bool wkDrawLine::draw(const AcGePoint3dArray& array)
{
	for(int i=0;i<array.length()-1;i++)
		draw(array.at(i), array.at(i+1));
	return true;
}

bool wkDrawLine::draw(const AcGePoint3d& pt0, const AcGePoint3d& pt1)
{
	AcGePoint3d ptList[2];
	ptList[0] = pt0;
	ptList[1] = pt1;

	if (m_pWorldDraw==NULL) {
		AcDbLine* pLine = new AcDbLine(ptList[0], ptList[1]);
		pLine->setColorIndex((Adesk::UInt16)m_color);
		pLine->setLayer(m_layerId);
		pLine->setLinetype(m_ltypeId);
		m_arrExplodeEnt.append((void*)pLine);		
	}
	else {
		int nOldColor = m_pWorldDraw->subEntityTraits().color();
		AcDbObjectId idOldLayer = m_pWorldDraw->subEntityTraits().layerId();
		AcDbObjectId idOldLtype = m_pWorldDraw->subEntityTraits().lineTypeId();
		m_pWorldDraw->subEntityTraits().setColor(m_color);
		m_pWorldDraw->subEntityTraits().setLayer(m_layerId);
		m_pWorldDraw->subEntityTraits().setLineType(m_ltypeId);
//		m_pWorldDraw->subEntityTraits().setSelectionMarker(-1);	// ¸ðµÎ -1

		m_pWorldDraw->geometry().polyline(2, ptList);	
		
		m_pWorldDraw->subEntityTraits().setColor(nOldColor);
		m_pWorldDraw->subEntityTraits().setLayer(idOldLayer);		
		m_pWorldDraw->subEntityTraits().setLineType(idOldLtype);
	}
	return true;
}