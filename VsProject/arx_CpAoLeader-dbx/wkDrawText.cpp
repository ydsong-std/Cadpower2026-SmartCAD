// wkDrawText.cpp: implementation of the wkDrawText class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "wkDrawText.h"



#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

wkDrawText::wkDrawText()
{
	m_jst = kTxtMiddleLeft;
	m_size = 2.5;
	m_dir = AcGeVector3d(1,0,0);
}

wkDrawText::~wkDrawText()
{

}

void wkDrawText::setTextstyle(const TCHAR* styname) 
{
	AcDbDatabase * pDb;
	pDb = acdbHostApplicationServices()->workingDatabase();
	if (styname)
		AcDbSymbolUtilities::getTextStyleId(m_txtSty, styname, pDb);
	else
		m_txtSty = pDb->textstyle();

	setAcGiStyle();
}

void wkDrawText::setTextstyle(AcDbObjectId styleId)
{
	m_txtSty = styleId;
	setAcGiStyle();
}

void wkDrawText::setAcGiStyle()
{
	fromAcDbTextStyle(m_AcGiText, m_txtSty);
	m_AcGiText.loadStyleRec();
	m_AcGiText.setTextSize(m_size);
}

// 딴방법도 있을텐데.. 우선..
double wkDrawText::calcRotation()
{
	AcGePoint3d pt1, pt2;
	pt2 = pt1 + m_dir;
	return acutAngle(asDblArray(pt1), asDblArray(pt2));
}

void wkDrawText::calcDrawPoint(const AcGePoint3d& opt, AcGePoint3d& npt, const TCHAR* str) 
{
	AcGePoint2d min, max;
	m_AcGiText.extentsBox(str, Adesk::kTrue, -1, Adesk::kTrue, min, max, m_pWorldDraw);

	AcGeVector3d wVec, hVec;
	wVec = hVec = m_dir;

	wVec = wVec.normalize() * max.x;

	hVec = m_normal.crossProduct(hVec);
	hVec = hVec.normalize() * max.y;

	switch (m_jst) {
	case kTxtTopLeft :			npt = opt - hVec;				break;
	case kTxtTopCenter :		npt = opt - wVec/2- hVec;		break;
	case kTxtTopRight :		npt = opt - wVec - hVec;		break;
		
	case kTxtMiddleLeft :		npt = opt - hVec/2;				break;
	case kTxtMiddleCenter :	npt = opt - wVec/2 - hVec/2;	break;
	case kTxtMiddleRight : 	npt = opt - wVec - hVec/2;		break;
		
	case kTxtBottomLeft :		npt = opt;						break;
	case kTxtBottomCenter :	npt = opt - wVec/2;				break;
	case kTxtBottomRight :		npt = opt - wVec;				break;
	default :				npt = opt;						break;
	}
}

bool wkDrawText::draw(const AcGePoint3d& opt, const TCHAR* str) 
{
	AcGePoint3d npt;
	calcDrawPoint(opt, npt, str);

	if (m_pWorldDraw==NULL) {
		AcDbText* pTxt = new AcDbText;
//-- by iknow... 2006.6.28 --//
		pTxt->setPosition(npt);
//		pTxt->setPosition(opt);
		pTxt->setTextString(str);
		pTxt->setTextStyle(m_txtSty);
		pTxt->setHeight(m_size);
		pTxt->setRotation(calcRotation());
		pTxt->setColorIndex((Adesk::UInt16)m_color);
		pTxt->setLayer(m_layerId);
		m_arrExplodeEnt.append((void*)pTxt);		
	}
	else {
		int nOldColor = m_pWorldDraw->subEntityTraits().color();
		AcDbObjectId idOldLayer = m_pWorldDraw->subEntityTraits().layerId();
//		m_pWorldDraw->subEntityTraits().setSelectionMarker(-1);	// 모두 -1
		
		m_pWorldDraw->subEntityTraits().setColor(m_color);
		m_pWorldDraw->subEntityTraits().setLayer(m_layerId);
		m_pWorldDraw->geometry().text(npt, m_normal, m_dir, str, -1, 0, m_AcGiText);
		
		m_pWorldDraw->subEntityTraits().setColor(nOldColor);
		m_pWorldDraw->subEntityTraits().setLayer(idOldLayer);	
	}
	return true;
}