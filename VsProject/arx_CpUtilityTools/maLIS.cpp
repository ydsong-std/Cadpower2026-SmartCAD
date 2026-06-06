// maLIS.cpp: implementation of the maLIS class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "maLIS.h"
//#include "maAcEd.h" //blocked by iknow

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

maLIS::maLIS()
{

}

maLIS::~maLIS()
{

}

void maLIS::Run()
{
	AcDbObjectId	objId;
	if(!maarx::selectOneEnt(CString(_T(">>Entity 선택 :")), objId)) 
		return;

	AcDbObject *pObj;
	AcDbText *pTextObj;
	if(acdbOpenObject(pObj, objId, AcDb::kForRead) != Acad::eOk)
	{
		ads_printf(_T("\n[ERROR] ObjectID로부터 Object Pointer를 알아낼 수 없습니다.")); 
		return;
	}

	if(pObj->isKindOf(AcDbText::desc()))
		pTextObj = AcDbText::cast(pObj);
	else
	{
		ads_printf(_T("\n[ERROR] 선택된 Entity가 Text가 아닙니다.")); 
		return;
	}

	AcDbTextStyleTableRecord	*pTextStyleRec;
	if(acdbOpenObject(pTextStyleRec, pTextObj->textStyle(), AcDb::kForRead) != Acad::eOk)
	{
		pObj->close();
		ads_printf(_T("\n[ERROR] Style Record를 받아낼 수 없습니다.")); 
		return;
	}
	pObj->close();

	TCHAR *pChar; 
	pTextStyleRec->getName(pChar);
	ads_printf(_T("\n>>Text Style이름은 [%s]입니다."), pChar); 
	pTextStyleRec->close();
}
