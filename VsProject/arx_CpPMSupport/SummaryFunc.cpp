// made by lado

#include "StdAfx.h"
#include "StdArx.h"
#include "SummaryFunc.h"
#include "XRecFunc.h"
#include "summinfo.h"
#include "Resource.h"



//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpVersion.h"

#define	INIFILE	_T("PMData.info") 
#define	TITLE	1
#define	SUBJECT	2
#define	AUTHOR	3
#define	KEYWORD	4
#define	COMMENT	5
/*
// trailing back slash...
bool GetMyPath(char * strPath)
{
	char strFileName[_MAX_PATH];
	if (::GetModuleFileName((HMODULE)_hdllInstance, strFileName, _MAX_PATH) < 1 )
		return false;
	// DLL에서 INSTANCE Handle과 MODULE Handle은 동일하다.

	char Drive[_MAX_DRIVE];
	char Path[_MAX_PATH];
	char Filename[_MAX_FNAME];
	char Ext[_MAX_EXT];
	_splitpath(strFileName, Drive, Path, Filename, Ext);

	strcpy(strPath, Drive);
	strcat(strPath, Path);
	return true;
}
*/
bool CheckTag(const TCHAR* pszTag, int nField)  
{
	bool ret = false;
	TCHAR* tag = _tcsdup(pszTag);   
	_tcsupr(tag);  

//	char path[_MAX_PATH];
//	GetMyPath(path);
//	strcat(path, "\\PMData.info");

//-- by iknow... 2006.5.15 --//	
	CString path = acpxDataLocation(8) + _T("\\") + INIFILE;
	//CString path = GetCadpowerLocation(8) + _T("\\") + INIFILE;
//
	TCHAR* temp;  
	switch (nField) {
	case TITLE: temp = _T("TITLE"); break;  
	case SUBJECT: temp = _T("SUBJECT"); break;  
	case AUTHOR: temp = _T("AUTHOR"); break;  
	case KEYWORD: temp = _T("KEYWORD"); break;  
	case COMMENT: temp = _T("COMMENT"); break;  
	}

	TCHAR buf[64];  
	::GetPrivateProfileString(_T("TAG NAMING"), temp, temp, buf, 64, path);  
	_tcsupr(buf);  

	TCHAR* pos = _tcstok(buf, _T(";"));  
	while (pos) {
		//if (strstr(tag, pos)) { ret = true; break; }
		if (_tcsicmp(tag, pos)==0) { ret = true; break; }  
		pos = _tcstok(NULL, _T(";"));  
	}

	free(tag);
	return ret;
}

bool PutFormData2DWGProps(const AcDbObjectId& idForm)
{
	AcDbBlockReference* pBlkRef;
	if (acdbOpenObject(pBlkRef, idForm, AcDb::kForRead) != Acad::eOk) return false;

	AcDbObjectIterator *pIter = pBlkRef->attributeIterator();
	if (!pIter) { pBlkRef->close(); return false; }

	if (!InitDWGProps()) { delete pIter; pBlkRef->close(); return false; }

	AcDbDatabaseSummaryInfo* pInfo;
	acdbGetSummaryInfo(acdbHostApplicationServices()->workingDatabase(), pInfo);

	for (; !pIter->done(); pIter->step()) {
		AcDbAttribute* pAtt;
		if (acdbOpenObject(pAtt, pIter->objectId(), AcDb::kForRead) != Acad::eOk) continue;

		TCHAR* tag = pAtt->tag();  
		TCHAR* text = pAtt->textString();  
		// 여기 분기 조건에 strlen()을 넣느냐 마느냐는 이후의 반응을 봐서 수정할 필요가 있다.
		// 이 cpp내에 있는 다른 strlen()들 또한 마찬가지이다.
		//if (tag != NULL && text != NULL) {
		if (tag != NULL && text != NULL && _tcslen(tag)>0 && _tcslen(text)>0) {  
			if (CheckTag(tag, TITLE)) pInfo->setTitle(text);
			else if (CheckTag(tag, SUBJECT)) pInfo->setSubject(text);
			else if (CheckTag(tag, AUTHOR)) pInfo->setAuthor(text);
			else if (CheckTag(tag, KEYWORD)) pInfo->setKeywords(text);
			else if (CheckTag(tag, COMMENT)) pInfo->setComments(text);
			else {
			//	if (pInfo->setCustomSummaryInfo(tag, text) != Acad::eOk)
					pInfo->addCustomSummaryInfo(tag, text);
			}
		}

		if (tag) free(tag);
		if (text) free(text);

		pAtt->close();
	}

	acdbPutSummaryInfo(pInfo);
//	pInfo->close(); // 닫을 필요 없다.

	delete pIter;
	pBlkRef->close();

	return true;
}

