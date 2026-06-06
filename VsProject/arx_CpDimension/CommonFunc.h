#ifndef __COMMONFUNC_H
#define __COMMONFUNC_H



BOOL addLayer(const TCHAR* szName, const TCHAR* szLineType, int color);	


//---14 에 없어. 함수 구현 --------------------------------------
void	dimpost(AcDbDimension* pDim, TCHAR* str);	
int		dimdec(AcDbDimension* pDim);
int		dimzin(AcDbDimension* pDim);
int		dimunit(AcDbDimension* pDim);
double	dimlfac(AcDbDimension* pDim);

bool	setDimvar(AcDbEntity *pEnt, int dxf, int iVal, double rVal, const TCHAR* pszVal);	
//----------------------------------------------------------------------------------

void	roundString(CString& str, double val, int dec);	// 해당자릿수 하나 아래서 반올림
void	strByDimzin(CString& str, int zin);
double	getArcLength(double rad, double ang);

void	CStringInsert(CString& string, int idx, TCHAR ch);	
void	addComma2Num(CString& string);

//void	runByFunctionAddr(const TCHAR* globalCmd);//-- by iknow... 2006.9.6 --// commonarx.lib 포함
int		CStringArray2Combo(CComboBox& ctrl, CStringArray& strArr);

//----------------------------------------------------------------------------------

AcDbObjectId	getCurDimstyleId();
CString			getCurDimstyleName();
CString			getCurLayerName();
int				getCurLayerColor();
int				layerId2Color(AcDbObjectId LId);
AcDbObjectId	getCurLayerId();
COLORREF		COLORREFonLayer(int layerClr, int Clr);
COLORREF		dimCOLORREFonLayer(int layerClr, int Clr);

Acad::ErrorStatus objIdToEname(const AcDbObjectId& objId, ads_name& ent);
int		loadSymTblRec2Combo(CComboBox& ctrl, TCHAR* Tbl);	
CString getSelectCombo(CComboBox& ctrl);
int		getSelectCombo(CComboBox& ctrl, CString& Text);
//int	setSelectCombo(CComboBox& ctrl, CString& Text);
int		setSelectCombo(CComboBox& ctrl, LPCTSTR Text);

int		setSelectCombo(CComboBox& ctrl, const AcDbObjectId& symbolId);
void	reloadSymTblCmbo(CComboBox& ctrl, TCHAR* Tbl);	

//----------------------------------------------------------------------------------
void	UpdateDimension(); // 14 에서 구조가 다른 관계로..
void	UpdateGraphics(AcRxClass* aClass);

BOOL	isPurgable(AcDbObjectId objId);
bool	symbolExists(AcRxClass* symTblClass, LPCTSTR name);
bool	symbolExists(AcRxClass* symTblClass, LPCTSTR name, AcDbDatabase* db);


AcDbSymbolTableRecord* openSymbolTableRecord(AcRxClass* symTblClass, const TCHAR *strRec,	
											 AcDb::OpenMode mode);
AcDbSymbolTable*	openSymbolTable(AcRxClass* symTblClass, AcDb::OpenMode mode);		
AcDbSymbolTable*	openSymbolTable(AcRxClass* symTblClass, AcDb::OpenMode mode, AcDbDatabase* db);	

BOOL				addToSymbolTableAndClose(AcDbSymbolTableRecord* symRec);

Acad::ErrorStatus	removeSymbol(AcRxClass* symTblClass, const TCHAR* strRem);	
Acad::ErrorStatus	renameSymbol(AcRxClass* symTblClass, const TCHAR* strOld, const TCHAR* strNew);	

Acad::ErrorStatus	symbolIdToName(const AcDbObjectId& symbolId, CString& name);
AcDbObjectId		nameToSymbolId(AcRxClass* symTblClass, LPCTSTR name);	
Acad::ErrorStatus	nameToSymbolId(AcRxClass* symTblClass, LPCTSTR name, AcDbObjectId& recordId);
Acad::ErrorStatus	nameToSymbolId(AcRxClass* symTblClass, LPCTSTR name, AcDbObjectId& recordId,
								   AcDbDatabase* db);

//-- by iknow... 2004.03.02 --//	버그 수정하여 별도 파일로 분리.
//Acad::ErrorStatus	postToDb(AcDbEntity* ent);
//Acad::ErrorStatus	postToDb(AcDbEntity* ent, AcDbObjectId& objId);

#endif //__COMMONFUNC_H

	

