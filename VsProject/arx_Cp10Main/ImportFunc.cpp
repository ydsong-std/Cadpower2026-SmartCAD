// made by lado

#include "stdafx.h"
#include "stdarx.h"
#include "resource.h"
#include <direct.h>
#include "DDStartDlg.h"
#include "ImportFunc.h"

void MakeDir(CString Path)
{
   TCHAR drive[_MAX_DRIVE]={0}; 
   TCHAR dir[_MAX_DIR]={0}; 
   TCHAR fname[_MAX_FNAME]={0}; 
   TCHAR ext[_MAX_EXT]={0}; 

   if (Path.Right(1)==_T("\\")) Path = Path.Left(Path.GetLength()-1); 
   _tsplitpath(Path, drive, dir, fname, ext); 
   if (dir[0]) {
	   CString mPath;
	   mPath.Format(_T("%s%s"), drive, dir); 
	   MakeDir(mPath);
	   _tmkdir(Path); 
   }
}

int CallDDSTARTDlg(bool bFixedPath, int& bAlwaysMode,
					TCHAR FileName[1024], int& bAutoSave, TCHAR WorkPath[2048],  
					TCHAR Scale[1024], int& bForm, TCHAR FormName[2048],  
					int& bChange, int& bMenuCheck, TCHAR PaperKinds[1024], 
					int& bWorkPanel, int& bMDITab, int& nUnits, int& nPrecision,
					TCHAR* LineTypeF, TCHAR* LayerF, TCHAR* TextStyleF, TCHAR* DimStyleF) 
{
	CAcModuleResourceOverride resOverride;

	int ret = 1;
	CDDStartDlg dlg;
	
	dlg.m_bAlwaysMode = bAlwaysMode;
	dlg.m_bFixedPath = bFixedPath;
	dlg.m_strImportedWorkPath = WorkPath;
	dlg.m_strImportedScale = Scale;
	dlg.m_strFileName = FileName;
	dlg.m_bAutoSave = bAutoSave ? 1 : 0;
	dlg.m_bForm = bForm ? 1 : 0;
	if (FormName[0]) dlg.m_strFormName = FormName;
	dlg.m_bChangeWorkPath = bChange ? 1 : 0;
	dlg.m_bMenuCheck = bMenuCheck ? 1 : 0;
	dlg.m_strPaperKinds = PaperKinds;
	dlg.m_bWorkPanel = bWorkPanel ? 1 : 0;
	dlg.m_bMDITab = bMDITab ? 1 : 0;
	dlg.m_nUnits = nUnits-1;
	dlg.m_nPrecision = nPrecision;
	dlg.m_strLineType = LineTypeF;
	dlg.m_strLayer = LayerF;
	dlg.m_strTextStyle = TextStyleF;
	dlg.m_strDimStyle = DimStyleF;

	int status = dlg.DoModal();
	if (status == IDOK) ret = 1;
	else if (status == IDOK+10) ret = 3; // form manager..
	else {
		if(bAlwaysMode){
			bWorkPanel = dlg.m_bWorkPanel;
			bMDITab = dlg.m_bMDITab;
			bMenuCheck = dlg.m_bMenuCheck;
		}
		return 0;
	}
	
	bChange = dlg.m_bChangeWorkPath;
	_stprintf(FileName, _T("%s"), dlg.m_strFileName); 
	_stprintf(WorkPath, _T("%s"), dlg.m_strWorkPath); 
	MakeDir(WorkPath);
	_stprintf(Scale, _T("%s"), dlg.m_strScale); 
	_stprintf(FormName, _T("%s"), dlg.m_strFormName); 
	bForm = dlg.m_bForm;
	bAutoSave = dlg.m_bAutoSave;
	bMenuCheck = dlg.m_bMenuCheck;
	_stprintf(PaperKinds, _T("%s"), dlg.m_strPaperKinds); 
	bWorkPanel = dlg.m_bWorkPanel;
	bMDITab = dlg.m_bMDITab;
	nUnits = dlg.m_nUnits+1;
	nPrecision = dlg.m_nPrecision;
	_tcscpy(LineTypeF, dlg.m_strLineType); 
	_tcscpy(LayerF, dlg.m_strLayer); 
	_tcscpy(TextStyleF, dlg.m_strTextStyle); 
	_tcscpy(DimStyleF, dlg.m_strDimStyle); 

	return ret;
}

INT_PTR CallAttrDlg(LONG_PTR lObjId)
{
	CAcModuleResourceOverride resOverride;

	typedef INT_PTR (*CallFunc) (LONG_PTR);	// 2007.1 x64 Migration

	CString dllPath;
	dllPath = acpxDataLocation(3) + _T("\\AttrDlg.irx");

	HINSTANCE hDll;
	hDll = ::LoadLibrary(dllPath);
	if (!hDll) return 0;

	CallFunc lpCallFunc=NULL;
	lpCallFunc = (CallFunc)GetProcAddress(hDll, "CallAttrDlg");
	if (!lpCallFunc) {
		::FreeLibrary(hDll);
		return 0;
	}

	INT_PTR ret = lpCallFunc(lObjId);

	::FreeLibrary(hDll);
	return ret;
}

Acad::ErrorStatus 
copySymbolTableRecord(AcDbSymbolTableRecord* pTarget, AcDbSymbolTableRecord* pSource)
{
	typedef Acad::ErrorStatus (*CallFunc) (AcDbSymbolTableRecord*, AcDbSymbolTableRecord*);

	TCHAR path[_MAX_PATH]={0}; 
	_stprintf(path, _T("%s\\%s"), acpxDataLocation(3), _T("CpDataMgr.irx"));

	HINSTANCE hModule = ::LoadLibrary(path);
	if (!hModule) return Acad::eNotApplicable;

	CallFunc pFunc = (CallFunc)::GetProcAddress(hModule, "copySymbolTableRecord");
	if (!pFunc) { ::FreeLibrary(hModule); return Acad::eNotApplicable; }

	Acad::ErrorStatus ret = pFunc(pTarget, pSource);

	::FreeLibrary(hModule);
	return ret;
}

Acad::ErrorStatus 
dealDimStyleStuff(AcDbDatabase* pSourceDB,
				AcDbDimStyleTableRecord* pSourceRcd,
				AcDbDatabase* pTargetDB,
				bool bOverwrite)
{
	typedef Acad::ErrorStatus (*CallFunc) (AcDbDatabase*, AcDbDimStyleTableRecord*, AcDbDatabase*, bool);

	TCHAR path[_MAX_PATH]={0}; 
	_stprintf(path, _T("%s\\%s"), acpxDataLocation(3), _T("CpDataMgr.irx"));

	HINSTANCE hModule = ::LoadLibrary(path);
	if (!hModule) return Acad::eNotApplicable;

	CallFunc pFunc = (CallFunc)::GetProcAddress(hModule, "dealDimStyleStuff");
	if (!pFunc) { ::FreeLibrary(hModule); return Acad::eNotApplicable; }

	Acad::ErrorStatus ret = pFunc(pSourceDB, pSourceRcd, pTargetDB, bOverwrite);

	::FreeLibrary(hModule);
	return ret;
}
