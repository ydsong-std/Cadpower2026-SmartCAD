
#if !defined(_OPERATIONFUNC_H_INCLUDED_)
#define _OPERATIONFUNC_H_INCLUDED_


extern "C" void  CommaAddSub();
extern "C" void  M2ConvPy();
extern "C" void  PyConvM2();
extern "C" void  OperationAdd();
extern "C" void  OperationSub();
extern "C" void  OperationMul();
extern "C" void  OperationDiv();
void	OperationProc(const TCHAR* pszOperator);	

bool GetTextString(AcDbObjectId objId, CString& rStr);
bool GetTextString(const AcDbEntity* pEnt, CString& rStr);
bool SetTextString(AcDbObjectId objId, const TCHAR* pszStr);	
bool SetTextString(AcDbEntity* pEnt, const TCHAR* pszStr);	

//Acad::ErrorStatus SelectEntity(AcDbObjectIdArray& idArray, ads_name selection);
//Acad::ErrorStatus SelectEntity(AcDbObjectIdArray& idArray);
//Acad::ErrorStatus GetEntitySelection(AcDbObjectIdArray& idArray);

bool RemoveChar(CString& rStr, TCHAR ch);	
bool InsertChar(CString& rStr, int nIdx, TCHAR ch);	
bool InsertComma(CString& rStr);

#endif // !defined(_OPERATIONFUNC_H_INCLUDED_)
