#ifndef _IMPORT_FUNC_H_
#define _IMPORT_FUNC_H_


Acad::ErrorStatus dealDimStyleStuff(AcDbDatabase* pSourceDB, AcDbDimStyleTableRecord* pSourceRcd,
									AcDbDatabase* pTargetDB, bool bOverwrite);

Acad::ErrorStatus copySymbolTableRecord(AcDbSymbolTableRecord* pTarget, AcDbSymbolTableRecord* pSource);


#endif // _IMPORT_FUNC_H_