bool PutFormBTR2DWGProps(const AcDbObjectId& idFormBTR)
{
	AcDbBlockTableRecord* pFormBTR;
	if (acdbOpenObject(pFormBTR, idFormBTR, AcDb::kForRead) != Acad::eOk) return false;

	AcDbBlockTableRecordIterator *pIter;
	if (pFormBTR->newIterator(pIter) != Acad::eOk) { pFormBTR->close(); return false; }

	if (!InitDWGProps()) { delete pIter; pFormBTR->close(); return false; }

	AcDbDatabaseSummaryInfo* pInfo;
	acdbGetSummaryInfo(acdbHostApplicationServices()->workingDatabase(), pInfo);

	AcDbEntity *pEnt;
	AcDbAttributeDefinition *pAttdef;
	for (pIter->start(); !pIter->done(); pIter->step()) {
		if (pIter->getEntity(pEnt, AcDb::kForRead) != Acad::eOk) continue;

		pAttdef = AcDbAttributeDefinition::cast(pEnt);
		if (pAttdef != NULL && !pAttdef->isConstant()) {
			TCHAR* tag = pAttdef->tag();  
			TCHAR* text = pAttdef->textString();  
			//if (tag != NULL && text != NULL) {
			if (tag != NULL && text != NULL && _tcslen(tag)>0 && _tcslen(text)>0) {  
				if (CheckTag(tag, TITLE)) pInfo->setTitle(text);
				else if (CheckTag(tag, SUBJECT)) pInfo->setSubject(text);
				else if (CheckTag(tag, AUTHOR)) pInfo->setAuthor(text);
				else if (CheckTag(tag, KEYWORD)) pInfo->setKeywords(text);
				else if (CheckTag(tag, COMMENT)) pInfo->setComments(text);
				else {
				//	if (pInfo->setCustomSummaryInfo(tag, text) != Acad::eOk)
						pInfo->addCustomSummaryInfo(tag, text);
				}
			}

			if (tag) free(tag);
			if (text) free(text);
		}

		pEnt->close();
	}

	acdbPutSummaryInfo(pInfo);
//	pInfo->close(); // 닫을 필요 없다.

	delete pIter;
	pFormBTR->close();

	return true;
}

