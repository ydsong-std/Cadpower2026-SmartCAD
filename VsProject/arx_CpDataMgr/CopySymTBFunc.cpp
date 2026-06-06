// made by lado

#include "StdAfx.h"
#include "dbsymtb.h"
#include "DimBlkFunc.h"
#include "Resource.h"
#include "CopySymTBFunc.h"
//#include "MsgBox.h"

bool IsPredefinedDimBlock(const TCHAR* pBlockName);	

static Acad::ErrorStatus 
copyBlockTableRecord(AcDbBlockTableRecord* pTarget, AcDbBlockTableRecord* pSource);
static Acad::ErrorStatus 
copyLayerTableRecord(AcDbLayerTableRecord* pTarget, AcDbLayerTableRecord* pSource);
static Acad::ErrorStatus 
copyLinetypeTableRecord(AcDbLinetypeTableRecord* pTarget, AcDbLinetypeTableRecord* pSource);
static Acad::ErrorStatus 
copyTextStyleTableRecord(AcDbTextStyleTableRecord* pTarget, AcDbTextStyleTableRecord* pSource);
static Acad::ErrorStatus 
copyDimStyleTableRecord(AcDbDimStyleTableRecord* pTarget, AcDbDimStyleTableRecord* pSource);

Acad::ErrorStatus 
copySymbolTableRecord(AcDbSymbolTableRecord* pTarget, AcDbSymbolTableRecord* pSource)
{
	Acad::ErrorStatus es = Acad::eNotImplemented;

	const TCHAR* name;	
	es = pSource->getName(name);
	if (es != Acad::eOk) return es;
	es = pTarget->setName(name);
	if (es != Acad::eOk && es != Acad::eDuplicateRecordName) return es;

	if (!pTarget->isKindOf(pSource->isA())) return Acad::eNotThatKindOfClass;

	if (pSource->isKindOf(AcDbBlockTableRecord::desc()))
		es = copyBlockTableRecord(AcDbBlockTableRecord::cast(pTarget), AcDbBlockTableRecord::cast(pSource));
	else if (pSource->isKindOf(AcDbLayerTableRecord::desc()))
		es = copyLayerTableRecord(AcDbLayerTableRecord::cast(pTarget), AcDbLayerTableRecord::cast(pSource));
	else if (pSource->isKindOf(AcDbLinetypeTableRecord::desc()))
		es = copyLinetypeTableRecord(AcDbLinetypeTableRecord::cast(pTarget), AcDbLinetypeTableRecord::cast(pSource));
	else if (pSource->isKindOf(AcDbTextStyleTableRecord::desc()))
		es = copyTextStyleTableRecord(AcDbTextStyleTableRecord::cast(pTarget), AcDbTextStyleTableRecord::cast(pSource));
	else if (pSource->isKindOf(AcDbDimStyleTableRecord::desc()))
		es = copyDimStyleTableRecord(AcDbDimStyleTableRecord::cast(pTarget), AcDbDimStyleTableRecord::cast(pSource));

	return es;
}

Acad::ErrorStatus 
copyBlockTableRecord(AcDbBlockTableRecord* pTarget, AcDbBlockTableRecord* pSource)
{
/*	Acad::ErrorStatus es = Acad::eOk;

	if (pSource->isFromExternalReference()) {
		char* path;
		es = pSource->pathName(path);
		if (es != Acad::eOk) return es;
		es = pTarget->setPathName(path);
		free(path);
		if (es != Acad::eOk) return es;
		es = pTarget->setIsUnloaded(pSource->isUnloaded());
		if (es != Acad::eOk) return es;
		es = pTarget->setOrigin(pSource->origin());
		if (es != Acad::eOk) return es;
	}

	return es;*/
	return Acad::eNotImplemented;
}

