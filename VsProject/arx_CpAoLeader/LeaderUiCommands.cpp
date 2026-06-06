//
// ObjectARX defined commands, created by  [5/27/2002], , 

#include "StdAfx.h"
//#include "IsActiveCmd.h"
//#include "swlock.h"



//CpAoLeaderDlg _Dlg;
static double gTmpDist = 200.0; // 화살 간격 백업.
//int	osmode_Val = 163;


//-----------------------------------------------------------------------------
bool CheckFunction()
{
	if (!LOCK_OK()) {
		ads_printf(_T("\n<*ERROR*> 캐드파워 권한 정보가 없습니다.")); 
		return false;
	}
	CString DwgName;
	if (isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName); 
		return true;
	}
	return true;
}

void LeaderDraw2()
{
	if (!CheckFunction())	return;

	CAcModuleResourceOverride thisResource;

	CpAoLeaderDlg _Dlg;
	_Dlg.setLeaderId(AcDbObjectId::kNull);
	if (_Dlg.DoModal()!=IDOK)
		return;
	
//-- by iknow... 2006.9.6 --//
	AcGePoint3d	spt;
	if (RTNORM != GetPoint(NULL, _T("\n Start point: "), asDblArray( spt ))) 
		return;
	//struct resbuf rbFrom, rbTo;
	//rbFrom.restype = RTSHORT;
	//rbFrom.resval.rint = 1; // from UCS
	//rbTo.restype = RTSHORT;
	//rbTo.resval.rint = 0; // to WCS
	//acedTrans( asDblArray( spt ), &rbFrom, &rbTo, Adesk::kFalse, asDblArray( spt ));
//

	AcDbObjectId ledId;
	LeaderJig* pJig = NewLeaderJig(_Dlg.m_ldrType);
	if (pJig)
	{
		kLeaderType type = (kLeaderType)_Dlg.m_ldrType;

		// 스플라인 지그 업데이트 에서 문제...
		// 임시로 스플라인 막음.
		if (TypeSpline==type)	type=TypeNormal;

		pJig->setPtPos(spt);	
		pJig->setLeaderType(type);
		pJig->setAnnot(_Dlg.m_Annot);
		pJig->setLayer(_Dlg.m_layer);
		pJig->setDimStyleId(_Dlg.m_DimstyleCmbo.getCurSelId());
		ledId = pJig->doIt();
		delete pJig;
		
		if(ledId!=AcDbObjectId::kNull && type!=TypeSpline)
			LeaderArrowAdd(ledId);
	}		
}


//-----------------------------------------------------------------------------
void LeaderEdit()
{
	if (!CheckFunction())	return;

	AcDbObjectIdArray idArray;

	//-- by iknow... 2007.5.3 --//
	AcRxClass* pDesc[] = { CpAoLeader::desc(),
						   NULL };
	Acad::ErrorStatus es = GetEntitySelection(idArray, pDesc);
	if(es != Acad::eOk)
		return;
	LeaderEdit(idArray[0]);
}

void LeaderEdit(AcDbObjectId ledId)
{
	CAcModuleResourceOverride thisResource;
	CpAoLeaderDlg _Dlg;
	_Dlg.setLeaderId(ledId);
	if (_Dlg.DoModal()==IDOK)
	{
		CpAoLeader* pLed;
		if(acdbOpenObject(pLed, ledId, AcDb::kForWrite)==Acad::eOk)
		{
			AcDbObjectId dimId;
			dimId = nameToSymbolId(AcDbDimStyleTableRecord::desc(), _Dlg.m_dimstyle);
			pLed->setDimensionStyle(dimId);
			pLed->setLdrType(_Dlg.m_ldrType);
			pLed->setAnnotation(_Dlg.m_Annot);
			pLed->close();
		}
	}
	_Dlg.setLeaderId(AcDbObjectId::kNull);
}

