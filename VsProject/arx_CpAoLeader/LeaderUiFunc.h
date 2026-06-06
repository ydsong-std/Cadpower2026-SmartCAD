#ifndef __LEADER_UI_FUNC_H
#define	__LEADER_UI_FUNC_H





extern int acedEditDimstyleInteractive(AcDbDatabase*, AcDbDimStyleTableRecord*, int);

void midPoint(const AcGePoint3d spt,const AcGePoint3d ept,
	AcGePoint3d& mpt);

int positionOnLine(	const AcGePoint3d pt1, const AcGePoint3d pt2,
	const AcGeVector3d normal, AcGePoint3d pt3);

AcGeVector3d psmsXvector();
AcGeVector3d psmsYvector();
AcGeVector3d psmsZvector();
bool inPaperSpace();
 
int getIntSysVar(TCHAR* pszVarName); 
bool setIntSysVar(TCHAR* pszVarName, int val);	 	

int					split(const CString str,
							const CString delim,
							CStringArray &strarray);
Adesk::Boolean		intersPt(const AcGePoint3d spt1,
							 const AcGePoint3d ept1,
							 const AcGePoint3d spt2,
							 const AcGePoint3d ept2,
							 AcGePoint3d& ipt);
bool				oneLine(const AcGePoint3d pt1,
							const AcGePoint3d pt2,
							const AcGePoint3d pt3);
bool				externPt1(const AcGePoint3d pt1,
							  const AcGePoint3d pt2,
							  const AcGePoint3d pt3);	
Acad::ErrorStatus	ptOffset(const AcGePoint3d& opt,
							 const AcGeVector3d& off,
							 const int num,
							 AcGePoint3dArray& nArr);
Acad::ErrorStatus	ptArrayOffset(const AcGePoint3dArray& oArr,
								  AcGePoint3dArray& nArr,
								  AcGeVector3d offset);


AcDbObjectId getCurDimstyleId();
CString getCurDimstyleName();

int loadSymTblRec2Combo(CComboBox& ctrl, TCHAR* Tbl);  
void	getArraySymTblRec(CStringArray& arr, TCHAR* Tbl); //추가분...   

CString getSelectCombo(CComboBox& ctrl);
int getSelectCombo(CComboBox& ctrl, CString& Text);
int setSelectCombo(CComboBox& ctrl, CString& Text);
int setSelectCombo(CComboBox& ctrl, const AcDbObjectId& symbolId);

void reloadSymTblCmbo(CComboBox& ctrl, TCHAR* Tbl); 


Acad::ErrorStatus symbolIdToName(const AcDbObjectId& symbolId,
	CString& name);

AcDbObjectId nameToSymbolId(AcRxClass* symTblClass, LPCTSTR name);

Acad::ErrorStatus nameToSymbolId(AcRxClass* symTblClass, LPCTSTR name,
	AcDbObjectId& recordId);

Acad::ErrorStatus nameToSymbolId(AcRxClass* symTblClass, LPCTSTR name,
	AcDbObjectId& recordId, AcDbDatabase* db);

AcDbSymbolTable* openSymbolTable(AcRxClass* symTblClass, AcDb::OpenMode mode);		

AcDbSymbolTable* openSymbolTable(AcRxClass* symTblClass,
	AcDb::OpenMode mode, AcDbDatabase* db);	

BOOL setSymbolName(AcDbSymbolTableRecord* newRec, LPCTSTR newName);	

int  indexOfKeyWord(const TCHAR* keyWord, const TCHAR* initList); 

AcGeDoubleArray dividedByRatio(AcGeDoubleArray ratio, double total);

// 추가기능..
AcGePlane getUcsPlane();
AcGePlane getUcsPlane(AcDbDatabase* db);


BOOL VarGetString(const TCHAR *sym, LPTSTR str); 
AcDbSymbolTableRecord* openSymbolTableRecord(AcRxClass* symTblClass, const TCHAR *strRec, 
											 AcDb::OpenMode mode);

//-- by iknow... 2006.9.6 --// commonarx.lib 포함
//void runByFunctionAddr(const TCHAR* globalCmd); 

void UpdateGraphics(AcRxClass* aClass);

bool				symbolExists(AcRxClass* symTblClass, LPCTSTR name);
bool				symbolExists(AcRxClass* symTblClass, LPCTSTR name, AcDbDatabase* db);


Acad::ErrorStatus	removeSymbol(AcRxClass* symTblClass, const TCHAR* strRem); 
Acad::ErrorStatus	renameSymbol(AcRxClass* symTblClass, const TCHAR* strOld, const TCHAR* strNew); 


BOOL				isPurgable(AcDbObjectId objId);

BOOL addToSymbolTableAndClose(AcDbSymbolTableRecord* symRec);


#endif// __LEADER_UI_FUNC_H