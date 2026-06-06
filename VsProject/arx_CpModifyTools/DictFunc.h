#ifndef _DICT_FUNC_H_
#define _DICT_FUNC_H_



AcDbObjectId	getRegularDictId(LPCTSTR dictName, bool createIfNotFound);
AcDbObjectId	getSubDictId(LPCTSTR dictName, bool createIfNotFound, AcDbObjectId& idParent);
AcDbObjectId	getSubDictId(LPCTSTR dictName, bool createIfNotFound, AcDbDictionary* pParent);

AcDbDictionary*	openDictForRead(LPCTSTR dictName);	// Dictionary Direct open...
AcDbDictionary*	openDictForRead(LPCTSTR dictName, const AcDbObjectId& idParent);
AcDbDictionary*	openDictForRead(LPCTSTR dictName, AcDbDictionary* pParent);

AcDbDictionary* openDictForWrite(LPCTSTR dictName, bool createIfNotFound);
AcDbDictionary* openDictForWrite(LPCTSTR dictName, bool createIfNotFound, const AcDbObjectId& idParent);
AcDbDictionary* openDictForWrite(LPCTSTR dictName, bool createIfNotFound, AcDbDictionary* pParent);


Acad::ErrorStatus removeDictEntry(const AcDbObjectId& dictId, const TCHAR* strRem);	
Acad::ErrorStatus renameDictEntry(const AcDbObjectId& dictId, const TCHAR* strOld, const TCHAR* strNew);	

Acad::ErrorStatus collectDictEntry(const AcDbObjectId& dictId, CStringArray& strarr, AcDbObjectIdArray& idArr);
Acad::ErrorStatus collectDictEntry(const AcDbObjectId& dictId, CStringArray& strarr, AcRxClass* classType=NULL);
Acad::ErrorStatus collectDictEntry(const AcDbObjectId& dictId, AcDbObjectIdArray& idArr, AcRxClass* classType=NULL);

bool			lookUpDictEntryName(const AcDbObjectId& objId, CString& entryName);

// extension dictionary routines
AcDbDictionary*	openExtDictForRead(const AcDbObject* obj);
AcDbDictionary*	openExtDictForWrite(AcDbObject* obj, bool createIfNotFound);


#endif//_DICT_FUNC_H_
