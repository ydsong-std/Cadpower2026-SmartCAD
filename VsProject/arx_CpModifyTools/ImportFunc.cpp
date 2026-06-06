// made by lado

#include "StdAfx.h"
#include "aced.h"
#include "ImportFunc.h"
//#include "CpVersion.h"

BOOL CallSelLayerDlg(AcDbDatabase *pDB, TCHAR *curLayer, TCHAR *Layer)	
{
	typedef BOOL (*CallFunc) (AcDbDatabase*, TCHAR*, TCHAR*);	

	CString strPath;	
	strPath = acpxDataLocation(3) + _T("\\SelLayer.irx");

	HINSTANCE hDll = NULL;
	hDll = ::LoadLibrary(strPath);
	if (!hDll) return FALSE;
	CallFunc pFunc = NULL;
	pFunc = (CallFunc)::GetProcAddress(hDll, "CallSelLayerDlg");	//-- by iknow... 2006.5.3 --//
	if (!pFunc) { ::FreeLibrary(hDll); return FALSE; }

	BOOL ret = pFunc(pDB, curLayer, Layer);

	::FreeLibrary(hDll);
	return ret;
}

BOOL CallSelLTypeDlg(AcDbDatabase *pDB, TCHAR *curLType, TCHAR *LType)	
{
	typedef BOOL (*CallFunc) (AcDbDatabase*, TCHAR*, TCHAR*);	

	CString strPath;
	strPath = acpxDataLocation(3) + _T("\\SelLType.irx");	
	
	HINSTANCE hDll = NULL;
	hDll = ::LoadLibrary(strPath);
	if (!hDll) return FALSE;
	CallFunc pFunc = NULL;
	pFunc = (CallFunc)::GetProcAddress(hDll, "CallSelLTypeDlg"); //-- by iknow... 2006.5.3 --//
	if (!pFunc) { ::FreeLibrary(hDll); return FALSE; }

	BOOL ret = pFunc(pDB, curLType, LType);

	::FreeLibrary(hDll);
	return ret;
}