bool PutDWGProps2FormData(const AcDbObjectId& idForm)
{
	AcDbBlockReference* pBlkRef;
	if (acdbOpenObject(pBlkRef, idForm, AcDb::kForRead) != Acad::eOk) return false;

	AcDbObjectIterator *pIter = pBlkRef->attributeIterator();
	if (!pIter) { pBlkRef->close(); return false; }

	AcDbDatabaseSummaryInfo* pInfo;
	acdbGetSummaryInfo(acdbHostApplicationServices()->workingDatabase(), pInfo);

	for (; !pIter->done(); pIter->step()) {
		AcDbAttribute* pAtt;
		if (acdbOpenObject(pAtt, pIter->objectId(), AcDb::kForRead) != Acad::eOk) continue;

		TCHAR* tag = pAtt->tag();  
		TCHAR* text = NULL;  

		if (CheckTag(tag, TITLE)) pInfo->getTitle(text);
		else if (CheckTag(tag, SUBJECT)) pInfo->getSubject(text);
		else if (CheckTag(tag, AUTHOR)) pInfo->getAuthor(text);
		else if (CheckTag(tag, KEYWORD)) pInfo->getKeywords(text);
		else if (CheckTag(tag, COMMENT)) pInfo->getComments(text);
		else pInfo->getCustomSummaryInfo(tag, text);

		//if (text) {
		if (text && _tcslen(text)>0) {  
			pAtt->upgradeOpen();
			pAtt->setTextString(text);
		}
		if (tag) free(tag);
		if (text) free(text);

		pAtt->close();
	}

	acdbPutSummaryInfo(pInfo);
//	pInfo->close(); // 닫을 필요 없다.

	delete pIter;
	pBlkRef->close();

	return true;
}

bool PutDWGProps2FormBTR(const AcDbObjectId& idFormBTR)
{
	AcDbBlockTableRecord* pFormBTR;
	if (acdbOpenObject(pFormBTR, idFormBTR, AcDb::kForRead) != Acad::eOk) return false;

	AcDbBlockTableRecordIterator *pIter;
	if (pFormBTR->newIterator(pIter) != Acad::eOk) { pFormBTR->close(); return false; }

	AcDbDatabaseSummaryInfo* pInfo;
	acdbGetSummaryInfo(acdbHostApplicationServices()->workingDatabase(), pInfo);

	AcDbEntity *pEnt;
	AcDbAttributeDefinition *pAttdef;
	for (pIter->start(); !pIter->done(); pIter->step()) {
		if (pIter->getEntity(pEnt, AcDb::kForRead) != Acad::eOk) continue;

		pAttdef = AcDbAttributeDefinition::cast(pEnt);
		if (pAttdef != NULL && !pAttdef->isConstant()) {
			TCHAR* tag = pAttdef->tag();  
			TCHAR* text = NULL;  
  
			if (CheckTag(tag, TITLE)) pInfo->getTitle(text);
			else if (CheckTag(tag, SUBJECT)) pInfo->getSubject(text);
			else if (CheckTag(tag, AUTHOR)) pInfo->getAuthor(text);
			else if (CheckTag(tag, KEYWORD)) pInfo->getKeywords(text);
			else if (CheckTag(tag, COMMENT)) pInfo->getComments(text);
			else pInfo->getCustomSummaryInfo(tag, text);

			//if (text) {
			if (text && _tcslen(text)>0) {  
				pAttdef->upgradeOpen();
				pAttdef->setTextString(text);
			}
			if (tag) free(tag);
			if (text) free(text);
		}

		pEnt->close();
	}

	acdbPutSummaryInfo(pInfo);
//	pInfo->close(); // 닫을 필요 없다.

	delete pIter;
	pFormBTR->close();

	return true;
}

bool GetFromDWGProps(CMapStringToString& map)
{
	AcDbDatabaseSummaryInfo* pInfo;
	acdbGetSummaryInfo(acdbHostApplicationServices()->workingDatabase(), pInfo);

	TCHAR *key = NULL, *value = NULL;  

	pInfo->getTitle(value);
	map.SetAt(_T("Title"), value);  
	free(value);

	pInfo->getSubject(value); 
	map.SetAt(_T("Subject"), value); 
	free(value);

	pInfo->getAuthor(value);
	map.SetAt(_T("Author"), value);	 
	free(value);

	pInfo->getKeywords(value);
	map.SetAt(_T("Keywords"), value);	
	free(value);

	pInfo->getComments(value);
	map.SetAt(_T("Comments"), value); 
	free(value);

	int nCount = pInfo->numCustomInfo();
	for (int i=0; i<nCount; i++) {
		pInfo->getCustomSummaryInfo(i, key, value);
		map.SetAt(key, value);
		free(key); free(value);
	}

	acdbPutSummaryInfo(pInfo);
//	pInfo->close(); // 닫을 필요 없다.

	return true;
}

