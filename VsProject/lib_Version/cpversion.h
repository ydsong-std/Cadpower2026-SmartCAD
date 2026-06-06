#pragma once



//////////////////////////////////////////////////////////////////////////
//
//	'nType' value
//	0 : (root) (default)
//	1 : for MNU/MNL
//	2 : for Common DLL
//	3 : for ARX
//	4 : for Support file (LIN, PAT, SHX)
//	5 : for LISP
//	6 : for DCL
//	7 : for SLD, SLB
//	8 : for Data file, INI, SCR
//	9 : for Library file
//
//	'nVer' value ( CP )
//	0 : (root) (default)
//	1 : for R14 (+ "\\R14")
//	2 : for R15 (+ "\\R15")
//	3 : for R16 (+ "\\R16")


CString acpxLocation(int nType, int nVer = 0);
CString acpxDataLocation(int nType, int nVer = 0);
CString acpxGetArxPathString(CPX::AcRel rRel);

//////////////////////////////////////////////////////////////////////////
BOOL	acpxIsLT();

CString acpxProductType();
CString acpxProductKey();
CString acpxProductVersion();

//-- by iknow... 2008.3.25 --// 항목추가
CString acpxProductRegName();
CString acpxProductSnPol();
bool	acpxProductFilterVal(int& nMgr, int& nPrd, int& nVer, int& nRel);


//-- by iknow... 2007.4.17 --// users 레지스트리 경로 추가..
CString acpxUsersProductKey();

//////////////////////////////////////////////////////////////////////////

CString	GetRegString(LPCTSTR lpszKey, LPCTSTR lpszName, 
					 HKEY hkOpenKey = HKEY_CURRENT_USER, BOOL bNoCreate = TRUE);
void	SetRegString(LPCTSTR lpszKey, LPCTSTR lpszName, LPCTSTR lpszVal, 
					 HKEY hkOpenKey = HKEY_CURRENT_USER, BOOL bNoCreate = TRUE);
DWORD	GetRegDword(LPCTSTR lpszKey, LPCTSTR lpszName, 
					HKEY hkOpenKey = HKEY_CURRENT_USER, BOOL bNoCreate = TRUE);
void	SetRegDword(LPCTSTR lpszKey, LPCTSTR lpszName, DWORD dwVal, 
					HKEY hkOpenKey = HKEY_CURRENT_USER, BOOL bNoCreate = TRUE);

//////////////////////////////////////////////////////////////////////////

CString acpxHddID();		//-- by iknow... 2007.1.9 --// 추가..
//-- by iknow... 2006.6.2 --// MBCS로 유지..
BYTE	acpxIDCharacter(int nPos);		// TCHAR acpxIDCharacter(int nPos)
//long	acpxHddIdNum();
CString	acpxHddSnString();


//-- by iknow... 2007.3.12 --// 문자열 처리 제외..
//CString acpxTitleName();		// 표시 이름. CADPOWER 2006 시험판, CADPOWER 2006 미등록 버전. CADPOWER 2006 교육용 미등록 버전....
//void	acpxSetTitleName(LPCTSTR strVal);
//CString acpxRegProductName();	// 권한코드 발급후 이름 :	
//void	acpxSetRegProductName(LPCTSTR strVal);

//////////////////////////////////////////////////////////////////////////

CString acpxLocation();
void	acpxSetLocation(LPCTSTR strVal);
CString acpxDataLocation();
void	acpxSetDataLocation(LPCTSTR strVal);
CString acpxProductName();
void	acpxSetProductName(LPCTSTR strVal);
CString acpxRevision();
void	acpxSetRevision(LPCTSTR strVal);
CString acpxPatch();
void	acpxSetPatch(LPCTSTR strVal);
CString acpxPMRegKey();
void	acpxSetPMRegKey(LPCTSTR strVal);
DWORD	acpxSubProduct();
void	acpxSetSubProduct(DWORD dwVal);
DWORD	acpxSupportType();
void	acpxSetSupportType(DWORD dwVal);


//-- by iknow... 2007.4.17 --// HKEY_CURRENT_USER 레지스리키로 이동... 권한등록시 UAC 제한없는 권한처리를 위해..
CString acpxSerialNumber();
void	acpxSetSerialNumber(LPCTSTR strVal);
CString acpxAppCode1();
void	acpxSetAppCode1(LPCTSTR strVal);
CString acpxAppCode2();
void	acpxSetAppCode2(LPCTSTR strVal);
CString acpxAuthoCode();
void	acpxSetAuthoCode(LPCTSTR strVal);
CString acpxDefaultMenu();
void	acpxSetDefaultMenu(LPCTSTR strVal);
CString acpxInfoData();
void	acpxSetInfoData(LPCTSTR strVal);