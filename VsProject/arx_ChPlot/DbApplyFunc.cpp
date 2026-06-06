#include "stdafx.h"
#include "dbapplyfunc.h"

//#include "Path.h"


static struct tagVer
{
	const TCHAR *szId;  // Unicode 2006.05	
	const TCHAR *szName;  // Unicode 2006.05	
} 
tagVerArr[] = 
{	
	{ _T("AC1027"), _T("AutoCAD 2013")},            // 2013
	{ _T("AC1024"), _T("AutoCAD 2010")},            // 2010
	{ _T("AC1021"), _T("AutoCAD 2007")},			// 2007
	{ _T("AC1018"), _T("AutoCAD 2004")},  
	{ _T("AC1018a"), _T("AutoCAD 2004 Early?")},	// 넣어야 하나...       

	{ _T("AC1015"), _T("AutoCAD 2000")},  
	{ _T("AC1500"), _T("Release T")},  
	{ _T("AC1014"), _T("Release 14")},  
	{ _T("AC1013"), _T("Internal: Early 14")},  
	{ _T("AC1012"), _T("Release 13")},				// 이전은 취급 말것...       

	{ _T("AC1011"), _T("Internal: Late 13")},  
	{ _T("AC1010"), _T("Internal: Early 13")},  
	{ _T("AC1009"), _T("Release 11/12")},  
	{ _T("AC1008"), _T("Internal: Late Z")},  
	{ _T("AC1007"), _T("Internal: Early Z")},  
	{ _T("AC1006"), _T("Release 10")},  
	{ _T("AC1005"), _T("Version Y")},  
	{ _T("AC1004"), _T("Release 9")},  

	{ _T("AC1003"), _T("Version 2.60")},  
	{ _T("AC1002"), _T("Version 2.50")},  
	{ _T("AC1001"), _T("Version 2.22 (Unix)")},  
	{ _T("AC2.22"), _T("Version 2.22 (MS-DOS)")},  
	{ _T("AC2.21"), _T("Version 2.21")},  
	{ _T("AC2.20"), _T("Internal: 2.20")},  
	{ _T("AC2.10"), _T("Version 2.10")},  
	{ _T("AC1.50"), _T("Version 1.50")},  
	{ _T("AC1.40"), _T("Version 1.40")},  
	{ _T("AC1.2"),  _T("Version 1.2")},    
	{ _T("MC0.0"),  _T("Version 1.0")},  
	{ 0, 0 }
};


int getFileVersion(LPCTSTR lpszFileName, CString& rstId, CString& rstrName)
{
	CString strExt;
	CPath filePath(lpszFileName);
	
	strExt = filePath.GetExtension();

	if(strExt == _T(".DWG") || strExt == _T(".dwg"))
		return getDwgVersion(lpszFileName, rstId, rstrName);
	else if(strExt == _T(".DXF") || strExt == _T(".dxf"))
		return getDxfVersion(lpszFileName, rstId, rstrName);

	return -1;
}

//-- by iknow... 2006.10.19 --// unicode, ascii 동시사용을 위해..
//  버전및 버전명을 리턴..	원하는 버전보다 낮으면.. 경고 메시지..
int getDwgVersion(LPCTSTR lpszFileName, CString& rstId, CString& rstrName)
{
	char buf[7] = {0};
	FILE *pFile = _tfopen(lpszFileName, _T("rb"));  // Unicode 2006.05	
	if(pFile==NULL)
	{
		rstId = _T("Unknown");  // Unicode 2006.05	
		rstrName = _T("Fail to open file...");  // Unicode 2006.05	
		return -1;
	}
	fread(buf, 1, 6, pFile);
	fclose(pFile);

	int i=0;
	for(struct tagVer *pTag = tagVerArr;pTag->szId;pTag++)
	{
		if(!_tcscmp(pTag->szId, CA2T(buf)))
		{
			rstId = pTag->szId;
			rstrName = pTag->szName;
			return i;
		}
		i++;
	}

	rstId = _T("Unknown");  // Unicode 2006.05	
	rstrName = _T("Unknown Version...");  // Unicode 2006.05	
	return -1;
}

//-- by ryu... 2008.2.22 --// dxf 파일의 버전을 알기위해
//  버전및 버전명을 리턴..	원하는 버전보다 낮으면.. 경고 메시지..
int getDxfVersion(LPCTSTR lpszFileName, CString& rstId, CString& rstrName)
{
	char buf1[256] = {0}, buf2[7] = {0};
	FILE *pFile = _tfopen(lpszFileName, _T("rb"));  // Unicode 2006.05	
	if(pFile==NULL)
	{
		rstId = _T("Unknown");  // Unicode 2006.05	
		rstrName = _T("Fail to open file...");  // Unicode 2006.05	
		return -1;
	}
	for(int in=0; in<7; in++) // dxf 파일 7번째 라인에 버전이 표시되어 있음.
		fgets(buf1, 255, pFile);
	fread(buf2, 1, 6, pFile);
	fclose(pFile);

	int i=0;
	for(struct tagVer *pTag = tagVerArr;pTag->szId;pTag++)
	{
		int ret = _tcscmp(pTag->szId, CA2T(buf2));
		if(ret == 0)
		{
			rstId = pTag->szId;
			rstrName = pTag->szName;
			return i;
		}
		i++;
	}

	rstId = _T("Unknown");  // Unicode 2006.05	
	rstrName = _T("Unknown Version...");  // Unicode 2006.05	
	return -1;
}

//////////////////////////////////////////////////////////////////////////

