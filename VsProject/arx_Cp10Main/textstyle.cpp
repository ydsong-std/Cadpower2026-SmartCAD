#include "stdafx.h"
#include "stdarx.h"
#include "acestext.h" // acadErrorStatusText(); - added by lado
#include "textstyle.h"
#include "BlockFunc.h"

//--------------------------------------------
Acad::ErrorStatus
CreateTextStyle(CString Style,
				CString	szUniFont, 
				CString	szBigFont,
				double height,
				double dPriorSize,
				double widthFactor,
				double obliquingAngle,
				Adesk::UInt8 nFlag,
				Adesk::Boolean bVertical,
				Adesk::Boolean bIsShape,
				struct wndfont* pFont)
{
//	double	height=0.0, widthFactor=1.0, obliquingAngle=0.0;
//	Adesk::Boolean	bReverse=Adesk::kFalse, bUpDown=Adesk::kFalse, 
//		bVertical=Adesk::kFalse;				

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

	//먼저 입력된 szStyle과 동일한 TextStyle이 있는지 Check한다.
	Acad::ErrorStatus es;
	AcDbTextStyleTable* pTable;
	es = acdbCurDwg()->getTextStyleTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) return es;

	Adesk::Boolean bHas = pTable->has(Style);
	es = pTable->close();
	if (es != Acad::eOk) {
		acrx_abort(_T("Error create text style: %d"), acadErrorStatusText(es));  
	}

	if (bHas == Adesk::kTrue) {//있으면 Current text style로 한다.
	//	struct resbuf rb;
	//	rb.restype = RTSTR;
	//	rb.resval.rstring = Style.GetBuffer(Style.GetLength());
	//	ads_setvar("TEXTSTYLE", &rb);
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
	es = pTextStyleTblRcd->setFileName(UniFont);
	if (es != Acad::eOk) {
		delete pTextStyleTblRcd;
		return es;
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
	es = pTextStyleTblRcd->setObliquingAngle(obliquingAngle);
	if (es != Acad::eOk) {
		delete pTextStyleTblRcd;
		return es;
	}

/*	Adesk::UInt8 flag = 0;
	// 거꾸로 여부(Reverse)를 지정한다.
	if (bReverse == Adesk::kTrue) {
		flag = flag | 0x04;
	}
	// 위아래로 뒤집힘 여부(Up-Down)를 지정한다.
	if (bUpDown == Adesk::kTrue) {
		flag = flag | 0x06;
	}
	pTextStyleTblRcd->setFlagBits(flag);*/
	pTextStyleTblRcd->setFlagBits(nFlag);

	// 수직 여부(Vertical)를 지정한다.
	pTextStyleTblRcd->setIsVertical(bVertical);

	// is Shape file ?
	if (!bIsShape) // shape file인 경우에 이 설정을 하면 style창에서 안보이는 버그가..
		pTextStyleTblRcd->setIsShapeFile(bIsShape);

	// prior size
	pTextStyleTblRcd->setPriorSize(dPriorSize);

	// window font
	if (pFont) {
		pTextStyleTblRcd->setFont(pFont->pszTypeface, pFont->bold, pFont->italic, 
									(Charset)pFont->charset, (Autodesk::AutoCAD::PAL::FontUtils::FontPitch)LOBYTE(pFont->pitchAndFamily), (Autodesk::AutoCAD::PAL::FontUtils::FontFamily)HIBYTE(pFont->pitchAndFamily));
	}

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
/*
	if (es == Acad::eOk) {
		// set to current text style
		struct resbuf rb;
		rb.restype = RTSTR;
		rb.resval.rstring = Style.GetBuffer(Style.GetLength());
		ads_setvar("TEXTSTYLE", &rb);
	}
*/
	return es;
}

// 이거 안되드라...
Acad::ErrorStatus CopyTextStyle(AcDbTextStyleTableRecord* pRecord)
{
	Acad::ErrorStatus es = Acad::eOk;

	AcDbTextStyleTable* pTable;
	es = acdbCurDwg()->getTextStyleTable(pTable, AcDb::kForWrite);
	if (es != Acad::eOk) return es;

	TCHAR* debug;  
	pRecord->getName(debug);
	free(debug);

	es = pTable->add(pRecord);

	pTable->close();

	return es;
}


Acad::ErrorStatus CreateDimStyle(AcDbDimStyleTableRecord* pRecord)
{
	Acad::ErrorStatus es;
	AcDbDimStyleTable* pTable;
	es = acdbCurDwg()->getDimStyleTable(pTable, AcDb::kForWrite);
	if (es != Acad::eOk) return es;

	AcDbDimStyleTableRecord* pRecord1 = new AcDbDimStyleTableRecord;
	es = CopyDimStyle(pRecord, pRecord1);
	if (es != Acad::eOk) {
		delete pRecord1;
		pTable->close();
		return es;
	}

	es = pTable->add(pRecord1);
	if (es == Acad::eOk) pRecord1->close();
	else delete pRecord1;

	pTable->close();
	return es;
}

Acad::ErrorStatus CopyDimStyle(AcDbDimStyleTableRecord* source,
								AcDbDimStyleTableRecord* target)
{
	Acad::ErrorStatus es = Acad::eOk;

//	target = (AcDbDimStyleTableRecord*)source->clone();
//	if (!target) return Acad::eNotApplicable;
//	memcpy((void*)target, (void*)source, sizeof(AcDbDimStyleTableRecord));

	TCHAR* pBuf;  
	source->getName(pBuf);
	target->setName(pBuf);
	free(pBuf);

	AcDbDimStyleTableRecord* newRec = new AcDbDimStyleTableRecord;

	// 현재 디비의 설정을 백업..
	es = acdbCurDwg()->getDimstyleData(newRec);
	if (es != Acad::eOk) { delete newRec; return es; }
	es = acdbCurDwg()->setDimstyleData(source);
	if (es != Acad::eOk) { delete newRec; return es; }
	es = acdbCurDwg()->getDimstyleData(target);  // target으로 받아오기..
	if (es != Acad::eOk) { delete newRec; return es; }
	es = acdbCurDwg()->setDimstyleData(newRec);
	
	delete newRec;

	// for R14
//	char* buf;
//	if (source->getDimblk(buf) == Acad::eOk) { target->setDimblk(buf); free(buf); }
//	if (source->getDimblk1(buf) == Acad::eOk) { target->setDimblk1(buf); free(buf); }
//	if (source->getDimblk2(buf) == Acad::eOk) { target->setDimblk2(buf); free(buf); }
	// for R15
	TCHAR buf[64]; 
	if (getDimBlkName(source->dimblk(), buf)) target->setDimblk(buf);
	if (getDimBlkName(source->dimblk1(), buf)) target->setDimblk1(buf);
	if (getDimBlkName(source->dimblk2(), buf)) target->setDimblk2(buf);
	if (getDimBlkName(source->dimldrblk(), buf)) target->setDimldrblk(buf);

	AcDbTextStyleTableRecord* pRecord;
	es = acdbOpenObject(pRecord, source->dimtxsty(), AcDb::kForRead);
	if (es != Acad::eOk) return es;
	pRecord->getName(pBuf);
	pRecord->close();

	ads_name ename;
	int rc = ads_tblobjname(_T("STYLE"), pBuf, ename); 
	free(pBuf);
	if (rc != RTNORM) {
		ads_tblobjname(_T("STYLE"), _T("HGTXT"), ename); 
	}

	AcDbObjectId idStyle;
	acdbGetObjectId(idStyle, ename);
	target->setDimtxsty(idStyle);

	return es;
}

bool getDimBlkName(const AcDbObjectId& idExt, TCHAR* buf) 
{
	if (idExt == AcDbObjectId::kNull) return false;

	Acad::ErrorStatus es;

	try {
	//	AcDbBlockReference* pBlkRef;
	//	es = acdbOpenObject(pBlkRef, idExt, AcDb::kForRead);
	//	if (es != Acad::eOk) throw es;
	//	AcDbObjectId idBlkDef = pBlkRef->blockTableRecord();
	//	pBlkRef->close();

		AcDbBlockTableRecord* pRecord;
		es = acdbOpenObject(pRecord, idExt, AcDb::kForRead);
		if (es != Acad::eOk) throw es;

		TCHAR* pBuf; 
		es = pRecord->getName(pBuf);
		if (es != Acad::eOk) { pRecord->close(); throw es; }

		_tcscpy(buf, pBuf); 
		free(pBuf);
		pRecord->close();

		return true;
	}
	catch (Acad::ErrorStatus es) {
		TCHAR buf[133]; 
		_stprintf(buf, _T("에러 발생!! 'getDimBlkName' : %s"), acadErrorStatusText(es)); 
		ads_alert(buf);
		return false;
	}
}

bool getDimBlkId(AcDbDatabase& extDatabase, const TCHAR* pszName, AcDbObjectId& idExt) 
{
	if (pszName == NULL) return false;

	Acad::ErrorStatus es;

	try {
		AcDbBlockTable* pTable;
		es = extDatabase.getBlockTable(pTable, AcDb::kForRead);
		if (es != Acad::eOk) throw es;
/*
		AcDbBlockTableIterator* pIter;
		es = pTable->newIterator(pIter);
		if (es != Acad::eOk) throw es;

		AcDbObjectId idBlkDef;
		AcDbBlockTableRecord* pRecord;
		for (pIter->start(); !pIter->done(); pIter->step()) {
			es = pIter->getRecord(pRecord, AcDb::kForRead);
			if (es != Acad::eOk) continue;

			char* buf;
			pRecord->getName(buf);
			if (stricmp(buf, pszName)==0) idBlkDef = pRecord->objectId();
			free(buf);
			pRecord->close();
		}

		delete pIter;
		pTable->close();
		if (idBlkDef == AcDbObjectId::kNull) throw Acad::eInvalidInput;
*/
		AcDbObjectId idBlkDef;
		es = pTable->getAt(pszName, idExt);
		pTable->close();
		if (es != Acad::eOk) throw es;

		return true;
	}
	catch (Acad::ErrorStatus es) {
		TCHAR buf[133]; 
		_stprintf(buf, _T("에러 발생!! 'getDimBlkId' : %s"), acadErrorStatusText(es)); 
		ads_alert(buf);
		return false;
	}
}

static const TCHAR buf[][16] = { 
	_T("_ArchTick"), 
	_T("_BoxBlank"), 
	_T("_BoxFilled"), 
	_T("_Closed"), 
	_T("_ClosedBlank"), 
	_T("_DatumBlank"), 
	_T("_DatumFilled"), 
	_T("_Dot"), 
	_T("_DotBlank"), 
	_T("_DotSmall"), 
	_T("_Integral"), 
	_T("_None"), 
	_T("_Oblique"), 
	_T("_Open"), 
	_T("_Open30"), 
	_T("_Open90"), 
	_T("_Origin"), 
	_T("_Origin2"), // for R15      
	_T("_Small"), 
	_T("*"), 
};

bool IsPredefinedDimBlock(const TCHAR* pBlockName) 
{
	for (int i=0; _tcsicmp(buf[i], _T("*"))!=0; i++) 
		if (_tcsicmp(pBlockName, buf[i])==0) 
			return true;

	return false;
}

bool ImportDimBlock(AcDbDatabase& extDatabase, const TCHAR* pBlockName, AcDbObjectId& blkDefId) 
{
	if (_tcslen(pBlockName) < 1) return false; 

	if (IsBlockInThisDwg(pBlockName, blkDefId)) return true;

	if (IsPredefinedDimBlock(pBlockName)) return true;

	AcDbObjectId idBlkDef;
	if (!getDimBlkId(extDatabase, pBlockName, idBlkDef)) return false;

	Acad::ErrorStatus es;

	try {
		AcDbDatabase *pTempDb;
		es = extDatabase.wblock(pTempDb, idBlkDef);
		if (es != Acad::eOk) throw es;

		AcDbObjectId newblockId;
		es = acdbCurDwg()->insert(newblockId, pBlockName, pTempDb);
		delete pTempDb;
		if (es != Acad::eOk) throw es;

		blkDefId = newblockId;

		return true;
	}
	catch (Acad::ErrorStatus es) {
		if (es == Acad::eSelfReference) return true;

		TCHAR buf[133]; 
		_stprintf(buf, _T("에러 발생!! 'ImportDimBlock' : %s"), acadErrorStatusText(es)); 
		ads_alert(buf);
		return false;
	}
}

bool ImportDimBlock(AcDbDatabase& extDatabase, AcDbObjectId idBlkDef, AcDbObjectId& blkDefId)
{
	if (idBlkDef == AcDbObjectId::kNull) return false;

	TCHAR pBlockName[64]; 
	if (!getDimBlkName(idBlkDef, pBlockName)) return false;

	if (IsBlockInThisDwg(pBlockName, blkDefId)) return true;

	if (IsPredefinedDimBlock(pBlockName)) return true;

	Acad::ErrorStatus es;

	try {
		AcDbDatabase *pTempDb;
		es = extDatabase.wblock(pTempDb, idBlkDef);
		if (es != Acad::eOk) throw es;

		AcDbObjectId newblockId;
		es = acdbCurDwg()->insert(newblockId, pBlockName, pTempDb);
		delete pTempDb;
		if (es != Acad::eOk) throw es;

		blkDefId = newblockId;

		return true;
	}
	catch (Acad::ErrorStatus es) {
		if (es == Acad::eSelfReference) return true;

		TCHAR buf[133]; 
		_stprintf(buf, _T("에러 발생!! 'ImportDimBlock' : %s"), acadErrorStatusText(es)); 
		ads_alert(buf);
		return false;
	}
}


//-- by iknow... 2005.7.10 --//
//char *ComStrTrim(char *s)
//{
//	return ComStrLTrim(ComStrRTrim(s));
//}
//
//char *ComStrLTrim(char *s)
//{
//	while(isspace(*s++));
//	return --s;
//}
//
//char *ComStrRTrim(char *s)
//{
//	int i;
//	i=strlen(s)-1;
//	while(isspace(*(s+i))) i--;
//	*(s+i+1)='\0';
//	return s;
//}

