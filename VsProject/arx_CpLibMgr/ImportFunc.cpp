// made by lado

#include "StdAfx.h"
#include "stdarx.h"
//#include "CpLibDlg.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpVersion.h"

#include "dbxrecrd.h"
#include "acestext.h"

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
/*
#define MODULENAME	"ODTFunc.dll"

bool GetBlockXRecord(const char* pszFile, char* pszResult)
{
	char path[_MAX_PATH];
	//GetMyPath(path);
	//strcat(path, "ODTFunc.dll");
	sprintf(path, "%s\\%s", acpxLocation(2), MODULENAME);

	typedef bool (*CallFunc) (const char*, char*);
	HINSTANCE hModule = ::LoadLibrary(path);
	if (!hModule) return false;
	CallFunc pFunc = (CallFunc)::GetProcAddress(hModule, "GetBlockXRec");
	if (!pFunc) { ::FreeLibrary(hModule); return false; }
	bool ret = pFunc(pszFile, pszResult);
	::FreeLibrary(hModule);

	return ret;
}

bool GetBlockAttDef(const char* pszFile, char* pszResult)
{
	char path[_MAX_PATH];
	//GetMyPath(path);
	//strcat(path, "ODTFunc.dll");
	sprintf(path, "%s\\%s", acpxLocation(2), MODULENAME);

	typedef bool (*CallFunc) (const char*, char*);
	HINSTANCE hModule = ::LoadLibrary(path);
	if (!hModule) return false;
	CallFunc pFunc = (CallFunc)::GetProcAddress(hModule, "GetBlockAttDef");
	if (!pFunc) { ::FreeLibrary(hModule); return false; }
	bool ret = pFunc(pszFile, pszResult);
	::FreeLibrary(hModule);

	return true;
}

#undef	MODULENAME
*/
bool GetBlockXRecord(const TCHAR* pszFile, TCHAR* pszResult)	
{
	pszResult[0] = _T('\0');	

	Acad::ErrorStatus es;
	try {
		AcDbDatabase extDatabase(false, true);

//-- by iknow... 2005.10.5 --//	사용중 파일등의 메시지 보이지 않도록 처리...
		es = extDatabase.readDwgFile(pszFile, (AcDbDatabase::OpenMode)AcDbDatabase::kForReadAndAllShare);
//		es = extDatabase.readDwgFile(pszFile);
		if (es != Acad::eOk) throw es;

		AcDbDictionary *pNOD;
		es = extDatabase.getNamedObjectsDictionary(pNOD, AcDb::kForRead);
		if (es != Acad::eOk) throw es;

		AcDbXrecord *pXrec;
		es = pNOD->getAt(_T("CP_BLOCK_XRECORD"), (AcDbObject*&)pXrec, AcDb::kForRead);	
		pNOD->close();
		if (es == Acad::eKeyNotFound) return false;
		else if (es != Acad::eOk) throw es;

		struct resbuf* pRb = NULL;
		es = pXrec->rbChain(&pRb);
		pXrec->close();
		if (es != Acad::eOk) return false;

		struct resbuf* pTemp = pRb;
		while (pTemp) {
			if (pTemp->restype == AcDb::kDxfText &&
				_tcsicmp(_T("CpBlockData"), pTemp->resval.rstring)) {	
				_tcscat(pszResult, pTemp->resval.rstring);	
				_tcscat(pszResult, _T(";"));	
			}
			pTemp = pTemp->rbnext;
		}
		
		ads_relrb(pRb);

		if (pszResult[_tcslen(pszResult)-1] == _T(';')) 
			pszResult[_tcslen(pszResult)-1] = _T('\0');	

		return true;
	}
	catch (Acad::ErrorStatus es) {
		TCHAR buf[133];	
		_stprintf(buf, _T("에러 발생 !! 'GetBlockXRecord' : %s"), acadErrorStatusText(es));	
		ads_alert(buf);
		return false;
	}
} // for R16..

bool GetBlockAttDef(const TCHAR* pszFile, TCHAR* pszResult)	
{
	pszResult[0] = _T('\0');	

	Acad::ErrorStatus es;
	try {
		AcDbDatabase extDatabase(false, true);

		es = extDatabase.readDwgFile(pszFile);
		if (es != Acad::eOk) throw es;

		AcDbBlockTable *pTable;
		es = extDatabase.getBlockTable(pTable, AcDb::kForRead);
		if (es != Acad::eOk) throw es;

		AcDbBlockTableRecord *pRecord;
		es = pTable->getAt(ACDB_MODEL_SPACE, pRecord, AcDb::kForRead);
		pTable->close();
		if (es != Acad::eOk) throw es;

		AcDbBlockTableRecordIterator *pIter;
		es = pRecord->newIterator(pIter);
		if (es != Acad::eOk) {
			pRecord->close();
			throw es;
		}

		int i=0;
		for (pIter->start(); !pIter->done(); pIter->step()) {
			AcDbEntity *pEnt;
			es = pIter->getEntity(pEnt, AcDb::kForRead);
			if (es != Acad::eOk) break;
			if (pEnt->isKindOf(AcDbAttributeDefinition::desc())) {
				AcDbAttributeDefinition *pAttDef = AcDbAttributeDefinition::cast(pEnt);
				if (!pAttDef->isInvisible() && !pAttDef->isConstant()) {
					TCHAR *tag = pAttDef->tag(); _tcscat(pszResult, tag); free(tag);	
					_tcscat(pszResult, _T("@"));	
					TCHAR *string = pAttDef->textString(); _tcscat(pszResult, string); free(string);	
					_tcscat(pszResult, _T(";"));	
				}
				i++;
			}
			pEnt->close();
		}

		delete pIter;
		pRecord->close();

		if (pszResult[_tcslen(pszResult)-1] == _T(';')) pszResult[_tcslen(pszResult)-1] = _T('\0');	

		return true;
	}
	catch (Acad::ErrorStatus es) {
		TCHAR buf[133];	
		_stprintf(buf, _T("에러 발생 !! 'GetBlockAttDef' : %s"), acadErrorStatusText(es));	
		ads_alert(buf);
		return false;
	}
} // for R16..

#define MODULENAME	_T("Cp90Wall.irx")	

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
	if (!hModule) return 0;
	CallFunc1 pFunc1 = (CallFunc1)::GetProcAddress(hModule, "CallWallOpenDlg");
	CallFunc2 pFunc2 = (CallFunc2)::GetProcAddress(hModule, "Wot4Export");
	if (!pFunc1 || !pFunc2) { ::FreeLibrary(hModule); return 0; }

	int ret = pFunc1((int)*wall_width, bPlan);
	if (ret <= 0) {
		::FreeLibrary(hModule);
		return 0;
	}

	ret = pFunc2(2, angle_check, wall_width, wall_thick, draw_sill,
					bkin_angle, bkin_point, lm_base_point);

	::FreeLibrary(hModule);
	return ret;
}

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


//-- by iknow... 2004.12.13 --//	tet...
//	sprintf(path, "%s\\%s", acpxDataLocation(3), "CpPMSupport.irx");
	_stprintf(path, _T("%s"), _T("E:\\- Work\\04.08.11.Refactoring - cadpower 2005\\CpPMSupport\\R15\\Debug\\CpPMSupport.irx"));	
	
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