AcDbSymbolTable* openSymbolTable(AcRxClass* symTblClass, AcDb::OpenMode mode, AcDbDatabase* db)
{
	ASSERT(symTblClass != NULL);
	ASSERT(db != NULL);

	AcDbSymbolTable* symTbl = NULL;
	Acad::ErrorStatus es;

	if (symTblClass == AcDbBlockTableRecord::desc()) {
		AcDbBlockTable* blkTbl;
		es = db->getBlockTable(blkTbl, mode);
		symTbl = blkTbl;
	}
	else if (symTblClass == AcDbDimStyleTableRecord::desc()) {
		AcDbDimStyleTable* dimTbl;
		es = db->getDimStyleTable(dimTbl, mode);
		symTbl = dimTbl;
	}
	else if (symTblClass == AcDbLayerTableRecord::desc()) {
		AcDbLayerTable* layerTbl;
		es = db->getLayerTable(layerTbl, mode);
		symTbl = layerTbl;
	}
	else if (symTblClass == AcDbLinetypeTableRecord::desc()) {
		AcDbLinetypeTable* ltypeTbl;
		es = db->getLinetypeTable(ltypeTbl, mode);
		symTbl = ltypeTbl;
	}
	else if (symTblClass == AcDbTextStyleTableRecord::desc()) {
		AcDbTextStyleTable* textTbl;
		es = db->getTextStyleTable(textTbl, mode);
		symTbl = textTbl;
	}
	else if (symTblClass == AcDbRegAppTableRecord::desc()) {
		AcDbRegAppTable* appTbl;
		es = db->getRegAppTable(appTbl, mode);
		symTbl = appTbl;
	}
	else if (symTblClass == AcDbUCSTableRecord::desc()) {
		AcDbUCSTable* ucsTbl;
		es = db->getUCSTable(ucsTbl, mode);
		symTbl = ucsTbl;
	}
	else if (symTblClass == AcDbViewTableRecord::desc()) {
		AcDbViewTable* viewTbl;
		es = db->getViewTable(viewTbl, mode);
		symTbl = viewTbl;
	}
	else if (symTblClass == AcDbViewportTableRecord::desc()) {
		AcDbViewportTable* vportTbl;
		es = db->getViewportTable(vportTbl, mode);
		symTbl = vportTbl;
	}
	else
		es = Acad::eInvalidInput;    // passed in a class type that is illegal

	ASSERT(es == Acad::eOk);    // should never fail!
	if (es != Acad::eOk)
		return NULL;
	else
		return symTbl;
}

Acad::ErrorStatus purgeSymbolTable(AcRxClass* symTblClass, AcDbDatabase* pDb)
{
	AcDbSymbolTable* pTbl = NULL;
	RXNULL(pTbl=openSymbolTable(symTblClass, AcDb::kForRead, pDb));

	AcDbObjectId id;
	AcDbObjectIdArray idArray;
	AcDbSymbolTableIterator* pIter = NULL;
	for (pTbl->newIterator(pIter);!pIter->done();pIter->step()) 
	{
		if (pIter->getRecordId(id)!=Acad::eOk)	continue;
		idArray.append(id);
	}
	delete pIter;
	pTbl->close();

	RXOK(pDb->purge(idArray));
	long lLen = idArray.length();
	for (long i=0;i<lLen;i++)
	{			
		AcDbSymbolTableRecord* pRecord;
		acdbOpenObject(pRecord, idArray.at(i), AcDb::kForWrite);
		pRecord->erase(Adesk::kTrue);
		pRecord->close() ;
	}

	return Acad::eOk;
}

Acad::ErrorStatus purgeDictionary(LPCTSTR lpszDictName, AcDbDatabase* pDb)
{
	AcDbDictionary* pRootDict = NULL;	
	RXOK(pDb->getNamedObjectsDictionary(pRootDict, AcDb::kForRead));

	AcDbDictionary* pDict = NULL;
	RXOK2(pRootDict->getAt(lpszDictName, (AcDbObject*&)pDict, AcDb::kForRead), pRootDict->close());
	pRootDict->close();

	AcDbObjectIdArray idArray;
	AcDbDictionaryIterator* pIter = pDict->newIterator();
	if (pIter)
	{
		for (;!pIter->done(); pIter->next())
		{
			idArray.append(pIter->objectId());			
		}
		delete pIter;
	}
	if (pDb->purge(idArray) == Acad::eOk)
	{
		pDict->upgradeOpen();
		long lLen = idArray.length();
		for (long i=0;i<lLen;i++)
		{			
			pDict->remove(idArray.at(i));
		}
	}
	return pDict->close();
}


