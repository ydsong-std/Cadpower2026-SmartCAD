// maEraseList.cpp: implementation of the maEraseList class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "maEraseList.h"
#include "maEraseObjItem.h"
#include "maarx.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif



//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

maEraseList::maEraseList()
{
//	InitObjectList();
}

// modified by iknow 
maEraseList::~maEraseList()	// 리스트 정리.
{
	while (!this->IsEmpty())
		delete this->RemoveHead(); 
}

void maEraseList::InitObjectList(AcDb::Visibility eVisible)
{
	Acad::ErrorStatus es ;
	AcDbBlockTable* pBlockTbl ;
	AcDbBlockTableRecord* pMS ;

	if ( (es =acdbCurDwg()->getBlockTable (pBlockTbl, AcDb::kForRead)) != Acad::eOk ) {
		ads_printf (_T("\n\n <*ERROR*>Block Table을 열수 없습니다!\n")) ;	
		return ;
	}
	if ( (es =pBlockTbl->getAt (ACDB_MODEL_SPACE, pMS, AcDb::kForWrite)) != Acad::eOk ) {
		ads_printf (_T("\n\n <*ERROR*>Model Space를 얻을수 없습니다!\n")) ;	
		pBlockTbl->close () ;
		return ;
	}
	pBlockTbl->close () ;

	AcDbBlockTableRecordIterator *pBtrIter ;
	if ( (es =pMS->newIterator (pBtrIter) ) != Acad::eOk ) {
		ads_printf (_T("\n\n <*ERROR*>Model Space iterator를 생성할수 없습니다!\n")) ;	
		pMS->close () ;
		return ;
	}
	AcDbEntity* pEnt ;
	for ( pBtrIter->start (); !pBtrIter->done () ; pBtrIter->step () ) {
		if ( (es =pBtrIter->getEntity (pEnt, AcDb::kForRead)) != Acad::eOk ) {
//-- by iknow... 2004.07.02 --//
//			ads_printf ("\n\n <*ERROR*>Entity를 열수 없습니다!\n");
			continue ;
		}

		if (pEnt->visibility() != eVisible) {
			pEnt->close();
			continue;
		}
//		pEnt->list();
		
		int nnCol = pEnt->colorIndex();
		if(nnCol == 256) {	// ByLayer;
			if(!maarx::GetObjectColorByLayer(nnCol, pEnt->layerId())) {
				pEnt->close();
				continue;
			}
		}

		if (!AddObjectId2Item(nnCol, pEnt->objectId()))
			ads_printf(_T("\n\n <*ERROR*>목록에 objectId를 더할수 없습니다!\n"));	

		pEnt->close();
	}
	delete pBtrIter;
	pMS->close();
}

// added by iknow
bool maEraseList::getObjectIdArr(int nCol, AcDbObjectIdArray &objIdArr)
{
	maEraseObjItem* pItem = NULL;
	for(POSITION pos=GetHeadPosition();pos!=NULL;)
	{
		pItem = (maEraseObjItem *)GetAt(pos);

		if (pItem->m_nColor == nCol) {
			objIdArr.append(pItem->m_eraseObjIdArr);
			return true;
		}

		GetNext(pos);
	}
	return false;
}

// added by iknow 
bool maEraseList::AddObjectId2Item(int nCol, AcDbObjectId& objId)
{
	maEraseObjItem* pItem = NULL;

	if (GetCount() == 0) {	// 첨일때..
		pItem = new maEraseObjItem;
		pItem->m_nColor = nCol;
		pItem->m_eraseObjIdArr.append(objId);
		CObList::AddTail(pItem);
		return true;		
	}

	for(POSITION pos=GetHeadPosition();pos!=NULL;)
	{
		pItem = (maEraseObjItem *)GetAt(pos);

		if (pItem->m_nColor == nCol) {
			pItem->m_eraseObjIdArr.append(objId);
			return true;
		}
		else if(pItem->m_nColor > nCol) {  // 넣으려는 색의 아템보다 큰게 있을때			
			pItem = new maEraseObjItem;
			pItem->m_nColor = nCol;			
			pItem->m_eraseObjIdArr.append(objId);
			CObList::InsertBefore(pos, pItem);
			return true;			
		}
		GetNext(pos);
	}	
	pItem = new maEraseObjItem;		// 제일 큰거면. 마지막에 추가.
	pItem->m_nColor = nCol;			
	pItem->m_eraseObjIdArr.append(objId);
	CObList::AddTail(pItem);
	return true;
}


POSITION maEraseList::AddTail(int nCol, const AcDbObjectIdArray &objIdArr)
{
	maEraseObjItem *pItem = new maEraseObjItem;
	pItem->m_nColor = nCol;
	pItem->m_eraseObjIdArr.append(objIdArr);
	return CObList::AddTail(pItem);
}


void maEraseList::RemoveAt(const POSITION &pos)
{
	delete (maEraseObjItem *) GetAt(pos);
	CObList::RemoveAt(pos);
}

