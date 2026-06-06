
#include "stdafx.h"
#include "utility.h"
#include <math.h>
#include <getol.h>
#include <gemat3d.h>
#include "acestext.h"


#define  PI   3.14159265358979323846

//////////////////////////////////////////////////////////////////////
double dtr (const double dgr)
{
    double rad;

    rad = PI *  dgr / 180.0;
    return (rad);
}
//////////////////////////////////////////////////////////////////////
double rtd (const double red)
{
    double deg;

    deg = red * 180.0 / PI;
    return (deg);
}
//////////////////////////////////////////////////////////////////////
double RoundUp(const double value, const int degitno)
{
    double no, round, fr;

    no = pow(10.0, degitno);
    fr = 0.5;
    round = floor(value * no + fr) / no;
    return (round);
}

//////////////////////////////////////////////////////////////////////
double RoundDn(const double value, const int degitno)
{
    double no, round;

    no = pow(10.0, degitno);
    round = floor(value * no) / no;
    return (round);
}

//-- ryu code... 2007.12.7 --//
//////////////////////////////////////////////////////////////////////
//--> 0.5 -> 0.4999999996 으로 인식되는 문제 해결하기 위해
double CheckDoubleError(const double value, const int degitno)
{
	double r_value = value;
	r_value *= (int)pow(10.0, degitno);	
	r_value = floor(r_value+0.50000001);    
	for (int i=0;i<degitno;i++)
		r_value /= (int)pow(10.0, 1);	  

	return r_value;
}

//////////////////////////////////////////////////////////////////////////////////
//  두 선분이 교차하는지, 교차하지 않는지, 아니면 한선분의 끝점이 다른선분에
//  포함되는지를 판단하는 함수.
//  교차하는 경우 return 1
//  교차하지 않는 경우 return -1
//  한선분의 끝점이 다른선분에 포함되는 경우 return 0
//
int IsLineIntersection(AcGePoint3d Line1pt1, AcGePoint3d Line1pt2,
					   AcGePoint3d Line2pt1, AcGePoint3d Line2pt2)
{
    int rc;
    ads_point pc;

	rc = ads_inters(asDblArray(Line1pt1), asDblArray(Line1pt2),
					asDblArray(Line2pt1), asDblArray(Line2pt2), 
					1, pc);
    if (rc != RTNORM) return(-1); //전혀 교차되지 않는다.

	AcGePoint3d ptc;
	ptc.set(pc[X], pc[Y], pc[Z]);

	if (RoundUp(ptc.distanceTo(Line2pt1), 2) == 0.0) return(0); //끝점이 교차된다.
	if (RoundUp(ptc.distanceTo(Line2pt2), 2) == 0.0) return(0); //끝점이 교차된다.

	return(1); //완전교차된다.

}
//////////////////////////////////////////////////////////////////////
double GetAngle3Point (AcGePoint3d p1, AcGePoint3d p2, AcGePoint3d p3)
{
    double ag1, ag2, retangle;

    ag1 = ads_angle(asDblArray(p1), asDblArray(p2));
    ag2 = ads_angle(asDblArray(p2), asDblArray(p3));

    if ((ag1 >= dtr(0)) && (ag1 < dtr(90))) {
        if (ag2 < ag1)
            retangle = (dtr(90) - ag1) + dtr(90) + ag2;
        if ((ag2 > ag1) && (ag2 < (ag1 + dtr(180))))
            retangle = (ag1 + dtr(180)) - ag2;
        if (ag2 > (ag1 + dtr(180)))
            retangle = ag2 - dtr(180) - ag1;
    }
    else if ((ag1 >= dtr(90)) && (ag1 < dtr(180))) {
        if (ag2 < ag1)
            retangle = (dtr(180) - ag1) + ag2;
        if ((ag2 > ag1) && (ag2 < (ag1 + dtr(180))))
            retangle = dtr(360) - (dtr(180) - ag1) - ag2;
        if (ag2 > (ag1 + dtr(180)))
            retangle = ag2 - dtr(180) - ag1;
    }
    else if ((ag1 >= dtr(180)) && (ag1 < dtr(270))) {
        if (ag2 < (ag1 - dtr(180)))
            retangle = (ag1 - dtr(180)) - ag2;
        if ((ag2 > (ag1 - dtr(180))) && (ag2 < ag1))
            retangle = ag2 - (ag1 - dtr(180));
        if (ag2 > ag1)
            retangle = (dtr(360) - ag2) + (ag1 - dtr(180));
    }
    else if (ag1 >= dtr(270)) {
        if (ag2 < (ag1 - dtr(180)))
            retangle = dtr(180) - (dtr(360) - ag1) - ag2;
        if ((ag2 > (ag1 - dtr(180))) && (ag2 < ag1))
            retangle = ag2 - (ag1 - dtr(180));
        if (ag2 > ag1)
            retangle = (dtr(360) - ag2) + (ag1 - dtr(180));
    }
    return(retangle);
}
////////////////////////////////////////////////////////////////////////
BOOL IsTriAngle (AcGePoint3d p1, AcGePoint3d p2, AcGePoint3d p3)
{
    double a1, a2, a3, ag;

    a1 = rtd(GetAngle3Point(p1, p2, p3));
    a2 = rtd(GetAngle3Point(p2, p3, p1));
    a3 = rtd(GetAngle3Point(p3, p1, p2));

    ag = max(a1, a2);
    ag = max(ag, a3);
    if (ag > 135) return FALSE;		// 135도 이상이면 FALSE
    ag = min(a1, a2);
    ag = min(ag, a3);
    if (ag < 1) return FALSE;		// 1도 미만이면 FALSE
    return TRUE;
}

