
#include "stdafx.h"
#include "math.h"
#include "utility.h"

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
/*****************************************************************************/
double get_angle3point (const AcGePoint3d p1,
						const AcGePoint3d p2,
						const AcGePoint3d p3)
{
    double ag1, ag2, retangle;

	ag1 = ads_angle(asDblArray(p2), asDblArray(p1));
    ag2 = ads_angle(asDblArray(p2), asDblArray(p3));

	if ((ag1 - ag2) == dtr(180)) return(dtr(0)); //incase 0 degree
	if ((ag1 - ag2) == 0.0) return(dtr(180)); //incase 180 degree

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
///////////////////////////////////////////////////////////////////////////////////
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
//*************************************************************************
// 기존에 있는 TextStyle의 UniFont와 BigFont의 이름을 얻는다.
BOOL GetTextStyleFont(const TCHAR* StyleName, TCHAR* UniFont, TCHAR* BigFont)	
{
//-- by iknow... 2006.5.23 --//
	memset(UniFont, 0, sizeof(UniFont));
	memset(UniFont, 0, sizeof(UniFont));
	//strset(UniFont, _T('\0'));
	//strset(BigFont, _T('\0'));
//
	AcDbTextStyleTable* pTable;
	acdbCurDwg()->getTextStyleTable(pTable, AcDb::kForRead);
	Adesk::Boolean exist = pTable->has(StyleName);
	if (exist == Adesk::kFalse) {
		pTable->close();
		CString msg;
		msg.Format(_T("%s 이름의 TextStyle이 없습니다.!"), StyleName);	
		AfxMessageBox(msg);
		return FALSE;
	}

	Acad::ErrorStatus es;
	AcDbTextStyleTableRecord* pRecord;
	es = pTable->getAt(StyleName, pRecord, AcDb::kForRead);
    if (es != Acad::eOk) {
        if (pTable->close() != Acad::eOk) {
			acrx_abort(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"),	
				acadErrorStatusText(es));
        }
        return es;
    }
	es = pTable->close();
	if (es != Acad::eOk) {
		acrx_abort(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"),	
			acadErrorStatusText(es));
	}

	TCHAR* pTypeface;
	bool bold;
	bool italic;
	Charset charset;
	Autodesk::AutoCAD::PAL::FontUtils::FontPitch pitch;
	Autodesk::AutoCAD::PAL::FontUtils::FontFamily family;
	es = pRecord->font(pTypeface, bold, italic, charset, pitch, family);
	if (es != Acad::eOk) {
		acrx_abort(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"),
			acadErrorStatusText(es));
	}
	if (pTypeface == NULL) {
		TCHAR* fileName;	
		es = pRecord->fileName(fileName);
		if (es == Acad::eOk) {
			_tcscpy(UniFont, fileName);	
			free(fileName);
		}
		es = pRecord->bigFontFileName(fileName);
		if (es == Acad::eOk) {
			_tcscpy(BigFont, fileName);	
			free(fileName);
		}
	}
	else {
		_tcscpy(UniFont, pTypeface);	
		free(pTypeface);
	}

	es = pRecord->close();
	if (es != Acad::eOk) {
		acrx_abort(_T("더 이상 작업을 진행할 수 없습니다. 에러: %d"),	
			acadErrorStatusText(es));
	}

	return TRUE;

}

////////////////////////////////////////////////////////////////////////////
BOOL GetTextSize(CString csString,
				 const double TextHeight, 
				 const double TextWidth,
				 double& width,
				 double& height)
{
    width = 0.0;
    height = 0.0;
    if (csString.IsEmpty()) return FALSE;

	Acad::ErrorStatus es;
	AcDbObjectId styleId = acdbCurDwg()->textstyle();
	AcDbTextStyleTableRecord* pRecord;
	AcDbObject* pObj;
	es = acdbOpenObject(pObj, styleId, AcDb::kForWrite);
	if (es != Acad::eOk)
		return FALSE;

	pRecord = AcDbTextStyleTableRecord::cast(pObj);
	ads_point lowleft, upright;
	double h, w;
	int checkh, checkw;

	checkh = 0;
	checkw = 0;
	h = w = 0.0;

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

// Testing by iknow...
	const TCHAR* bfile;	
	const TCHAR* file;	
	pRecord->bigFontFileName(bfile);
	pRecord->fileName(file);


	pRecord->close();

	TCHAR *pString = csString.GetBuffer(csString.GetLength());	
	struct resbuf *ent;
    ent = ads_buildlist(RTDXF0, _T("TEXT"), 1, pString, 0);	

    if(ads_textbox(ent, lowleft, upright) != RTNORM)
		return FALSE;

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
// 새로운 레이어를 생성한다.
//----------------------------------------------------------------
Acad::ErrorStatus
CreateLayer(CString sName, Adesk::UInt16 nColor, TCHAR* szLinetype)	
{
	TCHAR *szName = sName.GetBuffer(sName.GetLength());	
	if (nColor == 0 || nColor == 256) nColor = 7;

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
////////////////////////////////////////////////////////////////////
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
////////////////////////////////////////////////////////////////////////////////
void setSysVarInt(CString csName, int nValue)
{
	struct resbuf buf;
	buf.restype = RTSHORT;
	buf.resval.rint = nValue;
	ads_setvar(csName, &buf);
}
void setSysVarDouble(CString csName, int rValue)
{
	struct resbuf buf;
	buf.restype = RTREAL;
	buf.resval.rreal = rValue;
	ads_setvar(csName, &buf);
}
void setSysVarStr(CString csName, CString csValue)
{
	struct resbuf buf;
	buf.restype = RTSTR;
	buf.resval.rstring = csValue.GetBuffer(csValue.GetLength());
	ads_setvar(csName, &buf);
}
int getSysVarInt(CString csName)
{
	struct resbuf buf;
	ads_getvar(csName, &buf);
	return(buf.resval.rint);
}
double getSysVarDouble(CString csName)
{
	struct resbuf buf;
	ads_getvar(csName, &buf);
	return(buf.resval.rreal);
}
CString getSysVarString(CString csName)
{
	struct resbuf buf;
	ads_getvar(csName, &buf);
	CString string;
	string = buf.resval.rstring;
	ads_free(buf.resval.rstring);
	return(string);
}

//----------------------------------------------------------------
// 임의의 두 점(spt1, ept1)이 이루는 선분과 또 다른 임의의 두 점
// (spt2, ept2)의 교차점을 구한다.
//----------------------------------------------------------------
BOOL
intersPt(const AcGePoint3d spt1, const AcGePoint3d ept1,
		 const AcGePoint3d spt2, const AcGePoint3d ept2, AcGePoint3d& ipt) 
{
	AcGeLine3d line1, line2;
	line1.set(spt1, ept1);
	line2.set(spt2, ept2);
	return(line1.intersectWith(line2, ipt));
}

/////////////////////////////////////////////////////////////////////////////


CString rg_ConvertcharToCString(const char* from, UINT codepage)
{
	CString toStr = _T("");

#if defined(_UNICODE) || defined(UNICODE)

	ASSERT(IsLegalCodePage(codepage));
	
	int wlen = MultiByteToWideChar( codepage, 0, from, -1, NULL, 0);

	wchar_t* wbuffer = new wchar_t[wlen+2];

	MultiByteToWideChar(codepage, 0, from, -1, wbuffer, wlen);

	toStr.Format(_T("%s"), wbuffer);

	delete [] wbuffer;
#else
	toStr.Format("%s", from);
#endif

	return toStr;
}

