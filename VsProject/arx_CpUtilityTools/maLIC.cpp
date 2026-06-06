// maLIC.cpp: implementation of the maLIC class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "maLIC.h"
//#include "maAcEd.h" //blocked by iknow

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

maLIC::maLIC()
{

}

maLIC::~maLIC()
{

}

// 2001-03-06, mania
/* Entity는 ByBlock, ByLayer, ByEntity 이렇게 세가지의 Color를 가질 수 있다.
ByBlock의 경우 Block으로 정의되었을 때 Block이 속한 Layer의 Color로 변경하도록 하는 Option이다.
때문에 Block안에서도 ByBlock, ByLayer, ByEntity 이렇게 세가지 종류의 Entity Color가 존재하게 된다.

만약 Block에 속하지 않은 Entity가 ByBlock의 속성을 갖는다면 7(white)색을 갖게 된다.
이경우 Entity Color를 그냥 추출하면 된다.*/
void maLIC::Run()
{
	if(!InitGetObjectId()) return;


	AcCmColor cmColor;
	int nColor, nTmpColor;
	//// Get Entity Pointer 
	AcDbEntity	*pEnt;
	if(acdbOpenAcDbEntity(pEnt, m_objId, AcDb::kForRead) != Acad::eOk)
	{
		ads_printf(_T("\n[ERROR] ObjectID로부터 Entity Pointer를 알아낼 수 없습니다.")); 
		return;
	}
	nColor = pEnt->colorIndex();	// Entity Color


	/*if(nColor == 0 && ((AcDbObject *) pEnt)->isKindOf(AcDbBlockReference::desc()) )		// Block Reference Color
	{
		//cmColor = pEnt->color();
		//nColor = cmColor.color();
		if(GetBlockRefColor(nTmpColor))
		{
			nColor = nTmpColor;
			ads_printf("\n>>선택한 Entity는 현재 BlockReference상태 입니다.");
		}
		else
		{
			pEnt->close();
			return;
		}
	}*/
	if(nColor == 256 || nColor == 0)	// Layer Reference Color
	{
		/*cmColor = pEnt->color();
		nColor = cmColor.color();*/
		if(GetLayerRefColor(nTmpColor))
		{
			nColor = nTmpColor;
			ads_printf(_T("\n>>선택한 Entity는 현재 LayerReference[ByLayer]상태 입니다.")); 
		}
		else
		{
			pEnt->close();
			return;
		}
	}

	ads_printf(_T("\n>>Entity Color is [%d]"), nColor); 
	pEnt->close();
}

bool maLIC::InitGetObjectId()
{
	if(maarx::selectOneEnt(CString(_T(">>Entity 선택 :")), m_objId)) 
		return true;
	return false;
}


bool maLIC::GetBlockRefColor(int &nCol)
{
	Acad::ErrorStatus es;
	AcDbObject				*pObj, *pRecObj;
	AcDbBlockReference		*pBlockObj;	// block object
	AcDbBlockTable			*pTable ;
	AcDbBlockTableRecord	*pBlockRecord;
	AcCmColor	cmColor;

	if(acdbOpenAcDbObject(pObj, m_objId, AcDb::kForRead) != Acad::eOk)
	{
		ads_printf(_T("\n[ERROR] ObjectID로부터 Entity Pointer를 알아낼 수 없습니다.")); 
		return false;
	}

	if(pObj->isKindOf(AcDbBlockReference::desc()))
		pBlockObj = AcDbBlockReference::cast(pObj);
	else
	{
		pObj->close();
		ads_printf(_T("\n[ERROR] AcDbBlockReference객체가 아닙니다. AEC_*** 객체는 지원하지 않습니다.")); 
		return false;
	}

	if ( (es =acdbCurDwg()->getBlockTable(pTable, AcDb::kForRead)) == Acad::eOk ) {

		/*if ( (es =pTable->getAt (pBlockRef->name(), pBlockRecord, Adesk::kFalse)) != Acad::eOk ) {
			pTable->close();
			return false;
		}*/

		if(acdbOpenAcDbObject(pRecObj, pBlockObj->blockId(), AcDb::kForRead) != Acad::eOk)
		{
			pObj->close();
			pTable->close();
			return false;
		}
		pObj->close();

		if(pRecObj->isKindOf(AcDbBlockTableRecord::desc()))
			pBlockRecord  = AcDbBlockTableRecord::cast(pRecObj);
		else
		{
			pRecObj->close();
			pTable->close();
			return false;
		}

		if(pBlockRecord)
		{
/*			cmColor = pBlockRecord->color();
			nCol = cmColor.colorIndex();*/
		}
		pRecObj->close();
	}
	pTable->close();

	return true;
}

bool maLIC::GetLayerRefColor(int &nCol)
{
	AcDbEntity *pEnt;
	if(acdbOpenObject(pEnt, m_objId, AcDb::kForRead) != Acad::eOk)
	{
		ads_printf(_T("\n[ERROR] Entity Pointer를 얻을 수 없습니다.")); 
		return false;
	}
	
	bool bRet = maarx::GetObjectColorByLayer(nCol, pEnt->layerId());
	pEnt->close();
	return bRet;
}