// 블록 정의하고.. 라인타입 만들어서 테스트 해볼것.. 꼭........???
// 삭제 되면 안돼는게 삭제 되는지..
// 삭제 되야 될것이 안됄지...
Acad::ErrorStatus purgeDatabase(AcDbDatabase* pDb)	
{
	//[블록(B)/치수유형(D)/도면층(LA)/선종류(LT)/플롯유형(P)/쉐이프(SH)/문자유형(ST)/
	//	다중선유형(M)/전체(A)]: *취소*
	//		clayer 
	//		dimstyle
	//		textstyle
	//AcDbLayerTable 
	//AcDbTextStyleTable 
	//AcDbBlockTable 
	//AcDbLinetypeTable 
	//AcDbDimStyleTable 
	//ACAD_GROUP///???
	//ACAD_MLINESTYLE
	//ACAD_PLOTSTYLENAME		ACAD_PLOTSTYLENAME

	for (int i=0;i<3;i++)	// 참조로인해 퍼지 되지 않는경우를 위해 반복수행..
	{
//-- by iknow... 2005.11.7 --// 
// 도면을 열지 않고 읽어 올경우..... AcDbDatabase 파라미터 확인.... (저장시 에러 발생)...
		RXOK(purgeDictionary(_T("ACAD_GROUP"), pDb));
		RXOK(purgeDictionary(_T("ACAD_MLINESTYLE"), pDb));
		RXOK(purgeDictionary(_T("ACAD_PLOTSTYLENAME"), pDb));
		RXOK(purgeSymbolTable(AcDbLayerTableRecord::desc(), pDb));
		RXOK(purgeSymbolTable(AcDbTextStyleTableRecord::desc(), pDb));
		RXOK(purgeSymbolTable(AcDbBlockTableRecord::desc(), pDb));
		RXOK(purgeSymbolTable(AcDbLinetypeTableRecord::desc(), pDb));
		RXOK(purgeSymbolTable(AcDbDimStyleTableRecord::desc(), pDb));
	}

	// 사용되지 않는 블록 삭제...????

	return Acad::eOk;
}



AcDbDictionary* openDictForWrite(const wchar_t * dictName, bool createIfNotFound, AcDbDictionary* pParent)
{
	ASSERT(dictName != NULL);
	ASSERT(pParent != NULL);
	ASSERT(pParent->isWriteEnabled());    // make sure parent is open for write

	AcDbDictionary* dict = NULL;
	AcDbObject* obj;
	Acad::ErrorStatus es;
	// get the dictionary that we are looking for
	es = pParent->getAt(dictName, obj, AcDb::kForWrite);
	if (es == Acad::eOk)
	{
		dict = AcDbDictionary::cast(obj);
	}
	else if (es == Acad::eKeyNotFound)
	{
		if (createIfNotFound)
		{
			dict = new AcDbDictionary;
			AcDbObjectId dictId;
			es = pParent->setAt(dictName, dict, dictId);
			if (es != Acad::eOk)
			{
				//				ads_printf("\nERROR: could not create dictionary ");
				//              acutPrintf(_T("\nERROR: could not create dictionary \"%s\" (%s)"), dictName, ArxDbgUtils::rxErrorStr(es));
				delete dict;
				dict = NULL;
			}
		}
	}
	else
	{
		//       ArxDbgUtils::rxErrorMsg(es);
	}

	return dict;
}

AcDbDictionary* openDictForWrite(LPCTSTR dictName, bool createIfNotFound, const AcDbObjectId& idParent)
{
	ASSERT(dictName != NULL);
	if (idParent == AcDbObjectId::kNull)
		return NULL;

	// figure out what parent directory they want
	AcDbDictionary* pParent;
	Acad::ErrorStatus es = acdbOpenObject(pParent, idParent, AcDb::kForWrite);
	if (es != Acad::eOk)
	{
		//      ArxDbgUtils::rxErrorMsg(es);
		return NULL;
	}
	AcDbDictionary* dict = openDictForWrite(dictName, createIfNotFound, pParent);
	pParent->close();
	return dict;
}

//-- by iknow... 2007.2.5 --// 형태 유지하며 카운터 추가..
Acad::ErrorStatus deleteLayerFilter(AcDbDatabase* pDb, long* plCount)	// 레이어 필터 삭제
{
	Acad::ErrorStatus es = Acad::eOk;
	AcDbObject* pObj;
	AcDbObjectId idLayer = pDb->layerTableId();

	RXOK(acdbOpenObject(pObj, idLayer, AcDb::kForRead));
	AcDbObjectId extDictId = pObj->extensionDictionary();
	pObj->close();

	AcDbDictionary* dict = NULL;
	AcDbDictionaryIterator* dictIter = NULL;

	//-- by iknow... 2005.11.3 --//
	long lCount=0;	//-- by iknow... 2007.2.5 --// 	// 필터 카운트.
	//	RXNULL(dict = openDictForWrite("ACAD_LAYERFILTERS", false, extDictId));
	dict = openDictForWrite(_T("ACAD_LAYERFILTERS"), false, extDictId);  // Unicode 2006.05	
	if (dict)
	{
		dictIter = dict->newIterator();
		if (dictIter != NULL)
		{
			for (;!dictIter->done();dictIter->next())
			{
				lCount++;
				dict->remove(dictIter->objectId());				
			}
			delete dictIter;            
		}            
		dict->close();
	}

	//-- by iknow... 2005.11.3 --//
	//RXNULL(dict = openDictForWrite("ACLYDICTIONARY", false, extDictId));
	dict = openDictForWrite(_T("ACLYDICTIONARY"), false, extDictId);  // Unicode 2006.05	
	if (dict)
	{
		dictIter = dict->newIterator();
		if (dictIter != NULL)
		{
			for (;!dictIter->done(); dictIter->next())
			{
				lCount++;
				dict->remove(dictIter->objectId());				
			}
			delete dictIter;            
		}            
		dict->close();
	}

	if (plCount)	*plCount = lCount;
	return es;
}


