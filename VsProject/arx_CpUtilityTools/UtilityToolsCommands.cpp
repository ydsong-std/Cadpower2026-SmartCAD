//
// ObjectARX defined commands

#include "StdAfx.h"
//#include "swLock.h"
#include "resource.h"
#include "ApertureDlg.h"
#include "SnapUCSDlg.h"
#include "ImportFunc.h"		//-- by iknow... 2003.10.02 --//

//added by iknow... from CpMaBaseFunc.
#include "maLIB.h"
#include "maLIC.h"
#include "maLIE.h"
#include "maLIS.h"
#include "maLIT.h"
#include "maLIU.h"

#include "OsnapSetDlg.h"

void TwoPt(int result);
void Entity(int result);
void Reset(int result);

bool CheckFunction()
{
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return false;
	}	

	CString DwgName;
	if (isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName);  
		return false;
	}
	return true;
}

//-- by iknow... 2003.10.02 --//
void AboutCP(void)	
{
	CallAboutCP();
}


//////////////////////////////////////////////////////////////////////////
//-- by iknow... 2005.10.6 --//
// HCH 2006 추가 기능. explode 후 블록의 레이어로 변경기능.
Acad::ErrorStatus postToDatabase(AcDbVoidPtrArray eSet, AcDbObjectId layerId)
{
	Acad::ErrorStatus es;
	AcDbBlockTable *pBtbl;
	AcDbBlockTableRecord *pBtblr;
	es = acdbHostApplicationServices()->workingDatabase()->getSymbolTable(pBtbl, AcDb::kForRead);
	if (es != Acad::eOk)	return es;

	es = pBtbl->getAt(ACDB_MODEL_SPACE, pBtblr, AcDb::kForWrite);
	pBtbl->close();
	if (es != Acad::eOk)	return es;

	for(int i=0; i < eSet.length(); i++)
	{
		AcDbObjectId ObjId;
		AcDbEntity *pNewEnt = AcDbEntity::cast((AcRxObject*)eSet[i]);
		pNewEnt->setLayer(layerId);
		es = pBtblr->appendAcDbEntity(ObjId, pNewEnt);
		if (es != Acad::eOk)	continue;
		es = pNewEnt->close();
	}
	return pBtblr->close();
}

void ExplodeByLayer()	
{
	ads_printf(_T("\n>> 블록 레이어로 분해하기.."));  

	if (!CheckFunction()) return;

	ads_name ss;
	if (acedSSGet(NULL, NULL, NULL, NULL, ss) != RTNORM)	return;

	long i=0;
	acedSSLength(ss, (Adesk::Int32*)&i);
	for (int j=0;j<i;j++)
	{
		ads_name eName;
		if(acedSSName(ss, j, eName) != RTNORM)
		{
			acedSSFree(ss);
			return;
		}
		AcDbObjectId objId;
		acdbGetObjectId(objId, eName);
		AcDbEntity* pEnt;
		acdbOpenAcDbEntity(pEnt, objId, AcDb::kForWrite);
		AcDbVoidPtrArray eSet;
		AcDbObjectId layerId = pEnt->layerId();
		Acad::ErrorStatus es = pEnt->explode(eSet);
		if (es==Acad::eOk)
		{
			pEnt->close();
			acdbEntDel(eName);
			es = postToDatabase(eSet, layerId);
			if (es != Acad::eOk)
			{
				acutPrintf(_T("\n엔티티 추가 실패!!!"));  
				acedSSFree(ss);
				return;
			}
		}
		else //self
			pEnt->close();
	}	
	acedSSFree(ss);
}

//////////////////////////////////////////////////////////////////////////

// This is command 'APERTURE_PICKBOX'
void AperturePickbox()
{
	// TODO: Implement the command
	ads_printf(_T("\nAperture & Pick Box"));  

	//-- by iknow... 2005.7.6 --//
	if (!CheckFunction()) return;

	CAcModuleResourceOverride temporaryResourceOverride;

	CApertureDlg dlg(CWnd::FromHandle(adsw_acadMainWnd()));
	dlg.DoModal();
	return;
}