Acad::ErrorStatus 
copyLayerTableRecord(AcDbLayerTableRecord* pTarget, AcDbLayerTableRecord* pSource)
{
	Acad::ErrorStatus es = Acad::eOk;

	pTarget->setColor(pSource->color());
	es = pTarget->setIsFrozen(pSource->isFrozen()); if (es != Acad::eOk) return es;
	pTarget->setIsLocked(pSource->isLocked());
	pTarget->setIsOff(pSource->isOff());
	pTarget->setLinetypeObjectId(pSource->linetypeObjectId());
	pTarget->setVPDFLT(pSource->VPDFLT());

//-- by iknow... 2004.12.13 --//	refactoring...
#if !defined(_ACR14)
//#if defined(_R15_)

	es = pTarget->setLineWeight(pSource->lineWeight()); if (es != Acad::eOk) return es;
	es = pTarget->setIsPlottable(pSource->isPlottable()); if (es != Acad::eOk) return es;
/*	if (pSource->isPlottable() && !pSource->database()->plotStyleMode()) {
	//	es = pTarget->database()->getNamedObjectsDictionary(pNOD, AcDb::kForWrite);
		char* name = pSource->plotStyleName();
		es = pTarget->setPlotStyleName(name);
		if (es == Acad::eKeyNotFound) ads_printf("copyLayer Problem...");
		free(name);
	}*/

#endif

	return es;
}

Acad::ErrorStatus 
copyLinetypeTableRecord(AcDbLinetypeTableRecord* pTarget, AcDbLinetypeTableRecord* pSource)
{
	Acad::ErrorStatus es = Acad::eOk;

	pTarget->setIsScaledToFit(pSource->isScaledToFit());
	pTarget->setPatternLength(pSource->patternLength());
	int nDash = pSource->numDashes();
	pTarget->setNumDashes(nDash);
	for (int i=0; i<nDash; i++) {
		pTarget->setDashLengthAt(i, pSource->dashLengthAt(i));
		pTarget->setShapeIsUcsOrientedAt(i, pSource->shapeIsUcsOrientedAt(i));
		pTarget->setShapeNumberAt(i, pSource->shapeNumberAt(i));
		pTarget->setShapeOffsetAt(i, pSource->shapeOffsetAt(i));
		pTarget->setShapeRotationAt(i, pSource->shapeRotationAt(i));
		pTarget->setShapeScaleAt(i, pSource->shapeScaleAt(i));
		pTarget->setShapeStyleAt(i, pSource->shapeStyleAt(i));
		const TCHAR* text;	
		if (pSource->textAt(i, text) == Acad::eOk) {
			es = pTarget->setTextAt(i, text);
			if (es != Acad::eOk) return es;
		}
	}

//-- by iknow... 2004.12.13 --//	refactoring...
//#if defined(_R14_)
#if defined(_ACR14)

	const TCHAR* comment;	
	es = pSource->asciiDescription(comment);
	if (es != Acad::eOk) return es;
	es = pTarget->setAsciiDescription(comment);
	if (es != Acad::eOk) return es;

//#elif defined(_R15_)	//-- by iknow... 2004.12.13 --//	refactoring...
#else

	const TCHAR* comment;	
	es = pSource->comments(comment);
	if (es != Acad::eOk) return es;
	es = pTarget->setComments(comment);
	if (es != Acad::eOk) return es;

#endif
	
	return es;
}