// rStrOut 디렉토리 입력. FullPath 돌려줌..
Acad::ErrorStatus convertFormat(AcDbDatabase* pDb, LPCTSTR lpszSrc, CString& rStrOut, AcApDocument::SaveFormat kFormat)
{
	CPath path(rStrOut, TRUE);
	if (!path.ExistLocation())		return Acad::eInetBadPath;

	rStrOut = path.GetLocation();
	path.SetPath(lpszSrc);
	rStrOut += path.GetFileTitle();

	switch( kFormat )
	{
#if defined(_ACR15)
	case AcApDocument::kR12_dxf :
		{
			rStrOut+=_T(".dxf");	return acdbDxfOutAsR12(pDb, rStrOut);  // Unicode 2006.05	
		}
	case AcApDocument::kR13_dwg :	
		{
			rStrOut+=_T(".dwg");	return acdbSaveAsR13(pDb, rStrOut);  // Unicode 2006.05	
		}
	case AcApDocument::kR13_dxf :
		{
			rStrOut+=_T(".dxf");	return  acdbDxfOutAsR13(pDb, rStrOut);  // Unicode 2006.05	
		}
	case AcApDocument::kR14_dwg :
		{
			rStrOut+=_T(".dwg");	return acdbSaveAsR14(pDb, rStrOut);  // Unicode 2006.05	
		}
	case AcApDocument::kR14_dxf :	
		{
			rStrOut+=_T(".dxf");	return acdbDxfOutAsR14(pDb, rStrOut);  // Unicode 2006.05	
		}
	case AcApDocument::kR15_dwg :
		{
			rStrOut+=_T(".dwg");	return pDb->saveAs(rStrOut);  // Unicode 2006.05	
		}		
	case AcApDocument::kR15_dxf :
		{
			rStrOut+=_T(".dxf");	return pDb->dxfOut(rStrOut);  // Unicode 2006.05	
		}
#elif defined(_ACR16)
	case AcApDocument::kR12_dxf :	
		{
			rStrOut+=_T(".dxf");	return acdbDxfOutAsR12(pDb, rStrOut);  // Unicode 2006.05	
		}
	case AcApDocument::k2000_dwg :
		{
			rStrOut+=_T(".dwg");	return acdbSaveAs2000(pDb, rStrOut);  // Unicode 2006.05	
		}
	case AcApDocument::k2000_dxf :	
		{
			rStrOut+=_T(".dxf");	return acdbDxfOutAs2000(pDb, rStrOut);  // Unicode 2006.05	
		}
	case AcApDocument::k2004_dwg :
		{
			rStrOut+=_T(".dwg");	return pDb->saveAs(rStrOut);  // Unicode 2006.05	
		}		
	case AcApDocument::k2004_dxf :
		{
			rStrOut+=_T(".dxf");	return pDb->dxfOut(rStrOut);  // Unicode 2006.05	
		}
#elif defined(_ACR17)	//-- by iknow... 2007.3.15 --//
	case AcApDocument::kR14_dwg :
		{
			rStrOut+=_T(".dwg");	return acdbSaveAsR14(pDb, rStrOut);  // Unicode 2006.05	
		}
	case AcApDocument::kR12_dxf :	
		{
			rStrOut+=_T(".dxf");	return acdbDxfOutAsR12(pDb, rStrOut);  // Unicode 2006.05	
		}
	case AcApDocument::k2000_dwg :
		{
			rStrOut+=_T(".dwg");	return acdbSaveAs2000(pDb, rStrOut);  // Unicode 2006.05	
		}
	case AcApDocument::k2000_dxf :	
		{
			rStrOut+=_T(".dxf");	return acdbDxfOutAs2000(pDb, rStrOut);  // Unicode 2006.05	
		}
	case AcApDocument::k2004_dwg :
		{
			rStrOut+=_T(".dwg");	return acdbSaveAs2004(pDb, rStrOut);  // Unicode 2006.05	
		}
	case AcApDocument::k2004_dxf :	
		{
			rStrOut+=_T(".dxf");	return acdbDxfOutAs2004(pDb, rStrOut);  // Unicode 2006.05	
		}
	case AcApDocument::k2007_dwg :
		{
			rStrOut+=_T(".dwg");	return pDb->saveAs(rStrOut);  // Unicode 2006.05	
		}		
	case AcApDocument::k2007_dxf :
		{
			rStrOut+=_T(".dxf");	return pDb->dxfOut(rStrOut);  // Unicode 2006.05	
		}
#elif defined(_ACR18)
	case AcApDocument::kR14_dwg :
		{
			rStrOut+=_T(".dwg");	return acdbSaveAsR14(pDb, rStrOut);  // Unicode 2006.05	
		}
	case AcApDocument::kR12_dxf :	
		{
			rStrOut+=_T(".dxf");	return acdbDxfOutAsR12(pDb, rStrOut);  // Unicode 2006.05	
		}
	case AcApDocument::k2000_dwg :
		{
			rStrOut+=_T(".dwg");	return acdbSaveAs2000(pDb, rStrOut);  // Unicode 2006.05	
		}
	case AcApDocument::k2000_dxf :	
		{
			rStrOut+=_T(".dxf");	return acdbDxfOutAs2000(pDb, rStrOut);  // Unicode 2006.05	
		}
	case AcApDocument::k2004_dwg :
		{
			rStrOut+=_T(".dwg");	return acdbSaveAs2004(pDb, rStrOut);  // Unicode 2006.05	
		}
	case AcApDocument::k2004_dxf :	
		{
			rStrOut+=_T(".dxf");	return acdbDxfOutAs2004(pDb, rStrOut);  // Unicode 2006.05	
		}
	case AcApDocument::k2007_dwg :
		{
			rStrOut+=_T(".dwg");	return pDb->saveAs(rStrOut);  // Unicode 2006.05	
		}		
	case AcApDocument::k2007_dxf :
		{
			rStrOut+=_T(".dxf");	return pDb->dxfOut(rStrOut);  // Unicode 2006.05	
		}
	case AcApDocument::k2010_dwg :
		{
			rStrOut+=_T(".dwg");	return pDb->saveAs(rStrOut);  // Unicode 2006.05	
		}		
	case AcApDocument::k2010_dxf :
		{
			rStrOut+=_T(".dxf");	return pDb->dxfOut(rStrOut);  // Unicode 2006.05	
		}
#elif (defined(_ACR19)||defined(_ACR23))
	case AcApDocument::kR14_dwg :
		{
			rStrOut+=_T(".dwg");	return acdbSaveAsR14(pDb, rStrOut);  // Unicode 2006.05	
		}
	case AcApDocument::kR12_dxf :	
		{
			rStrOut+=_T(".dxf");	return acdbDxfOutAsR12(pDb, rStrOut);  // Unicode 2006.05	
		}
	case AcApDocument::k2000_dwg :
		{
			rStrOut+=_T(".dwg");	return acdbSaveAs2000(pDb, rStrOut);  // Unicode 2006.05	
		}
	case AcApDocument::k2000_dxf :	
		{
			rStrOut+=_T(".dxf");	return acdbDxfOutAs2000(pDb, rStrOut);  // Unicode 2006.05	
		}
	case AcApDocument::k2004_dwg :
		{
			rStrOut+=_T(".dwg");	return acdbSaveAs2004(pDb, rStrOut);  // Unicode 2006.05	
		}
	case AcApDocument::k2004_dxf :	
		{
			rStrOut+=_T(".dxf");	return acdbDxfOutAs2004(pDb, rStrOut);  // Unicode 2006.05	
		}
	case AcApDocument::k2007_dwg :
		{
			rStrOut+=_T(".dwg");	return pDb->saveAs(rStrOut);  // Unicode 2006.05	
		}		
	case AcApDocument::k2007_dxf :
		{
			rStrOut+=_T(".dxf");	return pDb->dxfOut(rStrOut);  // Unicode 2006.05	
		}
	case AcApDocument::k2010_dwg :
		{
			rStrOut+=_T(".dwg");	return pDb->saveAs(rStrOut);  // Unicode 2006.05	
		}		
	case AcApDocument::k2010_dxf :
		{
			rStrOut+=_T(".dxf");	return pDb->dxfOut(rStrOut);  // Unicode 2006.05	
		}
	case AcApDocument::k2013_dwg :
		{
			rStrOut+=_T(".dwg");	return pDb->saveAs(rStrOut);  // Unicode 2006.05	
		}		
	case AcApDocument::k2013_dxf :
		{
			rStrOut+=_T(".dxf");	return pDb->dxfOut(rStrOut);  // Unicode 2006.05	
		}
#endif
	default:						
		return Acad::eNullHandle;
	}	 
}