//-----------------------------------------------------------------------------
void LeaderArrowMod()
{
	if (!CheckFunction())	return;
	
	AcDbObjectIdArray idArray;

	//-- by iknow... 2007.5.3 --//
	AcRxClass* pDesc[] = { CpAoLeader::desc(),
						   NULL };
	Acad::ErrorStatus es = GetEntitySelection(idArray, pDesc);
	if(es != Acad::eOk)
		return;
	LeaderArrowMod(idArray[0]);
}

void LeaderArrowMod(AcDbObjectId ledId)
{
	CpAoLeader* pLed;
	if (acdbOpenObject(pLed, ledId, AcDb::kForWrite) != Acad::eOk) {
		acutPrintf(_T("\n\n <*ERROR*>객체를 열수 없습니다!\n")); 
		return;
	}
	Adesk::UInt8 type = pLed->ldrType();
	AcGePoint3d pos = pLed->ptPos();
	AcGeVector3d Dir1 = pLed->vtDir1();
	pLed->close();

	if (type==TypeSpline) {
		AfxMessageBox(_T("이 지시선 유형은 화살을 추가 및 삭제할 수 없습니다!        "));  
		return;
	}

	int stat;	
	TCHAR kwd[20]; 
	ads_initget(0, _T("A D")); 
	stat = acedGetKword(_T("\n <화살추가(A)>/화살삭제(D) : "), kwd); 
	if (stat==RTCAN || stat==RTERROR)	return;
	if (stat==RTNONE)		kwd[0] = _T('A'); 
	if (_tcsicmp(kwd, _T("A"))==0) 
		LeaderArrowAdd(ledId);
	else if(_tcsicmp(kwd, _T("D"))==0) 
		LeaderArrowRem(ledId);
}

void LeaderArrowAdd()
{
	if (!CheckFunction())	return;
	
	AcDbObjectIdArray idArray;
	//-- by iknow... 2007.5.3 --//
	AcRxClass* pDesc[] = { CpAoLeader::desc(),
						   NULL };
	Acad::ErrorStatus es = GetEntitySelection(idArray, pDesc);
	if(es != Acad::eOk)
		return;
	LeaderArrowAdd(idArray[0]);
}

void LeaderArrowAdd(AcDbObjectId ledId)	//-- by iknow... 2003.06.24 --//
{
	CpAoLeader* pLed;
	if (acdbOpenObject(pLed, ledId, AcDb::kForWrite) != Acad::eOk) {
		acutPrintf(_T("\n\n <*ERROR*>객체를 열수 없습니다!\n")); 
		return;
	}
	Adesk::UInt8 type = pLed->ldrType();
	AcGePoint3d pos = pLed->ptPos();
	AcGeVector3d Dir1 = pLed->vtDir1();
	pLed->close();

	if (type==TypeSpline) {
		AfxMessageBox(_T("이 지시선 유형은 화살을 추가할 수 없습니다!        "));  
		return;
	}
	int stat;
	TCHAR keyWord[128];  
	AcGePoint3d spt, bpt, npt;
	spt = bpt = pos; // 해당 지시선의 시작점 저장.
	while(1) {
		acedInitGet(RSG_OTHER, NULL);
		CString prompt;
		prompt.Format(_T("\n 추가할 화살 삽입점 지정, 또는 이전점에서의 거리<%f> : "), gTmpDist);   
		stat = GetPoint(asDblArray(bpt), (LPCTSTR)prompt, asDblArray(npt)); 

		switch (stat) {
		case RTCAN	: return;	break;

		case RTKWORD:
			acedGetInput(keyWord);
			gTmpDist = _tstof(keyWord); 
		case RTNONE	:
			npt = AcGePoint3d(bpt + Dir1.normalize() * gTmpDist);
		case RTNORM	:
			if (!addArrow(ledId, npt)) {
				acutPrintf(_T("\n\n <*ERROR*>적합하지 않은 삽입점 입니다!\n")); 
			} else {
				acutPrintf(_T("\n 화살이 추가되었습니다!")); 
				gTmpDist = bpt.distanceTo(npt);
				prompt.Format(_T("\n 추가할 화살 삽입점 지정, 또는 이전점에서의 거리<%f> : "), gTmpDist); 
				bpt = npt;
			}
			break;

		default		: return;	break;
		}
	}
}
//-----------------------------------------------------------------------------
void LeaderArrowRem()
{
	if (!CheckFunction())	return;

	AcDbObjectIdArray idArray;

	//-- by iknow... 2007.5.3 --//
	AcRxClass* pDesc[] = { CpAoLeader::desc(),
						   NULL };
	Acad::ErrorStatus es = GetEntitySelection(idArray, pDesc);
	if(es != Acad::eOk)
		return;
	LeaderArrowRem(idArray[0]);
}

