#ifndef _IMPORT_FUNC_H_
#define _IMPORT_FUNC_H_

int CallDDSTARTDlg(bool bFixedPath, int& bAlwaysMode,
					TCHAR FileName[1024], int& bAutoSave, TCHAR WorkPath[2048],   
					TCHAR Scale[1024], int& bForm, TCHAR FormName[2048],   
					int& bChange, int& bMenuCheck, TCHAR PaperKinds[1024],  
					int& bWorkPanel, int& bMDITab, int& nUnits, int& nPrecision,
					TCHAR* LineTypeF, TCHAR* LayerF, TCHAR* TextStyleF, TCHAR* DimStyleF);  

INT_PTR CallAttrDlg(LONG_PTR lObjId);		// 2007.1 x64 Migration

Acad::ErrorStatus 
copySymbolTableRecord(AcDbSymbolTableRecord* pTarget, AcDbSymbolTableRecord* pSource);
Acad::ErrorStatus 
dealDimStyleStuff(AcDbDatabase* pSourceDB,
				AcDbDimStyleTableRecord* pSourceRcd,
				AcDbDatabase* pTargetDB,
				bool bOverwrite = false);

#endif // _IMPORT_FUNC_H_