// This is command 'SNAP_UCS_MODE'
void SnapUCSMode()
{
	// TODO: Implement the command
	ads_printf(_T("\nSnap UCS Mode"));  

	//-- by iknow... 2005.7.6 --//
	if (!CheckFunction()) return;

	CAcModuleResourceOverride temporaryResourceOverride;

	CSnapUCSDlg dlg(CWnd::FromHandle(adsw_acadMainWnd()));
	int result = dlg.DoModal();

	struct resbuf * rb = ads_buildlist(RTSHORT, 0, RTNONE);
	if(rb==NULL) {ads_printf(_T("Error1")); return;}  
	if(ads_setvar(_T("cmdecho"), rb)!=RTNORM) {ads_printf(_T("Error2")); ads_relrb(rb); return;}
	ads_relrb(rb);

	switch(result) {
	case 11: 
	case 12: TwoPt(result); break;
	case 21:
	case 22: Entity(result); break;
	case 31:
	case 32: Reset(result);
	}
	return;
}

void TwoPt(int result)
{
	ads_point pt1;
	ads_real angle;
	GetPoint(NULL, _T("\n각도 첫번째 점: "), pt1);  
	GetAngle(pt1, _T("\n각도 두번째 점: "), &angle);  
	TCHAR sAng[10];  
	_stprintf(sAng, _T("%fr"), angle);//angle이 radian값이므로 이렇게 뒤에 'r'을 붙여줘야 한다.  

	if(result==11) ads_command(RTSTR, _T("snap"), RTSTR, _T("r"), RTPOINT, pt1, RTSTR, sAng, RTNONE);  
	else if(result==12) {
		ads_command(RTSTR, _T("snap"), RTSTR, _T("r"), RTPOINT, pt1, RTSTR, sAng, RTNONE);  
		ads_command(RTSTR, _T("units"), RTSTR, _T(""), RTSTR, _T(""), RTSTR, _T(""), RTSTR, _T(""), RTSTR, sAng, RTSTR, _T(""), RTNONE);   
	}
	else AfxMessageBox(_T("전달 인자 오류"));  
}

void Entity(int result)
{
	ads_name name;
	ads_point pt1;
	AcDbObjectId LineId;
	AcDbEntity* pObj;
	int rc = EntSel(_T("\n선 선택: "), name, pt1);  
	if(rc!=RTNORM) return;
	Acad::ErrorStatus es = acdbGetObjectId(LineId, name);
	es = acdbOpenObject(pObj, LineId, AcDb::kForRead);
	AcDbLine *pLine;
	if((pLine = AcDbLine::cast(pObj)) == NULL) {pObj->close(); return;}
	AcGePoint3d startPt = pLine->startPoint();
	AcGePoint3d endPt = pLine->endPoint();
	ads_real angle = ads_angle(asDblArray(startPt), asDblArray(endPt));
	pLine->close();

//	modify by iknow...
	double deg = RTD(angle);
	if(result==21) ads_command(RTSTR, _T("snap"), RTSTR, _T("r"), RTPOINT, asDblArray(startPt), RTPOINT, asDblArray(endPt), RTNONE);  
	else if(result==22) {
		ads_command(RTSTR, _T("snap"), RTSTR, _T("r"), RTPOINT, asDblArray(startPt), RTPOINT, asDblArray(endPt), RTNONE);  
		ads_command(RTSTR, _T("units"), RTSTR, _T(""), RTSTR, _T(""), RTSTR, _T(""), RTSTR, _T(""), RTANG, deg, RTSTR, _T(""), RTNONE);  
	}
//	char sAng[10];
//	sprintf(sAng, "%fr", angle);
//	if(result==21) ads_command(RTSTR, "snap", RTSTR, "r", RTPOINT, pt1, RTSTR, sAng, RTNONE);
//	else if(result==22) {
//		ads_command(RTSTR, "snap", RTSTR, "r", RTPOINT, pt1, RTSTR, sAng, RTNONE);
//		ads_command(RTSTR, "units", RTSTR, "", RTSTR, "", RTSTR, "", RTSTR, "", RTSTR, sAng, RTSTR, "", RTNONE);
//	}
	else AfxMessageBox(_T("전달 인자 오류"));  
}

