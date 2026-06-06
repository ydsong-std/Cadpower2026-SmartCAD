// CpLayerControl.cpp : Defines the initialization routines for the DLL.
//

#include "stdafx.h"
#include <adslib.h>
#include <acdb.h>
#include <dbsymtb.h>
#include <aced.h>
#include <dbents.h>

//#include "swlock.h"

#include "AcExtensionModule.h"
#include "layercontroldlg.h"
#include "acdocman.h"
#include "MakeLayerDlg.h"	//-- by iknow... 2005.10.6 --//

//#include "CpCoVariable.h" // added by lado

TCHAR m_AppPath[_MAX_PATH];	

void ConvertLayer(tDoubleLinkList<tLAYER>& m_LayerList);
BOOL ConvertLayerItem(TCHAR *SourLayerName, TCHAR *DestLayerName);	
void LayerRecordDelete(TCHAR *LayerName);	
void LayerRecordRename(TCHAR *SourLayerName, TCHAR *DestLayerName);	
void ChangeBlockItemLayer(const AcDbObjectId blockId, 
						  TCHAR *SourLayerName,		
						  const AcDbObjectId LayerRecordId);
//기존의 프로그램은 레이어 변경후 현재의 설정값을 적용하지 않는다.
//해서, 다음의 함수를 추가해서 현재 설정된 레이어 값을 반영하도록 한다.
//                                     1999.08.31  안창근
void SetLayerAttr(TCHAR *DestName, int Color, CString LineType);	

///////////////////////////////////////////////


//-- by iknow... 2005.10.6 --// HCH CAD 추가 명령...
extern "C" void MakeLayer()
{
	ads_printf(_T("\n>>> 도면층 추가 도구..."));	

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	CAcModuleResourceOverride use;
	acDocManager->lockDocument(acDocManager->curDocument());
	CMakeLayerDlg dlg;
	dlg.DoModal();
	acDocManager->unlockDocument(acDocManager->curDocument());
}

extern "C" void LayerConv()
{
	ads_printf(_T("\n>> 도면층 제어기..."));	

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	acDocManager->lockDocument(acDocManager->mdiActiveDocument());

	CAcModuleResourceOverride useThisDllResource;
	CLayerControlDlg dlg(_T("도면층 제어기"));	
	// begin-lado
	CpCoVariable varLayerFile(_T("StartUp\\LayerFile"));	
	dlg.m_page1.m_curLayer = varLayerFile;
	dlg.m_page2.m_curLayer = varLayerFile;
	dlg.m_page3.m_curLayer = varLayerFile;
	// end-lado - added by lado
	if (dlg.DoModal() == IDOK) {
		CLayerConvertDlg *page1 = (CLayerConvertDlg *)dlg.GetPage(0);
		if (page1->m_Convert) 
			ConvertLayer(page1->m_layerlist);
	}
	acDocManager->unlockDocument(acDocManager->mdiActiveDocument());
}

/////////////////////////////////////////
void ConvertLayer(tDoubleLinkList<tLAYER>& m_LayerList)
{
	struct resbuf buf;
	ads_getvar(_T("CLAYER"), &buf);	
	TCHAR CurLayer[31];	
	_tcscpy(CurLayer, buf.resval.rstring);	
	free(buf.resval.rstring);
	
	// 현재 레이어를 0 레이어로 잠시 대피 시킨다. 
	buf.restype = RTSTR;
	buf.resval.rstring = _T("0");	
	buf.rbnext = NULL;
	ads_setvar(_T("CLAYER"), &buf);	

	TCHAR SourceName[40];	
	TCHAR DestName[40];	
	CString str;

	tLAYER *pLayer = m_LayerList.Top();
	while (pLayer)
	{
		_tcscpy(DestName, pLayer->Name);	
		if (!pLayer->NameFrom.IsEmpty())
		{
			str = pLayer->NameFrom;
			TCHAR *pStr = str.GetBuffer(str.GetLength()+1);	
			TCHAR *ps = _tcstok(pStr, _T(","));	
			while (ps)
			{
				_tcscpy(SourceName, ps);	
				if (ConvertLayerItem(SourceName, DestName)) 
					SetLayerAttr(DestName, pLayer->Color, pLayer->LineType);
				ps = _tcstok(NULL, _T(","));	
			}

		}
		pLayer = m_LayerList.Next();
	}
	
	Acad::ErrorStatus es;
	AcDbLayerTable* pTable;
	es = acdbCurDwg()->getLayerTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) return;
	Adesk::Boolean bOk = pTable->has(CurLayer);
	if (bOk == Adesk::kTrue)
	{
		buf.restype = RTSTR;
		buf.resval.rstring = CurLayer;
		buf.rbnext = NULL;
		ads_setvar(_T("CLAYER"), &buf);	
	}
	pTable->close();

	ads_printf(_T("\n>>> Layer 변환 완료.."));	

}