// 빈 그룹 지우기..
//////////////////////////////////////////////////////////////////////////
Acad::ErrorStatus deleteEmptyGroup(AcDbDatabase* pDb)
{
	// Some variables...
	AcDbDictionary *pGroupDict;
	AcDbDictionaryIterator *pIter;

	// Get the group dictionary
	RXOK(pDb->getGroupDictionary(pGroupDict, AcDb::kForRead));

	pIter = pGroupDict->newIterator();	//-- by iknow... 2006.10.18 --// AcRx::kDictSorted 제거..

	if (pIter)
	{
		// Get all elements from the group dictionary
		AcDbObject *pObj;		  // one group (before casting)
		AcDbGroup *pGroup;		  // one group
		TCHAR groupName[128];		  // group name  // Unicode 2006.05	

		for (; !pIter->done(); pIter->next())
		{
			// Store group name (if group can be erased)
			_tcscpy(groupName, pIter->name());  // Unicode 2006.05	

			if (Acad::eOk != pIter->getObject(pObj, AcDb::kForRead))
			{
				continue;
			}
			if (!pObj->isKindOf(AcDbGroup::desc()))
			{
				pObj->close();
				continue;
			}

			pGroup = (AcDbGroup*) pObj;
			if (pGroup->numEntities() == 0)
			{
				pGroup->upgradeOpen();
				pGroup->erase();	
			}
			pGroup->close();

		} // pIter->next()

		// Delete the group iterator
		delete pIter;
	}

	return pGroupDict->close();
}


