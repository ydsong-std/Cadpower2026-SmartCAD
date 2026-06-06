#ifndef __RG_SYMBOL_H__
#define __RG_SYMBOL_H__

//----------------------------------------------------------------
// 지정하는 SymbolTable을 open하여 리턴한다.
//----------------------------------------------------------------
AcDbSymbolTable*		rg_OpenSymbolTable(AcDbDatabase* pDB, LPCTSTR lpsType, BOOL bWritable);
AcDbSymbolTable*		rg_OpenSymbolTable(LPCTSTR lpsType, BOOL bWritable);
//----------------------------------------------------------------
// 지정하는 SymbolTableRecord을 open하여 리턴한다.
//----------------------------------------------------------------
AcDbSymbolTableRecord*	rg_OpenSymbolTableRecord(AcDbObjectId objID, BOOL bWritable, BOOL openErased=false);
//----------------------------------------------------------------
// 지정하는 이름의 심볼 ObjectID를 리턴한다.
//----------------------------------------------------------------
AcDbObjectId			rg_GetSymbolObjectId(AcDbDatabase* pDB, LPCTSTR lpsType, LPCTSTR lpsBlkName);
AcDbObjectId			rg_GetSymbolObjectId(LPCTSTR lpsType, LPCTSTR lpsBlkName);
//----------------------------------------------------------------
// 지정하는 SymbolTableRecord의 이름을 리턴한다.
//----------------------------------------------------------------
CString					rg_GetSymbolTableRecordName(AcDbObjectId objID);
//----------------------------------------------------------------
// 지정하는 이름의 심볼이 존재하는지 검사한다.
//----------------------------------------------------------------
bool					rg_SymbolExist(AcDbDatabase* pDB, LPCTSTR lpsType, LPCTSTR sName);
bool					rg_SymbolExist(LPCTSTR lpsType, LPCTSTR sName);
//----------------------------------------------------------------
// 지정하는 SymbolTable의 이름 리스트를 리턴한다.
//----------------------------------------------------------------
RgStringArray			rg_GetSymbolTableNameList(AcDbDatabase* pDB, LPCTSTR lpsType);
RgStringArray			rg_GetSymbolTableNameList(LPCTSTR lpsType);
//----------------------------------------------------------------
// 레이어
//----------------------------------------------------------------
void					rg_SetLayerName(AcDbDatabase* pDB, LPCTSTR layername, LPCTSTR newlayername);
void					rg_SetLayerName(LPCTSTR layername, LPCTSTR newlayername);
void					rg_SetLayerLock(AcDbDatabase* pDB, LPCTSTR layername, bool bLock);
void					rg_SetLayerLock(LPCTSTR layername, bool bLock);
void					rg_SetLayerFreez(AcDbDatabase* pDB, LPCTSTR layername, bool bFrozen);
void					rg_SetLayerFreez(LPCTSTR layername, bool bFrozen);
void					rg_SetLayerOff(AcDbDatabase* pDB, LPCTSTR layername, bool bOff);
void					rg_SetLayerOff(LPCTSTR layername, bool bOff);
void					rg_SetLayerColor(AcDbDatabase* pDB, LPCTSTR layername, int color);
void					rg_SetLayerColor(LPCTSTR layername, int color);
void					rg_SetLayerLineType(AcDbDatabase* pDB, LPCTSTR layername, AcDbObjectId ltID);
void					rg_SetLayerLineType(LPCTSTR layername, AcDbObjectId ltID);
void					rg_SetLayerLineWeight(AcDbDatabase* pDB, LPCTSTR layername, AcDb::LineWeight lweight);
void					rg_SetLayerLineWeight(LPCTSTR layername, AcDb::LineWeight lweight);
bool					rg_IsLayerLock(AcDbDatabase* pDB, LPCTSTR layername);
bool					rg_IsLayerLock(LPCTSTR layername);
void					rg_GetLayerProp(AcDbDatabase* pDB,TCHAR* layname, int& icolor, CString& ltype);
void					rg_GetLayerProp(TCHAR* layname, int& icolor, CString& ltype);
bool					rg_HasLayer(AcDbDatabase* pDb, TCHAR* layname);
bool					rg_HasLayer(TCHAR* layname);
void					rg_CreateLayer(TCHAR* layname);
bool					rg_CreateLayer(LPCTSTR sName, int color, CString linetype = _T("CONTINUOUS"), 
									   AcDb::LineWeight lineweight = AcDb::kLnWtByLwDefault);
void					rg_SetCLayer(TCHAR* layname);

bool                    rg_PurgeLayer(AcDbDatabase* pDb);
//----------------------------------------------------------------
// LineType
//----------------------------------------------------------------
AcDbObjectId			rg_LoadLineType(LPCTSTR linetype, CString file_name = _T(""));
AcDbObjectId			rg_LoadLineType(AcDbDatabase* pDb, LPCTSTR linetype, CString file_name = _T(""));
AcDbObjectId            rg_LoadLineType(LPCTSTR linetype, RgStringArray& fileNameList);
AcDbObjectId            rg_LoadLineType(AcDbDatabase* pDb, LPCTSTR linetype, RgStringArray& fileNameList);
int                     rg_GetLineTypeList(AcDbDatabase* pDb, RgLineTypeArray* linetypelist);
bool					rg_HasLineType(AcDbDatabase* pDb, TCHAR* linetype);
bool					rg_SetLineTypeName(TCHAR* linetype, TCHAR* newlinetype);

//----------------------------------------------------------------
// Text Style
//----------------------------------------------------------------
bool					rg_CreateTextstyle(LPCTSTR sName, LPCTSTR sEngFont, LPCTSTR sKorFont=_T(""), double rTxsz=1.0);

//----------------------------------------------------------------
// Dim Style
//----------------------------------------------------------------
bool					rg_CreateDimstyle(LPCTSTR sName, int color, int colorT, LPCTSTR sArowBlk, LPCTSTR sStyleTxt, double scale,
							double rTxsz, double rArowSz, double rEXE, double	rEXO);

//----------------------------------------------------------------
//
//----------------------------------------------------------------
TCHAR*					rg_GetLayoutName(AcDbEntity* pEnt);
TCHAR*					rg_GetLayoutName(AcDbObjectId EntId);

#endif