void Reset(int result)
{
	struct resbuf * pRb = ads_buildlist(RTSHORT, 0, RTNONE);
	if(pRb==NULL) return;

	if(result==31) {
		ads_setvar(_T("snapang"), pRb);  
		ads_command(RTSTR, _T("snap"), RTSTR, _T("off"), RTNONE);  
	}
	else if(result==32) {
		ads_setvar(_T("snapang"), pRb);  
		ads_command(RTSTR, _T("snap"), RTSTR, _T("off"), RTNONE);  
		ads_command(RTSTR, _T("units"), RTSTR, _T(""), RTSTR, _T(""), RTSTR, _T(""), RTSTR, _T(""), RTANG, 0, RTSTR, _T(""), RTNONE);  
	}
	else AfxMessageBox(_T("전달 인자 오류"));  

	ads_relrb(pRb);
}

ads_real baseSize = 1000.0;
ads_point baseCen = {0.0, 0.0, 0.0};
bool baseSetting = false;

// This is command 'ZOOM1'
void Zoom1()
{
	// TODO: Implement the command

	//-- by iknow... 2005.7.6 --//
	if (!CheckFunction()) return;

	ads_printf(_T("\n>> Zoom 1... "));  
	struct resbuf rb;
	rb.restype = RTSHORT;
	rb.resval.rint = 0;
	if (ads_setvar(_T("cmdecho"), &rb) != RTNORM) return;  

	if(baseSetting)	ads_command(RTSTR, _T("ZOOM"), RTSTR, _T("c"), RTPOINT, baseCen, RTREAL, 4.0*baseSize, RTNONE);  
	else {
		ads_printf(_T("\n줌 기준(Zoom 3)이 설정되지 않아 현 화면을 기준으로 합니다."));  
		struct resbuf rb;
		ads_getvar(_T("viewsize"), &rb);  
		baseSize = rb.resval.rreal;
		GetPoint(NULL, _T("\n중심점 지정: "), baseCen);  
		ads_command(RTSTR, _T("ZOOM"), RTSTR, _T("c"), RTPOINT, baseCen, RTREAL, 4.0*baseSize, RTNONE);  
		baseSetting = true;
	}
}

// This is command 'ZOOM2'
void Zoom2()
{
	// TODO: Implement the command
	ads_printf(_T("\n>> Zoom 2... "));  
	
	//-- by iknow... 2005.7.6 --//
	if (!CheckFunction()) return;

	struct resbuf rb;
	rb.restype = RTSHORT;
	rb.resval.rint = 0;
	if (ads_setvar(_T("cmdecho"), &rb) != RTNORM) return;  

	if(baseSetting)	ads_command(RTSTR, _T("ZOOM"), RTSTR, _T("c"), RTPOINT, baseCen, RTREAL, 2.0*baseSize, RTNONE);  
	else {
		ads_printf(_T("\n줌 기준(Zoom 3)이 설정되지 않아 현 화면을 기준으로 합니다."));  
		struct resbuf rb;
		ads_getvar(_T("viewsize"), &rb); 
		baseSize = rb.resval.rreal;
		GetPoint(NULL, _T("\n중심점 지정: "), baseCen);  
		ads_command(RTSTR, _T("ZOOM"), RTSTR, _T("c"), RTPOINT, baseCen, RTREAL, 2.0*baseSize, RTNONE);  
		baseSetting = true;
	}
}

