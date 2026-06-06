#ifndef __RG_UTILITY_H__
#define __RG_UTILITY_H__

 void		    rg_ObjectArray2ss(RgEntIdArray& idArr, ads_name eset);
 RgEntIdArray	rg_getEntIdArray(AcDbObjectIdArray& ids);
 AcDbObjectIdArray rg_getAcDbObjectIdArray(RgEntIdArray& idArr);
 CString		rg_getCurDwgFile();
 CString		rg_getCurDwgName();
 CString		rg_getProductName();
 void			rg_acadInvalidate();
 void			rg_SetCommandString(LPCTSTR lpCommand, BOOL bRedraw);
 void			rg_SetCommandAbort(BOOL bRedraw);
 int			rg_GetAcadColor(short defcolor, short bylayColor);
 void			rg_GetRGB(int color, int& R, int& G, int& B);
 COLORREF		rg_GetRGB(int color);

 CString		rg_getAppPath(HINSTANCE hInstance=NULL);
 CString		rg_setCurWorkPath(LPCTSTR spath);
 CString		rg_getArgument();
 void			rg_strsplit(CString sdata, RgStringArray& slist, TCHAR split=_T(';'), BOOL bTrim=true);
 int			rg_getStrIndex(RgStringArray& slist, CString string);
 void			rg_strtrim(CString& str);
 void			rg_strtrim(RgStringArray& slist);
 CString		rg_strTrim(CString string, int start, TCHAR split, int dir);

 double		rg_atof(LPCTSTR sval);
 int			rg_atoi(LPCTSTR sval);
 long			rg_atol(LPCTSTR sval);
 BOOL			rg_atob(CString sval);
 CString		rg_itoa(int val);
 CString		rg_btoa(BOOL val);
 int			rg_dtoi(double val);
 int           rg_isAlpha(CString str, BOOL bBig = TRUE);
 int			rg_isDigit(CString str);

 CString		rg_getFilePath(CString spath, TCHAR split=_T('\\'));
 CString		rg_getFileName(CString spath, TCHAR split=_T('\\'));
 CString		rg_getFileNameExt(CString spath, BOOL bExtern=false, TCHAR split=_T('\\'));
 CString		rg_getFileExt(CString spath);
 BOOL			rg_ExistFile(LPCTSTR sFilePath);
 CString		rg_getFilePathNoEnd(CString spath, TCHAR split=_T('\\'));
 CString		rg_getShortString(CDC* pDC, CString string, int width);
 DWORD			rg_getLongPathName(CString strShortPath, CString& strLongPath);

 void          rg_ConvertcharToWchar(const char* from, LPTSTR to, UINT codepage=CP_ACP);
 void          rg_ConvertWcharTochar(LPCTSTR from, char* to, UINT codepage=CP_ACP);

 int			rg__MessageBox(CWnd* pWnd, LPCTSTR sCaption, CString str, UINT nType=MB_ICONEXCLAMATION|MB_OK);
 void			rg_MessageBox(CWnd* pWnd, LPCTSTR sCaption, LPTSTR sz,...);
 void			rg_MessageBox(CWnd* pWnd, LPCTSTR sCaption, LPCTSTR lpstr);
 int			rg_MessageBoxYesNo(CWnd* pWnd, LPCTSTR sCaption, LPTSTR sz,...);
 int			rg_MessageBoxYesNo(CWnd* pWnd, LPCTSTR sCaption, LPCTSTR lpstr);
 int			rg_MessageBoxYesNoCancel(CWnd* pWnd, LPCTSTR sCaption, LPTSTR sz,...);
 int			rg_MessageBoxYesNoCancel(CWnd* pWnd, LPCTSTR sCaption, LPCTSTR lpstr);
 void			rg_MessageBox(LPTSTR sz,...);

 CString		rg_strFtos(double value, int ndigit);
 void			rg_strDelZero(CString& str);
 CString		rg_strFtos(double value);

 CString		rg_strUnitValue(double value, int idigit, UNITS& Units);
 BOOL			rg_convUnitValue(CString str, double& rval, UNITS& Units);
 double		rg_Fracttion2float(CString str);
 CString		rg_strFracttion(double rval);

 double		rg_floor(double val);
 CString		rg_SetStringSlash(LPCTSTR lpstr, BOOL bRevers);
 CString		rg_SetChangeString(CString str, CString str1, CString str2);
 BOOL			rg_isValidValue(LPCTSTR lpstr);

 void			rg_getRectPoint(RgPoint pt, double gapDist, RgPoint& pmin, RgPoint& pmax);
 void			rg_getPrinterPageSize(CSize &pageSize, short& dmOrientation);

 VARIANT		rg_getVariant(RgStringArray& slist);

 int			rg_GetMDICount(CMDIFrameWnd* pFrame);


 AcDb::LineWeight rg_GetLineWiehgt(CString str);
 CString        rg_GetLineWiehgt(AcDb::LineWeight acLW);



#endif
