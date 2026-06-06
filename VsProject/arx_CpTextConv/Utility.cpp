
#include "stdafx.h"
#include "utility.h"
#include "math.h"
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
////////////////////////////////////////////////////////////////////
CString GetStyleName(CString csUniFont, CString csBigFont)
{

	CString csStyleName;
	TCHAR UniFont[40]; 
	TCHAR BigFont[40]; 

	_tcscpy(UniFont, (LPCTSTR)csUniFont);
	if (!csBigFont.IsEmpty()) _tcscpy(BigFont, (LPCTSTR)csBigFont); 

	TCHAR drive[_MAX_DRIVE], dir[_MAX_DIR]; 
	TCHAR fname[_MAX_FNAME], ext[_MAX_EXT]; 

	if (csBigFont.IsEmpty()) 
		 _tsplitpath(UniFont, drive, dir, fname, ext); 
	else _tsplitpath(BigFont, drive, dir, fname, ext); 

	csStyleName = fname;
	return(csStyleName);

}
/////////////////////////////////////////////////////////////////////////////
BOOL IsExistStyleName(CString csStyleName, AcDbObjectId& recordId)
{

	Acad::ErrorStatus es;
	AcDbTextStyleTable* pTable;
	es = acdbCurDwg()->getTextStyleTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) return FALSE;

	es = pTable->getAt((LPCTSTR)csStyleName, recordId);
	pTable->close();

	if (es == Acad::eOk) return TRUE;
	return FALSE;

}
/////////////////////////////////////////////////////////////////////////////
