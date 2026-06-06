#ifndef __RG_USER_H__
#define __RG_USER_H__

//----------------------------------------------------------------
// UCS좌표를 WCS좌표로 바꾼다.
//----------------------------------------------------------------
int			rg_transU2W(const ads_point p1, ads_point p2);
//----------------------------------------------------------------
// WCS좌표를 UCS좌표로 바꾼다.
//----------------------------------------------------------------
int			rg_transW2U(const ads_point p1, ads_point p2);

//----------------------------------------------------------------
// 입력상태를 가져온다.
//----------------------------------------------------------------
int			rg_getInputState(int stat, RgStringArray* pCmdList);
//----------------------------------------------------------------
// keyWord String을 만든다.
//----------------------------------------------------------------
CString		rg_makeKeyWord(RgStringArray* pCmdList);

//----------------------------------------------------------------
// 사용자로부터 점을 입력받는다.
//----------------------------------------------------------------
int			rg_getPoint(TCHAR ctype, AcGePoint3d& p_get, AcGePoint3d p_base, LPCTSTR lpMessage, RgStringArray* pCmdList = NULL);
//----------------------------------------------------------------
// 사용자로부터 점을 입력받는다.
//----------------------------------------------------------------
int			rg_getPoint(AcGePoint3d& pt, LPCTSTR sMessage, RgStringArray* pCmdList=NULL);
//----------------------------------------------------------------
// 사용자로부터 Angle값을 입력받는다.
//----------------------------------------------------------------
int			rg_getAngleTo(double& rval, LPCTSTR sMessage, AcGePoint3d pBase);
//----------------------------------------------------------------
// 사용자로부터 라인 형태의 두번째 점을 입력받는다.
//----------------------------------------------------------------
int			rg_getPointTo(AcGePoint3d& pt, LPCTSTR sMessage, AcGePoint3d pBase, RgStringArray* pCmdList=NULL);
//----------------------------------------------------------------
// 사용자로부터 박스 형태의 두번째 점을 입력받는다.
//----------------------------------------------------------------
int			rg_getPointBox(AcGePoint3d& pt, LPCTSTR sMessage, AcGePoint3d pBase, RgStringArray* pCmdList=NULL);
//----------------------------------------------------------------
// 사용자로부터 문자열을 입력받는다.
//----------------------------------------------------------------
int			rg_getString(CString& sget, LPCTSTR sMessage, BOOL bAllowSpaces = TRUE);
//----------------------------------------------------------------
// 사용자로부터 KeyWord를 입력받는다.
//----------------------------------------------------------------
BOOL		rg_getKeyWord(CString& sget, TCHAR* keyword, LPCTSTR sMessage);
//----------------------------------------------------------------
// 사용자로부터 double값을 입력받는다.
//----------------------------------------------------------------
BOOL		rg_getReal(double& rval, LPCTSTR lpMessage, double rDefValue);
//----------------------------------------------------------------
// 사용자로부터 int값을 입력받는다.
//----------------------------------------------------------------
BOOL		rg_getInt(int& ival, LPCTSTR lpMessage, int iDefValue);

AcDbObjectId rg_getSelectEntity(LPCTSTR sMessage, LPCTSTR lpsGroup, LPCTSTR lpXsubj, RgIntArray eModeArr, int* retVal);
AcDbObjectId rg_getSelectEntity(LPCTSTR sMessage, int* retVal = NULL, LPCTSTR lpsGroup=NULL, LPCTSTR lpXsubj=NULL, int entMode=ENT_TYPE);

#endif
