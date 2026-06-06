// maLMC.cpp: implementation of the maLMC class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "resource.h"
#include "maLMC.h"
#include "dbsymtb.h"
#include "migrtion.h"
#include "maarx.h"
#include "ImportFunc.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//extern "C" int CallLayerDlg(AcDbDatabase *pDB, const char *curlayer, CStringList &lstLayer);
//extern "C" BOOL CallSelLayerDlg(AcDbDatabase *pDB, char *curlayer, char *layer);
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

maLMC::maLMC()
{

}

maLMC::~maLMC()
{

}

void maLMC::Run()
{
	ads_point	pt;
	ads_name	ename;
	CString		stSelLayer;
	CString		stLayer;
    TCHAR		opt[128];	
	AcDbEntity				*pEnt = NULL;
	AcDbObjectId			objId;
	AcDbBlockTable			*pBlockTable = NULL;
	AcDbBlockTableRecord	*pBlockRecord = NULL;
	AcDbBlockTableRecordIterator	*pRecordIter = NULL;

	ads_printf(_T("\n>> Layer Modify Copy..."));	
	ads_initget(NULL, _T("Dialog"));	
	int nRet = EntSel(_T("\n>> 복사할 레이어의 Entity선택 또는 [Dialog]: "), ename, pt);	
	if(nRet == RTKWORD || nRet == RTERROR){
		if(ads_getinput(opt) == RTCAN) return;
		if (nRet == RTERROR) _tcscpy(opt, _T("Dialog"));	

		if ((_tcscmp(opt, _T("Dialog")) == 0)) {	
			//bOpt = Adesk::kTrue;
			TCHAR sellay[255];	
			CStringList stSelLayList;
			//CallLayerDlg(acdbCurDwg(), curlay, stSelLayList);	// Dll call (SelLayer)
			CallSelLayerDlg(acdbCurDwg(), NULL, sellay);	// Dll call (SelLayer)
			if(_tcslen(sellay) <= 0) return;	
			stSelLayer =  sellay;		// x64...
		}
	}
	else if(nRet == RTNORM){
		// Get Layer Name.
		if(acdbGetObjectId(objId, ename) != Acad::eOk){
			ads_printf(_T("\n[ERROR] ename to ObjectId 오류"));	
			ads_ssfree(ename);
			return;
		}
		ads_ssfree(ename);
		if(acdbOpenObject(pEnt, objId, AcDb::kForRead) != Acad::eOk){
			ads_printf(_T("\n[ERROR] acdbOpenObject 오류"));	
			return;
		}
		stSelLayer =  pEnt->layer();		// x64...
		pEnt->close();
	}
	else{
		ads_printf(_T("\n[ERROR] Entity를 선택되지 않았습니다."));	
		return;
	}


	if(acdbCurDwg()->getBlockTable(pBlockTable, AcDb::kForWrite) != Acad::eOk){
		ads_printf(_T("\n[ERROR] Block Table 획득 오류"));	
		return;
	}
	if(pBlockTable->getAt(ACDB_MODEL_SPACE, pBlockRecord, AcDb::kForWrite) != Acad::eOk){
		pBlockTable->close();
		ads_printf(_T("\n[ERROR] Table Record 획득 오류"));	
		return;
	}
	pBlockTable->close();
	delete pRecordIter;
	pBlockRecord->close();

	ads_name ss;
	//struct resbuf *pFilter = ads_buildlist(-4, "<NOT", 8, stSelLayer, -4, "NOT>", RTNONE);
	struct resbuf *pFilter = ads_buildlist(8, stSelLayer, RTNONE);

	if(ads_ssget(_T("X"), NULL, NULL, pFilter, ss) != RTNORM){	
		ads_printf(_T("\n[ERROR] 선택된 Entity가 없습니다."));	
		ads_relrb(pFilter);
		return;
	}
	ads_relrb(pFilter);

	Adesk::Int32 sslen=-1; 
	if(ads_sslength(ss, &sslen) != RTNORM){
		ads_ssfree(ss);
		return;
	}

	maarx::set_var_int(_T("CMDECHO"), 0);	
	ads_command(RTSTR,	_T("COPY"),	
				RTPICKS, ss,
				RTSTR, _T(""),	
/*				RTPOINT, sp,
				RTPOINT, ep, RTNONE);*/
				RTSTR, PAUSE, RTNONE);

	ads_ssfree(ss);
	maarx::set_var_int(_T("CMDECHO"), 1);	
}