//----------------------------------------------------------------
// 새로운 레이어를 생성한다.
//----------------------------------------------------------------
Acad::ErrorStatus
CreateLayer(CString sName, Adesk::UInt16 nColor, TCHAR* szLinetype) 
{
	TCHAR *szName = sName.GetBuffer(sName.GetLength()); 

	Adesk::Boolean bHas = Adesk::kFalse;
	AcDbLayerTable* pTable;
	Acad::ErrorStatus es;
	es = acdbCurDwg()->getLayerTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) return es;
	bHas = pTable->has(szName);
	es = pTable->close();
	if (es != Acad::eOk) {
		acrx_abort(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"),  
			acadErrorStatusText(es));
	}

	if (bHas == Adesk::kTrue) {
		struct resbuf rb;
		rb.restype = RTSTR;
		rb.resval.rstring = szName;
		ads_setvar(_T("CLAYER"), &rb); 
		return Acad::eOk;
	}

	////////////////////////
	AcDbLayerTableRecord* pLayerTblRcd = new AcDbLayerTableRecord;
	if (pLayerTblRcd == NULL) return Acad::eOutOfMemory;

	es = pLayerTblRcd->setName(szName);
	if (es != Acad::eOk) {
		delete pLayerTblRcd;
		return es;
	}
	
	AcDbLayerTable* pLayerTbl;
	es = acdbCurDwg()->getLayerTable(pLayerTbl, AcDb::kForWrite);
	if (es != Acad::eOk) {
		delete pLayerTblRcd;
		return es;
	}

	AcCmColor cmColor;
	cmColor.setColorIndex(nColor);
	pLayerTblRcd->setColor(cmColor);

	AcDbLinetypeTable* pLinetypeTbl;
	es = acdbCurDwg()->getLinetypeTable(pLinetypeTbl, AcDb::kForRead);
	if (es != Acad::eOk) {
		delete pLayerTblRcd;
		Acad::ErrorStatus es2 = pLayerTbl->close();
		if (es2 != Acad::eOk) {
			acrx_abort(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"),  
				acadErrorStatusText(es2));			
		}
		return es2;
	}

	AcDbObjectId ltypeObjId;
	es = pLinetypeTbl->getAt(szLinetype, ltypeObjId);
	if (es != Acad::eOk) {
		delete pLayerTblRcd;
		Acad::ErrorStatus es2 = pLayerTbl->close();
		if (es2 != Acad::eOk) {
			acrx_abort(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"),  
				acadErrorStatusText(es2));			
		}
		return es2;
	}

	pLayerTblRcd->setLinetypeObjectId(ltypeObjId);

	es = pLayerTbl->add(pLayerTblRcd);
	if (es != Acad::eOk) {
		Acad::ErrorStatus es2 = pLayerTbl->close();
		if (es2 != Acad::eOk) {
			acrx_abort(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"),  
				acadErrorStatusText(es2));			
		}
		delete pLayerTblRcd;
		return es2;
	}
	
	es = pLayerTbl->close();
	if (es != Acad::eOk) {
		acrx_abort(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"),  
			acadErrorStatusText(es));			
	}

	es = pLayerTblRcd->close();
	if (es != Acad::eOk) {
		acrx_abort(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"),  
			acadErrorStatusText(es));			
	}

	if (es == Acad::eOk) {
		struct resbuf rb;
		rb.restype = RTSTR;
		rb.resval.rstring = szName;
		ads_setvar(_T("CLAYER"), &rb); 
	}

	return es;

}
////////////////////////////////////////////////////////////////////////
Acad::ErrorStatus
CreateLine(AcDbObjectId&		lineId, 
		   const AcGePoint3d	spt, 
		   const AcGePoint3d	ept,
		   const Adesk::UInt16	nColor)
{

	AcDbDatabase *pDb = acdbCurDwg();
	Acad::ErrorStatus es;

	struct resbuf buf;
	TCHAR szLayer[60]; 
	ads_getvar(_T("CLAYER"), &buf); 
	_tcscpy(szLayer, buf.resval.rstring); 
	free(buf.resval.rstring);

	AcDbLine* pLine = new AcDbLine;
	if (pLine == NULL) return Acad::eOutOfMemory;

	pLine->setDatabaseDefaults(pDb);
	
	AcGeVector3d normal;
	AcGeVector3d x = pDb->pucsxdir();
    AcGeVector3d y = pDb->pucsydir();
    normal = x.crossProduct(y);
    normal.normalize();
	pLine->setNormal(normal);

	pLine->setStartPoint(spt);
	pLine->setEndPoint(ept);

	pLine->setLayer(szLayer);
	pLine->setColorIndex(nColor);

	AcDbBlockTable* pTable;
	es = pDb->getBlockTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) {
		delete pLine;
		return es;
	}

	AcDbBlockTableRecord* pRecord;
	es = pTable->getAt(ACDB_MODEL_SPACE, pRecord, AcDb::kForWrite);
	if (es != Acad::eOk) {
		pTable->close();
		delete pLine;
		return es;
	}

	es = pTable->close();
	if (es != Acad::eOk) {
		acrx_abort(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"),  
			acadErrorStatusText(es));
	}

	es = pRecord->appendAcDbEntity(lineId, pLine);
	if (es != Acad::eOk) {
		pRecord->close();
		delete pLine;
		return es;
	}

	es = pRecord->close();
	if (es != Acad::eOk) {
		acrx_abort(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"),  
			acadErrorStatusText(es));
	}

	es = pLine->close();
	if (es != Acad::eOk) {
		acrx_abort(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"),  
				acadErrorStatusText(es));
	}

	return es;

}
//----------------------------------------------------------------
// 원(Circle) 엔티티를 생성한다.
//----------------------------------------------------------------
Acad::ErrorStatus
CreateCircle(AcDbObjectId&			lineId, 
			 const AcGePoint3d		cpt, 
			 const double			radius,
			 const Adesk::UInt16	nColor)
{
	AcDbDatabase *pDb = acdbCurDwg();
	Acad::ErrorStatus es;

	struct resbuf buf;
	TCHAR curlayer[60]; 
	ads_getvar(_T("CLAYER"), &buf); 
	_tcscpy(curlayer, buf.resval.rstring); 
	free(buf.resval.rstring);

	AcDbCircle* pCircle = new AcDbCircle;
	if (pCircle == NULL) return Acad::eOutOfMemory;
	
	pCircle->setDatabaseDefaults(pDb);

	AcGeVector3d normal;
	AcGeVector3d x = pDb->pucsxdir();
    AcGeVector3d y = pDb->pucsydir();
    normal = x.crossProduct(y);
    normal.normalize();
	pCircle->setNormal(normal);

	pCircle->setCenter(cpt);
	pCircle->setRadius(radius);

	pCircle->setLayer(curlayer);
	pCircle->setColorIndex(nColor);

	AcDbBlockTable* pTable;
	es = pDb->getBlockTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) {
		delete pCircle;
		return es;
	}

	AcDbBlockTableRecord* pRecord;
	es = pTable->getAt(ACDB_MODEL_SPACE, pRecord, AcDb::kForWrite);
	if (es != Acad::eOk) {
		Acad::ErrorStatus es2 = pTable->close();
		if (es2 != Acad::eOk) {
			acrx_abort(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"),  
				acadErrorStatusText(es2));
		}
		delete pCircle;
		return es;
	}

	es = pTable->close();
	if (es != Acad::eOk) {
		acrx_abort(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"),  
			acadErrorStatusText(es));
	}

	es = pRecord->appendAcDbEntity(lineId, pCircle);
	if (es != Acad::eOk) {
		Acad::ErrorStatus es2 = pRecord->close();
		if (es2 != Acad::eOk) {
			acrx_abort(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"),  
				acadErrorStatusText(es2));
		}
		delete pCircle;
		return es;
	}

	es = pRecord->close();
	if (es != Acad::eOk) {
		acrx_abort(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"),  
			acadErrorStatusText(es));
	}

	es = pCircle->close();
	if (es != Acad::eOk) {
		acrx_abort(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"),  
				acadErrorStatusText(es));
	}

	return es;

}
//----------------------------------------------------------------
// 새로운 문자유형을 생성한다.
//----------------------------------------------------------------
static int CALLBACK FindTrueTypeFontProc(ENUMLOGFONT* lpelf, NEWTEXTMETRIC* lpntm,
						  int nFontType, LPARAM lParam)
{
	if (_tcscmp((TCHAR *)lpelf->elfStyle, _T("Regular")) == 0) 
		memcpy((LOGFONT *)lParam, &lpelf->elfLogFont, sizeof(LOGFONT));
	return(TRUE);
}
//--------------------------------------------
Acad::ErrorStatus
CreateTextStyle(CString			szUniFont, 
				CString			szBigFont,
				double			height, 
				double			widthFactor, 
				double			obliquingAngle,
				Adesk::Boolean	bReverse,
				Adesk::Boolean	bUpDown, 
				Adesk::Boolean	bVertical)
{

	TCHAR Style[40]; 
	TCHAR UniFont[40]; 
	TCHAR BigFont[40]; 

	_tcscpy(UniFont, szUniFont.GetBuffer(szUniFont.GetLength())); 
	if (!szBigFont.IsEmpty()) 
		_tcscpy(BigFont, szBigFont.GetBuffer(szBigFont.GetLength())); 
 
	TCHAR drive[_MAX_DRIVE], dir[_MAX_DIR]; 
	TCHAR fname[_MAX_FNAME], ext[_MAX_EXT]; 

	if (szBigFont.IsEmpty()) 
		 _tsplitpath(UniFont, drive, dir, fname, ext); 
	else _tsplitpath(BigFont, drive, dir, fname, ext); 

	_tcscpy(Style, fname); 
	

	//먼저 입력된 szStyle과 동일한 TextStyle이 있는지 Check하여
	//있으면 Current text style로 한다.
	Acad::ErrorStatus es;
	AcDbTextStyleTable* pTable;
	es = acdbCurDwg()->getTextStyleTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) return es;

	Adesk::Boolean bHas = pTable->has(Style);
	es = pTable->close();
	if (es != Acad::eOk) {
		acrx_abort(_T("Error create text style: %d"), acadErrorStatusText(es)); 
	}

	if (bHas == Adesk::kTrue) {
		struct resbuf rb;
		rb.restype = RTSTR;
		rb.resval.rstring = Style;
		ads_setvar(_T("TEXTSTYLE"), &rb); 
		return Acad::eOk;
	}

	///////////////////////////////////////////////////////////////////
	// szStyle과 동일한 TextStyle이 없어서 새로 만든다.
	AcDbTextStyleTableRecord* pTextStyleTblRcd = new AcDbTextStyleTableRecord;
	if (pTextStyleTblRcd == NULL) return Acad::eOutOfMemory;

	es = pTextStyleTblRcd->setName(Style);
	if (es != Acad::eOk) {
		delete pTextStyleTblRcd;
		return es;
	}
	
	AcDbTextStyleTable* pTextStyleTbl;
	es = acdbCurDwg()->getTextStyleTable(pTextStyleTbl, AcDb::kForWrite);
	if (es != Acad::eOk) {
		delete pTextStyleTblRcd;
		return es;
	}

	// UniFont 파일을 지정한다.
	if (_tcsstr(UniFont, _T(".shx")) == NULL) { 
		LOGFONT Lf;
		HDC hdc = ::GetDC(adsw_acadMainWnd());
		::EnumFontFamilies(hdc, UniFont, 
			(FONTENUMPROC)FindTrueTypeFontProc, (LPARAM)&Lf);
		::ReleaseDC(adsw_acadMainWnd(), hdc);
		es = pTextStyleTblRcd->setFont(UniFont, TRUE, FALSE, 
			(Charset)Lf.lfCharSet, (Autodesk::AutoCAD::PAL::FontUtils::FontPitch)LOBYTE(Lf.lfPitchAndFamily), (Autodesk::AutoCAD::PAL::FontUtils::FontFamily)HIBYTE(Lf.lfPitchAndFamily));
		if (es != Acad::eOk) {
			delete pTextStyleTblRcd;
			return es;
		}
	}
	else {
		es = pTextStyleTblRcd->setFileName(UniFont);
		if (es != Acad::eOk) {
			delete pTextStyleTblRcd;
			return es;
		}
	}

	if (!szBigFont.IsEmpty()) {
		// BigFont 파일을 지정한다.
		es = pTextStyleTblRcd->setBigFontFileName(BigFont);
		if (es != Acad::eOk) {
			delete pTextStyleTblRcd;
			return es;
		}
	}

	// 높이(Height)를 지정한다.
	es = pTextStyleTblRcd->setTextSize(height);
	if (es != Acad::eOk) {
		delete pTextStyleTblRcd;
		return es;
	}

	// 폭 요인(Width Factor)를 지정한다.
	es = pTextStyleTblRcd->setXScale(widthFactor);
	if (es != Acad::eOk) {
		delete pTextStyleTblRcd;
		return es;
	}

	// 기울기 각도(Obliquing Angle)를 지정한다.
	es = pTextStyleTblRcd->setObliquingAngle(dtr(obliquingAngle));
	if (es != Acad::eOk) {
		delete pTextStyleTblRcd;
		return es;
	}

	Adesk::UInt8 flag = 0;
	// 거꾸로 여부(Reverse)를 지정한다.
	if (bReverse == Adesk::kTrue) {
		flag = flag | 0x04;
	}
	// 위아래로 뒤집힘 여부(Up-Down)를 지정한다.
	if (bUpDown == Adesk::kTrue) {
		flag = flag | 0x06;
	}
	pTextStyleTblRcd->setFlagBits(flag);	

	// 수직 여부(Vertical)를 지정한다.
	pTextStyleTblRcd->setIsVertical(bVertical);

	es = pTextStyleTbl->add(pTextStyleTblRcd);
	if (es != Acad::eOk) {
		Acad::ErrorStatus es2 = pTextStyleTbl->close();
		if (es2 != Acad::eOk) {
			acrx_abort(_T("Error create text style: %d"), acadErrorStatusText(es2));	 		
		}
		delete pTextStyleTblRcd;
		return es2;
	}
	
	es = pTextStyleTbl->close();
	if (es != Acad::eOk) {
		acrx_abort(_T("Error create text style: %d"), acadErrorStatusText(es));	 		
	}

	es = pTextStyleTblRcd->close();
	if (es != Acad::eOk) {
		acrx_abort(_T("Error create text style: %d"), acadErrorStatusText(es));	 		
	}

	if (es == Acad::eOk) {
		// set to current text style
		struct resbuf rb;
		rb.restype = RTSTR;
		rb.resval.rstring = Style;
		ads_setvar(_T("TEXTSTYLE"), &rb); 
	}

	return es;
}
/////////////////////////////////////////////////////////////////////////
/*
The allowable values for hMode are:
	AcDb::kTextLeft
	AcDb::kTextCenter
	AcDb::kTextRight
	AcDb::kTextAlign
	AcDb::kTextMid
	AcDb::kTextFit
The horizontal mode is used for DXF group code 72.
//
The allowable values for vMode are:
	AcDb::kTextBase
	AcDb::kTextBottom
	AcDb::kTextVertMid
	AcDb::kTextTop
The vertical mode is used for DXF group code 73.
*/
Acad::ErrorStatus
CreateText(AcDbObjectId& objectId, 
		   CString csString, 
		   const AcGePoint3d bpt,
		   const double height, 
		   const double ang, 
		   const AcDb::TextHorzMode hMode,
		   const AcDb::TextVertMode	vMode,
		   const Adesk::UInt16 nColor)
{

	AcDbObjectId styleId;
	styleId = acdbCurDwg()->textstyle();

	TCHAR *szString = csString.GetBuffer(csString.GetLength()); 
	
	AcDbText* pText = new AcDbText;
	if (pText == NULL) return Acad::eOutOfMemory;

	AcDbObjectId textId;

	AcDbDatabase *pDb = acdbCurDwg();
	pText->setDatabaseDefaults(pDb);
	pText->setTextStyle(styleId);
	pText->setTextString(szString);		
	pText->setHeight(height);
	pText->setRotation(dtr(ang));
	pText->setHorizontalMode(hMode);
	pText->setVerticalMode(vMode);
	
	pText->setAlignmentPoint(bpt);
	if (vMode != AcDb::kTextBase) pText->setPosition(bpt);
	

	AcGeMatrix3d m;
	AcGeVector3d x = pDb->ucsxdir();
	AcGeVector3d y = pDb->ucsydir();
	AcGeVector3d z = x.crossProduct(y);
	m.setCoordSystem(pDb->ucsorg(), x, y, z);
	pText->transformBy(m);


	Acad::ErrorStatus es;
	AcDbBlockTable* pTable;
	es = acdbCurDwg()->getBlockTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) {
		delete pText;
		return es;
	}

	AcDbBlockTableRecord* pRecord;
	es = pTable->getAt(ACDB_MODEL_SPACE, pRecord, AcDb::kForWrite);
	if (es != Acad::eOk) {
		Acad::ErrorStatus es2 = pTable->close();
		if (es2 != Acad::eOk) {
			acrx_abort(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"),  
				acadErrorStatusText(es2));
		}
		delete pText;
		return es;
	}

	es = pTable->close();
	if (es != Acad::eOk) {
		acrx_abort(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"),  
			acadErrorStatusText(es));
	}

	es = pRecord->appendAcDbEntity(objectId, pText);
	if (es != Acad::eOk) {
		Acad::ErrorStatus es2 = pRecord->close();
		if (es2 != Acad::eOk) {
			acrx_abort(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"),  
				acadErrorStatusText(es2));
		}
		delete pText;
		return es;
	}

	es = pRecord->close();
	if (es != Acad::eOk) {
		acrx_abort(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"),  
			acadErrorStatusText(es));
	}

	es = pText->close();
	if (es != Acad::eOk) {
		acrx_abort(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"),  
				acadErrorStatusText(es));
	}

	return es;

}
/////////////////////////////////////////////////////////////////////
Acad::ErrorStatus
CreatePoint(const AcGePoint3d pt, const Adesk::UInt16 nColor)
{

	AcDbPoint* pPoint = new AcDbPoint;
	if (pPoint == NULL)	return Acad::eOutOfMemory;

	AcDbObjectId ptId;
	AcDbDatabase *pDb = acdbCurDwg();

	AcGeVector3d normal;
	AcGeVector3d x = pDb->pucsxdir();
    AcGeVector3d y = pDb->pucsydir();
    normal = x.crossProduct(y);
    normal.normalize();
	pPoint->setNormal(normal);
	pPoint->setDatabaseDefaults(pDb);
	pPoint->setPosition(pt);
	pPoint->setColorIndex(nColor);


	Acad::ErrorStatus es;
	AcDbBlockTable* pTable;
	es = acdbCurDwg()->getBlockTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) {
		delete pPoint;
		return es;
	}

	AcDbBlockTableRecord* pRecord;
	es = pTable->getAt(ACDB_MODEL_SPACE, pRecord, AcDb::kForWrite);
	if (es != Acad::eOk) {
		Acad::ErrorStatus es2 = pTable->close();
		if (es2 != Acad::eOk) {
			acrx_abort(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"),  
				acadErrorStatusText(es2));
		}
		delete pPoint;
		return es;
	}

	es = pTable->close();
	if (es != Acad::eOk) {
		delete pPoint;
		acrx_abort(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"),  
			acadErrorStatusText(es));
	}

	es = pRecord->appendAcDbEntity(pPoint);
	if (es != Acad::eOk) {
		delete pPoint;
		Acad::ErrorStatus es2 = pRecord->close();
		if (es2 != Acad::eOk) {
			acrx_abort(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"),  
				acadErrorStatusText(es2));
		}
		return es;
	}

	es = pRecord->close();
	if (es != Acad::eOk) {
		acrx_abort(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"),  
			acadErrorStatusText(es));
	}

	es = pPoint->close();
	if (es != Acad::eOk) {
		acrx_abort(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"),  
				acadErrorStatusText(es));
	}

	return es;

}

