// made by lado

#include "StdAfx.h"
#include <aced.h>
//#include "CpLibDlg.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpVersion.h"

extern "C" HINSTANCE _hdllInstance;

// trailing back slash...
bool GetMyPath(TCHAR * strPath)  
{
	TCHAR strFileName[_MAX_PATH]; 
	if (::GetModuleFileName((HMODULE)_hdllInstance, strFileName, _MAX_PATH) < 1 )
		return false;
	// DLL에서 INSTANCE Handle과 MODULE Handle은 동일하다.

	TCHAR Drive[_MAX_DRIVE]; 
	TCHAR Path[_MAX_PATH]; 
	TCHAR Filename[_MAX_FNAME]; 
	TCHAR Ext[_MAX_EXT]; 
	_tsplitpath(strFileName, Drive, Path, Filename, Ext); 

	_tcscpy(strPath, Drive); 
	_tcscat(strPath, Path); 
	return true;
}

#define	MODULENAME	_T("ODTFunc.dll") 

bool GetBlockXRecord(const TCHAR* pszFile, TCHAR* pszResult) 
{
	TCHAR path[_MAX_PATH]; 
	//GetMyPath(path);
	//strcat(path, "ODTFunc.dll");
	_stprintf(path, _T("%s\\%s"), acpxLocation(2), MODULENAME); 

	typedef bool (*CallFunc) (const TCHAR*, TCHAR*); 
	HINSTANCE hModule = ::LoadLibrary(path);
	if (!hModule) return false;
	CallFunc pFunc = (CallFunc)::GetProcAddress(hModule, "GetBlockXRec");
	if (!pFunc) { ::FreeLibrary(hModule); return false; }
	bool ret = pFunc(pszFile, pszResult);
	::FreeLibrary(hModule);

	return ret;
}

bool GetBlockAttDef(const TCHAR* pszFile, TCHAR* pszResult) 
{
	TCHAR path[_MAX_PATH]; 
	//GetMyPath(path);
	//strcat(path, "ODTFunc.dll");
	_stprintf(path, _T("%s\\%s"), acpxLocation(2), MODULENAME); 

	typedef bool (*CallFunc) (const TCHAR*, TCHAR*); 
	HINSTANCE hModule = ::LoadLibrary(path);
	if (!hModule) return false;
	CallFunc pFunc = (CallFunc)::GetProcAddress(hModule, "GetBlockAttDef");
	if (!pFunc) { ::FreeLibrary(hModule); return false; }
	bool ret = pFunc(pszFile, pszResult);
	::FreeLibrary(hModule);

	return true;
}

#undef	MODULENAME
#define	MODULENAME	_T("Cp90Wall.irx") 

int CallWallOpenDlg(int nWidth, bool bPlan)
{
	TCHAR path[_MAX_PATH]; 
	_stprintf(path, _T("%s\\%s"), acpxDataLocation(3), MODULENAME); 

	typedef int (*CallFunc) (int, bool);
	HINSTANCE hModule = ::LoadLibrary(path);
	if (!hModule) return false; 
	CallFunc pFunc = (CallFunc)::GetProcAddress(hModule, "CallWallOpenDlg");
	if (!pFunc) { ::FreeLibrary(hModule); return false; }
	int ret = pFunc(nWidth, bPlan);
	::FreeLibrary(hModule);

	return ret;
}

int Wot4Export(int Wid_Wot_Flag
			   , int * angle_check
			   , double * wall_width
			   , double * wall_thick
			   , double * bkin_angle
			   , double * bkin_point
			   , double * lm_base_point
			   )
{
	TCHAR path[_MAX_PATH]; 
	_stprintf(path, _T("%s\\%s"), acpxDataLocation(3), MODULENAME); 

	typedef int (*CallFunc) (int, int*, double*, double*, double*, double*, double*);
	HINSTANCE hModule = ::LoadLibrary(path);
	if (!hModule) return false;
	CallFunc pFunc = (CallFunc)::GetProcAddress(hModule, "Wot4Export");
	if (!pFunc) { ::FreeLibrary(hModule); return false; }
	int ret = pFunc(Wid_Wot_Flag, angle_check, wall_width, wall_thick, bkin_angle, bkin_point, lm_base_point);
	::FreeLibrary(hModule);

	return ret;
}

