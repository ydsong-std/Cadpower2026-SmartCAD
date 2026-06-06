// maLIT.cpp: implementation of the maLIT class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "maLIT.h"
//#include "maAcEd.h" //blocked by iknow


#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

maLIT::maLIT()
{

}

maLIT::~maLIT()
{

}

void maLIT::Run()
{
	AcDbObjectId	objId;
	if(!maarx::selectOneEnt(CString(_T(">>Entity 선택 :")), objId))  
		return;

	AcDbEntity	*pEnt;

	if(acdbOpenObject(pEnt, objId, AcDb::kForRead) != Acad::eOk)
	{
		ads_printf(_T("\n[ERROR] ObjectID로부터 Entity Pointer를 알아낼 수 없습니다."));  
		return;
	}

	AcDbLinetypeTableRecord	*pLinetypeRec;
	if(acdbOpenObject(pLinetypeRec, pEnt->linetypeId(), AcDb::kForRead) != Acad::eOk)
	{
		pEnt->close();
		ads_printf(_T("\n[ERROR] Linetype Record를 받아낼 수 없습니다."));  
		return;
	}
	pEnt->close();

	TCHAR *pChar;  
	pLinetypeRec->getName(pChar);
	ads_printf(_T("\n>>Entity의 Linetype이름은 [%s]입니다."), pChar);  
	pLinetypeRec->close();

}
