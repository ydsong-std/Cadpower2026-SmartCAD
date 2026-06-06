#include "stdafx.h"
#include "DivideMeasureOffset.h"
//#include "profileFunc.h"
//#include "CpVersion.h"
//#include "CpOsMode.h"
//#include "postToDb.h"
//#include "swLock.h"


//-- by iknow... 2003.11.26 --//

//	전제 조건...
//	1. 두 직선은 평행하도록 한다.
//	2. 두 원 및 두 호는 중심이 같도록 한다.
//	3. 기준점은 엔티티 선상에 있도록 한다.

void DivideMeasureOffset()
{
	ads_printf(_T("\n>> 등분 분할 간격띄우기(Divide Measure Offset)..."));	

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	CString DwgName;
	if (isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName);	
		return;
	}

	CpOsMode::GetPtr()->initialize();
	OffsetProcess();
	CpOsMode::GetPtr()->restore();
}

void OffsetProcess()
{
	CString msg;
	AcDbObjectIdArray idArray;

	//-- by iknow... 2007.5.3 --//
	AcRxClass* pDesc[] = { AcDbLine::desc(),
						   AcDbArc::desc(),
						   AcDbCircle::desc(),
						   NULL };

	Acad::ErrorStatus es = GetEntitySelection(idArray, pDesc);
	if (es != Acad::eOk)		return;
	if (idArray.length() < 2)	return;

	bool bDivMode;  // 2007.1 x64 Migration
	int nDiv;
	double dDist;
	AcGePoint3d bpt;
	CString inifile = acpxDataLocation(8) + _T("\\CPCFG.info");	
	_LoadPro(_T("MODIFYTOOLS"), _T("OFFSETNUM"), nDiv, 2, inifile);	
	_LoadPro(_T("MODIFYTOOLS"), _T("OFFSETDIST"), dDist, 10.0, inifile);	// 2007.1 x64 Migration
	_LoadPro(_T("MODIFYTOOLS"), _T("DIVMODE"), bDivMode, true, inifile);	// 2007.1 x64 Migration

	int ret;
	TCHAR buf[16]=_T("\0");	
	if (bDivMode) {
		msg.Format(_T("\n등분할 숫자를 입력하세요 <%d> / 지정거리로 분할(M) : "), nDiv);	
		ads_initget(RSG_OTHER, _T("Measure"));	
		ads_printf(_T("\n>> 지정 숫자 등분"));	
		ret = ads_getint(msg, &nDiv);
		if		 (ret==RTCAN)	return;
		else if	 (ret==RTNONE||ret==RTNORM) {
			bDivMode = true;
			_SavePro(_T("MODIFYTOOLS"), _T("OFFSETNUM"), nDiv, inifile);	
			_SavePro(_T("MODIFYTOOLS"), _T("DIVMODE"), (bool)bDivMode, inifile);	// 2007.1 x64 Migration

			DivideOffset(idArray[0], idArray[1], nDiv);
		} else if(ret==RTKWORD) {
			if (ads_getinput(buf)!=RTNORM)	return;
			if (_tcsicmp(buf,_T("Measure")))		return;	

			CpOsMode::GetPtr()->addMask(CpOsMode::kEnd|CpOsMode::kMid|CpOsMode::kInt|CpOsMode::kPerp|CpOsMode::kQuad|CpOsMode::kCen);
			ret = GetPoint(NULL, _T("\n분할할 기준점을 지정 하세요 : "), asDblArray(bpt));	
			if	(ret!=RTNORM)				return;

			msg.Format(_T("\n분할할 거리를 지정하세요 <%ld> : "), dDist);	
			ret = GetDist(asDblArray(bpt), msg, &dDist);
			if		(ret==RTCAN)	return;
			else if	(ret!=RTNONE && ret!=RTNORM)	return;

			bDivMode = false;
			_SavePro(_T("MODIFYTOOLS"), _T("OFFSETDIST"), dDist, inifile);	
			_SavePro(_T("MODIFYTOOLS"), _T("DIVMODE"), bDivMode, inifile);	
	
			MeasureOffset(idArray[0], idArray[1], dDist, bpt);
		}
	} else {
		CpOsMode::GetPtr()->addMask(CpOsMode::kEnd|CpOsMode::kMid|CpOsMode::kInt|CpOsMode::kPerp|CpOsMode::kQuad|CpOsMode::kCen);
		msg.Format(_T("\n분할할 기준점을 지정 하세요 / 지정숫자로 등분(D) : "), dDist);	
		ads_initget(RSG_OTHER, _T("Divide"));	
		ads_printf(_T("\n>> 지정 거리 분할"));	
		ret = GetPoint(NULL, msg, asDblArray(bpt));
		if		 (ret==RTCAN)	return;
		else if	 (ret==RTNONE||ret==RTNORM) {
			msg.Format(_T("\n분할할 거리를 지정하세요 <%f> : "), dDist);	
			ret = GetDist(asDblArray(bpt), msg, &dDist);
			if		(ret==RTCAN)	return;
			else if	(ret!=RTNONE && ret!=RTNORM)	return;
			
			bDivMode = false;
			_SavePro(_T("MODIFYTOOLS"), _T("OFFSETDIST"), dDist, inifile);	
			_SavePro(_T("MODIFYTOOLS"), _T("DIVMODE"), bDivMode, inifile);	

			MeasureOffset(idArray[0], idArray[1], dDist, bpt);

		} else if(ret==RTKWORD) {
			if		(ads_getinput(buf)!=RTNORM)	return;
			else if (_tcsicmp(buf,_T("Divide")))		return;	

			msg.Format(_T("\n등분할 숫자를 입력하세요 <%d> : "), nDiv);	
			int ret = ads_getint(msg, &nDiv);
			if		(ret==RTCAN)	return;
			else if	(ret!=RTNONE && ret!=RTNORM)	return;

			bDivMode = true;
			_SavePro(_T("MODIFYTOOLS"), _T("OFFSETNUM"), nDiv, inifile);	
			_SavePro(_T("MODIFYTOOLS"), _T("DIVMODE"), bDivMode, inifile);	

			DivideOffset(idArray[0], idArray[1], nDiv);
		}
	}
}

