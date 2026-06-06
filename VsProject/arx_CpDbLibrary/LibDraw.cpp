// LibDraw.cpp: implementation of the LibDraw class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "resource.h"
#include "LibDraw.h"

//#include "xac.h"	//-- by iknow... 2006.6.9 --// CommonArx의 xac.h 로 통합..


#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif


#define AIRCON_DECO_VAL	30.0
#define DOOR_THICK_VAL	50.0
#define OFFSET_VAL		12.5


//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

LibDraw::LibDraw()
{
	InitData();
}

LibDraw::~LibDraw()
{

}

BOOL LibDraw::setDrawData(const LibData &data, int nColor, const CString& strLayer, bool bMark)
{
	m_LibData = data;

	CString strHor, strVer, strBuf;
	CTokenizer tok(m_LibData.m_strSize, _T("*xX"));	
	tok.Next(strHor);
	tok.Next(strBuf);
	tok.Next(strVer);
	if (strHor.IsEmpty() || strBuf.IsEmpty() || strVer.IsEmpty())
		return FALSE;
	if (!(m_lHorSize = _ttol(strHor)) || !(m_lVerSize = _ttol(strVer)))	
		return FALSE;

	m_bMark = bMark;
	xacSetEntProp(strLayer, nColor);
	return TRUE;
}

BOOL LibDraw::draw()
{
	if(m_LibData.m_strCode.IsEmpty()
		|| m_LibData.m_strSize.IsEmpty()
		|| m_LibData.m_strType.IsEmpty() )		return FALSE;

	AcGePoint3d pt;
	xacSetVarInt(_T("OSMODE"), XAC_OS_INT + XAC_OS_MID + XAC_OS_INT + XAC_OS_PER );		
	if(xacGetPoint(_T("\n>> 삽입될 기준점을 지정 하세요:"), m_ptBase)!=RTNORM) return TRUE;		
	xacSetVarInt(_T("OSMODE"),XAC_OS_NONE );	


	int ret = xacGetPoint(m_ptBase, _T("\n>> 삽입될 각도를 지정 하세요:"), pt);	
	if (ret==RTCAN)	return TRUE;
	else if (ret==RTNONE)
		m_dBAng = 0;
	else if (ret==RTNORM)
		m_dBAng = xacAngle(m_ptBase, pt);

	if (!_tcscmp(m_LibData.m_strCode, _T("냉장고"))) {	
		drawFridge();
	}else if (!_tcscmp(m_LibData.m_strCode, _T("세탁기"))) {	
		drawWasher();
	}else if (!_tcscmp(m_LibData.m_strCode, _T("에어컨"))) {	
		drawAircon();
	}

//	MakeGroup();
	return TRUE;
}

void LibDraw::DrawBox(AcGePoint3d bpt, double dAng, double dWidth, double dThick, bool bMark)	// dThick 가로.
{
	AcGePoint3dArray pa;
	AcGePoint3d pt;
	AcDbObjectId oid;

	pa.append(bpt);
	xacPolar(bpt, dAng, dThick, pt);			pa.append(pt);
	xacPolar(pt, dAng+XDTR(90), dWidth, pt);	pa.append(pt);
	xacPolar(pt, dAng-XDTR(180), dThick, pt);	pa.append(pt);

	oid=xacCreatePolyline(pa, TRUE, TRUE);
	m_objArr.append(oid);

	if (bMark) {	// x 마크.
		oid=xacCreateLine(pa[0], pa[2], TRUE);
		m_objArr.append(oid);
		oid=xacCreateLine(pa[1], pa[3], TRUE);
		m_objArr.append(oid);
	}
}

