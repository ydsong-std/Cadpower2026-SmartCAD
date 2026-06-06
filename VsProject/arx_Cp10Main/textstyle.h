#ifndef __TEXTSTYLE_H_19990427
#define __TEXTSTYLE_H_19990427

//#include "acdb.h"
//#include "adesk.h"
//#include "dbsymtb.h" // blocked by lado
struct wndfont {
	TCHAR* pszTypeface; 
	Adesk::Boolean bold;
	Adesk::Boolean italic;
	int charset;
	int pitchAndFamily;
};

Acad::ErrorStatus
CreateTextStyle(CString Style,
				CString	szUniFont, 
				CString	szBigFont,
				double height = 0.0,
				double dPriorSize = 0.0,
				double widthFactor = 1.0,
				double obliquingAngle = 0.0,
				Adesk::UInt8 nFlag = 0,
				Adesk::Boolean bVertical = Adesk::kFalse,
				Adesk::Boolean bIsShape = Adesk::kTrue,
				struct wndfont* pFont = NULL);

Acad::ErrorStatus CopyTextStyle(AcDbTextStyleTableRecord* pRecord);

//-- by iknow... 2006.5.15 --// 
//Acad::ErrorStatus CreateLayer(const TCHAR* Name, const TCHAR* Line, int Color);

Acad::ErrorStatus CreateDimStyle(AcDbDimStyleTableRecord* pRecord);

Acad::ErrorStatus CopyDimStyle(AcDbDimStyleTableRecord* source,
								AcDbDimStyleTableRecord* target);

bool getDimBlkName(const AcDbObjectId& idExt, TCHAR* buf); 
bool getDimBlkId(AcDbDatabase& extDatabase, const TCHAR* pszName, AcDbObjectId& idExt); 
bool ImportDimBlock(AcDbDatabase& extDatabase, const TCHAR* pBlockName, AcDbObjectId& blkDefId); 
bool ImportDimBlock(AcDbDatabase& extDatabase, AcDbObjectId idBlock, AcDbObjectId& blkDefId);


//-- by iknow... 2005.7.10 --//
//char *ComStrTrim(char *s);
//char *ComStrLTrim(char *s);
//char *ComStrRTrim(char *s);

#endif