// This is command 'ZOOM3'
void Zoom3()
{
	// TODO: Implement the command
	ads_printf(_T("\n>> Zoom 3 (Base View Setting)... "));  

	//-- by iknow... 2005.7.6 --//
	if (!CheckFunction()) return;

	int rc;
	struct resbuf rb;
	rb.restype = RTSHORT;
	rb.resval.rint = 0;
	if (ads_setvar(_T("cmdecho"), &rb) != RTNORM) return;  

	if(baseSetting) {
		TCHAR temp[133];  
		ads_initget(0, _T("Yes No"));  
		rc = ads_getkword(_T("\n줌 기준 설정을 하시겠습니까? Yes/<No>: "), temp);  
		
		if(rc==RTNONE) _tcscpy(temp, _T("No"));  
		if(rc!=RTNORM && rc!=RTNONE) return;
 
		if(!_tcsicmp(temp, _T("No"))) {  
			ads_command(RTSTR, _T("ZOOM"), RTSTR, _T("c"), RTPOINT, baseCen, RTREAL, baseSize, RTNONE);  
			return;
		}
	}

	struct resbuf rb2;
	ads_getvar(_T("viewsize"), &rb2);  
	baseSize = rb2.resval.rreal;
	ads_printf(_T("\n현재 화면 크기를 줌 기준 크기로 설정합니다."));  
	rc = GetPoint(NULL, _T("\n중심점 지정: "), baseCen);  
	ads_command(RTSTR, _T("ZOOM"), RTSTR, _T("c"), RTPOINT, baseCen, RTREAL, baseSize, RTNONE);  
	
	baseSetting = true;
}

// This is command 'ZOOM4'
void Zoom4()
{
	// TODO: Implement the command
	ads_printf(_T("\n>> Zoom 4... "));  

	if(!CheckFunction()) return;

	struct resbuf rb;
	rb.restype = RTSHORT;
	rb.resval.rint = 0;
	if (ads_setvar(_T("cmdecho"), &rb) != RTNORM) return;  

	if(baseSetting)	ads_command(RTSTR, _T("ZOOM"), RTSTR, _T("c"), RTPOINT, baseCen, RTREAL, 0.5*baseSize, RTNONE);  
	else {
		ads_printf(_T("\n줌 기준(Zoom 3)이 설정되지 않아 현 화면을 기준으로 합니다."));  
		struct resbuf rb;
		ads_getvar(_T("viewsize"), &rb);  
		baseSize = rb.resval.rreal;
		GetPoint(NULL, _T("\n중심점 지정: "), baseCen);  
		ads_command(RTSTR, _T("ZOOM"), RTSTR, _T("c"), RTPOINT, baseCen, RTREAL, 0.5*baseSize, RTNONE);  
		baseSetting = true;
	}
}

// This is command 'ZOOM5'
void Zoom5()
{
	// TODO: Implement the command
	ads_printf(_T("\n>> Zoom 5... "));  

	if(!CheckFunction()) return;

	struct resbuf rb;
	rb.restype = RTSHORT;
	rb.resval.rint = 0;
	if (ads_setvar(_T("cmdecho"), &rb) != RTNORM) return;  

	if(baseSetting)	ads_command(RTSTR, _T("ZOOM"), RTSTR, _T("c"), RTPOINT, baseCen, RTREAL, 0.25*baseSize, RTNONE);  
	else {
		ads_printf(_T("\n줌 기준(Zoom 3)이 설정되지 않아 현 화면을 기준으로 합니다."));  
		struct resbuf rb;
		ads_getvar(_T("viewsize"), &rb);  
		baseSize = rb.resval.rreal;
		GetPoint(NULL, _T("\n중심점 지정: "), baseCen);  
		ads_command(RTSTR, _T("ZOOM"), RTSTR, _T("c"), RTPOINT, baseCen, RTREAL, 0.25*baseSize, RTNONE);  
		baseSetting = true;
	}
}