BOOL LibDraw::drawWasher()
{
	AcDbObjectId oid;
	AcGePoint3d pt;

	if (!_tcscmp(m_LibData.m_strType, _T("일반"))) {	

		AcGePoint3dArray pa1;
		pa1.append(m_ptBase);
		xacPolar(m_ptBase, m_dBAng, m_lHorSize, pt);			pa1.append(pt);
		xacPolar(pt, m_dBAng+XDTR(90), m_lVerSize, pt);			pa1.append(pt);
		xacPolar(pt, m_dBAng-XDTR(180), m_lHorSize, pt);		pa1.append(pt);
		
		oid=xacCreatePolyline(pa1, TRUE, TRUE);
		m_objArr.append(oid);
		
		if (m_bMark) {	// x 마크.
			oid = xacCreateLine(pa1[0], pa1[2], TRUE);
			m_objArr.append(oid);
			oid = xacCreateLine(pa1[1], pa1[3], TRUE);
			m_objArr.append(oid);
		}

	} else {	// 드럼형.

		AcGePoint3dArray pa1, pa2, pa3;
		double dMainVer = m_lVerSize - (DOOR_THICK_VAL+OFFSET_VAL);

		pa1.append(m_ptBase);
		xacPolar(m_ptBase, m_dBAng, m_lHorSize, pt);			pa1.append(pt);
		xacPolar(pt, m_dBAng+XDTR(90), DOOR_THICK_VAL, pt);		pa1.append(pt);
		xacPolar(pt, m_dBAng-XDTR(180), m_lHorSize, pt);		pa1.append(pt);

		xacPolar(pa1[3], m_dBAng+XDTR(90), OFFSET_VAL, pt);		pa2.append(pt);
		xacPolar(pt, m_dBAng, m_lHorSize, pt);					pa2.append(pt);
		xacPolar(pt, m_dBAng+XDTR(90), dMainVer, pt);			pa2.append(pt);
		xacPolar(pt, m_dBAng-XDTR(180), m_lHorSize, pt);		pa2.append(pt);

		RectOffsetArray(pa2, pa3, OFFSET_VAL);

		oid=xacCreatePolyline(pa1, TRUE, TRUE);
		m_objArr.append(oid);
		oid=xacCreatePolyline(pa2, TRUE, TRUE);
		m_objArr.append(oid);
		oid=xacCreatePolyline(pa3, TRUE, TRUE);
		m_objArr.append(oid);
		
		if (m_bMark) {	// x 마크.
			oid = xacCreateLine(pa3[0], pa3[2], TRUE);
			m_objArr.append(oid);
			oid = xacCreateLine(pa3[1], pa3[3], TRUE);
			m_objArr.append(oid);
		}
	}
	return TRUE;
}

BOOL LibDraw::drawAircon()
{
	AcDbObjectId oid;
	AcGePoint3d pt;

	if (!_tcscmp(m_LibData.m_strType, _T("벽걸이형"))) {	
		AcGePoint3dArray pa1, pa2;		
		pa1.append(m_ptBase);
		xacPolar(m_ptBase, m_dBAng, m_lHorSize, pt);			pa1.append(pt);
		xacPolar(pt, m_dBAng+XDTR(90), m_lVerSize, pt);			pa1.append(pt);
		xacPolar(pt, m_dBAng-XDTR(180), m_lHorSize, pt);		pa1.append(pt);
		
		xacPolar(pa1[0], m_dBAng, OFFSET_VAL, pt);				pa2.append(pt);
		xacPolar(pa1[1], m_dBAng, -OFFSET_VAL, pt);				pa2.append(pt);
		xacPolar(pa1[2], m_dBAng, -OFFSET_VAL, pt);				pa2.append(pt);
		xacPolar(pa1[3], m_dBAng, OFFSET_VAL, pt);				pa2.append(pt);
		
		oid=xacCreatePolyline(pa1, TRUE, TRUE);
		m_objArr.append(oid);
		oid=xacCreateLine(pa2[0], pa2[3], TRUE);
		m_objArr.append(oid);
		oid=xacCreateLine(pa2[1], pa2[2], TRUE);
		m_objArr.append(oid);
	} else {
		AcGePoint3dArray pa1, pa2, pa3;		
		pa1.append(m_ptBase);
		xacPolar(m_ptBase, m_dBAng, m_lHorSize, pt);			pa1.append(pt);
		xacPolar(pt, m_dBAng+XDTR(90), m_lVerSize, pt);			pa1.append(pt);
		xacPolar(pt, m_dBAng-XDTR(180), m_lHorSize, pt);		pa1.append(pt);
		
		xacPolar(pa1[0], m_dBAng, OFFSET_VAL, pt);				pa2.append(pt);
		xacPolar(pa1[1], m_dBAng, -OFFSET_VAL, pt);				pa2.append(pt);
		xacPolar(pa1[2], m_dBAng, -OFFSET_VAL, pt);				pa2.append(pt);
		xacPolar(pa1[3], m_dBAng, OFFSET_VAL, pt);				pa2.append(pt);
		
		xacPolar(pa2[0], m_dBAng+XDTR(90), AIRCON_DECO_VAL, pt);	pa3.append(pt);
		xacPolar(pa2[1], m_dBAng+XDTR(90), AIRCON_DECO_VAL, pt);	pa3.append(pt);
		xacPolar(pa3[1], m_dBAng+XDTR(90), OFFSET_VAL, pt);			pa3.append(pt);
		xacPolar(pa3[0], m_dBAng+XDTR(90), OFFSET_VAL, pt);			pa3.append(pt);	
		
		oid=xacCreatePolyline(pa1, TRUE, TRUE);
		m_objArr.append(oid);
		oid=xacCreateLine(pa2[0], pa2[3], TRUE);
		m_objArr.append(oid);
		oid=xacCreateLine(pa2[1], pa2[2], TRUE);
		m_objArr.append(oid);
		
		oid=xacCreateLine(pa3[0], pa3[1], TRUE);
		m_objArr.append(oid);
		oid=xacCreateLine(pa3[2], pa3[3], TRUE);
		m_objArr.append(oid);
	}
	return TRUE;
}

