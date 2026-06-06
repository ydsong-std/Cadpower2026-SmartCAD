// TJMFunc.cpp: implementation of the TJMFunc class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "TJMFunc.h"
#include "TJMDialog.h"
#include "TextFunc.h"



#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

TCHAR TJMFunc::m_szInput[10] = _T("\0"); 

TJMFunc::TJMFunc()
{

}

TJMFunc::~TJMFunc()
{

}

int TJMFunc::GetInuputCallBack(TCHAR* kword) 
{
	if (m_szInput==NULL)
		return RTERROR;
	_tcscpy(kword, m_szInput); 
	memset(m_szInput, _T('\0'), sizeof(TCHAR)); 
	return RTNORM;
}

struct resbuf* TJMFunc::SSGetKwordCallBack(const TCHAR *kword) 
{
	_tcscpy(m_szInput, kword); 
	return (acutBuildList(RTSHORT, -1, RTNONE));
}

void TJMFunc::UpdateProfile(BOOL bGet)
{
	CString file = acpxDataLocation(8) + _T("\\") + FUNC_INI_FILE;	 
	CIni ini(file, _T("TJM"), FALSE); 
	ini.SER_GETD(bGet, m_nAlign, 3);
}

void TJMFunc::go()
{
	ads_printf(_T("\n>> 문자 정렬...")); 

	if(!CheckFunction())	return;

	UpdateProfile(TRUE);

	CAcModuleResourceOverride over;
	TJMDialog dlg;

	static BOOL bFirst = TRUE;
	if (bFirst) {
		dlg.m_nAlign = m_nAlign;
		int nRet = dlg.DoModal();
		if (nRet!=IDOK)		return;			
		m_nAlign = dlg.m_nAlign;
		bFirst = FALSE;
	}

	BOOL bLoop = TRUE;
	while (bLoop) {
		switch (m_nFunc) {
		case 0:		bLoop = FuncTextAli();	break;
//		case 1:		bLoop = FuncTextPos();	break;
//		case 2:		bLoop = FuncTextRect();	break;
		default:	bLoop = FuncTextAli();
		}
		dlg.m_nAlign = m_nAlign;
		if (bLoop && dlg.DoModal()!=IDOK)	break;
		m_nAlign = dlg.m_nAlign;
	}

	UpdateProfile(FALSE);
}