BOOL ConvertLayerItem(TCHAR *SourLayerName, TCHAR *DestLayerName)	
{

	Acad::ErrorStatus es;
	AcDbLayerTable* pTable;
	es = acdbCurDwg()->getLayerTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) return FALSE;

	Adesk::Boolean bSour = pTable->has(SourLayerName);
	Adesk::Boolean bDest = pTable->has(DestLayerName);

	if (bSour == Adesk::kFalse && bDest == Adesk::kFalse)
	{
		pTable->close();
		return FALSE;
	}

	if (bSour == Adesk::kTrue && bDest == Adesk::kFalse)
	{
		pTable->close();
		ads_printf(_T("\n>>> %s Layer를 %s Layer로 변환...."), SourLayerName, DestLayerName);	
		LayerRecordRename(SourLayerName, DestLayerName);
		ads_printf(_T("성공."));	
		return TRUE;
	}

	if (bSour == Adesk::kTrue && bDest == Adesk::kTrue)
	{
		ads_printf(_T("\n>>> %s Layer를 %s로 변환...."), SourLayerName, DestLayerName);	
		AcDbObjectId LayerRecordId;
		es = pTable->getAt(DestLayerName, LayerRecordId);
		pTable->close();
		if (es != Acad::eOk) {
			ads_printf(_T("실패."));	
			return FALSE;
		}
		
		struct resbuf *filter = ads_buildlist(8, SourLayerName, 0);
		if (!filter) {
			ads_printf(_T("error to create filter..."));	
			return FALSE;
		}
		ads_name sset;
		Adesk::Int32 maxn = 0L;
		long i = 0L;
		ads_ssget(_T("X"), NULL, NULL, filter, sset);	
		ads_relrb(filter);
		ads_sslength(sset, &maxn);
		if (maxn == 0L) {
			ads_ssfree(sset);
			LayerRecordDelete(SourLayerName);
			ads_printf(_T("성공."));	
			return TRUE; 
		}
		ads_name ename;
		AcDbObjectId objectId;
		AcDbEntity *pEntity;
		for (i = 0L; i < maxn; i++) {
			ads_ssname(sset, i, ename);
			acdbGetObjectId(objectId, ename);
			acdbOpenAcDbEntity(pEntity, objectId, AcDb::kForWrite);
			pEntity->setLayer(LayerRecordId);
			if (pEntity->isKindOf(AcDbBlockReference::desc()) == Adesk::kTrue) {
				AcDbBlockReference *pBlockRef;
				pBlockRef = AcDbBlockReference::cast(pEntity);
				AcDbObjectId blockId = pBlockRef->blockTableRecord();
				if (blockId != AcDbObjectId::kNull) {
					ChangeBlockItemLayer(blockId, SourLayerName, LayerRecordId);
				}
			}
			pEntity->close();
		}
		ads_ssfree(sset);
		
		LayerRecordDelete(SourLayerName);
		ads_printf(_T("성공."));	

		return TRUE;
	}
	pTable->close();
	return FALSE;
}
	
void ChangeBlockItemLayer(const AcDbObjectId blockId, 
						  TCHAR *SourLayerName,		
						  const AcDbObjectId LayerRecordId)
{
	AcDbBlockTableRecord *pBlockDef;
	Acad::ErrorStatus es;
	es = acdbOpenObject(pBlockDef, blockId, AcDb::kForWrite);
	if (es != Acad::eOk) return;

	AcDbEntity *pEntity;
	AcDbBlockTableRecordIterator *pBlockIter;
	pBlockDef->newIterator(pBlockIter);
	
	for (pBlockIter->start(); !pBlockIter->done(); pBlockIter->step())
	{
		es = pBlockIter->getEntity(pEntity, AcDb::kForWrite);
		if (es == Acad::eOk)
		{
			TCHAR* pName = pEntity->layer();	
			if (_tcsicmp(SourLayerName, pName) == 0)	
				pEntity->setLayer(LayerRecordId);
			pEntity->close();
			free(pName);
		}
	}
	delete pBlockIter;
	pBlockDef->close();

}

