//----------------------------------------------------------------
//
//  rxSymTbl.h
// 
//  Author		: Lim seok woo
//  Description : rxLib symbol table handling module header file
//
//----------------------------------------------------------------

#ifndef __RX_SYMTBL_H_INCLUDED__
#define __RX_SYMTBL_H_INCLUDED__

struct rxSymTbl {
//----------------------------------------------------------------
// Symbol Table에 대한 포인터를 얻어온다.
//----------------------------------------------------------------
static Acad::ErrorStatus 
getBlockTable(AcDbBlockTable*& pTable,
			  const AcDb::OpenMode mode = AcDb::kForRead);

static Acad::ErrorStatus 
getDimStyleTable(AcDbDimStyleTable*& pTable,
				 const AcDb::OpenMode mode = AcDb::kForRead);

static Acad::ErrorStatus 
getLayerTable(AcDbLayerTable*& pTable,
			  const AcDb::OpenMode mode = AcDb::kForRead);

static Acad::ErrorStatus 
getLinetypeTable(AcDbLinetypeTable*& pTable,
				 const AcDb::OpenMode mode = AcDb::kForRead);

static Acad::ErrorStatus 
getRegAppTable(AcDbRegAppTable*& pTable,
			   const AcDb::OpenMode mode = AcDb::kForRead);

static Acad::ErrorStatus 
getTextStyleTable(AcDbTextStyleTable*& pTable,
				  const AcDb::OpenMode mode = AcDb::kForRead);

static Acad::ErrorStatus 
getUCSTable(AcDbUCSTable*& pTable,
			const AcDb::OpenMode mode = AcDb::kForRead);

static Acad::ErrorStatus 
getViewportTable(AcDbViewportTable*& pTable,
				 const AcDb::OpenMode mode = AcDb::kForRead);

static Acad::ErrorStatus 
getViewTable(AcDbViewTable*& pTable,
			 const AcDb::OpenMode mode = AcDb::kForRead);

//----------------------------------------------------------------
// Symbol Table Record에 대한 포인터를 얻어온다.
//----------------------------------------------------------------
static Acad::ErrorStatus 
getBlockTableRecord(AcDbBlockTableRecord*& pRecord,
					const TCHAR* szName = _T("*MODEL_SPACE"),
					const AcDb::OpenMode mode = AcDb::kForRead);

static Acad::ErrorStatus 
getDimStyleTableRecord(AcDbDimStyleTableRecord*& pRecord, 						   
					   const TCHAR* szName = _T("STANDARD"),
					   const AcDb::OpenMode mode = AcDb::kForRead);

static Acad::ErrorStatus 
getLayerTableRecord(AcDbLayerTableRecord*& pRecord, 						
					const TCHAR* szName = _T("0"),
					const AcDb::OpenMode mode = AcDb::kForRead);

static Acad::ErrorStatus 
getLinetypeTableRecord(AcDbLinetypeTableRecord*& pRecord, 						 
					   const TCHAR* szName = _T("CONTINUOUS"),
					   const AcDb::OpenMode mode = AcDb::kForRead);

static Acad::ErrorStatus 
getRegAppTableRecord(AcDbRegAppTableRecord*& pRecord, 						 
					 const TCHAR* szName = _T(""),
					 const AcDb::OpenMode mode = AcDb::kForRead);

static Acad::ErrorStatus 
getTextStyleTableRecord(AcDbTextStyleTableRecord*& pRecord,
						const TCHAR* szName = _T("STANDARD"),
						const AcDb::OpenMode mode = AcDb::kForRead);

static Acad::ErrorStatus 
getUCSTableRecord(AcDbUCSTableRecord*& pRecord, 					  
				  const TCHAR* szName = _T(""),
				  const AcDb::OpenMode mode = AcDb::kForRead);

static Acad::ErrorStatus 
getViewportTableRecord(AcDbViewportTableRecord*& pRecord, 						   
					   const TCHAR* szName = _T(""),
					   const AcDb::OpenMode mode = AcDb::kForRead);

static Acad::ErrorStatus 
getViewTableRecord(AcDbViewTableRecord*& pRecord, 					   
				   const TCHAR* szName = _T(""),
				   const AcDb::OpenMode mode = AcDb::kForRead);

//----------------------------------------------------------------
// Symbol Table Record에 대한 Object Id를 얻어온다.
//----------------------------------------------------------------
static Acad::ErrorStatus
getBlockTableRecord(AcDbObjectId& objId,
					const TCHAR* szName = _T("*MODEL_SPACE"));

static Acad::ErrorStatus 
getDimStyleTableRecord(AcDbObjectId& objId,
					   const TCHAR* szName = _T("STANDARD"));

static Acad::ErrorStatus 
getLayerTableRecord(AcDbObjectId& objId,
					const TCHAR* szName = _T("0"));

static Acad::ErrorStatus 
getLinetypeTableRecord(AcDbObjectId& objId,
					   const TCHAR* szName = _T("CONTINUOUS"));

static Acad::ErrorStatus 
getRegAppTableRecord(AcDbObjectId& objId,
					 const TCHAR* szName = _T(""));

static Acad::ErrorStatus 
getTextStyleTableRecord(AcDbObjectId& objId,
						const TCHAR* szName = _T("STANDARD"));

static Acad::ErrorStatus 
getUCSTableRecord(AcDbObjectId& objId,
				  const TCHAR* szName = _T(""));

static Acad::ErrorStatus 
getViewportTableRecord(AcDbObjectId& objId,
					   const TCHAR* szName = _T(""));

static Acad::ErrorStatus 
getViewTableRecord(AcDbObjectId& objId,
				   const TCHAR* szName = _T(""));

//----------------------------------------------------------------
// Symbol Table에 해당 심볼이 존재하는 지를 리턴한다.
//----------------------------------------------------------------
static Adesk::Boolean
isBlockTable(const TCHAR* sym);

static Adesk::Boolean
isDimStyleTable(const TCHAR* sym);

static Adesk::Boolean
isLayerTable(const TCHAR* sym);

static Adesk::Boolean
isLinetypeTable(const TCHAR* sym);

static Adesk::Boolean
isRegAppTable(const TCHAR* sym);

static Adesk::Boolean
isTextStyleTable(const TCHAR* sym);

static Adesk::Boolean
isUCSTable(const TCHAR* sym);

static Adesk::Boolean
isViewportTable(const TCHAR* sym);

static Adesk::Boolean
isViewTable(const TCHAR* sym);

//----------------------------------------------------------------
// Symbol Table에 존재하는 모든 심볼 이름을 리턴한다.
//----------------------------------------------------------------
static Acad::ErrorStatus
iterateBlockTable(rxSortedStrList& strList);

static Acad::ErrorStatus
iterateDimStyleTable(rxSortedStrList& strList);

static Acad::ErrorStatus
iterateLayerTable(rxSortedStrList& strList);

static Acad::ErrorStatus
iterateLinetypeTable(rxSortedStrList& strList);

static Acad::ErrorStatus
iterateRegAppTable(rxSortedStrList& strList);

static Acad::ErrorStatus
iterateTextStyleTable(rxSortedStrList& strList);

static Acad::ErrorStatus
iterateUCSTable(rxSortedStrList& strList);

static Acad::ErrorStatus
iterateViewportTable(rxSortedStrList& strList);

static Acad::ErrorStatus
iterateViewTable(rxSortedStrList& strList);

//----------------------------------------------------------------
// 새로운 레이어를 생성한다.
//----------------------------------------------------------------
static Acad::ErrorStatus
createLayer(const TCHAR* szName, 
			const Adesk::UInt16 nColor = rxDefs::kWhite, 
			const TCHAR* szLinetype = rxAcadString::continuous);

static Acad::ErrorStatus
changeLayer(const AcDbObjectId& objId,
			const TCHAR* szLayer);

//----------------------------------------------------------------
// 새로운 문자유형을 생성한다.
//----------------------------------------------------------------
static Acad::ErrorStatus
createTextStyle(const TCHAR* szStyle, 
				const Adesk::Boolean bBigFont = Adesk::kFalse,
				const TCHAR* szEngFont = _T("txt.shx"), 
				const TCHAR* szHanFont = _T("bigfont.shx"),
				const double height = 0.0, 
				const double width = 1.0, 
				const Adesk::UInt16 angle = 0,
				const Adesk::Boolean bReverse = Adesk::kFalse,
				const Adesk::Boolean bUpDown = Adesk::kFalse, 					
				const Adesk::Boolean bVertical = Adesk::kFalse);

static Acad::ErrorStatus
createTextStyle(AcDbObjectId& objId, 
				const TCHAR* szStyle, 
				const Adesk::Boolean bBigFont = Adesk::kFalse,
				const TCHAR* szEngFont = _T("txt.shx"), 
				const TCHAR* szHanFont = _T("bigfont.shx"),
				const double height = 0.0, 
				const double width = 1.0, 
				const Adesk::UInt16 angle = 0,
				const Adesk::Boolean bReverse = Adesk::kFalse,
				const Adesk::Boolean bUpDown = Adesk::kFalse, 					
				const Adesk::Boolean bVertical = Adesk::kFalse);
};

#endif // __RX_SYMTBL_H_INCLUDED__