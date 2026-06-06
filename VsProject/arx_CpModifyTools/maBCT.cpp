// maBCT.cpp: implementation of the maBCT class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "maBCT.h"
#include "maarx.h"


#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

maBCT::maBCT()
{

}

maBCT::~maBCT()
{

}

void maBCT::Run()
{
	long lLen = 0;
	int i=0;
	TCHAR *pChar;	
	CString stBlockName;
	CStringArray stArr;
	ads_name ss;
	struct resbuf *pFilter = NULL;
	AcDbObjectIdArray	idArr;
	AcDbObjectId blockRecId;
	AcDbBlockReference		*pBlockRef;
	AcDbBlockTableRecord	*pBlockRec;

	// init
	m_stArr.RemoveAll();

	pFilter = ads_buildlist(RTDXF0, _T("INSERT"), 100, _T("AcDbBlockReference"), RTNONE);	
	if(ads_ssget(NULL, NULL, NULL, pFilter, ss) != RTNORM)
	{
		ads_relrb(pFilter);
		ads_printf(_T("\n[ERROR] 선택된 Entity가 없습니다."));	
		return;
	}
	ads_relrb(pFilter);


	// 4. break 명령실행
	if(!maarx::enameToObjectIdArray(ss, lLen, idArr))
	{
		ads_ssfree(ss);
		return;
	}
	ads_ssfree(ss);

	//	??? 선택된 블록의 이름을 stArr에 추가
	for(i=0; i<idArr.length(); i++)
	{
		if(acdbOpenObject(pBlockRef, idArr.at(i), AcDb::kForRead) != Acad::eOk)
		{
			return;
		}
		blockRecId = pBlockRef->blockTableRecord();
		//blockRecId = pEnt->blockId();
		pBlockRef->close();

		if(acdbOpenObject(pBlockRec, blockRecId, AcDb::kForRead) != Acad::eOk)
		{
			ads_printf(_T("\n[ERROR] Block Record Object를 열 수 없습니다."));	
			return;
		}
		pBlockRec->getName(pChar);
		stBlockName =  pChar;		// x64...
		stArr.Add(stBlockName);
		acdbFree(pChar);
		pBlockRec->close();
	}

	// ??? stArr 에서 중복되는 블록명을 제거, 블록 카운팅 증가.
	for(i=0; i<stArr.GetSize(); i++)
	{
		if(IsContaining(stArr.GetAt(i)))
		{
			Increment(stArr.GetAt(i));
		}
		else
		{
			if((m_stArr.GetSize() == 0))
			{
				m_stArr.Add(stArr.GetAt(i));
				m_nArr[0] = 1;
			}
			else
			{
				m_nArr[m_stArr.GetSize()] = 1;
				m_stArr.Add(stArr.GetAt(i));
			}
		}
	}

	PrintBlockName();
}

bool maBCT::IsContaining(const CString &st)
{
	for(int i=0; i<m_stArr.GetSize(); i++)
	{
		if(m_stArr.GetAt(i).Compare(st) == 0)
		{
			return true;
		}
	}
	return false;
}

void maBCT::Increment(const CString &st)
{
	for(int i=0; i<m_stArr.GetSize(); i++)
	{
		if(m_stArr.GetAt(i).Compare(st) == 0)
		{
			m_nArr[i] += 1;
			return;
		}
	}
}

void maBCT::PrintBlockName()
{
//-- by iknow... 2003.12.03 --//
	ads_printf(_T("\n>> 선택된 객체중 Block 사용 갯수는"));	
//	ads_printf("\n>> 현재 작업 도면의 Block사용 갯수는");
	for(int i=0; i<m_stArr.GetSize(); i++)
	{
		ads_printf(_T("\n>> [%s]--> [%d]개"), m_stArr.GetAt(i), m_nArr[i]);	
	}
	ads_printf(_T("-- 입니다."));	
}