void LayerRecordDelete(TCHAR *LayerName)	
{
	ads_printf(_T("\n>>> delete layer %s:"), LayerName);	

	Acad::ErrorStatus es;
	AcDbLayerTable* pTable;
	es = acdbCurDwg()->getLayerTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) return;

	Adesk::Boolean bSour = pTable->has(LayerName);
	if (bSour == Adesk::kFalse)	{
		pTable->close();
		ads_printf(_T("\n can't found %s"), LayerName);	
		return;
	}

	AcDbLayerTableRecord* pRecord;
	es = pTable->getAt(LayerName, pRecord, AcDb::kForWrite, Adesk::kFalse);
	pTable->close();
	if (es != Acad::eOk) {
		if (es == Acad::eWasOpenForRead) {
			ads_printf(_T("\n Acad::eWasOpenForRead"));	
			if (pRecord != NULL) {
				es = pRecord->upgradeOpen();
				if (es != Acad::eOk) {
					ads_printf(_T("\n upgradeOpen fail"));	
					return;
				}
			}
			else return;
		}
		else return;
	}
	
	Adesk::Boolean bOk;
	bOk = pRecord->isWriteEnabled();
	if (bOk != Adesk::kTrue) {
		pRecord->close();
		return;
	}

	es = pRecord->erase();
	pRecord->close();


}

void LayerRecordRename(TCHAR *SourLayerName, TCHAR *DestLayerName)	
{
	ads_printf(_T("\n>>> rename layer %s -> %s"), SourLayerName, DestLayerName);	

	Acad::ErrorStatus es;
	AcDbLayerTable* pTable;
	es = acdbCurDwg()->getLayerTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) return;

	Adesk::Boolean bSour = pTable->has(SourLayerName);
	if (bSour == Adesk::kFalse)	{
		pTable->close();
		ads_printf(_T("\n can't found %s"), SourLayerName);	
		return;
	}

	AcDbLayerTableRecord* pRecord;
	es = pTable->getAt(SourLayerName, pRecord, AcDb::kForWrite, Adesk::kFalse);
	pTable->close();
	if (es != Acad::eOk) {
		if (es == Acad::eWasOpenForRead) {
			ads_printf(_T("\n Acad::eWasOpenForRead"));	
			es = pRecord->upgradeOpen();
			if (es != Acad::eOk) {
				ads_printf(_T("\n upgradeOpen fail"));	
				return;
			}
		}
		else return;
	}
	
	Adesk::Boolean bOk;
	bOk = pRecord->isWriteEnabled();
	if (bOk != Adesk::kTrue) {
		pRecord->close();
		return;
	}

	pRecord->setName(DestLayerName);
	pRecord->close();
}

void SetLayerAttr(TCHAR *DestName, int Color, CString LineType)	
{
	Acad::ErrorStatus es;
	AcDbLayerTable* pTable;
	es = acdbCurDwg()->getLayerTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) return;

	Adesk::Boolean bSour = pTable->has(DestName);
	if (bSour == Adesk::kFalse)	{
		pTable->close();
		return;
	}

	AcDbLayerTableRecord* pRecord;
	es = pTable->getAt(DestName, pRecord, AcDb::kForWrite, Adesk::kFalse);
	pTable->close();
	if (es != Acad::eOk) return;
	////////////COLOR//////////////////////////////////
	AcCmColor cm;
	cm.setColorIndex(Color);
	pRecord->setColor(cm);
	//////////////LINETYPE////////////////////////////////////
	AcDbObjectId lineID;
	AcDbLinetypeTable *pLineTable;
	es = acdbCurDwg()->getLinetypeTable(pLineTable, AcDb::kForRead);
	if (es != Acad::eOk) {
		pRecord->close();
		return;
	}
	//es = pLineTable->getAt(LineType.GetBuffer(0), lineID);
	es = pLineTable->getAt(LineType, lineID); // modified by lado
	pLineTable->close();
	if (es != Acad::eOk) {
		pRecord->close();
		return;
	}
	pRecord->setLinetypeObjectId(lineID);
	pRecord->close();
}

/////////////////////////////////////////////////////////////////////////////