Acad::ErrorStatus DivideOffset(AcDbObjectId idObj1, AcDbObjectId idObj2, int nDiv)
{
	Acad::ErrorStatus es = Acad::eNotApplicable;
	AcDbEntity *pEnt1, *pEnt2;
	es = acdbOpenObject(pEnt1, idObj1, AcDb::kForWrite);
	if (es!=Acad::eOk)	return es;
	es = acdbOpenObject(pEnt2, idObj2, AcDb::kForWrite);
	if (es!=Acad::eOk)	{
		pEnt1->close();
		return es;
	}
	if (pEnt1->isKindOf(AcDbLine::desc()) && pEnt2->isKindOf(AcDbLine::desc())) {		
		es = offsetLine((AcDbLine*)pEnt1, (AcDbLine*)pEnt2, nDiv);
	} else if (pEnt1->isKindOf(AcDbArc::desc()) && pEnt2->isKindOf(AcDbArc::desc())) {
		es = offsetArc((AcDbArc*)pEnt1, (AcDbArc*)pEnt2, nDiv);
	} else if (pEnt1->isKindOf(AcDbCircle::desc()) && pEnt2->isKindOf(AcDbCircle::desc())) {
		es = offsetCircle((AcDbCircle*)pEnt1, (AcDbCircle*)pEnt2, nDiv);
	}

	pEnt1->close();
	pEnt2->close();
	return es;
}

Acad::ErrorStatus MeasureOffset(AcDbObjectId idObj1, AcDbObjectId idObj2, double dMea, AcGePoint3d bpt)
{
	Acad::ErrorStatus es = Acad::eNotApplicable;
	AcDbEntity *pEnt1, *pEnt2;
	es = acdbOpenObject(pEnt1, idObj1, AcDb::kForWrite);
	if (es!=Acad::eOk)	return es;
	es = acdbOpenObject(pEnt2, idObj2, AcDb::kForWrite);
	if (es!=Acad::eOk)	{
		pEnt1->close();
		return es;
	}
	if (pEnt1->isKindOf(AcDbLine::desc()) && pEnt2->isKindOf(AcDbLine::desc())) {		
		es = offsetLine((AcDbLine*)pEnt1, (AcDbLine*)pEnt2, dMea, bpt);
	} else if (pEnt1->isKindOf(AcDbArc::desc()) && pEnt2->isKindOf(AcDbArc::desc())) {
		es = offsetArc((AcDbArc*)pEnt1, (AcDbArc*)pEnt2, dMea, bpt);
	} else if (pEnt1->isKindOf(AcDbCircle::desc()) && pEnt2->isKindOf(AcDbCircle::desc())) {
		es = offsetCircle((AcDbCircle*)pEnt1, (AcDbCircle*)pEnt2, dMea, bpt);
	}

	pEnt1->close();
	pEnt2->close();
	return es;
}

