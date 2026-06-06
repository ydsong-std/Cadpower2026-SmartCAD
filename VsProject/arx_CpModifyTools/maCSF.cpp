// maCSF.cpp: implementation of the maCSF class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "maCSF.h"
#include "maarx.h"


#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif



//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

maCSF::maCSF()
{
//	m_nColNum = 0;
}

maCSF::~maCSF()
{

}

#include "Dlg_CSF.h"


void maCSF::Run() // modified by iknow.
{
	ads_printf(_T("\n>> 색상 선택하여 끄기 (Color Select Off)..."));	

	AcDbObjectId	objId;	
	Dlg_CSF dlg;
	dlg.m_pList.InitObjectList(AcDb::kVisible);
	if(dlg.m_pList.IsEmpty())		//	modified by iknow
	{
		ads_printf(_T("\n[INFO] 켜진 Color Item이 존재하지 않습니다."));	
		return;
	}

	CAcModuleResourceOverride thisResource;
	dlg.DoModal();

/*

	AcDbBlockTable					*pBlockTable = NULL;
	AcDbBlockTableRecord			*pBlockTableRecord = NULL;
	AcDbBlockTableRecordIterator	*pBlockIter = NULL;
	AcDbObjectIdArray objIdArr;
	AcDbObjectId	objId;
	AcDbEntity		*pEnt = NULL;
	int nnCol;
	int nSelCol;
	ads_name	ename;
	ads_point	pt;

	// 2. Select entity And Get entity color/////////////////////////////////////
	if(ads_entsel("\n>> Off할 Color를 갖고있는 Entity선택 : ", ename, pt) != RTNORM)	{
		//// Listup color in curent drawing./////////////////////////////////////////

										// ...엔티티 선택 안한경우...  리스트 보여줌.
		InitCurDwgColorList();			// ...현재 도면의 색 목록을 획득.

		Dlg_CSF dlg;				
		dlg.SetColorNum(m_nColNum);		// ..대화상자에 셋 하는건가?
		dlg.SetColorPtr(m_nColArr);
		if(dlg.DoModal() != IDOK) {
			// To do...
			return;
		}
		nSelCol = dlg.GetSelectColor();
		if(nSelCol < 0) return;
	}

	else{								// ...선택한 경우. 엔티티의 정보 획득.
		//// Get entity color to selected entity//////////////////////////////////
		acdbGetObjectId(objId, ename);
		if(acdbOpenObject(pEnt, objId, AcDb::kForRead) != Acad::eOk) {
			ads_printf("\n[ERROR] acdbOpenObject() 오류");
			return;
		}
		nSelCol = pEnt->colorIndex();
		if(nSelCol == 256)	// ByLayer;
			if(!maarx::GetObjectColorByLayer(nSelCol, pEnt->layerId())) {
				pEnt->close();
				return;
			}
		pEnt->close();
	}


	// 3. Erase Same Color Entity ///////////////////////////////////////////////////
	if (acdbCurDwg()->getBlockTable (pBlockTable, AcDb::kForWrite) == Acad::eOk ) {
		if(pBlockTable->getAt(ACDB_MODEL_SPACE, pBlockTableRecord, AcDb::kForRead) != Acad::eOk) {
			pBlockTable->close();
			ads_printf(_T("\n[ERROR] Block Table Record Id 를 얻을 수 없습니다."));	
			return;
		}

		pBlockTable->close();

		//// Entity erase same to selected color/////////////////////////////////
		if(pBlockTableRecord->newIterator(pBlockIter) != Acad::eOk)
		{
			ads_printf(_T("\n[ERROR] Block Table를 Iterate할 수 없습니다."));	
			pBlockTable->close();
			pBlockTableRecord->close();
			return;
		}
		// 블록 테이블을 뒤져 선택한 색의 아뒤를 objIdArr에 추가하고 지움.
		for(; !pBlockIter->done();pBlockIter->step()) {
			if(pBlockIter->getEntity(pEnt, AcDb::kForWrite) != Acad::eOk)
				continue;
			nnCol = pEnt->colorIndex();

			if(nnCol == 256)	// ByLayer;
				if(!maarx::GetObjectColorByLayer(nnCol, pEnt->layerId()))
					continue;			

			if(nSelCol == nnCol) {
				objIdArr.append(pEnt->objectId());
				pEnt->setVisibility(AcDb::kInvisible);   // modified by iknow.
//				pEnt->erase();
			}			
			pEnt->close();
		}

		// 4. Stored unique color///////////////////////////////////////////////
		//... objIdArr를 g_eraseItemList에 더함 ???

//		if(!objIdArr.isEmpty())
//			g_eraseItemList.AddTail(nSelCol, objIdArr);

		delete pBlockIter;
		pBlockTableRecord->close();
		pBlockTable->close();
 	}

	PrintColor();
*/

}


bool maCSF::IsContainColor(int nColor)
{
	for(int i=0; i<m_nColNum; i++)
	{
		if(m_nColArr[i] == nColor)
			return true; 
	}
	return false;
}

void maCSF::PrintColor()
{
	for(int i=0; i<m_nColNum; i++)
	{
		ads_printf(_T("\n[INFO] col%d = [%d]"),i,m_nColArr[i]);	
	}
}

void maCSF::InitCurDwgColorList()
{
	AcDbBlockTable	*pBlockTable = NULL;
	AcDbBlockTableRecord *pBlockTableRecord = NULL;
	AcDbBlockTableRecordIterator *pBlockIter = NULL;
	int nnCol;
	AcDbEntity	*pEnt = NULL;

	if (acdbCurDwg()->getBlockTable(pBlockTable, AcDb::kForWrite) == Acad::eOk)	{
		if(pBlockTable->getAt(ACDB_MODEL_SPACE, pBlockTableRecord, AcDb::kForWrite) != Acad::eOk)
		{
			pBlockTable->close();
			ads_printf(_T("\n[ERROR] Block Table Record Id 를 얻을 수 없습니다."));	
			return;
		}
		pBlockTable->close();
		if(pBlockTableRecord->newIterator(pBlockIter) != Acad::eOk)
		{
			ads_printf(_T("\n[INFO] Interator..."));	
			ads_printf(_T("\n[ERROR] Block Table을 Iterate할 수 없습니다."));	
			pBlockTableRecord->close();
			pBlockTable->close();
			return;
		}

		for(; !pBlockIter->done();pBlockIter->step())
		{
			if(pBlockIter->getEntity(pEnt, AcDb::kForRead) != Acad::eOk)
				continue;

			nnCol = pEnt->colorIndex();
			if(nnCol == 256)	// ByLayer;
				if(!maarx::GetObjectColorByLayer(nnCol, pEnt->layerId()))
					continue;

			if(!IsContainColor(nnCol))
			{
				m_nColArr[m_nColNum++] = nnCol;
			}
			pEnt->close();
		}

		delete pBlockIter;
		pBlockTableRecord->close();
		pBlockTable->close();
	}

}