Acad::ErrorStatus 
copyTextStyleTableRecord(AcDbTextStyleTableRecord* pTarget, AcDbTextStyleTableRecord* pSource)
{
	Acad::ErrorStatus es = Acad::eOk;

	const TCHAR* fn;	
	es = pSource->fileName(fn);
	if (es != Acad::eOk) return es;
	es = pTarget->setFileName(fn);
	if (es != Acad::eOk) return es;

	const TCHAR* bffn;	
	es = pSource->bigFontFileName(bffn);
	if (es != Acad::eOk) return es;
	es = pTarget->setBigFontFileName(bffn);
	if (es != Acad::eOk) return es;

	es = pTarget->setTextSize(pSource->textSize());
	if (es != Acad::eOk) return es;

	es = pTarget->setXScale(pSource->xScale());
	if (es != Acad::eOk) return es;

	es = pTarget->setObliquingAngle(pSource->obliquingAngle());
	if (es != Acad::eOk) return es;
	
	es = pTarget->setPriorSize(pSource->priorSize());
	if (es != Acad::eOk) return es;

	pTarget->setFlagBits(pSource->flagBits());

	pTarget->setIsVertical(pSource->isVertical());

	Adesk::Boolean bIsShape = pSource->isShapeFile();
	if (!bIsShape) // ...
		pTarget->setIsShapeFile(bIsShape);

	TCHAR* pTypeface = NULL;
	Adesk::Boolean bold, italic;
	Charset charset;
	Autodesk::AutoCAD::PAL::FontUtils::FontPitch pitch;
	Autodesk::AutoCAD::PAL::FontUtils::FontFamily family;
	es = pSource->font(pTypeface, bold, italic, charset, pitch, family);
	if (es != Acad::eOk) return es;

	es = pTarget->setFont(pTypeface, bold, italic, charset, pitch, family);
	free(pTypeface);
	if (es != Acad::eOk) return es;

	return es;
}