// 오픈 표시 그리기.
BOOL LibDraw::drawFridge()
{
	AcGePoint3d pt;
	AcDbObjectId oid;

	if (!_tcscmp(m_LibData.m_strType, _T("양문형"))) {	
		double d1Hor = (m_lHorSize/3 - OFFSET_VAL);		// 내부 사각형 가로
		AcGePoint3dArray pa1, pa2, pa3, pa4, pa5;
		double d1Ver = m_lVerSize - (DOOR_THICK_VAL+OFFSET_VAL*3);

		pa1.append(m_ptBase);
		xacPolar(m_ptBase, m_dBAng, d1Hor+OFFSET_VAL, pt);			pa1.append(pt);
		xacPolar(pt, m_dBAng+XDTR(90), DOOR_THICK_VAL, pt);			pa1.append(pt);
		xacPolar(pa1[0], m_dBAng+XDTR(90), DOOR_THICK_VAL, pt);		pa1.append(pt);

		xacPolar(pa1[1], m_dBAng, OFFSET_VAL, pt);					pa2.append(pt);
		xacPolar(pt, m_dBAng, d1Hor*2+OFFSET_VAL, pt);				pa2.append(pt);
		xacPolar(pt, m_dBAng+XDTR(90), DOOR_THICK_VAL, pt);			pa2.append(pt);
		xacPolar(pa2[0], m_dBAng+XDTR(90), DOOR_THICK_VAL, pt);		pa2.append(pt);

		xacPolar(pa1[3], m_dBAng+XDTR(90), OFFSET_VAL, pt);			pa3.append(pt);
		xacPolar(pt, m_dBAng, m_lHorSize, pt);						pa3.append(pt);
		xacPolar(pt, m_dBAng+XDTR(90), d1Ver+OFFSET_VAL*2, pt);		pa3.append(pt);
		xacPolar(pa3[0], m_dBAng+XDTR(90), d1Ver+OFFSET_VAL*2, pt);	pa3.append(pt);

		xacPolar(pa3[0], m_dBAng, OFFSET_VAL, pt);
		xacPolar(pt, m_dBAng+XDTR(90), OFFSET_VAL, pt);				pa4.append(pt);
		xacPolar(pt, m_dBAng, d1Hor, pt);							pa4.append(pt);
		xacPolar(pt, m_dBAng+XDTR(90), d1Ver, pt);					pa4.append(pt);
		xacPolar(pa4[0], m_dBAng+XDTR(90), d1Ver, pt);				pa4.append(pt);

		xacPolar(pa4[1], m_dBAng, OFFSET_VAL, pt);					pa5.append(pt);
		xacPolar(pt, m_dBAng, d1Hor*2, pt);							pa5.append(pt);
		xacPolar(pt, m_dBAng+XDTR(90), d1Ver, pt);					pa5.append(pt);
		xacPolar(pa5[0], m_dBAng+XDTR(90), d1Ver, pt);				pa5.append(pt);

		oid=xacCreatePolyline(pa1, TRUE, TRUE);
		m_objArr.append(oid);
		oid=xacCreatePolyline(pa2, TRUE, TRUE);
		m_objArr.append(oid);
		oid=xacCreatePolyline(pa3, TRUE, TRUE);
		m_objArr.append(oid);
		oid=xacCreatePolyline(pa4, TRUE, TRUE);
		m_objArr.append(oid);
		oid=xacCreatePolyline(pa5, TRUE, TRUE);
		m_objArr.append(oid);
		
		if (m_bMark) {	// x 마크.
			oid = xacCreateLine(pa4[0], pa4[2], TRUE);
			m_objArr.append(oid);
			oid = xacCreateLine(pa4[1], pa4[3], TRUE);
			m_objArr.append(oid);

			oid = xacCreateLine(pa5[0], pa5[2], TRUE);
			m_objArr.append(oid);
			oid = xacCreateLine(pa5[1], pa5[3], TRUE);
			m_objArr.append(oid);
		}
	} else {	// 단문형.
		AcGePoint3dArray pa1, pa2, pa3;
		double dMainVer = m_lVerSize - (DOOR_THICK_VAL+OFFSET_VAL);

		pa1.append(m_ptBase);
		xacPolar(m_ptBase, m_dBAng, m_lHorSize, pt);			pa1.append(pt);
		xacPolar(pt, m_dBAng+XDTR(90), DOOR_THICK_VAL, pt);		pa1.append(pt);
		xacPolar(pt, m_dBAng-XDTR(180), m_lHorSize, pt);		pa1.append(pt);

		xacPolar(pa1[3], m_dBAng+XDTR(90), OFFSET_VAL, pt);		pa2.append(pt);
		xacPolar(pt, m_dBAng, m_lHorSize, pt);					pa2.append(pt);
		xacPolar(pt, m_dBAng+XDTR(90), dMainVer, pt);			pa2.append(pt);
		xacPolar(pt, m_dBAng-XDTR(180), m_lHorSize, pt);		pa2.append(pt);

		RectOffsetArray(pa2, pa3, OFFSET_VAL);

		oid=xacCreatePolyline(pa1, TRUE, TRUE);
		m_objArr.append(oid);
		oid=xacCreatePolyline(pa2, TRUE, TRUE);
		m_objArr.append(oid);
		oid=xacCreatePolyline(pa3, TRUE, TRUE);
		m_objArr.append(oid);
		
		if (m_bMark) {	// x 마크.
			oid = xacCreateLine(pa3[0], pa3[2], TRUE);
			m_objArr.append(oid);
			oid = xacCreateLine(pa3[1], pa3[3], TRUE);
			m_objArr.append(oid);
		}
	}	
	return TRUE;
}