// 현재는 모델스페이스만 지원..
Acad::ErrorStatus deleteGhostEntity(AcDbDatabase* pDb)
{
	AcDbBlockTable* pTable;
	RXOK(pDb->getBlockTable(pTable, AcDb::kForRead));

	AcDbBlockTableRecord* pRec;
	RXOK2(pTable->getAt(ACDB_MODEL_SPACE, pRec,AcDb::kForRead), pTable->close());
	pTable->close();

	AcDbBlockTableRecordIterator* pIter;
	if (pRec->newIterator(pIter)==Acad::eOk)
	{
		AcDbEntity *pEnt;
		for (pIter->start();!pIter->done(); pIter->step())
		{
			if (pIter->getEntity(pEnt, AcDb::kForRead)!=Acad::eOk)	continue;

			if (pEnt->isKindOf(AcDbLine::desc()))		// 길이가 0인 라인 제거
			{
				AcDbLine* pLine = AcDbLine::cast(pEnt);
				if (pLine->startPoint()==pLine->endPoint())
				{
					pLine->upgradeOpen();		
					pLine->erase();
				}
			}	

			// 다운돼어 막아 놓음...
			//if (pEnt->isKindOf(AcDbCurve::desc()))		// 길이가 0인 커브 제거
			//{
			//	AcDbCurve* pCrv = AcDbCurve::cast(pEnt);
			//	AcGePoint3d pt;
			//	pCrv->getEndPoint(pt);
			//	double val;
			//	pCrv->getDistAtPoint(pt, val);
			//	if (0==val)
			//	{
			//		// complex entity...
			//		if (pEnt->isKindOf(AcDb2dPolyline::desc()))	
			//		{
			//			AcDb2dPolyline* pPline = AcDb2dPolyline::cast(pEnt);						
			//			AcDbObjectIterator* pIt=pPline->vertexIterator();
			//			AcDbEntity* pEnt; 
			//			for (;!pIt->done();)
			//			{
			//				pEnt=pIt->entity(); 
			//				pIt->step();
			//				delete pEnt;
			//			}
			//			delete pIt;
			//			delete pPline;
			//		}
			//		// complex entity...
			//		else if (pEnt->isKindOf(AcDb3dPolyline::desc()))	
			//		{
			//			AcDb3dPolyline* pPline = AcDb3dPolyline::cast(pEnt);						
			//			AcDbObjectIterator* pIt=pPline->vertexIterator();
			//			AcDbEntity* pEnt; 
			//			for (;!pIt->done();)
			//			{
			//				pEnt=pIt->entity(); 
			//				pIt->step();
			//				delete pEnt;
			//			}
			//			delete pIt;
			//			delete pPline;
			//		}
			//		
			//		else
			//		{
			//			pCrv->upgradeOpen();		
			//			pCrv->erase();
			//		}
			//	}
			//}	


			else if (pEnt->isKindOf(AcDbText::desc())) 	// 내용이 없는TEXT 제거..
			{	
				AcDbText* pTxt = AcDbText::cast(pEnt);
				TCHAR* pBuf;  // Unicode 2006.05	
				pBuf = pTxt->textString();
				if (pBuf==NULL || _tcslen(pBuf)==0)  // Unicode 2006.05	
				{
					pTxt->upgradeOpen();		
					pTxt->erase();
				}
				free(pBuf);				
			}	

			else if (pEnt->isKindOf(AcDbMText::desc())) // 내용이 없는MTEXT 제거..
			{
				AcDbMText* pTxt = AcDbMText::cast(pEnt);
				TCHAR* pBuf;  // Unicode 2006.05	
				pBuf = pTxt->contents();
				if (pBuf==NULL || _tcslen(pBuf)==0) // Unicode 2006.05	
				{
					pTxt->upgradeOpen();	
					pTxt->erase();
				}
				free(pBuf);				
			}

			pEnt->close();	// 엔티티 닫기..			
		}
		delete pIter;
	}

	return pRec->close();
}

//  객체의 UCS 초기화
Acad::ErrorStatus InitEntityUcs(AcDbDatabase* pDb)
{
	AcDbBlockTable* pTbl;
	RXOK(pDb->getBlockTable(pTbl, AcDb::kForRead));

	AcDbBlockTableRecord* pRec;
	RXOK2(pTbl->getAt(ACDB_MODEL_SPACE, pRec,AcDb::kForRead), pTbl->close());
	pTbl->close();

	AcGeVector3d vec(0,0,1);
	AcDbBlockTableRecordIterator* pIter;
	if (pRec->newIterator(pIter)==Acad::eOk)
	{
		pRec->close();
		for (pIter->start();!pIter->done(); pIter->step())
		{
			AcDbEntity *pEnt;
			if (pIter->getEntity(pEnt, AcDb::kForWrite)!=Acad::eOk)		continue;

			if (pEnt->isKindOf(AcDb2dPolyline::desc()))
			{
				AcDb2dPolyline* pObject = AcDb2dPolyline::cast(pEnt);
				if (pObject)
					pObject->setNormal(vec);
			}
			else if (pEnt->isKindOf(AcDbArc::desc()))
			{
				AcDbArc* pObject = AcDbArc::cast(pEnt);
				if (pObject)
					pObject->setNormal(vec);
			}
			else if (pEnt->isKindOf(AcDbBlockReference::desc()))
			{
				AcDbBlockReference* pObject = AcDbBlockReference::cast(pEnt);
				if (pObject)
					pObject->setNormal(vec);
			}
			else if (pEnt->isKindOf(AcDbCircle::desc()))
			{
				AcDbCircle* pObject = AcDbCircle::cast(pEnt);
				if (pObject)
					pObject->setNormal(vec);
			}
			else if (pEnt->isKindOf(AcDbDimension::desc()))
			{
				AcDbDimension* pObject = AcDbDimension::cast(pEnt);
				if (pObject)
					pObject->setNormal(vec);
			}
			else if (pEnt->isKindOf(AcDbHatch::desc()))
			{
				AcDbHatch* pObject = AcDbHatch::cast(pEnt);
				if (pObject)
					pObject->setNormal(vec);
			}
			else if (pEnt->isKindOf(AcDbLine::desc()))
			{
				AcDbLine* pObject = AcDbLine::cast(pEnt);
				if (pObject)
					pObject->setNormal(vec);
			}
			else if (pEnt->isKindOf(AcDbMline::desc()))
			{
				AcDbMline* pObject = AcDbMline::cast(pEnt);
				if (pObject)
					pObject->setNormal(vec);
			}
			else if (pEnt->isKindOf(AcDbPoint::desc()))
			{
				AcDbPoint* pObject = AcDbPoint::cast(pEnt);
				if (pObject)
					pObject->setNormal(vec);
			}
			else if (pEnt->isKindOf(AcDbPolyline::desc()))
			{
				AcDbPolyline* pObject = AcDbPolyline::cast(pEnt);
				if (pObject)
					pObject->setNormal(vec);
			}
			else if (pEnt->isKindOf(AcDbText::desc()))
			{
				AcDbText* pObject = AcDbText::cast(pEnt);
				if (pObject)
					pObject->setNormal(vec);
			}
			else if (pEnt->isKindOf(AcDbSolid::desc()))
			{
				AcDbSolid* pObject = AcDbSolid::cast(pEnt);
				if (pObject)
					pObject->setNormal(vec);
			}
			pEnt->close();			
		}
		delete pIter;	
	}
	return Acad::eOk;
}