void LeaderArrowRem(AcDbObjectId ledId)	//-- by iknow... 2003.06.24 --//
{
	CpAoLeader* pLed;
	if (acdbOpenObject(pLed, ledId, AcDb::kForWrite) != Acad::eOk) {
		acutPrintf(_T("\n\n <*ERROR*>객체를 열수 없습니다!\n")); 
		return;
	}
	Adesk::UInt8 type = pLed->ldrType();
	pLed->close();
	if (type==TypeSpline) {
		AfxMessageBox(_T("이 지시선 유형은 화살을 추가, 삭제할 수 없습니다!        "));	  
		return;
	}

	AcGePoint3d npt;
	TCHAR keyWord[128]; 
	int stat;
	while(1) {
		acedInitGet(RSG_OTHER, _T("All")); 
		CString prompt = _T("\n 삭제할 화살 지정 ,또는 추가된 화살 모두삭제[A]  : "); 
		stat = GetPoint(NULL, (LPCTSTR)prompt, asDblArray(npt));
		switch (stat) {
		case RTCAN	: return;	break;
		case RTNONE	:
			acutPrintf(_T("\n\n <*ERROR*>입력된 지점은 바르지 않습니다!\n")); 
			break;

		case RTKWORD:
			acedGetInput(keyWord);
			if (_tcsicmp(keyWord, _T("All"))) break;  
			else if(removeArrowArray(ledId)) {
				//flush.....
				acutPrintf(_T("\n 추가된 화살이 모두 삭제 되었습니다!"));  
				return;
			}
			break;

		case RTNORM	:
			if (!removeArrow(ledId, npt))
				acutPrintf(_T("\n\n <*ERROR*>입력된 지점은 바르지 않습니다!\n")); 
			else
				acutPrintf(_T("\n 화살이 삭제되었습니다!")); 
			break;

		default		: return;	break;
		}
	}
}
//-----------------------------------------------------------------------------
bool addArrow(AcDbObjectId ledId, AcGePoint3d pnt)
{
	CpAoLeader* pLed;
	if (acdbOpenObject(pLed, ledId, AcDb::kForWrite) != Acad::eOk)
		return false;
	if (pLed->addArrow(pnt) == -1) {
		pLed->close();
		return false;
	}
	pLed->close();
	return true;
}
bool removeArrow(AcDbObjectId ledId, AcGePoint3d pnt)
{
	bool ok;
	CpAoLeader* pLed;
	if (acdbOpenObject(pLed, ledId, AcDb::kForWrite) != Acad::eOk)
		return false;
	ok = pLed->removeArrow(pnt);
	pLed->close();
	return ok;
}
bool removeArrowArray(AcDbObjectId ledId)
{
	CpAoLeader* pLed;
	if (acdbOpenObject(pLed, ledId, AcDb::kForWrite) != Acad::eOk)
		return false;
	pLed->removeArrowArray();
	pLed->recordGraphicsModified();	// to update display
	pLed->close();
	return true;
}
