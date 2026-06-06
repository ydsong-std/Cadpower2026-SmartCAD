// made by lado

#include "StdAfx.h"
#include "StdArx.h"
//#include "CpVersion.h"

#define MODULENAME _T("CpAoOpenUI.irx") 
/*
bool countOpen4Block(const AcDbObjectId& idBlkDef, int& nCount1, int& nCount2)
{
	bool ret = false;

	CString strFile = acpxDataLocation(3) + "\\" + MODULENAME;

	typedef bool (*CallFunc) (long, int*, int*);
	HMODULE hModule = ::LoadLibrary(strFile);
	if (!hModule) return ret;

	CallFunc pFunc = (CallFunc)::GetProcAddress(hModule, "CountOpen4Block");
	if (!pFunc) { ::FreeLibrary(hModule); return ret; }

	ret = pFunc(idBlkDef.asOldId(), &nCount1, &nCount2);

	::FreeLibrary(hModule);

	return ret;
}
*/
bool cpaoGetSubEntId(AcDbObjectId idOpen, AcDbObjectId& idSubEnt)
{
	CString strFile = acpxDataLocation(3) + _T("\\") + MODULENAME; 

	typedef bool (*CallFunc) (AcDbObjectId, AcDbObjectId&);
	HMODULE hModule = ::LoadLibrary(strFile);
//	HMODULE hModule = ::GetModuleHandle(MODULENAME); // for debug
	if (!hModule) return false;

	CallFunc pFunc = (CallFunc)::GetProcAddress(hModule, "cpaoGetSubEntId");
	if (!pFunc) { ::FreeLibrary(hModule); return false; }

	bool ret = pFunc(idOpen, idSubEnt);

	::FreeLibrary(hModule);

	return ret;
}
/*
#undef MODULENAME
#define MODULENAME "CpLibDlg.DLL"

int CallLibDlg(char FN[_MAX_PATH], char BN[64], char LN[256], int& LC
			, BOOL& bDirect, double& scalex, double& scaley, double& angle, double& width)
{
	typedef void (*CallSetINIPath)(const char*);
	typedef void (*CallAddLayer)(char LN[256], int LC, int BC);
	typedef int (*CallLibDlg)(char FN[_MAX_PATH], char BN[64], char LN[256], int& LC
						  , BOOL& bDirect, double& scalex, double& scaley, double& angle, double& width);

	int ret = 1;

//	CString LibDlgDll = acpxDataLocation(3) + "\\" + MODULENAME;
	CString LibDlgDll = "E:\\My Projects\\CADPOWER R10\\R15\\DllProject\\CpLibDlg\\Debug\\CpLibDlg.DLL";

	HINSTANCE hDll;
	hDll = LoadLibrary(LibDlgDll);
	if (!hDll) return 0;
	/////////Set Function/////////////////////////////
	CallLibDlg lpCallLibDlg=NULL;
	CallAddLayer lpCallAddLayer=NULL;
	CallSetINIPath lpCallSetPath=NULL;
	lpCallLibDlg = (CallLibDlg)GetProcAddress(hDll, "CallLibDlg");
	lpCallAddLayer = (CallAddLayer)GetProcAddress(hDll, "CallAddLayer");
	lpCallSetPath = (CallSetINIPath)GetProcAddress(hDll, "CallSetINIPath");
	if (!lpCallLibDlg
		|| !lpCallAddLayer
		|| !lpCallSetPath
		) {
		FreeLibrary(hDll);
		return 0;
	}
	//////////////Set INI Path////////////////////////////////
	lpCallSetPath(acpxDataLocation(8));

	//////////////Add Layer List//////////////////////////////
	AcDbLayerTable *pTable=NULL;
	if (acdbCurDwg()->getLayerTable(pTable, AcDb::kForRead) != Acad::eOk) {
		FreeLibrary(hDll);
		ads_printf("\n<*ERROR*> fail to open layer table.");
		return 0;
	}
	AcDbLayerTableIterator *pIter=NULL;
	pTable->newIterator(pIter);
	AcDbLayerTableRecord *pRecord=NULL;
	for (; !pIter->done(); pIter->step()) {
		AcCmColor cm;
		pIter->getRecord(pRecord, AcDb::kForRead);
		char *name = NULL;
		pRecord->getName(name);
		cm = pRecord->color();
		lpCallAddLayer(name, cm.colorIndex(), 0);
		free(name);
		pRecord->close();
	}
	delete pIter;
	pTable->close();

	///////////////Call Dialog/////////////////////////////
	ret = lpCallLibDlg(FN, BN, LN, LC, bDirect, scalex, scaley, angle, width);

	FreeLibrary(hDll);

	return ret;
}
*/
#undef MODULENAME

int ColorSelect(UINT& ColorIndex, BOOL LogicalColor, UINT LayerColor, UINT BlockColor)
{
	typedef int (*CallFunc) (UINT&, BOOL, UINT, UINT);

	CString strPath = acpxLocation(2) + _T("\\ColorSelect.dll"); 

	HINSTANCE hDll = NULL;
	hDll = ::LoadLibrary(strPath);
	if (!hDll) return 0;
	CallFunc pFunc = NULL;
	pFunc = (CallFunc)::GetProcAddress(hDll, "ColorSelect");
	if (!pFunc) { ::FreeLibrary(hDll); return 0; }

	int ret = pFunc(ColorIndex, LogicalColor, LayerColor, BlockColor);

	::FreeLibrary(hDll);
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

bool GetDefaultForm(AcDbObjectId& idForm)
{
	typedef bool (*CallFunc) (Adesk::IntDbId *);    // 2007.1 x64 Migration

	CString dllPath = acpxDataLocation(3) + _T("\\CpPMSupport.irx");

	HINSTANCE hDll;
	hDll = ::LoadLibrary(dllPath);
	if (!hDll) return 0;

	CallFunc lpCallFunc=NULL;
	lpCallFunc = (CallFunc)GetProcAddress(hDll, "GetDefaultForm");
	if (!lpCallFunc) {
		::FreeLibrary(hDll);
		return 0;
	}

	Adesk::IntDbId lObjId = 0l;
	bool ret = lpCallFunc(&lObjId);

	::FreeLibrary(hDll);

	if (ret) idForm.setFromOldId(lObjId);
	return ret;
}