Acad::ErrorStatus 
copyDimStyleTableRecord(AcDbDimStyleTableRecord* pTarget, AcDbDimStyleTableRecord* pSource)
{
	Acad::ErrorStatus es = Acad::eOk;

//-- by iknow... 2004.12.13 --//	refactoring...
//#if defined(_R14_)	// for R14
#if defined(_ACR14)	// for R14

	pTarget->setDimtol(pSource->dimtol());
	pTarget->setDimlim(pSource->dimlim());
	pTarget->setDimtih(pSource->dimtih());
	pTarget->setDimtoh(pSource->dimtoh());
	pTarget->setDimse1(pSource->dimse1());
	pTarget->setDimse2(pSource->dimse2());
	pTarget->setDimalt(pSource->dimalt());
	pTarget->setDimtofl(pSource->dimtofl());
	pTarget->setDimsah(pSource->dimsah());
	pTarget->setDimtix(pSource->dimtix());
	pTarget->setDimsoxd(pSource->dimsoxd());
	pTarget->setDimsd1(pSource->dimsd1());
	pTarget->setDimsd2(pSource->dimsd2());
	pTarget->setDimtolj(pSource->dimtolj());
	pTarget->setDimupt(pSource->dimupt());
	pTarget->setDimaltd(pSource->dimaltd());
	pTarget->setDimzin(pSource->dimzin());
	pTarget->setDimjust(pSource->dimjust());
	pTarget->setDimfit(pSource->dimfit());
	pTarget->setDimtzin(pSource->dimtzin());
	pTarget->setDimaltz(pSource->dimaltz());
	pTarget->setDimalttz(pSource->dimalttz());
	pTarget->setDimtad(pSource->dimtad());
	pTarget->setDimunit(pSource->dimunit());
	pTarget->setDimaunit(pSource->dimaunit());
	pTarget->setDimdec(pSource->dimdec());
	pTarget->setDimtdec(pSource->dimtdec());
	pTarget->setDimaltu(pSource->dimaltu());
	pTarget->setDimalttd(pSource->dimalttd());
	pTarget->setDimscale(pSource->dimscale());
	pTarget->setDimasz(pSource->dimasz());
	pTarget->setDimexo(pSource->dimexo());
	pTarget->setDimdli(pSource->dimdli());
	pTarget->setDimexe(pSource->dimexe());
	pTarget->setDimrnd(pSource->dimrnd());
	pTarget->setDimdle(pSource->dimdle());
	pTarget->setDimtp(pSource->dimtp());
	pTarget->setDimtm(pSource->dimtm());
	pTarget->setDimtxt(pSource->dimtxt());
	pTarget->setDimcen(pSource->dimcen());
	pTarget->setDimtsz(pSource->dimtsz());
	pTarget->setDimaltf(pSource->dimaltf());
	pTarget->setDimlfac(pSource->dimlfac());
	pTarget->setDimtvp(pSource->dimtvp());
	pTarget->setDimtfac(pSource->dimtfac());
	pTarget->setDimgap(pSource->dimgap());
	pTarget->setDimclrd(pSource->dimclrd());
    pTarget->setDimclre(pSource->dimclre());
    pTarget->setDimclrt(pSource->dimclrt());

	TCHAR *strOut=NULL;	
	es = pSource->getDimpost(strOut);
	if (es != Acad::eOk) return es;
	es = pTarget->setDimpost(strOut);
	if (strOut) { free(strOut); strOut = NULL; }
	if (es != Acad::eOk) return es;

	es = pSource->getDimapost(strOut);
	if (es != Acad::eOk) return es;
	es = pTarget->setDimapost(strOut);
	if (strOut) { free(strOut); strOut = NULL; }
	if (es != Acad::eOk) return es;

	{ // dimtxsty...
		AcDbTextStyleTableRecord* pRecord;
		es = acdbOpenObject(pRecord, pSource->dimtxsty(), AcDb::kForRead);
		if (es != Acad::eOk) return es;
		TCHAR* stylename;	
		pRecord->getName(stylename);
		pRecord->close();

		AcDbTextStyleTable* pTable;
		es = pTarget->database()->getTextStyleTable(pTable, AcDb::kForRead);
		if (es != Acad::eOk) { free(stylename); return es; }
		AcDbObjectId idStyle;
		es = pTable->getAt(stylename, idStyle);
		pTable->close();
		free(stylename);

		if (es == Acad::eOk) pTarget->setDimtxsty(idStyle);
		else pTarget->setDimtxsty(pTarget->database()->dimtxsty());
	}

	{ // dimblk1...
		TCHAR* dimblk1;	
		es = pSource->getDimblk1(dimblk1);
		if (es != Acad::eOk) return es;

		if (_tcslen(dimblk1) > 0) {	
			AcDbBlockTable* pTable;
			es = pTarget->database()->getBlockTable(pTable, AcDb::kForRead);
			if (es != Acad::eOk) { free(dimblk1); return es; }
			bool bHas = pTable->has(dimblk1);
			pTable->close();

			if (bHas || IsPredefinedDimBlock(dimblk1)) es = pTarget->setDimblk1(dimblk1);
			else es = pTarget->setDimblk1(_T(""));	
		}
		else es = pTarget->setDimblk1(dimblk1);

		free(dimblk1);
		if (es != Acad::eOk) return es;
	}

	{ // dimblk2...
		TCHAR* dimblk2;	
		es = pSource->getDimblk2(dimblk2);
		if (es != Acad::eOk) return es;

		if (_tcslen(dimblk2) > 0) {	
			AcDbBlockTable* pTable;
			es = pTarget->database()->getBlockTable(pTable, AcDb::kForRead);
			if (es != Acad::eOk) { free(dimblk2); return es; }
			bool bHas = pTable->has(dimblk2);
			pTable->close();

			if (bHas || IsPredefinedDimBlock(dimblk2)) es = pTarget->setDimblk2(dimblk2);
			else es = pTarget->setDimblk2(_T(""));	
		}
		else es = pTarget->setDimblk2(dimblk2);

		free(dimblk2);
		if (es != Acad::eOk) return es;
	}

	{ // dimblk...
		TCHAR* dimblk;	
		es = pSource->getDimblk(dimblk);
		if (es != Acad::eOk) return es;

		if (_tcslen(dimblk) > 0) {	
			AcDbBlockTable* pTable;
			es = pTarget->database()->getBlockTable(pTable, AcDb::kForRead);
			if (es != Acad::eOk) { free(dimblk); return es; }
			bool bHas = pTable->has(dimblk);
			pTable->close();

			if (bHas || IsPredefinedDimBlock(dimblk)) es = pTarget->setDimblk(dimblk);
			else es = pTarget->setDimblk(_T(""));	
		}
		else es = pTarget->setDimblk(dimblk);

		free(dimblk);
		if (es != Acad::eOk) return es;
	}

//-- by iknow... 2004.12.13 --//	refactoring...
//#elif defined(_R15_) // for R15
#else

	if((es=pTarget->setDimadec  ( pSource->dimadec  ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimalt   ( pSource->dimalt   ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimaltd  ( pSource->dimaltd  ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimaltf  ( pSource->dimaltf  ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimaltrnd( pSource->dimaltrnd()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimalttd ( pSource->dimalttd ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimalttz ( pSource->dimalttz ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimaltu  ( pSource->dimaltu  ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimaltz  ( pSource->dimaltz  ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimapost ( pSource->dimapost ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimasz   ( pSource->dimasz   ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimatfit ( pSource->dimatfit ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimaunit ( pSource->dimaunit ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimazin  ( pSource->dimazin  ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimcen   ( pSource->dimcen   ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimclrd  ( pSource->dimclrd  ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimclre  ( pSource->dimclre  ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimclrt  ( pSource->dimclrt  ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimdec   ( pSource->dimdec   ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimdle   ( pSource->dimdle   ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimdli   ( pSource->dimdli   ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimdsep  ( pSource->dimdsep  ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimexe   ( pSource->dimexe   ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimexo   ( pSource->dimexo   ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimfrac  ( pSource->dimfrac  ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimgap   ( pSource->dimgap   ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimjust  ( pSource->dimjust  ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimlfac  ( pSource->dimlfac  ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimlim   ( pSource->dimlim   ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimlunit ( pSource->dimlunit ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimlwd   ( pSource->dimlwd   ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimlwe   ( pSource->dimlwe   ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimpost  ( pSource->dimpost  ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimrnd   ( pSource->dimrnd   ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimsah   ( pSource->dimsah   ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimscale ( pSource->dimscale ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimsd1   ( pSource->dimsd1   ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimsd2   ( pSource->dimsd2   ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimse1   ( pSource->dimse1   ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimse2   ( pSource->dimse2   ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimsoxd  ( pSource->dimsoxd  ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimtad   ( pSource->dimtad   ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimtdec  ( pSource->dimtdec  ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimtfac  ( pSource->dimtfac  ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimtih   ( pSource->dimtih   ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimtix   ( pSource->dimtix   ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimtm    ( pSource->dimtm    ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimtmove ( pSource->dimtmove ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimtofl  ( pSource->dimtofl  ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimtoh   ( pSource->dimtoh   ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimtol   ( pSource->dimtol   ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimtolj  ( pSource->dimtolj  ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimtp    ( pSource->dimtp    ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimtsz   ( pSource->dimtsz   ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimtvp   ( pSource->dimtvp   ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimtxt   ( pSource->dimtxt   ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimtzin  ( pSource->dimtzin  ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimupt   ( pSource->dimupt   ()))!=Acad::eOk)	return es;
	if((es=pTarget->setDimzin   ( pSource->dimzin   ()))!=Acad::eOk)	return es;

	{ // dimtxsty...
		AcDbTextStyleTableRecord* pRecord;
		es = acdbOpenObject(pRecord, pSource->dimtxsty(), AcDb::kForRead);
		if (es != Acad::eOk) return es;

		TCHAR* stylename;	
		pRecord->getName(stylename);
		pRecord->close();

		AcDbTextStyleTable* pTable;
		es = pTarget->database()->getTextStyleTable(pTable, AcDb::kForRead);
		if (es != Acad::eOk) { free(stylename); return es; }
		AcDbObjectId idStyle;
		es = pTable->getAt(stylename, idStyle);
		pTable->close();
		free(stylename);

		if (es == Acad::eOk) es = pTarget->setDimtxsty(idStyle);
		else es = pTarget->setDimtxsty(pTarget->database()->dimtxsty());

		if (es != Acad::eOk) return es;
	}

	if (pSource->dimblk1() != AcDbObjectId::kNull)
	{ // dimblk1...
		AcDbBlockTableRecord* pRecord;
		es = acdbOpenObject(pRecord, pSource->dimblk1(), AcDb::kForRead);
		if (es != Acad::eOk) return es;

		TCHAR* dimblk1;	
		pRecord->getName(dimblk1);
		pRecord->close();

		AcDbBlockTable* pTable;
		es = pTarget->database()->getBlockTable(pTable, AcDb::kForRead);
		if (es != Acad::eOk) { free(dimblk1); return es; }

		bool bHas = pTable->has(dimblk1);
		pTable->close();

		if (bHas || IsPredefinedDimBlock(dimblk1)) es = pTarget->setDimblk1(dimblk1);
		else es = pTarget->setDimblk1(_T(""));	

		free(dimblk1);
		if (es != Acad::eOk) return es;
	}
	else pTarget->setDimblk1(AcDbObjectId::kNull);

	if (pSource->dimblk2() != AcDbObjectId::kNull)
	{ // dimblk2...
		AcDbBlockTableRecord* pRecord;
		es = acdbOpenObject(pRecord, pSource->dimblk2(), AcDb::kForRead);
		if (es != Acad::eOk) return es;

		TCHAR* dimblk2;	
		pRecord->getName(dimblk2);
		pRecord->close();

		AcDbBlockTable* pTable;
		es = pTarget->database()->getBlockTable(pTable, AcDb::kForRead);
		if (es != Acad::eOk) { free(dimblk2); return es; }

		bool bHas = pTable->has(dimblk2);
		pTable->close();

		if (bHas || IsPredefinedDimBlock(dimblk2)) es = pTarget->setDimblk2(dimblk2);
		else es = pTarget->setDimblk2(_T(""));	

		free(dimblk2);
		if (es != Acad::eOk) return es;
	}
	else pTarget->setDimblk2(AcDbObjectId::kNull);

	if (pSource->dimblk() != AcDbObjectId::kNull)
	{ // dimblk...
		AcDbBlockTableRecord* pRecord;
		es = acdbOpenObject(pRecord, pSource->dimblk(), AcDb::kForRead);
		if (es != Acad::eOk) return es;

		TCHAR* dimblk;	
		pRecord->getName(dimblk);
		pRecord->close();

		AcDbBlockTable* pTable;
		es = pTarget->database()->getBlockTable(pTable, AcDb::kForRead);
		if (es != Acad::eOk) { free(dimblk); return es; }

		bool bHas = pTable->has(dimblk);
		pTable->close();

		if (bHas || IsPredefinedDimBlock(dimblk)) es = pTarget->setDimblk(dimblk);
		else es = pTarget->setDimblk(_T(""));	

		free(dimblk);
		if (es != Acad::eOk) return es;
	}
	else pTarget->setDimblk(AcDbObjectId::kNull);

	if (pSource->dimldrblk() != AcDbObjectId::kNull)
	{ // dimldrblk...
		AcDbBlockTableRecord* pRecord;
		es = acdbOpenObject(pRecord, pSource->dimldrblk(), AcDb::kForRead);
		if (es != Acad::eOk) return es;

		TCHAR* dimldrblk;	
		pRecord->getName(dimldrblk);
		pRecord->close();

		AcDbBlockTable* pTable;
		es = pTarget->database()->getBlockTable(pTable, AcDb::kForRead);
		if (es != Acad::eOk) { free(dimldrblk); return es; }

		bool bHas = pTable->has(dimldrblk);
		pTable->close();

		if (bHas || IsPredefinedDimBlock(dimldrblk)) es = pTarget->setDimldrblk(dimldrblk);
		else es = pTarget->setDimldrblk(_T(""));	

		free(dimldrblk);
		if (es != Acad::eOk) return es;
	}
	else pTarget->setDimldrblk(AcDbObjectId::kNull);

#endif

	return es;
}

Acad::ErrorStatus 
dealDimStyleStuff(AcDbDatabase* pSourceDB,
				AcDbDimStyleTableRecord* pSourceRcd,
				AcDbDatabase* pTargetDB,
				bool bOverwrite)
{
	Acad::ErrorStatus es;

	{ // dimtxsty...
		AcDbTextStyleTableRecord* pRecord;
		es = acdbOpenObject(pRecord, pSourceRcd->dimtxsty(), AcDb::kForRead);
		if (es != Acad::eOk) return es;
		TCHAR* stylename;	
		pRecord->getName(stylename);

		AcDbTextStyleTable* pTable;
		es = pTargetDB->getTextStyleTable(pTable, AcDb::kForRead);
		if (es != Acad::eOk) return es;

		//if (!pTable->has(stylename) &&
		//	ladoMsgBox("선택한 DimStyle이 다른 TextStyle을 참조하고 있습니다. TextStyle 또한 복사하시겠습니까?") == IDYES) {
		if (!pTable->has(stylename)) {
			AcDbTextStyleTableRecord* pNewRcd = new AcDbTextStyleTableRecord;
			pNewRcd->setName(stylename);
			AcDbObjectId idTemp;
			pTable->upgradeOpen();
			pTable->add(idTemp, pNewRcd);

			es = copySymbolTableRecord(pNewRcd, pRecord);

			pNewRcd->close();
		}
		else if (bOverwrite) {
			AcDbTextStyleTableRecord* pRcd;
			es = pTable->getAt(stylename, pRcd, AcDb::kForWrite);

			es = copySymbolTableRecord(pRcd, pRecord);

			pRcd->close();
		}

		pRecord->close();
		pTable->close();
		free(stylename);
	}

//-- by iknow... 2004.12.13 --//	refactoring...
//#if defined(_R14_)	// for R14
#if defined(_ACR14)	// for R14

	{ // dimblk...
		TCHAR* dimblk;	
		es = pSourceRcd->getDimblk(dimblk);
		if (es != Acad::eOk) return es;

		AcDbObjectId idTemp;
		ImportDimBlock(pTargetDB, pSourceDB, dimblk, idTemp, bOverwrite);

		free(dimblk);
	}

	{ // dimblk1...
		TCHAR* dimblk1;	
		es = pSourceRcd->getDimblk1(dimblk1);
		if (es != Acad::eOk) return es;

		AcDbObjectId idTemp;
		ImportDimBlock(pTargetDB, pSourceDB, dimblk1, idTemp, bOverwrite);

		free(dimblk1);
	}

	{ // dimblk2...
		TCHAR* dimblk2;	
		es = pSourceRcd->getDimblk2(dimblk2);
		if (es != Acad::eOk) return es;

		AcDbObjectId idTemp;
		ImportDimBlock(pTargetDB, pSourceDB, dimblk2, idTemp, bOverwrite);

		free(dimblk2);
	}

//-- by iknow... 2004.12.13 --//	refactoring...
//#elif defined(_R15_) // for R15
#else

	if (pSourceRcd->dimblk() != AcDbObjectId::kNull)
	{ // dimblk...
		AcDbObjectId idTemp;
		ImportDimBlock(pTargetDB, pSourceDB, pSourceRcd->dimblk(), idTemp, bOverwrite);
	}

	if (pSourceRcd->dimblk1() != pSourceRcd->dimblk())
	{ // dimblk1...
		AcDbObjectId idTemp;
		ImportDimBlock(pTargetDB, pSourceDB, pSourceRcd->dimblk1(), idTemp, bOverwrite);
	}

	if (pSourceRcd->dimblk2() != pSourceRcd->dimblk())
	{ // dimblk2...
		AcDbObjectId idTemp;
		ImportDimBlock(pTargetDB, pSourceDB, pSourceRcd->dimblk2(), idTemp, bOverwrite);
	}

	if (pSourceRcd->dimldrblk() != pSourceRcd->dimblk())
	{ // dimldrblk...
		AcDbObjectId idTemp;
		ImportDimBlock(pTargetDB, pSourceDB, pSourceRcd->dimldrblk(), idTemp, bOverwrite);
	}

#endif

	return es;
}
