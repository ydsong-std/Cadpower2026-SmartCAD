// StairSymList.cpp: implementation of the CStairSymList class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "stdarx.h"
#include "resource.h"
#include "StairSymList.h"
#include "dbelipse.h"

#include "C_common.h" // added by lado

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "adsdlg.h"
//#include "common.h" // added by lado

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CStairSymList::CStairSymList(CString name, double height, CString shape)
: m_Name(name), m_Height(height), m_Shape(shape)
{

}

CStairSymList::~CStairSymList()
{

}

void CStairSymList::Draw(ads_point fp, ads_point lp)
{
	ads_point pt1, pt2, pt3, pt4, pt5, pt6;
	TCHAR clayer[22]; 

	get_clayer(clayer);

	setlayer(STAIR_LAYER);

	DrawBox(fp, lp);
	
	pt1[X] = pt5[X] = pt3[X] = 0.65*fp[X] + 0.35*lp[X];
	pt2[X] = pt6[X] = pt4[X] = 0.35*fp[X] + 0.65*lp[X];
	pt1[Y] = pt2[Y] = fp[Y];
	pt3[Y] = pt4[Y] = lp[Y];
	pt5[Y] = pt6[Y] = 0.5*fp[Y] + 0.5*lp[Y];
	pt1[Z] = pt2[Z] = fp[Z];
	pt3[Z] = pt4[Z] = lp[Z];
	pt5[Z] = pt6[Z] = lp[Z];

	AcDbLine *pLine1 = new AcDbLine(asPnt3d(pt1), asPnt3d(pt3));
	AcDbLine *pLine2 = new AcDbLine(asPnt3d(pt2), asPnt3d(pt4));
	AcDbLine *pLine3 = new AcDbLine(asPnt3d(pt1), asPnt3d(pt6));
	AcDbLine *pLine4 = new AcDbLine(asPnt3d(pt3), asPnt3d(pt6));
	AcDbLine *pLine5 = new AcDbLine(asPnt3d(pt5), asPnt3d(pt6));
	PostToDb(pLine1);
	PostToDb(pLine2);
	PostToDb(pLine3);
	PostToDb(pLine4);
	PostToDb(pLine5);
	pLine1->close();
	pLine2->close();
	pLine3->close();
	pLine4->close();
	pLine5->close();

	ads_point cenPt;
	cenPt[X] = (fp[X]+lp[X])/2.0;
	cenPt[Y] = (fp[Y]+lp[Y])/2.0;
	cenPt[Z] = fp[Z];

	setlayer(MARK_LAYER);
/*
	m_Shape.MakeUpper();
	if (m_Shape == "Circle") DrawCircle(cenPt);
	else if (m_Shape == "Ellipse") DrawEllipse(cenPt);
	else if (m_Shape == "Box") DrawBox2(cenPt);
	else if (m_Shape == "Diamond") DrawDiamond(cenPt);
	else if (m_Shape == "Hexagon") DrawHexa(cenPt);
*/
	if (m_Shape == _T("원형")) DrawCircle(cenPt); 
	else if (m_Shape == _T("타원형")) DrawEllipse(cenPt); 
	else if (m_Shape == _T("직사각형")) DrawBox2(cenPt); 
	else if (m_Shape == _T("마름모")) DrawDiamond(cenPt); 
	else if (m_Shape == _T("육각형")) DrawHexa(cenPt); 
	
	set_clayer(clayer);//setlayer와 set_clayer의 차이점은...?
}

void CStairSymList::DrawCircle(ads_point cenPt)
{
	AcGeVector3d normal(0.0 ,0.0 ,1.0);

	AcDbCircle *pCircle = new AcDbCircle(asPnt3d(cenPt), normal, m_Height*m_Name.GetLength()*0.5);
	PostToDb(pCircle);
	pCircle->close();

	DrawText(cenPt, m_Name, m_Height);
}

