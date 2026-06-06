// wkDrawBlock.cpp: implementation of the wkDrawBlock class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "wkDrawBlock.h"



#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

wkDrawBlock::wkDrawBlock()
{
	m_blkId = AcDbObjectId::kNull;
}

wkDrawBlock::~wkDrawBlock()
{

}

bool wkDrawBlock::draw(const AcGePoint3d& insert)
{
	AcDbBlockReference* pRef;
	if(!(pRef = new AcDbBlockReference))
		return false;
	pRef->setBlockTableRecord(m_blkId);
	pRef->setBlockTransform(m_Mat);

	if (m_pWorldDraw==NULL) {
		pRef->setColorIndex((Adesk::UInt16)m_color);
		pRef->setLayer(m_layerId);
		m_arrExplodeEnt.append((void*)pRef);	
	}
	else {

		int nOldColor = m_pWorldDraw->subEntityTraits().color();
//		AcDbObjectId idOldLayer = m_pWorldDraw->subEntityTraits().layerId();
		AcDbObjectId idOldLtype = m_pWorldDraw->subEntityTraits().lineTypeId();
		m_pWorldDraw->subEntityTraits().setColor(m_color);
//		m_pWorldDraw->subEntityTraits().setLayer(m_layerId);		// 레이어 설정은 충돌남.
		m_pWorldDraw->subEntityTraits().setLineType(m_ltypeId);
//		m_pWorldDraw->subEntityTraits().setSelectionMarker(-1);	// 모두 -1

		pRef->worldDraw(m_pWorldDraw);
		delete pRef;
		m_pWorldDraw->subEntityTraits().setColor(nOldColor);
//		m_pWorldDraw->subEntityTraits().setLayer(idOldLayer);
		m_pWorldDraw->subEntityTraits().setLineType(idOldLtype);
	}
	return true;
}
