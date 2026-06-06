// maMBI.cpp: implementation of the maMBI class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "resource.h"
//#include "CpMacro.h"
//#include "CVar.h" // added by lado
#include "maMBI.h"


#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

maMBI::maMBI()
{

}

maMBI::~maMBI()
{

}

//static char g_MBI_BlockName[133] = "/0";
static TCHAR g_MBI_BlockName[_MAX_PATH] = {0};
static double	g_MBI_Scale = 1.0;
static double	g_MBI_Rotate = 0.0;
void maMBI::Run()
{
	int nRet;
	//char chBlockName[133] = "/0";
	TCHAR chBlockName[_MAX_PATH] = {0};
	ads_printf(_T("\n>> 다중 블록 삽입 (Multi Block Insert)..."));	

	PrintBlockNames(); // added by lado

	//nRet = ads_getstring(Adesk::kTrue, "\n>> 삽입할 도면 화일 이름 : ", chBlockName);
	// begin-lado
	TCHAR prompt[128];	
	_stprintf(prompt, _T("\n<삽입할 블록 이름>/파일 대화상자(D) <%s>: "), g_MBI_BlockName);	
	nRet = ads_getstring(1, prompt, chBlockName);
	// end-lado
	if(nRet != RTNORM)
	{
		ads_printf(_T("\n[ERROR] 도면 이름을 받지 못했습니다."));	
		return;
	}
	// begin-lado
	else if (_tcsicmp(chBlockName, _T("d"))==0)	
	{
		struct resbuf rb;
		rb.restype = RTSTR;				
		CString strInitPath = acpxLocation() + _T("\\LibNew");	//-- by iknow... 2007.5.4 --// 기본위치 지정..
		nRet = ads_getfiled(_T("삽입할 블록 파일 선택"), strInitPath, _T("dwg"), 18, &rb);	
		if (nRet != RTNORM) return;
		_tcscpy(chBlockName, rb.resval.rstring);	
		free(rb.resval.rstring);
	}
	else if (_tcslen(chBlockName)<1)	
	{
		_tcscpy(chBlockName, g_MBI_BlockName);	
	} // end-lado
//	else sprintf(g_MBI_BlockName, "%s", chBlockName); // blocked by lado

	// begin-lado
	if (_tcslen(chBlockName)<1) return;	
	else {
		TCHAR *pos;	
		pos = _tcsstr(chBlockName, _T(".dwg"));	
		if (pos) *pos = _T('\0');	
		pos = _tcsrchr(chBlockName, _T('\\'));	
		if (pos) _tcscpy(g_MBI_BlockName, pos+1);	
		else _tcscpy(g_MBI_BlockName, chBlockName);	
	} // end-lado
/*
	ads_initget(RSG_NONULL, "End Int Nea MEnd MInt MNea BInsert Quit");
	nRet = ads_getkword(msg, kw);
	if(nRet != RTNORM && nRet != RTNONE)
	{
		ads_printf("\n[ERROR] options선택이 잘못되었습니다.");
		return;
	}
*/
	double dScale = 0.0;
	double dRotate = 0.0;
	ads_point	insPt;
	TCHAR chPrompt[133] = _T("/0");	
	while(1)
	{
		if(acedGetPoint(NULL, _T("\n>> 삽입점 :"), insPt) != RTNORM)	
		{
			ads_printf(_T("\n>> 명령종료"));	
			return;
		}


		_stprintf(chPrompt, _T("\n축척 <%.2f>: "), g_MBI_Scale);	
		nRet = ads_getreal(chPrompt, &dScale);
		if(nRet != RTNORM)
		{
			if(nRet == RTNONE && g_MBI_Scale == 0.0)
			{
				ads_printf(_T("\n>> 명령종료"));	
				return;
			}
		}
		else g_MBI_Scale = dScale;


		_stprintf(chPrompt, _T("\n회전 <%0.2f>: "), g_MBI_Rotate);	
		nRet = acedGetAngle(insPt, chPrompt, &dRotate);
		if(nRet != RTNORM && nRet != RTNONE)
		{
			ads_printf(_T("\n>> 명령종료"));	
			return;
		}
		else if(nRet == RTNONE) dRotate = DTR(g_MBI_Rotate);
		else g_MBI_Rotate = RTD(dRotate);

		set_var_int(_T("CMDECHO"), 0);	
		nRet = ads_command(RTSTR, _T("INSERT"),	
			//RTSTR, g_MBI_BlockName,
			RTSTR, chBlockName, // modified by lado
			RTPOINT, insPt,
			RTREAL, g_MBI_Scale,
			RTREAL, g_MBI_Scale,
			RTREAL, g_MBI_Rotate,
			RTNONE);
		set_var_int(_T("CMDECHO"), 1);	

		    if(nRet != RTNORM)
				return;
	}
}

// made by lado
void maMBI::PrintBlockNames()
{
	ads_printf(_T("\n 현재 도면 내의 block..."));	

	Acad::ErrorStatus es;
	AcDbBlockTable* pTable;
	AcDbBlockTableIterator* pIter;
	AcDbBlockTableRecord* pRecord;

	es = acdbCurDwg()->getBlockTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) return;

	es = pTable->newIterator(pIter);
	if (es != Acad::eOk) { pTable->close(); return; }

	for (; !pIter->done(); pIter->step()) {
		es = pIter->getRecord(pRecord, AcDb::kForRead);
		if (es != Acad::eOk) continue;

		const TCHAR* name;	
		es = pRecord->getName(name);
		if (es != Acad::eOk || name[0] == _T('*')) { pRecord->close(); continue; }	

		ads_printf(_T("\n%s"), name);	

		pRecord->close();
	}

	delete pIter;
	pTable->close();
}