//////////////////////////////////////////////////////////////////////////

bool isModuleLoaded(const TCHAR* str)   // Unicode 2006.05	
{
	AcDbVoidPtrArray* pApps = reinterpret_cast<AcDbVoidPtrArray*>(acrxLoadedApps());
	if (pApps==NULL)
		return false;
	bool bFound = false;
	for (int i=0;i<pApps->length();i++)
	{
		if (_tcsicmp(reinterpret_cast<const TCHAR*>(pApps->at(i)),str)==0)  // Unicode 2006.05	
		{
			bFound = true;
			break;
		}
	}
	for (;pApps->length()>0;)
	{
		delete reinterpret_cast<TCHAR*>(pApps->at(0));  // Unicode 2006.05	
		pApps->removeAt(0);
	}
	delete pApps;
	return bFound;
}

Acad::ErrorStatus makeDrawingPreview(AcDbDatabase* pDb)		// 이후 저장 한번에만 사용됨..
{
	LPCTSTR lpszModuleName = _T("AcadBlock");
	if (!isModuleLoaded(lpszModuleName))
	{
		acrxLoadApp(lpszModuleName);
	}

	typedef Acad::ErrorStatus (*FuncPtr)(AcDbDatabase* pDataBase, bool bUseCurrentViewInfo);
	HMODULE hModule = GetModuleHandle(_T("acblock.irx"));  // Unicode 2006.05	
	if (hModule) 
	{
		FuncPtr pFunc = (FuncPtr)::GetProcAddress(hModule, "acdbMakeDrawingPreview");  // Unicode 2006.05	
		if (pFunc)
			return pFunc(pDb, false);
	}

	return Acad::eNullHandle;
}



AcGePoint3d dcsToUcs(const AcGePoint2d& pt)
{
	resbuf fromRb, toRb;
	ads_point newPt;

	fromRb.restype = RTSHORT;
	fromRb.resval.rint = AcDb::kCurDisplayCS;

	toRb.restype = RTSHORT;
	toRb.resval.rint = AcDb::kUserCS;

	short result = ads_trans(asDblArray(pt), &fromRb, &toRb, FALSE, newPt);
	ASSERT(result == RTNORM);

	return(asPnt3d(newPt));
}


AcGePoint2d ucsToDcs(const AcGePoint3d& pt)
{
	resbuf fromRb, toRb;
	ads_point newPt;

	fromRb.restype = RTSHORT;
	fromRb.resval.rint = AcDb::kUserCS;

	toRb.restype = RTSHORT;
	toRb.resval.rint = AcDb::kCurDisplayCS;

	short result = ads_trans(asDblArray(pt), &fromRb, &toRb, FALSE, newPt);
	ASSERT(result == RTNORM);

	return(asPnt2d(newPt));
}

AcGePoint2d wcsToDcs(const AcGePoint3d& pt)
{
	resbuf fromRb, toRb;
	ads_point newPt;

	fromRb.restype = RTSHORT;
	fromRb.resval.rint = AcDb::kWorldCS;

	toRb.restype = RTSHORT;
	toRb.resval.rint = AcDb::kCurDisplayCS;

	short result = ads_trans(asDblArray(pt), &fromRb, &toRb, FALSE, newPt);
	ASSERT(result == RTNORM);

	return(asPnt2d(newPt));
}

Acad::ErrorStatus updateLimits(AcDbDatabase* pDb)
{
	pDb->updateExt(TRUE);
	AcGePoint3d p1 =  pDb->extmin();
	AcGePoint3d p2 =  pDb->extmax();
	pDb->setLimmin(AcGePoint2d(p1.x, p1.y));
	pDb->setLimmax(AcGePoint2d(p2.x, p2.y));
	return Acad::eOk;
}

Acad::ErrorStatus dbZoomExtents(AcDbDatabase* pDb)
{
	AcDbViewportTable* pTbl;
	RXOK(pDb->getViewportTable(pTbl, AcDb::kForRead));

	AcDbViewportTableRecord* pRec;
	RXOK2(pTbl->getAt(_T("*Active"), pRec, AcDb::kForWrite), pTbl->close());
	pTbl->close();

	CRect rect;
	acedGetAcadDwgView()->GetClientRect(&rect);
	CPoint pBR = rect.BottomRight();
	if (pBR.y==0 || pBR.y==0 )	return Acad::eNotApplicable;

	pDb->updateExt(TRUE);
	AcGePoint3d p1 =  pDb->extmin();
	AcGePoint3d p2 =  pDb->extmax();
	AcGeVector3d vec(pDb->extmax() - pDb->extmin());
	vec*=1.01;

	if (vec.x < vec.y)
	{
		pRec->setHeight(vec.y);		
		pRec->setWidth(vec.y / pBR.y * pBR.x );
	}
	else
	{
		pRec->setWidth(vec.x);
		pRec->setHeight(vec.x / pBR.x * pBR.y);
	}
	pRec->close();

	return Acad::eOk;
}

