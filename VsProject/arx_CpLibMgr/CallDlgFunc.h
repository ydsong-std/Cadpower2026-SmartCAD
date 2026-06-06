#ifndef _CALL_DLG_FUNC_h_
#define _CALL_DLG_FUNC_h_

void AcadCmdView(BOOL status);
int CallLibDlg(TCHAR FN[_MAX_PATH], TCHAR BN[64], TCHAR ToName[64], TCHAR LN[256], int& LC	
	, BOOL& bSpec, double& specx, double& specy, BOOL& bDirect, double& scalex, double& scaley, double& angle
	, WALLOPENDATA& data, TCHAR* RelPoint, BOOL& bScreenScale, BOOL& bSingleScale);	
int CallFormDlg(TCHAR FN[_MAX_PATH], TCHAR BN[64], TCHAR ToName[64], TCHAR LN[256], int& LC	
	, BOOL& bSpec, double& specx, double& specy, BOOL& bDirect, double& scalex, double& scaley, double& angle
	, TCHAR* RelPoint);	
int CallLibDlgWithCode(const TCHAR* pszCode, TCHAR FN[_MAX_PATH], TCHAR BN[64], TCHAR ToName[64], TCHAR LN[256], int& LC	
			, BOOL& bSpec, double& specx, double& specy, BOOL& bDirect, double& scalex, double& scaley, double& angle
			, WALLOPENDATA& data, TCHAR* RelPoint);	

#endif // _CALL_DLG_FUNC_h_