Acad::ErrorStatus offsetLine(AcDbLine* pLine1, AcDbLine* pLine2, int nDiv)
{
	Acad::ErrorStatus es = Acad::eNotApplicable;
	if (nDiv==0) {
		ads_printf(_T("\n[ERROR] 등분 숫자가 0 입니다. 적합한 조건이 아닙니다."));	
		return es;
	}

	AcGeVector3d vec1(pLine1->startPoint()-pLine1->endPoint()); 
	AcGeVector3d vec2(pLine2->startPoint()-pLine2->endPoint());
	if(!vec1.isParallelTo(vec2)) {
		ads_printf(_T("\n[WARNING] 선이 서로 평행 하지 않습니다! 첫번째 선을 기준으로 합니다."));	
	}

	AcGePoint3d sp1, ep1, sp2, ep2;
	sp1 = pLine1->startPoint();
	ep1 = pLine1->endPoint();
	sp2 = pLine2->startPoint();
	ep2 = pLine2->endPoint();
	if(sp1.distanceTo(sp2)>sp1.distanceTo(ep2)) {
		sp2 = pLine2->endPoint();
		ep2 = pLine2->startPoint();
	}

	AcGeVector3d vecS((sp2-sp1)/nDiv), vecE((ep2-ep1)/nDiv);
	AcDbLine *pLine=NULL;
	for(int i=1;i<nDiv;i++) {
		pLine=AcDbLine::cast(pLine1->clone());
		pLine->setStartPoint(sp1+vecS*i);
		pLine->setEndPoint(ep1+vecE*i);
		es = postToDb(pLine);
	}
	return es;
}

Acad::ErrorStatus offsetLine(AcDbLine* pLine1, AcDbLine* pLine2, double dMea, AcGePoint3d bpt)
{
	Acad::ErrorStatus es = Acad::eNotApplicable;
	if (dMea==0) {
		ads_printf(_T("\n[ERROR] 간격이 0 입니다. 적합한 조건이 아닙니다."));	
		return es;
	}
	AcGeVector3d vec1(pLine1->startPoint()-pLine1->endPoint()); 
	AcGeVector3d vec2(pLine2->startPoint()-pLine2->endPoint());
	if(!vec1.isParallelTo(vec2)) {
		ads_printf(_T("\n[WARNING] 선이 서로 평행 하지 않습니다! 기준점의 선을 기준으로 합니다."));	
	}
	double dTmp;
	AcDbLine *pTmp1=NULL, *pTmp2=NULL;
	es = pLine2->getParamAtPoint(bpt, dTmp);
	if (es==Acad::eOk) {
		pTmp1 = pLine2;
		pTmp2 = pLine1;
	} else {
		pTmp1 = pLine1;
		pTmp2 = pLine2;
	}									// 기준선 지정.

	AcGePoint3d sp1, ep1, sp2, ep2;		// 대응점 지정.
	sp1 = pTmp1->startPoint();
	ep1 = pTmp1->endPoint();
	sp2 = pTmp2->startPoint();
	ep2 = pTmp2->endPoint();
	if(sp1.distanceTo(sp2)>sp1.distanceTo(ep2)) {
		sp2 = pTmp2->endPoint();
		ep2 = pTmp2->startPoint();
	}
	double distS=sp1.distanceTo(sp2), distE=ep1.distanceTo(ep2);
	AcGeVector3d vecS((sp2-sp1)/distS*dMea);
	AcGeVector3d vecE((ep2-ep1)/distE*dMea);

	double dDiv = (distS>distE)?distE/dMea:distS/dMea;
	if (dDiv<=1)	{
		ads_printf(_T("\n[WARNING] 분할을 위해 지정한 길이가 너무 작습니다."));	
		return es;
	}
	AcDbLine *pLine=NULL;
	for(int i=1;i<dDiv;i++) {
		pLine=AcDbLine::cast(pTmp1->clone());
		pLine->setStartPoint(sp1+vecS*i);
		pLine->setEndPoint(ep1+vecE*i);
		es = postToDb(pLine);
	}
	return es;
}