// This is command 'ZOOMX'
void ZoomX()
{
	// TODO: Implement the command
	ads_printf(_T("\n>> ZoomX..."));  

	if(!CheckFunction()) return;

	struct resbuf rb;
	rb.restype = RTSHORT;
	rb.resval.rint = 0;
	if (ads_setvar(_T("cmdecho"), &rb) != RTNORM) return;  

	struct resbuf rb1, rb2;
	ads_point minpt, maxpt;
	ads_getvar(_T("vsmin"), &rb1);  
	ads_point_set(rb1.resval.rpoint, minpt);//ads_point를 대입하는 명령이다. minpt = rb1.resval.rpoint; 물론 안된다.
	ads_getvar(_T("vsmax"), &rb2);  
	ads_point_set(rb2.resval.rpoint, maxpt);

	ads_command(RTSTR, _T("ZOOM"), RTSTR, _T("window"), RTPOINT, minpt, RTPOINT, maxpt, RTNONE);  
} 

void ListBlockName()
{
	if(!CheckFunction()) return;
	maLIB	ma;
	ma.Run();
}

void ListEntityName()
{
	if(!CheckFunction()) return;
	maLIE	ma;
	ma.Run();
}

void ListLinetypeName()
{
	if(!CheckFunction()) return;
	maLIT	ma;
	ma.Run();
}

void ListTextStyle()
{
	if(!CheckFunction()) return;
	maLIS	ma;
	ma.Run();
}

void ListColorNumber()
{
	if(!CheckFunction()) return;
	maLIC	ma;
	ma.Run();
}

void LimitsUpdate()
{
	if(!CheckFunction()) return;
	maLIU	ma;
	ma.Run();
}

void ListLayerName()
{
	ads_printf(_T("\n>> List Layer Name.."));  

	//-- by iknow... 2005.7.6 --//
	if (!CheckFunction()) return;

	while (1) {
		ads_name ename;
		ads_point pt;
		if (EntSel(NULL, ename, pt) != RTNORM) return;

		AcDbObjectId idEnt;
		if (acdbGetObjectId(idEnt, ename) != Acad::eOk) return;

		AcDbEntity* pEnt;
		if (acdbOpenObject(pEnt, idEnt, AcDb::kForRead) != Acad::eOk) return;

		TCHAR* buf = pEnt->layer();  
		ads_printf(_T("\n Layer name is %s."), buf);  
		free(buf);
		pEnt->close();
	}
}

void OsnapSet()
{
	//-- by iknow... 2008.8.22 --//
	ads_printf(_T("\n>> 오스냅 설정..."));
	
	if (!CheckFunction()) return;

	CAcModuleResourceOverride useThis;
	OsnapSetDlg dlg;
	dlg.DoModal();
}

void OSNAP1()	{ if (!CheckFunction()) return; OsnapSetDlg::OsnapSet(0); }
void OSNAP2()	{ if (!CheckFunction()) return; OsnapSetDlg::OsnapSet(1); }
void OSNAP3()	{ if (!CheckFunction()) return; OsnapSetDlg::OsnapSet(2); }
void OSNAP4()	{ if (!CheckFunction()) return; OsnapSetDlg::OsnapSet(3); }
void OSNAP5()	{ if (!CheckFunction()) return; OsnapSetDlg::OsnapSet(4); }
void OSNAP6()	{ if (!CheckFunction()) return; OsnapSetDlg::OsnapSet(5); }
void OSNAP7()	{ if (!CheckFunction()) return; OsnapSetDlg::OsnapSet(6); }
void OSNAP8()	{ if (!CheckFunction()) return; OsnapSetDlg::OsnapSet(7); }
void OSNAP9()	{ if (!CheckFunction()) return; OsnapSetDlg::OsnapSet(8); }
void OSNAP0()	{ if (!CheckFunction()) return; OsnapSetDlg::OsnapSet(9); }


