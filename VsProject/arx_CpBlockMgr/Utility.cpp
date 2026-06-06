#include "stdafx.h"
#include "stdarx.h"
#include "Utility.h"
#include <adslib.h>
#include <math.h>
#include "acestext.h"

#define  PI   3.14159265358979323846

///////////////////////////////////////////////////////////////////////////
double dtr (const double degree)
{
    return (PI *  degree / 180.0);
}
///////////////////////////////////////////////////////////////////////////
double rtd (double radian)
{
    return (radian * 180.0 / PI);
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

	if (nColor == 256) nColor = 7;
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
//-- by iknow... 2004.03.02 --// 객체 저장시 postToDb 사용 권장...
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
