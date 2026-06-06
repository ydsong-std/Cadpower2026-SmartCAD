#pragma once


int getFileVersion(LPCTSTR lpszFileName, CString& rstId, CString& rstrName);
int getDwgVersion(LPCTSTR lpszFileName, CString& rstId, CString& rstrName);
int getDxfVersion(LPCTSTR lpszFileName, CString& rstId, CString& rstrName);

AcDbSymbolTable* openSymbolTable(AcRxClass* symTblClass, AcDb::OpenMode mode, AcDbDatabase* db);

Acad::ErrorStatus purgeSymbolTable(AcRxClass* symTblClass, AcDbDatabase* pDb);
Acad::ErrorStatus purgeDictionary(LPCTSTR lpszDictName, AcDbDatabase* pDb);
Acad::ErrorStatus purgeDatabase(AcDbDatabase* pDb);

AcDbDictionary* openDictForWrite(const wchar_t * dictName, bool createIfNotFound, AcDbDictionary* pParent);
AcDbDictionary* openDictForWrite(LPCTSTR dictName, bool createIfNotFound, const AcDbObjectId& idParent);

Acad::ErrorStatus deleteLayerFilter(AcDbDatabase* pDb, long* lpCount);	// 레이어 필터 삭제

// rStrOut 디렉토리 입력. FullPath 돌려줌..
Acad::ErrorStatus convertFormat(AcDbDatabase* pDb, LPCTSTR lpszSrc, CString& rStrOut, AcApDocument::SaveFormat kFormat);
Acad::ErrorStatus deleteEmptyGroup(AcDbDatabase* pDb);

Acad::ErrorStatus deleteGhostEntity(AcDbDatabase* pDb);		// 현재는 모델스페이스만 지원..
Acad::ErrorStatus InitEntityUcs(AcDbDatabase* pDb);
bool isModuleLoaded(const TCHAR* str);  // Unicode 2006.05	
Acad::ErrorStatus makeDrawingPreview(AcDbDatabase* pDb);		// 이후 저장 한번에만 사용됨..

AcGePoint3d dcsToUcs(const AcGePoint2d& pt);
AcGePoint2d ucsToDcs(const AcGePoint3d& pt);
AcGePoint2d wcsToDcs(const AcGePoint3d& pt);
Acad::ErrorStatus updateLimits(AcDbDatabase* pDb);
Acad::ErrorStatus dbZoomExtents(AcDbDatabase* pDb);


//////////////////////////////////////////////////////////////////////////

//BOOL VarSetShort(const TCHAR *sym, short s);  // Unicode 2006.05
//void runByFunctionAddr(const TCHAR* globalCmd);  // Unicode 2006.05	


CString lookUpDictEntryName(const AcDbObjectId& objId);
AcDbObjectId GetLayoutId(void);
void SelectDevice(LPCTSTR device);
bool GetDevice(void);
bool GetMedia(void);