bool Put2DWGProps(const CMapStringToString& map)
{
	if (map.GetCount() < 1) return false;

	if (!InitDWGProps()) return false;

	AcDbDatabaseSummaryInfo* pInfo;
	acdbGetSummaryInfo(acdbHostApplicationServices()->workingDatabase(), pInfo);

	POSITION pos = map.GetStartPosition();
	while (pos) {
		CString key, value;
		map.GetNextAssoc(pos, key, value);

		if (CheckTag(key, TITLE)) pInfo->setTitle(value);
		else if (CheckTag(key, SUBJECT)) pInfo->setSubject(value);
		else if (CheckTag(key, AUTHOR)) pInfo->setAuthor(value);
		else if (CheckTag(key, KEYWORD)) pInfo->setKeywords(value);
		else if (CheckTag(key, COMMENT)) pInfo->setComments(value);
		else {
		//	if (pInfo->setCustomSummaryInfo(key, value) != Acad::eOk)
				pInfo->addCustomSummaryInfo(key, value);
		}
	}

	acdbPutSummaryInfo(pInfo);
//	pInfo->close(); // 닫을 필요 없다.

	return true;
}

bool InitDWGProps()
{
	Acad::ErrorStatus es;
	AcDbDatabaseSummaryInfo* pInfo;
	es = acdbGetSummaryInfo(acdbHostApplicationServices()->workingDatabase(), pInfo);
	if (es != Acad::eOk) return false;

	if (pInfo->setTitle(_T("")) != Acad::eOk) return false; 
	if (pInfo->setSubject(_T("")) != Acad::eOk) return false; 
	if (pInfo->setAuthor(_T("")) != Acad::eOk) return false; 
	if (pInfo->setKeywords(_T("")) != Acad::eOk) return false; 
	if (pInfo->setComments(_T("")) != Acad::eOk) return false; 
	int nCount = pInfo->numCustomInfo();
	for (; nCount>0; nCount--) // 이렇게 해야 제대로 지워진다... -_-
		es = pInfo->deleteCustomSummaryInfo(nCount-1);

	es = acdbPutSummaryInfo(pInfo);
//	pInfo->close(); // 닫을 필요 없다.
	if (es != Acad::eOk) return false;

	return true;
}

bool RegForm2DWG(const AcDbObjectId& idForm)
{
	struct resbuf *pRb;
	if (!GetXRec(_T("CP_DWGFORM_REGISTERED"), &pRb)) { 
		CreateXRec(_T("CP_DWGFORM_REGISTERED")); 
		pRb = ads_newrb(AcDb::kDxfSoftPointerId);
	}

	acdbGetAdsName(pRb->resval.rlname, idForm);
	SetXRec(_T("CP_DWGFORM_REGISTERED"), pRb); 
	ads_relrb(pRb);

	return true;
}
/*
bool RegReactor(AcDbDatabase* pDB)
{
	Acad::ErrorStatus es;
	AcDbDictionary *pNOD;
	es = pDB->getNamedObjectsDictionary(pNOD, AcDb::kForRead);
	if (es != Acad::eOk) return false;

	AcDbXrecord *pXrec;
	es = pNOD->getAt("DWGPROPS", (AcDbObject*&)pXrec, AcDb::kForRead);
	pNOD->close();
	if (es != Acad::eOk) return false;

	if (!DocVars.docData().m_pReactor) {
		DocVars.docData().m_pReactor = new CpSummaryObjectReactor;
		pXrec->addReactor(DocVars.docData().m_pReactor);
	}
	pXrec->close();

	return true;
}
*/
#undef	INIFILE
#undef	TITLE
#undef	SUBJECT
#undef	AUTHOR
#undef	KEYWORD
#undef	COMMENT