int CallWOT(bool bPlan
			, int * angle_check
			, double * wall_width
			, double * wall_thick
			, int * draw_sill
			, double * bkin_angle
			, double * bkin_point
			, double * lm_base_point
			)
{
	typedef int (*CallFunc1) (int, bool);
	typedef int (*CallFunc2) (int, int*, double*, double*, int*, double*, double*, double*);

	TCHAR path[_MAX_PATH]; 
	_stprintf(path, _T("%s\\%s"), acpxDataLocation(3), MODULENAME); 

	HINSTANCE hModule = ::LoadLibrary(path);
	if (!hModule) return false; 
	CallFunc1 pFunc1 = (CallFunc1)::GetProcAddress(hModule, "CallWallOpenDlg");
	CallFunc2 pFunc2 = (CallFunc2)::GetProcAddress(hModule, "Wot4Export");
	if (!pFunc1 || !pFunc2) return false;

	int ret = pFunc1((int)*wall_width, bPlan);
	if (ret <= 0) {
		::FreeLibrary(hModule);
		return ret;
	}

	ret = pFunc2(2, angle_check, wall_width, wall_thick, draw_sill,
					bkin_angle, bkin_point, lm_base_point);

	::FreeLibrary(hModule);
	return ret;
}

#undef MODULENAME

bool InsertIntoAoWall(AcDbObjectId idBlkDef
					, AcGePoint3d ptInsert
					, double dScaleX
					, double dScaleY
					, double dWidth
					, bool bDrawSill
					, TCHAR* pszLayer 
					, int nColor
					)
{
	typedef bool (*CallFunc) (AcDbObjectId, AcGePoint3d, double, double, double, bool, TCHAR*, int); 

	TCHAR path[_MAX_PATH]; 
	_stprintf(path, _T("%s\\%s"), acpxDataLocation(3), _T("CpAoOpenUI.irx")); 

	HINSTANCE hModule = ::LoadLibrary(path);
	if (!hModule) return false;
	CallFunc pFunc = (CallFunc)::GetProcAddress(hModule, "InsertIntoAoWall");
	if (!pFunc) { ::FreeLibrary(hModule); return false; }

	bool ret = pFunc(idBlkDef, ptInsert, dScaleX, dScaleY, dWidth, bDrawSill, pszLayer, nColor);

	::FreeLibrary(hModule);
	return ret;
}

bool RegisterForm(long lObjId)
{
	typedef bool (*CallFunc) (long);

	TCHAR path[_MAX_PATH]; 
	_stprintf(path, _T("%s\\%s"), acpxDataLocation(3), _T("CpPMSupport.irx")); 

	HINSTANCE hModule = ::LoadLibrary(path);
//	HINSTANCE hModule = ::GetModuleHandle("CpPMSupport.irx"); // 이 모듈은 PM이 관리한다.
	if (!hModule) return false;

	CallFunc pFunc = (CallFunc)::GetProcAddress(hModule, "RegisterForm");
	if (!pFunc) { ::FreeLibrary(hModule); return false; }

	bool ret = pFunc(lObjId);

	::FreeLibrary(hModule);
	return ret;
}

bool SetFormBTRwDWGProps(long lObjId)
{
	typedef bool (*CallFunc) (long);

	TCHAR path[_MAX_PATH]; 
	_stprintf(path, _T("%s\\%s"), acpxDataLocation(3), _T("CpPMSupport.irx")); 

	HINSTANCE hModule = ::LoadLibrary(path);
//	HINSTANCE hModule = ::GetModuleHandle("CpPMSupport.irx"); // 이 모듈은 PM이 관리한다.
	if (!hModule) return false;

	CallFunc pFunc = (CallFunc)::GetProcAddress(hModule, "SetFormBTRwDWGProps");
	if (!pFunc) { ::FreeLibrary(hModule); return false; }

	bool ret = pFunc(lObjId);

	::FreeLibrary(hModule);
	return ret;
}

//-- by iknow... 2007.4.30 --// x64 Migration  long -> LONG_PTR
int CallAttrDlg(LONG_PTR lObjId)
{
	CAcModuleResourceOverride resOverride;

	typedef int (*CallFunc) (LONG_PTR);

	CString dllPath = acpxDataLocation(3) + _T("\\AttrDlg.irx");

	HINSTANCE hDll;
	hDll = ::LoadLibrary(dllPath);
	if (!hDll) return 0;

	CallFunc lpCallFunc=NULL;
	lpCallFunc = (CallFunc)GetProcAddress(hDll, "CallAttrDlg");
	if (!lpCallFunc) {
		::FreeLibrary(hDll);
		return 0;
	}

	int ret = lpCallFunc(lObjId);

	::FreeLibrary(hDll);
	return ret;
}