//////////////////////////////////////////////////////////////////////////

//
//BOOL VarSetShort(const TCHAR *sym, short s)  // Unicode 2006.05	
//{
//	struct resbuf rbb;
//
//	rbb.restype=RTSHORT;
//	rbb.resval.rint=s;
//	if(ads_setvar(sym,&rbb)!=RTNORM) return FALSE;
//	return TRUE;
//}
//
//
//
//void runByFunctionAddr(const TCHAR* globalCmd)  // Unicode 2006.05	
//{
//	AcRxFunctionPtr FunctionAddr;
//	FunctionAddr = acedRegCmds->lookupGlobalCmd(globalCmd)->functionAddr();
//	if (!FunctionAddr)
//		ads_printf(_T("%s 명령 수행 실패!"), globalCmd);  // Unicode 2006.05	
//	else
//		FunctionAddr();
//}


CString lookUpDictEntryName(const AcDbObjectId& objId)
{
	CString strName;
	AcDbObject* pObj;
	if (acdbOpenAcDbObject(pObj, objId, AcDb::kForRead)!=Acad::eOk)	return strName;

	AcDbDictionary* pParent;
	if (acdbOpenObject(pParent, pObj->ownerId(), AcDb::kForRead)==Acad::eOk)
	{
		TCHAR* pBuf = NULL;  // Unicode 2006.05	
		if (pParent->nameAt(objId, pBuf)==Acad::eOk)
		{
			strName = pBuf;
			acutDelString(pBuf);
		}
		pParent->close();
	}
	pObj->close();

	return strName;
}


AcDbObjectId GetLayoutId(void)
{
	AcDbLayoutManager *pLayoutManager = acdbHostApplicationServices()->layoutManager(); 
	AcDbObjectId btrId = pLayoutManager->getActiveLayoutBTRId();

	AcDbBlockTableRecord *pBTR;
	AcDbObjectId layoutId;
	if (acdbOpenObject(pBTR, btrId, AcDb::kForRead)==Acad::eOk) {
		layoutId = pBTR->getLayoutId();
		pBTR->close();
	}

	return layoutId;
}

void SelectDevice(LPCTSTR device)
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	acDocManager->lockDocument(acDocManager->curDocument(),AcAp::kWrite);

	AcDbPlotSettingsValidator* pPSV = NULL;
	pPSV = (AcDbPlotSettingsValidator*)acdbHostApplicationServices()->plotSettingsValidator();

	AcDbPlotSettings *pPlotSet = NULL;
	if (acdbOpenObject(pPlotSet, GetLayoutId(), AcDb::kForWrite)==Acad::eOk) {
		//CString device;
		//m_comboDevice.GetLBText(m_comboDevice.GetCurSel(), device);
		pPSV->setPlotCfgName(pPlotSet, device);
		// Update the media for this device...
		pPSV->refreshLists(pPlotSet);
		pPlotSet->close();
	}

	acDocManager->unlockDocument(acDocManager->curDocument());
	//	FillMedia();	// Media refresh...
}


bool GetDevice(void)
{
	acDocManager->lockDocument(acDocManager->curDocument(),AcAp::kRead);

	AcArray<const TCHAR*> tArray;  // Unicode 2006.05	
	//m_comboDevice.ResetContent();

	AcDbPlotSettingsValidator* pPSV = NULL;
	pPSV = (AcDbPlotSettingsValidator*)acdbHostApplicationServices()->plotSettingsValidator();
	pPSV->plotDeviceList(tArray);
	for(int i=0;i<tArray.length();i++)
	{
		ads_printf(_T("\n%s"), tArray[i]);  // Unicode 2006.05	
		//char* pszTemp = strdup(tArray[i]);
		//if (pszTemp) {
		//	_strupr(pszTemp);
		//	if (strstr(pszTemp, "DWF") && strstr(pszTemp, ".PC3"))
		//		m_comboDevice.AddString(tArray[i]);
		//	ads_printf("\n%s", tArray[i]);
		//}
	}
	acDocManager->unlockDocument(acDocManager->curDocument());

	return true;
}


bool GetMedia(void)
{
	acDocManager->lockDocument(acDocManager->curDocument(),AcAp::kRead);	

	AcArray<const TCHAR*> tArray;  // Unicode 2006.05	
	//	m_comboMedia.ResetContent();

	AcDbPlotSettingsValidator* pPSV = NULL;
	pPSV = (AcDbPlotSettingsValidator*)acdbHostApplicationServices()->plotSettingsValidator();

	AcDbPlotSettings *pPlotSet = NULL;
	if (acdbOpenObject(pPlotSet, GetLayoutId(), AcDb::kForRead)==Acad::eOk) {
		pPSV->canonicalMediaNameList(pPlotSet,tArray);
		pPlotSet->close();
	}

	for(int i=0;i<tArray.length();i++)
	{
		//m_comboMedia.AddString(tArray[i]);
		ads_printf(_T("\n%s"), tArray[i]);  // Unicode 2006.05	
	}
	acDocManager->unlockDocument(acDocManager->curDocument());

	//if (m_comboMedia.SelectString(0, m_strMediaTemp)==-1)
	//	m_comboMedia.SetCurSel(0);
	pPlotSet->close();

	return true;
}