BOOL LibDraw::RectOffsetArray(const AcGePoint3dArray& pa, AcGePoint3dArray& rpa, double dOffset)
{
	AcGePoint3d pt;
	xacPolar(pa[0], m_dBAng, dOffset, pt);
	xacPolar(pt, m_dBAng+XDTR(90), dOffset, pt);
	rpa.append(pt);
	xacPolar(pa[1], m_dBAng-XDTR(180), dOffset, pt);
	xacPolar(pt, m_dBAng+XDTR(90), dOffset, pt);
	rpa.append(pt);
	xacPolar(pa[2], m_dBAng-XDTR(180), dOffset, pt);
	xacPolar(pt, m_dBAng-XDTR(90), dOffset, pt);
	rpa.append(pt);
	xacPolar(pa[3], m_dBAng, dOffset, pt);
	xacPolar(pt, m_dBAng-XDTR(90), dOffset, pt);
	rpa.append(pt);
	return TRUE;
}

void LibDraw::InitData()
{
	m_LibData.m_strCode=_T("");
	m_LibData.m_strMaker=_T("");
	m_LibData.m_strCapa=_T("");
	m_LibData.m_strSize=_T("");
	m_LibData.m_strModel=_T("");
	m_LibData.m_strType=_T("");
	m_LibData.m_strFile=_T("");
}

void LibDraw::MakeGroup()
{
	CString strName;

	strName=GetGroupName();

	AcDbGroup       *pGroup = new AcDbGroup;
	AcDbObjectId     groupObjectId;
	AcDbDictionary  *pGroupDict = NULL;

	acdbCurDwg()->getGroupDictionary(pGroupDict, AcDb::kForWrite);
	pGroupDict->setAt((LPCTSTR)strName, pGroup, groupObjectId);
	pGroupDict->close();
	
	for(int i=0;i<m_objArr.length();i++){
		pGroup->append(m_objArr.at(i));
	}	

	pGroup->close();
}

CString LibDraw::GetGroupName()
{
	AcDbDictionary *pGroupDict;
    acdbCurDwg()->getGroupDictionary(pGroupDict,AcDb::kForRead);
	
	int count=0;
	CString strName;

	for(;;){
		strName.Format(_T("ESS0%d"),count);	
		if(pGroupDict->has((LPCTSTR)strName)== Adesk::kFalse ) break;
		count++;		
	} 
    pGroupDict->close();

	return strName;
}