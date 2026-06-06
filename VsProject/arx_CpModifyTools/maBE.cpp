// maBE.cpp: implementation of the maBE class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "maBE.h"
#include "maarx.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

maBE::maBE()
{

}

maBE::~maBE()
{

}

void maBE::Run()
{
	struct resbuf *pFilter = NULL;
	ads_name ss;
	pFilter = ads_buildlist(RTDXF0, _T("INSERT"), 100, _T("AcDbBlockReference"), RTNONE);	
	if(ads_ssget(NULL, NULL, NULL, pFilter, ss) != RTNORM)
	{
		ads_relrb(pFilter);
		ads_printf(_T("\n[ERROR] 선택된 Entity가 없습니다."));	
		return;
	}
	ads_relrb(pFilter);


	long lLen = 0;
	AcDbObjectIdArray	idArr;
	AcDbEntity	*pEnt;
	if(!maarx::enameToObjectIdArray(ss, lLen, idArr))
	{
		ads_ssfree(ss);
		return;
	}
	ads_ssfree(ss);


	//-- by iknow... 2005.11.18 --//	선택된 블록만 지워지는 문제..
	//	선택된 블록참조 -> 블록 테이블 레코드 ID array.. -> 해당 모든 블록 참조 구하기..
	//				blockTableRecord			getBlockReferenceIds  
	AcDbObjectIdArray RecIdArray;
	for(int i=0;i<idArr.length();i++)
	{
		AcDbBlockReference *pRef = NULL;
		if(acdbOpenObject(pRef, idArr.at(i), AcDb::kForRead)==Acad::eOk)
		{
			AcDbObjectId idRec = pRef->blockTableRecord();
			if (!RecIdArray.contains(idRec))
				RecIdArray.append(idRec);
		}
		pRef->close();
	}

	AcDbObjectIdArray RefIdArray;
	for(int i=0;i<RecIdArray.length();i++)
	{
		AcDbBlockTableRecord *pRec = NULL;
		if(acdbOpenObject(pRec, RecIdArray.at(i), AcDb::kForRead)==Acad::eOk)
		{
			AcDbObjectIdArray idArr;
			if (pRec->getBlockReferenceIds(idArr)==Acad::eOk)
				RefIdArray.append(idArr);
		}
		pRec->close();
	}

	for(int i=0; i<RefIdArray.length(); i++)
	{
		if(acdbOpenObject(pEnt, RefIdArray.at(i), AcDb::kForWrite)==Acad::eOk)
			pEnt->erase();
		pEnt->close();
	}
	ads_printf(_T("\n총%d개의 블록(%d개 정의)이 삭제 되었습니다!"), RefIdArray.length(), RecIdArray.length());	
}