////////////////////////////////////////////////////////////////////////////
BOOL GetTextSize(CString csString,
				 const double TextHeight, 
				 const double TextWidth,
				 double& width,
				 double& height)
{
    
    if (csString.IsEmpty()) return FALSE;

	Acad::ErrorStatus es;
	AcDbDatabase *pDb = acdbCurDwg();

	AcDbObjectId styleId = pDb->textstyle();

	AcDbTextStyleTableRecord* pRecord;
	AcDbObject* pObj;
	es = acdbOpenObject(pObj, styleId, AcDb::kForWrite);
	if (es != Acad::eOk) return FALSE;
	pRecord = AcDbTextStyleTableRecord::cast(pObj);

	ads_point lowleft, upright;
	double h, w;
	int checkh, checkw;

	checkh = 0;
	checkw = 0;
	h = w = 0.0;
	width = 0.0;
    height = 0.0;

	h = pRecord->textSize();
	if (h != TextHeight) {
		pRecord->setTextSize(TextHeight);
		checkh = 1;
	}
	w = pRecord->xScale();
	if (w != TextWidth) {
		pRecord->setXScale(TextWidth);
		checkw = 1;
	}
	pRecord->close();

	
 
	TCHAR *pString = csString.GetBuffer(csString.GetLength()); 
	struct resbuf *ent;
    ent = ads_buildlist(RTDXF0, _T("TEXT"), 1, pString, 0); 
    if(ads_textbox(ent, lowleft, upright) != RTNORM) return FALSE;

    width = upright[X];
    height = upright[Y];

	CString strTemp;
	strTemp.Format(L"GetTextSize %f, %f, %f", width, height, lowleft);
	::OutputDebugStringW(strTemp);
	
	if (checkh) {
		es = acdbOpenObject(pObj, styleId, AcDb::kForWrite);
		if (es != Acad::eOk) return FALSE;
		pRecord = AcDbTextStyleTableRecord::cast(pObj);
		if (checkh) pRecord->setTextSize(h);
		if (checkw) pRecord->setXScale(w);
		pRecord->close();
	}

	return TRUE;

}
