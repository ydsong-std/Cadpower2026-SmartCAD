// maCSN.cpp: implementation of the maCSN class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "maCSN.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

#include "maEraseObjItem.h"
#include "resource.h"
#include "Dlg_CSN.h"



//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

maCSN::maCSN()
{

}

maCSN::~maCSN()
{

}

void maCSN::Run()
{
//	modified by iknow.......  for MDI
//	CObList	*pList = &g_eraseItemList;
//	POSITION pos1, pos = pList->GetHeadPosition();
//	AcDbEntity		*pEnt;
	ads_printf(_T("\n>> 색상 선택하여 켜기 (Color Select On)..."));	

	AcDbObjectId	objId;
	Dlg_CSN dlg;
	dlg.m_pList.InitObjectList(AcDb::kInvisible);
	if(dlg.m_pList.IsEmpty())		//	modified by iknow
//	if(pList->IsEmpty())
	{
		ads_printf(_T("\n[INFO] 꺼진 Color Item이 존재하지 않습니다."));	
		return;
	}
//	if(!pos) return;

	CAcModuleResourceOverride thisResource;
	dlg.DoModal();
/*
	if(dlg.DoModal() == IDOK)
	{
		pos = dlg.GetSelectPos();						// ...대화상자에서 선택된 위치로..
		if(pos != NULL)
		{
//			pos1 = pos;
//			pItem = (maEraseObjItem *) pList->GetNext(pos);
			pItem = (maEraseObjItem *) pList.GetNext(pos);
			ASSERT(pItem);
			for(int i=0; i<pItem->m_eraseObjIdArr.length(); i++)
			{
				objId = (AcDbObjectId) pItem->m_eraseObjIdArr.at(i);
				if(acdbOpenObject(pEnt, objId, AcDb::kForWrite, true) != Acad::eOk)
				{
					ads_printf("\n[ERROR] acdbOpenObject 오류");
					return;
				}
				pEnt->setVisibility(AcDb::kVisible); // modified by iknow.
//				pEnt->erase(false);
				pEnt->close();
			}
//			pList->RemoveAt(pos1);
			pList.RemoveAt(pos1);
		}
	}
*/

}