BOOL TJMFunc::FuncTextAli()
{
	ads_name ssname;
	int status;
	struct resbuf *filter;
	filter = ads_buildlist(RTDXF0, _T("TEXT"), NULL); 
	if (!filter) {
		ads_fail(_T(" 필터 초기화 실패...\n")); 
		return FALSE;
	}
	
	resbuf* (*oldFunc) (const TCHAR*);  
	ads_ssSetKwordCallbackPtr(oldFunc); 
	ads_ssSetKwordCallbackPtr(&SSGetKwordCallBack);	

	TCHAR kwd[10]; 
	TCHAR kwordlist[] = { _T("Dialog _ Dialog") };
	TCHAR* prompts[2]={_T("\n정렬할 문자 선택 또는 [대화상자(D)] : "),_T("\n제외할 문자 선택 또는 [대화상자(D)] : ")}; 
	status = ads_ssget(_T("_:K:$"), prompts, kwordlist, filter, ssname); 
	ads_relrb(filter);
	
	ads_ssSetKwordCallbackPtr(oldFunc);

	switch (status) {
	case RTNORM:		
		status = GetInuputCallBack(kwd);
		if (status==RTNORM && !_tcsicmp(kwd, _T("Dialog"))) {	 
			if (!ads_name_nil(ssname)) ads_ssfree(ssname);
			return TRUE;
		}			
		break;
	case RTCAN:		return FALSE;
//-- by iknow... 2005.12.7 --//  스페이스 및 엔터로 대화상자 표시 하도록 수정.
	default:
		if (!ads_name_nil(ssname)) ads_ssfree(ssname);
		status = GetInuputCallBack(kwd);
		if (status!=RTNORM)	return FALSE;
		if (_tcslen(kwd)==0||!_tcsicmp(kwd, _T("Dialog")))	return TRUE; 
		return FALSE;
	//case RTNONE:	return TRUE;	
	//default:
	//	if (!ads_name_nil(ssname)) ads_ssfree(ssname);
	//	status = GetInuputCallBack(kwd);
	//	if (status==RTNORM && !strcmpi(kwd, "Dialog"))	
	//		return TRUE;
	//	return FALSE;
//
	}

	long count;
	ads_name ename;
	ads_sslength(ssname, (Adesk::Int32*)&count);
	for(int i=0; i<count; i++) {
		ads_ssname(ssname, i, ename);		
		AcDbObjectId eId;
		if (acdbGetObjectId(eId, ename)!=Acad::eOk)	continue;
		AcDbObject* pObj = NULL;
		if (acdbOpenObject(pObj, eId, AcDb::kForWrite)!=Acad::eOk)	continue;
		AcDbText *pText = AcDbText::cast(pObj);
		if(!pText) {
			pObj->close();
			continue;
		}
//	Extents 2점. 추출..
		AcDbExtents extOld;
        pText->getGeomExtents(extOld);
		AcGePoint3d pMax = extOld.maxPoint();
		AcGePoint3d pMin = extOld.minPoint();

		AcGeVector3d vec(pMax-pMin);
		AcGeVector3d vecX = vec.orthoProject(AcGeVector3d(0,1,0))/2;
		AcGeVector3d vecY = vec.orthoProject(AcGeVector3d(1,0,0))/2;

		switch(m_nAlign) {
//	옵션정렬..
		case 0:
			pText->setHorizontalMode(AcDb::kTextAlign);
			pText->setVerticalMode(AcDb::kTextBase);
			pText->setPosition(pMin);
			pText->setAlignmentPoint(AcGePoint3d(pMin+vecX*2));
			break;
		case 1:
			pText->setHorizontalMode(AcDb::kTextMid);
			pText->setVerticalMode(AcDb::kTextBase);
			pText->setPosition(pMin);
			pText->setAlignmentPoint(AcGePoint3d(pMin+vecX+vecY));
			break;
		case 2:
			pText->setHorizontalMode(AcDb::kTextFit);
			pText->setVerticalMode(AcDb::kTextBase);
			pText->setPosition(pMin);
			pText->setAlignmentPoint(AcGePoint3d(pMin+vecX*2));
			break;
//	수평 정렬...
		case 3:
			pText->setHorizontalMode(AcDb::kTextLeft);
			pText->setVerticalMode(AcDb::kTextBase);
			pText->setPosition(pMin);
			pText->setAlignmentPoint(AcGePoint3d(0,0,0));
			break;
		case 4:
			pText->setHorizontalMode(AcDb::kTextCenter);
			pText->setVerticalMode(AcDb::kTextBase);
			pText->setPosition(pMin);
			pText->setAlignmentPoint(pMin+vecX);
			break;
		case 5:
			pText->setHorizontalMode(AcDb::kTextRight);
			pText->setVerticalMode(AcDb::kTextBase);
			pText->setPosition(pMin);
			pText->setAlignmentPoint(pMin+vecX*2);
			break;
//	수평수직.1
		case 6:
			pText->setHorizontalMode(AcDb::kTextLeft);
			pText->setVerticalMode(AcDb::kTextTop);
			pText->setPosition(pMin);
			pText->setAlignmentPoint(AcGePoint3d(pMin+vecY*2));
			break;
		case 7:
			pText->setHorizontalMode(AcDb::kTextCenter);
			pText->setVerticalMode(AcDb::kTextTop);
			pText->setPosition(pMin);
			pText->setAlignmentPoint(AcGePoint3d(pMin+vecX+vecY*2));
			break;
		case 8:
			pText->setHorizontalMode(AcDb::kTextRight);
			pText->setVerticalMode(AcDb::kTextTop);
			pText->setPosition(pMin);
			pText->setAlignmentPoint(AcGePoint3d(pMin+vecX*2+vecY*2));
			break;
//	수평수직.2
		case 9:
			pText->setHorizontalMode(AcDb::kTextLeft);
			pText->setVerticalMode(AcDb::kTextVertMid);
			pText->setPosition(pMin);
			pText->setAlignmentPoint(AcGePoint3d(pMin+vecY));
			break;
		case 10:
			pText->setHorizontalMode(AcDb::kTextCenter);	
			pText->setVerticalMode(AcDb::kTextVertMid);
			pText->setPosition(pMin);
			pText->setAlignmentPoint(AcGePoint3d(pMin+vecX+vecY));
			break;
		case 11:
			pText->setHorizontalMode(AcDb::kTextRight);	
			pText->setVerticalMode(AcDb::kTextVertMid);
			pText->setPosition(pMin);
			pText->setAlignmentPoint(AcGePoint3d(pMin+vecX*2+vecY));
			break;
//	수평수직.3
		case 12:
			pText->setHorizontalMode(AcDb::kTextLeft);
			pText->setVerticalMode(AcDb::kTextBottom);
			pText->setPosition(pMin);
			pText->setAlignmentPoint(AcGePoint3d(pMin));
			break;
		case 13:
			pText->setHorizontalMode(AcDb::kTextCenter);
			pText->setVerticalMode(AcDb::kTextBottom);
			pText->setPosition(pMin);
			pText->setAlignmentPoint(AcGePoint3d(pMin+vecX));
			break;
		case 14:
			pText->setHorizontalMode(AcDb::kTextRight);
			pText->setVerticalMode(AcDb::kTextBottom);
			pText->setPosition(pMin);
			pText->setAlignmentPoint(AcGePoint3d(pMin+vecX*2));
			break;
		}
		pText->close();

//		정렬점에의해 차이 나는 위치 보정..
		if (acdbOpenObject(pObj, eId, AcDb::kForWrite)!=Acad::eOk)	continue;
		pText = AcDbText::cast(pObj);
		if(pText) 
		{
			AcDbExtents extNew;
			pText->getGeomExtents(extNew);
			AcGeVector3d trans(extOld.minPoint()-extNew.minPoint());			
			pText->transformBy(AcGeMatrix3d::translation(trans));
		}
		pObj->close();

	}
	if (!ads_name_nil(ssname)) ads_ssfree(ssname);
	return FALSE;
}

BOOL TJMFunc::FuncTextPos()
{
	AfxMessageBox(_T("Pos")); 
	return FALSE;
}

BOOL TJMFunc::FuncTextRect()
{
	AfxMessageBox(_T("Rect")); 
	return FALSE;
}