Acad::ErrorStatus offsetArc(AcDbArc* pArc1, AcDbArc* pArc2, int nDiv)
{
	Acad::ErrorStatus es = Acad::eNotApplicable;
	if (nDiv==0) {
		ads_printf(_T("\n[ERROR] 등분 숫자가 0 입니다. 적합한 조건이 아닙니다."));	
		return es;
	}
	AcGePoint3d ptC1 = pArc1->center();
	AcGePoint3d ptC2 = pArc2->center();
	if(!ptC1.isEqualTo(ptC2))	{
		ads_printf(_T("\n[WARNING] 호의 중심이 서로 일치 하지 않습니다! 첫번째 호를 기준으로 합니다."));	
	}
	double dRad1 = pArc1->radius();
	double dRad2 = pArc2->radius();
	double dDist = (dRad1-dRad2)/nDiv;

	AcDbArc *pArc=NULL;
	for(int i=1;i<nDiv;i++) {
		pArc = AcDbArc::cast(pArc1->clone());
		es = pArc->setRadius(dRad1-dDist*i);
		if (es!=Acad::eOk) {
			delete pArc;
			return es;
		}
		es = postToDb(pArc);
	}
	return es;
}

Acad::ErrorStatus offsetArc(AcDbArc* pArc1, AcDbArc* pArc2, double dMea, AcGePoint3d bpt)
{
	Acad::ErrorStatus es = Acad::eNotApplicable;
	if (dMea==0) {
		ads_printf(_T("\n[ERROR] 간격이 0 입니다. 적합한 조건이 아닙니다."));	
		return es;
	}
	AcGePoint3d ptC1 = pArc1->center();
	AcGePoint3d ptC2 = pArc2->center();
	if(!ptC1.isEqualTo(ptC2))	{
		ads_printf(_T("\n[WARNING] 호의 중심이 서로 일치 하지 않습니다! 기준점의 호를 기준으로 합니다."));	
	}
	double dTmp;
	AcDbArc *pTmp1=NULL, *pTmp2=NULL;
	es = pArc2->getParamAtPoint(bpt, dTmp);
	if (es==Acad::eOk) {
		pTmp1 = pArc2;
		pTmp2 = pArc1;
	} else {
		pTmp1 = pArc1;
		pTmp2 = pArc2;
	}
	double dRad1 = pTmp1->radius();
	double dRad2 = pTmp2->radius();
	double dDir = ((dRad1-dRad2)<0)?-1.0:1.0;	
	double dDiv = (dRad1-dRad2)/dMea*dDir;

	if (dDiv<=1)	{
		ads_printf(_T("\n[WARNING] 분할을 위해 지정한 길이가 너무 작습니다."));	
		return es;
	}
	AcDbArc *pArc=NULL;
	for(int i=1;i<dDiv;i++) {
		pArc = AcDbArc::cast(pTmp1->clone());
		es = pArc->setRadius(dRad1-dMea*i*dDir);
		if (es!=Acad::eOk) {
			delete pArc;
			return es;
		}
		es = postToDb(pArc);
	}
	return es;
}

Acad::ErrorStatus offsetCircle(AcDbCircle* pCir1, AcDbCircle* pCir2, int nDiv)
{
	Acad::ErrorStatus es = Acad::eNotApplicable;
	if (nDiv==0) {
		ads_printf(_T("\n[ERROR] 등분 숫자가 0 입니다. 적합한 조건이 아닙니다."));	
		return es;
	}
	AcGePoint3d ptC1 = pCir1->center();
	AcGePoint3d ptC2 = pCir2->center();
	if(!ptC1.isEqualTo(ptC2))	{
		ads_printf(_T("\n[WARNING] 원의 중심이 서로 일치 하지 않습니다! 첫번째 원을 기준으로 합니다."));	
	}
	double dRad1 = pCir1->radius();
	double dRad2 = pCir2->radius();
	double dDist = (dRad1-dRad2)/nDiv;

	AcDbCircle *pCir=NULL;
	for(int i=1;i<nDiv;i++) {
		pCir = AcDbCircle::cast(pCir1->clone());
		es = pCir->setRadius(dRad1-dDist*i);
		if (es!=Acad::eOk) {
			delete pCir;
			return es;
		}
		es = postToDb(pCir);
	}
	return es;
}