void CStairSymList::DrawEllipse(ads_point cenPt)
{
	AcGeVector3d normal(0.0 ,0.0 ,1.0);
	AcGeVector3d majorAxis(m_Height*m_Name.GetLength()*0.5, 0.0, 0.0);

	AcDbEllipse *pEllipse = new AcDbEllipse(asPnt3d(cenPt), normal, majorAxis, 0.7);
	PostToDb(pEllipse);
	pEllipse->close();

	DrawText(cenPt, m_Name, m_Height);
}

void CStairSymList::DrawBox2(ads_point cenPt)
{
	ads_point pt1, pt2;

	pt1[Y] = cenPt[Y] + 0.6*m_Height;
	pt2[Y] = cenPt[Y] - 0.6*m_Height;
	pt1[X] = cenPt[X] - m_Height*m_Name.GetLength()*0.5;
	pt2[X] = cenPt[X] + m_Height*m_Name.GetLength()*0.5;
	pt1[Z] = pt2[Z] = cenPt[Z];
	DrawBox(pt1, pt2);

	DrawText(cenPt, m_Name, m_Height);
}

void CStairSymList::DrawDiamond(ads_point cenPt)
{
	ads_point pt1, pt2, pt3, pt4;

	pt1[X] = cenPt[X] - m_Height*m_Name.GetLength()*0.7;
	pt3[X] = cenPt[X] + m_Height*m_Name.GetLength()*0.7;
	pt2[X] = pt4[X] = cenPt[X];
	pt1[Y] = pt3[Y] = cenPt[Y];
	pt2[Y] = cenPt[Y] - m_Height;
	pt4[Y] = cenPt[Y] + m_Height;

	AcDbLine *pLine1 = new AcDbLine(asPnt3d(pt1), asPnt3d(pt2));
	AcDbLine *pLine2 = new AcDbLine(asPnt3d(pt2), asPnt3d(pt3));
	AcDbLine *pLine3 = new AcDbLine(asPnt3d(pt3), asPnt3d(pt4));
	AcDbLine *pLine4 = new AcDbLine(asPnt3d(pt4), asPnt3d(pt1));
	PostToDb(pLine1);
	PostToDb(pLine2);
	PostToDb(pLine3);
	PostToDb(pLine4);
	pLine1->close();
	pLine2->close();
	pLine3->close();
	pLine4->close();
	
	DrawText(cenPt, m_Name, m_Height);
}

void CStairSymList::DrawHexa(ads_point cenPt)
{
	ads_point pt1, pt2, pt3, pt4, pt5, pt6;

	ads_real width = m_Height*m_Name.GetLength();

	ads_polar(cenPt, 0., width*0.5, pt1);
    ads_polar(cenPt, 1.0471973328, width*0.5, pt2);
    ads_polar(cenPt, 2.0943946656, width*0.5, pt3);
    ads_polar(cenPt, PI, width*0.5, pt4);
    ads_polar(cenPt, PI+1.0471973328, width*0.5, pt5);
    ads_polar(cenPt, PI+2.0943946656, width*0.5, pt6);

	AcDbLine *pLine1 = new AcDbLine(asPnt3d(pt1), asPnt3d(pt2));
	AcDbLine *pLine2 = new AcDbLine(asPnt3d(pt2), asPnt3d(pt3));
	AcDbLine *pLine3 = new AcDbLine(asPnt3d(pt3), asPnt3d(pt4));
	AcDbLine *pLine4 = new AcDbLine(asPnt3d(pt4), asPnt3d(pt5));
	AcDbLine *pLine5 = new AcDbLine(asPnt3d(pt5), asPnt3d(pt6));
	AcDbLine *pLine6 = new AcDbLine(asPnt3d(pt6), asPnt3d(pt1));
	PostToDb(pLine1);
	PostToDb(pLine2);
	PostToDb(pLine3);
	PostToDb(pLine4);
	PostToDb(pLine5);
	PostToDb(pLine6);
	pLine1->close();
	pLine2->close();
	pLine3->close();
	pLine4->close();
	pLine5->close();
	pLine6->close();

	DrawText(cenPt, m_Name, m_Height);
}
