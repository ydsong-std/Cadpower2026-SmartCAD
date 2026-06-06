#pragma once


//-- by iknow... 2007.5.8 --// 체계 개편...
//BOOL IsRegistKey(LPCTSTR lpszKey);

void RegistAllAcadAclt(BOOL bInstall = TRUE);
void RegistAcadAclt(LPCTSTR lpszKey, BOOL bInstall = TRUE);
BOOL RegistAcad(LPCTSTR lpszKey, BOOL bInstall = TRUE);
BOOL RegistAclt(LPCTSTR lpszKey, BOOL bInstall = TRUE);


//-- by iknow... 2007.5.8 --// 체계 개편...
//-- by iknow... 2005.9.24 --// PowerToos.irx 등록 함수...
//BOOL RegistPowerTools2ACAD(LPCTSTR lpszKey);
//BOOL RegistPowerTools2ACLT(LPCTSTR lpszKey);


//void CopyPlotPC3();
//void CopyCxImageDll();

CString GetTroubleCpltPath();

int GetTroubleCpltVersion(const CString& rStrVer);
CString GetCpltArxPath(CString& rStrPath, CPX::AcRel rel);
CString GetArxModulePath(LPCTSTR lpszKey = NULL);


BOOL AcProductList(CStringArray& rKeyArr);
BOOL AcSupportProductList(CStringArray& rKeyArr);
BOOL AcSupportProductList(CStringArray& rKeyArr, UINT unFilterAcMgr, UINT unFilterAcPrd, UINT unFilterAcVer, UINT unFilterAcRel);
void SortAutoCADInfo(CStringArray& array);

BOOL	IsExcept(CStringArray& arrExcept, LPCTSTR lpszAppkey);
void	SetExcept(CStringArray& arrExcept, LPCTSTR lpszAppkey, BOOL bExcept);
void	UpdateExceptList(CStringArray& arrExcept, BOOL bGet);


//-- by iknow... 2007.4.18 --//
// .dwg 확장자를 연결하는 기능....
// UAC 지원을 위한.. HKEY_CLASSES_ROOT 대체키... HKEY_CURRENT_USER 사용..

BOOL IsEnableDwgDDE();	
void SetEnableDwgDDE(BOOL bEnable);
BOOL SetDwgDDE(BOOL bSet);