Acad::ErrorStatus offsetCircle(AcDbCircle* pCir1, AcDbCircle* pCir2, double dMea, AcGePoint3d bpt)
{
	Acad::ErrorStatus es = Acad::eNotApplicable;
	if (dMea==0) {
		ads_printf(_T("\n[ERROR] 간격이 0 입니다. 적합한 조건이 아닙니다."));	
		return es;
	}
	AcGePoint3d ptC1 = pCir1->center();
	AcGePoint3d ptC2 = pCir2->center();
	if(!ptC1.isEqualTo(ptC2))	{
		ads_printf(_T("\n[WARNING] 원의 중심이 서로 일치 하지 않습니다! 기준점의 원을 기준으로 합니다."));	
	}
	double dTmp;
	AcDbCircle *pTmp1=NULL, *pTmp2=NULL;
	es = pCir2->getParamAtPoint(bpt, dTmp);
	if (es==Acad::eOk) {
		pTmp1 = pCir2;
		pTmp2 = pCir1;
	} else {
		pTmp1 = pCir1;
		pTmp2 = pCir2;
	}
	double dRad1 = pTmp1->radius();
	double dRad2 = pTmp2->radius();
	double dDir = ((dRad1-dRad2)<0)?-1.0:1.0;	
	double dDiv = (dRad1-dRad2)/dMea*dDir;

	if (dDiv<=1)	{
		ads_printf(_T("\n[WARNING] 분할을 위해 지정한 길이가 너무 작습니다."));	
		return es;
	}
	AcDbCircle *pCir=NULL;
	for(int i=1;i<dDiv;i++) {
		pCir = AcDbCircle::cast(pTmp1->clone());
		es = pCir->setRadius(dRad1-dMea*i*dDir);
		if (es!=Acad::eOk) {
			delete pCir;
			return es;
		}
		es = postToDb(pCir);
	}
	return es;
}


//Acad::ErrorStatus GetEntitySelection(AcDbObjectIdArray& idArray, AcRxClass* pDesc[], int nDescNum)
//{
//	ads_name ss;
//	int ret = ads_ssget("_I", NULL, NULL, NULL, ss); 
//	Acad::ErrorStatus es;
//	if(ret != RTNORM) {
//		es = SelectEntity(idArray, pDesc, nDescNum);
//		if(es == Acad::eInvalidInput) {
//			ads_printf("객체가 선택되지 않았습니다!\n");
//			return es;
//		}
//		if(es != Acad::eOk)
//			return es;
//	}
//	else {
//		es = SelectEntity(idArray, ss, pDesc, nDescNum);
//		if(es == Acad::eInvalidInput) {
//			ads_printf("객체가 선택되지 않았습니다!\n");
//			return es;
//		}			
//		if(es != Acad::eOk)
//			return es;
//	}
//	return Acad::eOk;
//}
//
//Acad::ErrorStatus SelectEntity(AcDbObjectIdArray& idArray, AcRxClass* pDesc[], int nDescNum)
//{
//	ads_name selection;
//	int rc = ads_ssget(NULL, NULL, NULL, NULL, selection);
//	if(rc != RTNORM)
//		return Acad::eInvalidInput;
//	return SelectEntity(idArray, selection, pDesc, nDescNum);
//}
//
//Acad::ErrorStatus SelectEntity(AcDbObjectIdArray& idArray, ads_name selection, AcRxClass* pDesc[], int nDescNum)
//{
//	long length;
//	ads_sslength(selection, &length);
//	if(length == 0)	{
//		ads_ssfree(selection);
//		return Acad::eInvalidInput;
//	}
//	ads_name entName;
//	AcDbObjectId oId;
//	AcDbEntity* pEnt;
//	Acad::ErrorStatus es;
//	long rejected = 0;
//	for(long i=0; i<length; i++) {
//		ads_ssname(selection, i, entName);
//		acdbGetObjectId(oId, entName);
//		es = acdbOpenAcDbEntity(pEnt, oId, AcDb::kForRead);
//		if(es != Acad::eOk) {
//			ads_ssfree(selection);
//			return es;
//		}
//
//		bool bReject = true;
//		for (int j=0;j<nDescNum;j++) {
//			if (pEnt->isKindOf(pDesc[j])) {
//				idArray.append(oId);
//				bReject = false;
//				break;
//			}
//		}
//		if(bReject)
//			rejected++;
//
//		pEnt->close();
//	}
//	if(rejected > 0)
//		ads_printf("%d 개의 객체가 필터처리 되었습니다!\n", rejected);
//	ads_free(selection);
//	if(idArray.length() == 0)
//		return Acad::eInvalidInput;
//	return Acad::eOk;
//}
