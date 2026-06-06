// maBCH.cpp: implementation of the maBCH class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "maBCH.h"
#include "maarx.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

#include "maBlockItem.h"
#include "Dlg_BCH.h"
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

maBCH::maBCH()
{

}

maBCH::~maBCH()
{

}

void maBCH::Run()
{
	long lLeng = 0;
	AcDbObjectId	newObjId = NULL;
	AcDbObjectIdArray	idArr;
	AcDbBlockReference	*pBlockReference = NULL;
	AcDbEntity	*pEnt = NULL;
	struct resbuf *pFilter = NULL;
	ads_name ss;

	UpdateBlockList();
	Dlg_BCH dlg;
	dlg.SetBlockNamePtr(&m_saBlock);

	CAcModuleResourceOverride thisResource;
	if(dlg.DoModal() != IDOK)
		return;


	if(!maarx::GetBlockRecordId(dlg.m_stNew, newObjId))
		return;
	pFilter = ads_buildlist(RTDXF0, _T("INSERT"),	
							100, _T("AcDbBlockReference"),	
							2, dlg.m_stOld,
							RTNONE);
	if(ads_ssget(_T("A"), NULL,NULL,pFilter, ss) != RTNORM)	
	{
		ads_relrb(pFilter);
		return;
	}
	ads_relrb(pFilter);
	if(!maarx::enameToObjectIdArray(ss, lLeng, idArr))
	{
		ads_ssfree(ss);
		return;
	}
	ads_ssfree(ss);
	ads_printf(_T("\n>> obj Length [%d]"), lLeng);	


	for(int i=0; i<idArr.length(); i++)
	{
		if(acdbOpenObject(pEnt, idArr.at(i), AcDb::kForWrite) != Acad::eOk)
		{
			return;
		}
		if(!pEnt->isKindOf(AcDbBlockReference::desc()))
		{
			pEnt->close();
			continue;
		}
		pBlockReference = AcDbBlockReference::cast(pEnt);
		pBlockReference->setBlockTableRecord(newObjId);
		pEnt->close();
	}
}

void maBCH::UpdateBlockList()
{
	RemoveAllBlockList();

	CString	stTmpName;
	AcDbBlockTable	*pBlockTable = NULL;
	AcDbBlockTableRecord *pBlockTableRecord = NULL;
	AcDbBlockTableIterator	*pBlockIter = NULL;
	if (acdbCurDwg()->getBlockTable(pBlockTable, AcDb::kForRead) != Acad::eOk)
	{
		ads_printf(_T("\n[ERROR] AcDbDatabase를 얻지 못했습니다."));	
		return;
	}

	
	if(pBlockTable->newIterator(pBlockIter) != Acad::eOk)
	{
		ads_printf(_T("\n[ERROR] Iterator 오류."));	
		pBlockTable->close();
		return;
	}
	for(; !pBlockIter->done(); pBlockIter->step())
	{
		if(pBlockIter->getRecord(pBlockTableRecord, AcDb::kForRead) != Acad::eOk)
		{
			delete pBlockIter;
			pBlockTable->close();
			ads_printf(_T("\n[ERROR] Iterator에서 Table Record를 얻지 못했습니다."));	
			return;
		}
		const TCHAR *pName = NULL;	
		pBlockTableRecord->getName(pName);
		stTmpName =  pName;		// x64...
		if(stTmpName.Left(1) != _T("*"))	
		{
			m_saBlock.Add(stTmpName);
			ads_printf(_T("\n>> record name %s"), pName);	
		}
		pBlockTableRecord->close();
	}
	delete pBlockIter;
	pBlockTable->close();
}

void maBCH::RemoveAllBlockList()
{
/*	CObList	*pList = &m_blockList;
	POSITION oldpos, pos = pList->GetHeadPosition();
	if(pos == NULL) return;
	maBlockItem	*pItem = NULL;

	while(pos)
	{
		oldpos = pos;
		pItem = (maBlockItem *) pList->GetNext(pos);
		ASSERT(pItem);
		delete pItem;
		pList->RemoveAt(oldpos);
	}
	pList->RemoveAll();*/
}
