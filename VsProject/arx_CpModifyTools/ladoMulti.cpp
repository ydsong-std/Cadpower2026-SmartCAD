#include "stdafx.h"
#include "dbpl.h"		// added by iknow
#include "gept2dar.h"	// added by iknow

//#include "swLock.h"

#include "ladoMulti.h"

//#include "Common.h"
//#include "CVar.h"

//#include "postToDb.h"


#define PI 3.14159265358979323846

bool isErase = false;
//AcDbObjectId oId;
enum MULTI_TYPE {EXTEND, FILLET, TRIM};
	

BOOL CHK_LOCK()
{
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return FALSE;
	}	

#ifndef _R14_
	CString DwgName;
	if (isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName);	
		return FALSE;
	}
#endif

	return TRUE;
}

void layer_lock(ads_name layer)
{
	AcDbObjectId objId, layerId;
	AcDbEntity *pEnt;
	//AcDbLayerTable *pTable;
	AcDbLayerTableRecord *pRecord;

	if(acdbGetObjectId(objId, layer) != Acad::eOk)
	{
		ads_printf(_T("\n[ERROR] Entity의 ObjectId를 받아내지 못했습니다."));	
		return;
	}
	if(acdbOpenAcDbEntity(pEnt, objId, AcDb::kForRead) != Acad::eOk)
	{
		ads_printf(_T("\n[ERROR] 해당 object를 읽을 수 없습니다."));	
		return;
	}
	layerId = pEnt->layerId();
	pEnt->close();
	
	acdbOpenObject(pRecord, layerId, AcDb::kForWrite);
	pRecord->setIsLocked(1);
	pRecord->close();
}

void layer_unlock(ads_name layer)
{
	AcDbObjectId objId, layerId;
	AcDbEntity *pEnt;
	//AcDbLayerTable *pTable;
	AcDbLayerTableRecord *pRecord;

	if(acdbGetObjectId(objId, layer) != Acad::eOk)
	{
		ads_printf(_T("\n[ERROR] Entity의 ObjectId를 받아내지 못했습니다."));	
		return;
	}
	if(acdbOpenAcDbEntity(pEnt, objId, AcDb::kForRead) != Acad::eOk)
	{
		ads_printf(_T("\n[ERROR] 해당 object를 읽을 수 없습니다."));	
		return;
	}
	layerId = pEnt->layerId();
	pEnt->close();
	
	acdbOpenObject(pRecord, layerId, AcDb::kForWrite);
	pRecord->setIsLocked(0);
	pRecord->close();
}

//-- by iknow... 2004.04.28 --//	struct resbuf* 내부에서 해제함...
int pnt2adscmd(struct resbuf* rbStart, const AcGePoint3dArray& points, struct resbuf* rbEnd)
{
	if (points.length() < 1)	return RTERROR;
	if (rbStart==NULL || rbEnd==NULL) {
		if(rbStart)			ads_relrb(rbStart);
		if(rbEnd)			ads_relrb(rbEnd);
		return RTERROR;
	}

	struct resbuf* lastInList = rbStart;
    while (lastInList->rbnext != NULL)
        lastInList = lastInList->rbnext;

	struct resbuf* tmp = NULL;
	for(int i= 0;i<points.length();i++)
	{
		tmp = ads_newrb(RTPOINT);
		tmp->resval.rpoint[0] = points[i].x;
		tmp->resval.rpoint[1] = points[i].y;
		tmp->resval.rpoint[2] = points[i].z;
		tmp->rbnext = NULL;
		lastInList->rbnext = tmp;	
		lastInList = tmp;
	}
	lastInList->rbnext = rbEnd;

	int ret = ads_cmd(rbStart);
	ads_relrb(rbStart);
	return ret;
}

//-- by iknow... 2004.04.28 --//
void extend()
{
	int ret;
	ads_name ssname, ename;
	AcGePoint3d pPre, pTmp;
	AcGePoint3dArray IpArr;

	ads_printf(_T("\n>> 연장할 기준선을 선택, 또는 직접지정[Enter] :"));	
	ret = ads_ssget(NULL, NULL, NULL, NULL, ssname);
//-- by iknow... 2007.5.21 --// 기준선 점지정 추가..
	BOOL bPtmode = FALSE;
	if (ret!=RTNORM)
	{
		bPtmode = TRUE;
		ads_point tpt, ptgr[2];
		AcGePoint2dArray ptArr;
		int rc2 = acedGetPoint(NULL, _T("\n경계 모서리 시작점: "), tpt);
		if(rc2!=RTNORM)		return;
		ptArr.append(asPnt2d(tpt));
		ads_point_set(tpt, ptgr[0]);
		while(1) 
		{
			rc2 = acedGetPoint(ptgr[0], _T("\n경계 모서리 다음점: "), tpt);
			if(rc2!=RTNORM)	break;
			ptArr.append(asPnt2d(tpt));
			ads_point_set(tpt, ptgr[1]);
			ads_grdraw(ptgr[0], ptgr[1], 7, 1);
			ads_point_set(ptgr[1], ptgr[0]);
		}
		if(ptArr.length()<2)	return;
		AcDbPolyline *pPLine = new AcDbPolyline(ptArr.length());
		for(int i=0; i<ptArr.length(); i++) 
			pPLine->addVertexAt(i, ptArr.at(i));
		AcDbObjectId idBasePline;
		postToDb(pPLine, idBasePline);
		acdbGetAdsName(ename, idBasePline);
		acedSSAdd(NULL, NULL, ssname);
		acedSSAdd(ename, ssname, ssname);
	}	
	//if (ret!=RTNORM)	return;
//
	while(1) {
		ret = acedGetPoint(0 , _T("\n>> 연장할 첫점을 지정하세요 : "),asDblArray(pTmp));	
		if (ret!=RTNORM)	break;
		IpArr.append(pTmp);
		while(1) {
			pPre = pTmp;
			ret = acedGetPoint(asDblArray(pPre), _T("\n>> 연장할 다음점을 지정하세요 : "),asDblArray(pTmp));	
			if (ret==RTNORM) {
				IpArr.append(pTmp);
				ads_grdraw(asDblArray(pPre), asDblArray(pTmp), 7, 1);
			}
			else
				break;
		}
		if(ret==RTCAN)	break;
		if(IpArr.length() > 0) {
			struct resbuf *rbs = NULL, *rbe = NULL;
			rbs = ads_buildlist(RTSTR, _T("EXTEND"), RTPICKS, ssname, RTSTR, _T(""), RTSTR, _T("FENCE"), RTNONE);	
			rbe = ads_buildlist(RTSTR, _T(""), RTSTR, _T(""), 0);	
			ret = pnt2adscmd(rbs, IpArr, rbe);
			IpArr.removeSubArray(0, IpArr.length());
			if (ret!=RTNORM)	break;
		}
	}
	if (ssname)		acedSSFree(ssname);		
	if (bPtmode)	acdbEntDel(ename);	//-- by iknow... 2007.5.21 --// 기준선 점지정 추가..

//	ads_name ssname, plname;
//	ads_point pt1;
//	ads_point pts[2];
//	
//	ads_printf("\n경계 모서리 선택...");
//	struct resbuf *pRb;
//	int rc = ads_ssget(NULL, NULL, NULL, NULL, ssname);
//	if(rc == RTCAN) return;
//	else if(rc == RTERROR) {
//	//	return;
//		AcGePoint2dArray ptArr;
//		int rc2 = ads_getpoint(NULL, "\n경계 모서리 시작점: ", pt1);
//		if(rc2!=RTNORM) return;
//		ptArr.append(asPnt2d(pt1));
//		ads_point_set(pt1, pts[0]);
//		while(1) {
//			rc2 = ads_getpoint(pts[0], "\n경계 모서리 다음점: ", pts[1]);
//			if(rc2!=RTNORM) break;
//			ads_grdraw(pts[0], pts[1], 7, 1);
//			ptArr.append(asPnt2d(pts[1]));
//			ads_point_set(pts[1], pts[0]);
//		}
//		if(ptArr.length()<2) return;
//		AcDbPolyline *pPLine = new AcDbPolyline(ptArr.length());
//		for(int i=0; i<ptArr.length(); i++) {
//			pPLine->addVertexAt(i, ptArr.at(i));
//		}
//		postToDb(pPLine);
//		AcDbObjectId oId = pPLine->objectId(); // close하고 나서도 이런 게 된다.
//		pPLine->close();
//		acdbGetAdsName(plname, oId);
//		pRb = ads_buildlist(RTSTR, "extend", RTENAME, plname, RTSTR, "", 
//			RTSTR, "f", RTNONE);
//		isErase = true;
//		
//	}
//	else pRb = ads_buildlist(RTSTR, "extend", RTPICKS, ssname, RTSTR, "", 
//		RTSTR, "f", RTNONE);
//	
//	struct resbuf *pRb1 = pRb;
//	while(pRb1->rbnext!=NULL) pRb1 = pRb1->rbnext;
//	struct resbuf *pRb2 = pRb1;
//	pRb1->rbnext = ads_newrb(RTPOINT);
//	pRb1 = pRb1->rbnext;
//	ads_printf("\n연장할 객체 선택..");
//	rc = ads_getpoint(NULL, "\n시작점: ", pRb1->resval.rpoint);
//	if(rc!=RTNORM) return;
//	while(1){
//		ads_point tempPt;
//		rc = ads_getpoint(pRb1->resval.rpoint, "\n다음점: ", tempPt);
//		if(rc!=RTNORM) break;
//		
//		ads_grdraw(pRb1->resval.rpoint, tempPt, 7, 1);
//		pRb1->rbnext = ads_newrb(RTPOINT);
//		ads_point_set(tempPt, pRb1->rbnext->resval.rpoint);
//		pRb1 = pRb1->rbnext;
//	}
//	pRb1->rbnext = NULL;
//	
//	pRb1->rbnext = ads_newrb(RTSTR);
//	pRb1 = pRb1->rbnext;
//
//	pRb1->rbnext = ads_newrb(RTSTR);
//	pRb1->rbnext->rbnext = NULL;
//	
//	ads_cmd(pRb);
//	struct resbuf *pTemp = pRb2;
//	while(1) {
//		while(pTemp->rbnext->rbnext!=NULL) pTemp = pTemp->rbnext;
//		
//		ads_relrb(pTemp->rbnext);
//		pTemp->rbnext = NULL;
//
//		if(pTemp==pRb2) break;
//		pTemp = pRb2;
//	}
//
//	ads_relrb(pRb);
//	ads_ssfree(ssname);
}

//--> ryu modify start...2007/10/30
void fillet()
{
	int rc;
	long i, j, sslen1=0L, sslen2=0L;
	ads_name ssgrp1, ssgrp2, ssname1, ssname2;
	ads_point spt = {0}, ept = {0}, tp = {0}, tlp = {0}, brp = {0}, p1 = {0}, p2 = {0}, pt = {0};
	struct resbuf *ebuf, *rb, *plist1, *plist2;
	MF_List mflist1, mflist2;
	int osmode;

	VarGetShort(_T("OSMODE"), osmode);	 

	ads_real newval, oldval;
	get_var_real(_T("FILLETRAD"), oldval);	
	ads_printf(_T("\n모깎기 반지름 <%lf>: "), oldval);	
	rc = ads_getreal(NULL, &newval);
	if(rc==RTNONE) newval = oldval; // ads_getreal에서는 RTNONE이 그냥 된다. 이상하지?
	else if(rc!=RTNORM) return;
	set_var_real(_T("FILLETRAD"), newval);	

	rc = acedGetPoint(NULL, _T("\n영역 시작점 : "), spt);	
	if(rc!=RTNORM) return;
	rc = acedGetCorner(spt, _T("\n영역 끝점 : "), ept);	
	if(rc!=RTNORM) return;
	
	ads_point_set(spt, tp);
	tlp[X]=spt[X]; tlp[Y]=ept[Y];
	brp[X]=ept[X]; brp[Y]=spt[Y];

	plist1=ads_buildlist(RTPOINT,tp,RTPOINT,tlp,RTNONE);
	ads_ssget(_T("F"),plist1,NULL,NULL,ssgrp1);  
	ads_sslength(ssgrp1, (Adesk::Int32*)&sslen1);

	for(i=0L;i<sslen1;i++){
		ads_ssname(ssgrp1,i,ssname1);
		ebuf=ads_entget(ssname1);
		rb=assoc(ebuf,10); ads_point_set(rb->resval.rpoint, p1);
		rb=assoc(ebuf,11); ads_point_set(rb->resval.rpoint, p2);

		ads_inters(tp,tlp,p1,p2,1,pt);
		mflist1.Append(ssname1, ads_distance(tp,pt), pt);
		ads_relrb(ebuf);
	}
	
	if(sslen1>1){
		for(i=1L;i<sslen1;i++){
			for(j=i-1;j>=0;j--){
				M_Fillet* pMF1 = mflist1.GetData(j);
				M_Fillet* pMF2 = mflist1.GetData(j+1);
				if(pMF1->dist > pMF2->dist){
					M_Fillet tempMF;
					tempMF.Set(*pMF1);
					pMF1->Set(*pMF2);
					pMF2->Set(tempMF);
				}
			}
		}
	} 
	ads_ssfree(ssgrp1);
	if(plist1!=NULL) 
		ads_relrb(plist1);

	plist2=ads_buildlist(RTPOINT,tp,RTPOINT,brp,RTNONE);
	ads_ssget(_T("F"),plist2,NULL,NULL,ssgrp2);  
	ads_sslength(ssgrp2, (Adesk::Int32*)&sslen2);

	for(i=0L;i<sslen2;i++){
		ads_ssname(ssgrp2,i,ssname2);
		ebuf=ads_entget(ssname2);
		rb=assoc(ebuf,10); ads_point_set(rb->resval.rpoint, p1);
		rb=assoc(ebuf,11); ads_point_set(rb->resval.rpoint, p2);

		ads_inters(tp,brp,p1,p2,1,pt);
		mflist2.Append(ssname2, ads_distance(tp,pt), pt);
		ads_relrb(ebuf);
	}

	if(sslen2>1){
		for(i=1L;i<sslen2;i++){
			for(j=i-1;j>=0;j--){
				M_Fillet* pMF1 = mflist2.GetData(j);
				M_Fillet* pMF2 = mflist2.GetData(j+1);
				if(pMF1->dist > pMF2->dist){
					M_Fillet tempMF;
					tempMF.Set(*pMF1);
					pMF1->Set(*pMF2);
					pMF2->Set(tempMF);
				}
			}
		}
	} 
	ads_ssfree(ssgrp2);
	if(plist2!=NULL) 
		ads_relrb(plist2);

	AcDbObjectId eId1, eId2;
	AcDbEntity *pEnt1, *pEnt2;

	for(i=0; i<mflist2.GetCount(); i++){
		M_Fillet* pMF1 = mflist1.GetData(i);
		M_Fillet* pMF2 = mflist2.GetData(i);
		if(pMF1 && pMF2)
		{
			Acad::ErrorStatus es1, es2, es3, es4;
			es1 = acdbGetObjectId(eId1, pMF1->ename);
			es2 = acdbOpenAcDbEntity(pEnt1, eId1, AcDb::kForRead);
			es3 = acdbGetObjectId(eId2, pMF2->ename);
			es4 = acdbOpenAcDbEntity(pEnt2, eId2, AcDb::kForRead);
			pEnt1->close();
			pEnt2->close();
			if(es1 == Acad::eOk && es2 == Acad::eOk && es3 == Acad::eOk && es4 == Acad::eOk)
				ads_command(RTSTR, _T("fillet"), RTLB, RTENAME, pMF1->ename, RTPOINT, pMF1->ipt, RTLE,
							RTLB, RTENAME, pMF2->ename, RTPOINT, pMF2->ipt, RTLE, RTNONE);		

		}
	}

	VarSetShort(_T("OSMODE"), osmode);
}
//--> ryu modify end...2007/10/30

/*
void fillet()
{
	ads_name ssname, ename1, ename2;
	ads_point pt1, pt2;
	AcDbObjectId eId1, eId2;
	AcDbEntity *pEnt1, *pEnt2;
	AcGePoint3dArray points;

	ads_real newval, oldval;
	get_var_real(_T("FILLETRAD"), oldval);	
	ads_printf(_T("\n모깎기 반지름 <%lf>: "), oldval);	
	int rc = ads_getreal(NULL, &newval);
	if(rc==RTNONE) newval = oldval; // ads_getreal에서는 RTNONE이 그냥 된다. 이상하지?
	else if(rc!=RTNORM) return;
	set_var_real(_T("FILLETRAD"), newval);	

	rc = GetPoint(NULL, _T("\n영역 시작점 : "), pt1);	
	if(rc!=RTNORM) return;
	rc = GetCorner(pt1, _T("\n영역 끝점 : "), pt2);	
	if(rc!=RTNORM) return;
	rc = ads_ssget(_T("C"), pt1, pt2, NULL, ssname);	
	if(rc!=RTNORM) return;
	
	long length;
	ads_sslength(ssname, (Adesk::Int32*)&Length);

	for(int i=0; i<length-1; i++) {
		ads_ssname(ssname, i, ename1);
		Acad::ErrorStatus es = acdbGetObjectId(eId1, ename1);
		es = acdbOpenAcDbEntity(pEnt1, eId1, AcDb::kForRead);
		if(es!=Acad::eOk) break;
		for(int j=i+1; j<length; j++) {
			ads_ssname(ssname, j, ename2);
			es = acdbGetObjectId(eId2, ename2);
			es = acdbOpenAcDbEntity(pEnt2, eId2, AcDb::kForRead);
//-- by iknow... 2004.02.10 --//	사용자 요청 - 교차하지 않는 경우도 가능하도록
//			es = pEnt1->intersectWith(pEnt2, AcDb::kOnBothOperands, points);
			if(es!=Acad::eOk) {
				pEnt1->close();
				pEnt2->close();
				break;
			}
//			if(!points.length()) {							//-- by iknow... 2004.02.10 --//					
//				if(j==length-1) pEnt1->close();
//				pEnt2->close();
//				continue;
//			}
			pEnt1->close();
			pEnt2->close();
//			points.removeSubArray(0, points.length()-1);	//-- by iknow... 2004.02.10 --//		
			ads_command(RTSTR, _T("fillet"), RTENAME, ename1, RTENAME, ename2, RTNONE);		
		}
	//	pEnt->transformBy(matRotate);
	//	pEnt->transformBy(matTranslate);
	//	PostToDb(pEnt);
	//	pEnt->close();

	}
	ads_ssfree(ssname);
}
*/

//-- by iknow... 2004.04.28 --//
void trim()
{
	int ret;
	ads_name ssname, ename;
	AcGePoint3d pPre, pTmp;
	AcGePoint3dArray IpArr;

	ads_printf(_T("\n>> 자르기할 기준선을 선택, 또는 직접지정[Enter] :"));	
	ret = ads_ssget(NULL, NULL, NULL, NULL, ssname);
//-- by iknow... 2007.5.21 --// 기준선 점지정 추가..
	BOOL bPtmode = FALSE;
	if (ret!=RTNORM)
	{
		bPtmode = TRUE;
		ads_point tpt, ptgr[2];
		AcGePoint2dArray ptArr;
		int rc2 = acedGetPoint(NULL, _T("\n자르기할 시작점: "), tpt);
		if(rc2!=RTNORM)		return;
		ptArr.append(asPnt2d(tpt));
		ads_point_set(tpt, ptgr[0]);
		while(1) 
		{
			rc2 = acedGetPoint(ptgr[0], _T("\n자르기할 다음점: "), tpt);
			if(rc2!=RTNORM)	break;
			ptArr.append(asPnt2d(tpt));
			ads_point_set(tpt, ptgr[1]);
			ads_grdraw(ptgr[0], ptgr[1], 7, 1);
			ads_point_set(ptgr[1], ptgr[0]);
		}
		if(ptArr.length()<2)	return;
		AcDbPolyline *pPLine = new AcDbPolyline(ptArr.length());
		for(int i=0; i<ptArr.length(); i++) 
			pPLine->addVertexAt(i, ptArr.at(i));
		AcDbObjectId idBasePline;
		postToDb(pPLine, idBasePline);
		acdbGetAdsName(ename, idBasePline);
		acedSSAdd(NULL, NULL, ssname);
		acedSSAdd(ename, ssname, ssname);
	}	
	//if (ret!=RTNORM)	return;
//
	while(1) {
		ret = acedGetPoint(0 , _T("\n>> 잘라낼 첫점을 지정하세요 : "),asDblArray(pTmp));	
		if (ret!=RTNORM)	break;
		IpArr.append(pTmp);
		while(1) {
			pPre = pTmp;
			ret = acedGetPoint(asDblArray(pPre), _T("\n>> 잘라낼 다음점을 지정하세요 : "),asDblArray(pTmp));	
			if (ret==RTNORM) {
				IpArr.append(pTmp);
				ads_grdraw(asDblArray(pPre), asDblArray(pTmp), 7, 1);
			}
			else
				break;
		}
		if(ret==RTCAN)	break;
		if(IpArr.length() > 0) {
			struct resbuf *rbs = NULL, *rbe = NULL;
			rbs = ads_buildlist(RTSTR, _T("TRIM"), RTPICKS, ssname, RTSTR, _T(""), RTSTR, _T("FENCE"), RTNONE);	
			rbe = ads_buildlist(RTSTR, _T(""), RTSTR, _T(""), 0);	
			ret = pnt2adscmd(rbs, IpArr, rbe);
			IpArr.removeSubArray(0, IpArr.length());
			if (ret!=RTNORM)	break;
		}
	}
	if (ssname)		acedSSFree(ssname);		
	if (bPtmode)	acdbEntDel(ename);	//-- by iknow... 2007.5.21 --// 기준선 점지정 추가..

//	ads_name ssname, plname;
//	ads_point pt1;
//	ads_point pts[2];
//	
//	ads_printf("\n자르기할 선 선택...");
//	struct resbuf *pRb;
//	int rc = ads_ssget(NULL, NULL, NULL, NULL, ssname);
//	if(rc == RTCAN) return;
//	else if(rc == RTERROR) {
//	//	return;
//		AcGePoint2dArray ptArr;
//		int rc2 = ads_getpoint(NULL, "\n자르기할 시작점: ", pt1);
//		if(rc2!=RTNORM) return;
//		ptArr.append(asPnt2d(pt1));
//		ads_point_set(pt1, pts[0]);
//		while(1) {
//			rc2 = ads_getpoint(pts[0], "\n자르기할 다음점: ", pts[1]);
//			if(rc2!=RTNORM) break;
//			ads_grdraw(pts[0], pts[1], 7, 1);
//			ptArr.append(asPnt2d(pts[1]));
//			ads_point_set(pts[1], pts[0]);
//		}
//		if(ptArr.length()<2) return;
//		AcDbPolyline *pPLine = new AcDbPolyline(ptArr.length());
//		for(int i=0; i<ptArr.length(); i++) {
//			pPLine->addVertexAt(i, ptArr.at(i));
//		}
//		postToDb(pPLine);
//		AcDbObjectId oId = pPLine->objectId(); // close하고 나서도 이런 게 된다.
//		pPLine->close();
//		acdbGetAdsName(plname, oId);
//		pRb = ads_buildlist(RTSTR, "trim", RTENAME, plname, RTSTR, "", 
//			RTSTR, "f", RTNONE);
//		isErase = true;
//		
//	}
//	else pRb = ads_buildlist(RTSTR, "trim", RTPICKS, ssname, RTSTR, "", 
//		RTSTR, "f", RTNONE);
//	
//	struct resbuf *pRb1 = pRb;
//	while(pRb1->rbnext!=NULL) pRb1 = pRb1->rbnext;
//	struct resbuf *pRb2 = pRb1;
//	pRb1->rbnext = ads_newrb(RTPOINT);
//	pRb1 = pRb1->rbnext;
//	ads_printf("\n자를 객체 선택..");
//	rc = ads_getpoint(NULL, "\n시작점: ", pRb1->resval.rpoint);
//	if(rc!=RTNORM) return;
//	while(1){
//		ads_point tempPt;
//		rc = ads_getpoint(pRb1->resval.rpoint, "\n다음점: ", tempPt);
//		if(rc!=RTNORM) break;
//		
//		ads_grdraw(pRb1->resval.rpoint, tempPt, 7, 1);
//		pRb1->rbnext = ads_newrb(RTPOINT);
//		ads_point_set(tempPt, pRb1->rbnext->resval.rpoint);
//		pRb1 = pRb1->rbnext;
//	}
//	pRb1->rbnext = NULL;	
//	pRb1->rbnext = ads_newrb(RTSTR);
//	pRb1 = pRb1->rbnext;
//
//	pRb1->rbnext = ads_newrb(RTSTR);
//	pRb1->rbnext->rbnext = NULL;	
//	ads_cmd(pRb);
//
//	struct resbuf *pTemp = pRb2;
//	while(1) {
//		while(pTemp->rbnext->rbnext!=NULL) pTemp = pTemp->rbnext;
//		
//		ads_relrb(pTemp->rbnext);
//		pTemp->rbnext = NULL;
//
//		if(pTemp==pRb2) break;
//		pTemp = pRb2;
//	}
//
//	ads_relrb(pRb);
//	ads_ssfree(ssname);

}


static double g_dStretch2 = 100.0;

void stretch()	// Multi Stretch 2 명령...
{
	TCHAR prompt[133] = _T("/0");	
	double dStretchDist = 0.0;

	_stprintf(prompt, _T("\n>> 신축 길이 <%.2f> : "), g_dStretch2);		
	int rc = ads_getreal(prompt, &dStretchDist);
	if (rc != RTNORM && rc != RTNONE) return;
	else if (rc == RTNONE) dStretchDist = g_dStretch2;
	else g_dStretch2 = dStretchDist;

	while(1) {
		ads_point startPt, endPt;
		rc = GetPoint(NULL,_T("\n>> 첫번째 코너 : "), startPt);		
		if (rc != RTNORM) return;
		rc = GetCorner(startPt, _T("\n>> 두번째 코너 : "), endPt);		
		if (rc != RTNORM) return;

		ads_name ssname;
		rc = ads_ssget(_T("C"), startPt, endPt, NULL, ssname);	
		if (rc != RTNORM) {	
			ads_printf(_T("\n선택된 객체가 없습니다."));	
			continue;
		}

		long lCount = 0;
		rc = ads_sslength(ssname, (Adesk::Int32*)&lCount);
		if (rc != RTNORM || lCount < 1) {
			ads_printf(_T("\n선택된 객체가 없습니다."));	
			continue;
		}

		long i;
		ads_name ename;
		for (i=0l; i<lCount; i++) {
			ads_ssname(ssname, i, ename);
			ads_redraw(ename, 3);
		}

		struct resbuf rb;
		ads_getvar(_T("ORTHOMODE"), &rb);	
		set_var_int(_T("ORTHOMODE"), 1);	
	
		ads_point dirPt;
		rc = GetPoint(endPt, _T("\n방향 : "), dirPt);	
		if (rc != RTNORM) return;

		AcGeVector3d vecDir = asPnt3d(dirPt) - asPnt3d(endPt);
		vecDir = vecDir.normal() * dStretchDist;

		ads_setvar(_T("ORTHOMODE"), &rb);	

		for (i=0l; i<lCount; i++) {
			if (ads_ssname(ssname, i, ename) != RTNORM) continue;

			AcDbObjectId idEnt;
			if (acdbGetObjectId(idEnt, ename) != Acad::eOk) continue;

			AcDbEntity* pEnt;
			if (acdbOpenObject(pEnt, idEnt, AcDb::kForWrite) != Acad::eOk) continue;

			AcGePoint3dArray ptArr;
			if (pEnt->getStretchPoints(ptArr) != Acad::eOk) {
				pEnt->close();
				continue;
			}

			AcDbIntArray indexArr;
			for (int j=0; j<ptArr.length(); j++) {
				if ((asPnt3d(startPt)-ptArr[j]).angleTo(asPnt3d(endPt)-ptArr[j])
					> 0.5*PI) indexArr.append(j);
			}

			if (pEnt->moveStretchPointsAt(indexArr, vecDir) != Acad::eOk) {
				pEnt->close();
				continue;
			}

			pEnt->close();
		}

		for (i=0l; i<lCount; i++) {
			ads_ssname(ssname, i, ename);
			ads_redraw(ename, 4);
		}

		ads_ssfree(ssname);
	}
}
/*
void stretch2()
{
	char prompt[133] = "/0";
	double dStretchDist = 0.0;

	sprintf(prompt, "\n>> 신축 길이 <%.2f>", g_dStretch2); 
	int rc = ads_getreal(prompt, &dStretchDist);
	if (rc != RTNORM && rc != RTNONE) return;
	else if (rc == RTNONE) dStretchDist = g_dStretch2;
	else g_dStretch2 = dStretchDist;

	while(1) {
		ads_point startPt, endPt;
		rc = ads_getpoint(NULL,"\n>> 첫번째 코너 : ", startPt);
		if (rc != RTNORM) return;
		rc = ads_getcorner(startPt, "\n>> 두번째 코너 : ", endPt);
		if (rc != RTNORM) return;

		ads_name ssCross, ssWindow;
	//	struct resbuf *pRb = ads_newrb(0);
	//	pRb->resval.rstring = strdup("LINE");
		rc = ads_ssget("C", startPt, endPt, NULL, ssCross);
	//	ads_relrb(pRb);
		if (rc != RTNORM) {	
			ads_printf("\n선택된 객체가 없습니다.");
			return;
		}

		ads_point dirPt;
		rc = ads_getpoint(startPt, "\n방향 : ", dirPt);
		if (rc != RTNORM) return;

		rc = ads_ssget("W", startPt, endPt, NULL, ssWindow);
	//	ads_relrb(pRb);
		if (rc == RTNORM) {
			long lCountC, lCountW;
			ads_sslength(ssCross, &lCountC);
			ads_sslength(ssWindow, &lCountW);
			if (lCountC != lCountW) {
				for (long i=0l; i<lCountW; i++) {
					ads_name eTemp;
					if (ads_ssname(ssWindow, i, eTemp) != RTNORM) continue;
					ads_ssdel(eTemp, ssCross);
				}
			}
			ads_sslength(ssCross, &lCountC);

			ads_name ssTemp;
			ads_name_set(ssCross, ssTemp);
			for (long i=0l; i<lCountC; i++) {
				ads_name eTemp;
				ads_ssname(ssTemp, i, eTemp);
				struct resbuf *pRbData = ads_entget(eTemp);
				if (_tcsicmp(assoc(pRbData, 0)->resval.rstring, _T("LINE")) != 0)	
					ads_ssdel(eTemp, ssCross);
				ads_relrb(pRbData);
			}
			ads_sslength(ssCross, &lCountC);

			if (lCountC > 0) {
				ads_name eTemp1, eTemp2;
				ads_ssname(ssWindow, 0, eTemp1);
				ads_ssname(ssCross, 0, eTemp2);
				struct resbuf *pRbData1 = ads_entget(eTemp1);
				struct resbuf *pRbData2 = ads_entget(eTemp2);

				ads_point ptComp, ptStart, ptEnd;
				ads_point_set(assoc(pRbData1, 10)->resval.rpoint, ptComp);
				ads_point_set(assoc(pRbData2, 10)->resval.rpoint, ptStart);
				ads_point_set(assoc(pRbData2, 11)->resval.rpoint, ptEnd);

				if (ads_distance(ptComp, ptStart) < ads_distance(ptComp, ptEnd)) {
					ads_point ptTemp;
					ads_point_set(ptStart, ptTemp);
					ads_point_set(ptEnd, ptStart);
					ads_point_set(ptTemp, ptEnd);
				}

				ads_real dAngle;
				if (ads_distance(ptStart, ptEnd) < ads_distance(ptStart, dirPt))
					dAngle = ads_angle(ptStart, ptEnd);
				else dAngle = ads_angle(ptEnd, ptStart);

				TCHAR buf[64], dist[32], angle[16];	
				ads_rtos(dStretchDist, 2, 2, dist);
				ads_angtos(dAngle, 0, 2, angle);
				_stprintf(buf, _T("@%s<%s "), dist, angle);	

				ads_name ssFinal;	
				ads_ssget(_T("C"), startPt, endPt, NULL, ssFinal);	
				if (lCountC == lCountW)
					ads_command(RTSTR, _T("_.move"), RTPICKS, ssFinal, RTSTR, _T(""),	
								RTPOINT, startPt, RTSTR, buf, RTNONE);
				else ads_command(RTSTR, _T("_.stretch"), RTPICKS, ssFinal, RTSTR, _T(""),	
								RTPOINT, startPt, RTSTR, buf, RTNONE);
				ads_ssfree(ssFinal);
			//	if (lCountC == lCountW)
			//		ads_command(RTSTR, "_.move", RTPOINT, startPt, RTPOINT, endPt, RTSTR, "", 
			//					RTPOINT, startPt, RTSTR, buf, RTNONE);
			//	else ads_command(RTSTR, "_.stretch", RTPOINT, startPt, RTPOINT, endPt, RTSTR, "", 
			//					RTPOINT, startPt, RTSTR, buf, RTNONE);

				ads_relrb(pRbData1);
				ads_relrb(pRbData2);
			}

			ads_ssfree(ssWindow);
		}
		else {
			ads_name ssTemp;
			ads_name_set(ssCross, ssTemp);
			long lCountC;
			ads_sslength(ssCross, &lCountC);
			for (long i=0l; i<lCountC; i++) {
				ads_name eTemp;
				ads_ssname(ssTemp, i, eTemp);
				struct resbuf *pRbData = ads_entget(eTemp);
				if (_tcsicmp(assoc(pRbData, 0)->resval.rstring, _T("LINE"))==0) {	
					ads_point ptStart, ptEnd;
					ads_point_set(assoc(pRbData, 10)->resval.rpoint, ptStart);
					ads_point_set(assoc(pRbData, 11)->resval.rpoint, ptEnd);

					ads_command(RTSTR, _T("_.point"), RTPOINT, ptStart, RTNONE);	

					ads_name ss;
					if (ads_ssget(_T("W"), startPt, endPt, NULL, ss) == RTNORM) {	
						ads_ssfree(ss);

						ads_point ptTemp;
						ads_point_set(ptStart, ptTemp);
						ads_point_set(ptEnd, ptStart);
						ads_point_set(ptTemp, ptEnd);
					}

					ads_command(RTSTR, _T("_.erase"), RTSTR, _T("l"), RTSTR, _T(""), RTNONE);	

					ads_real dAngle;
					if (ads_distance(ptStart, ptEnd) < ads_distance(ptStart, dirPt))
						dAngle = ads_angle(ptStart, ptEnd);
					else dAngle = ads_angle(ptEnd, ptStart);

					ads_point ptFinal;
					ads_polar(ptEnd, dAngle, dStretchDist, ptFinal);

					ads_point_set(ptFinal, assoc(pRbData, 11)->resval.rpoint);
					ads_point_set(ptStart, assoc(pRbData, 10)->resval.rpoint);

					ads_entmod(pRbData);
				}
				else ads_ssdel(eTemp, ssCross);

				ads_relrb(pRbData);
			}
		}

		ads_ssfree(ssCross);
	}
}
*/
void multi_main(TCHAR * buf, enum MULTI_TYPE type)	
{
	if(!CHK_LOCK()) return;
	ads_printf(buf);

	ads_name ename;
	ads_point pt;
	bool islocked = false;

	set_var_int(_T("CMDECHO"), 0);	
	ads_initget(0, _T(" "));	
	int rc = acedEntSel(_T("\n예외 처리할 레이어 선택 <none>: "), ename, pt);	
	switch(rc) {
	case RTCAN:
	case RTERROR:
		set_var_int(_T("CMDECHO"), 1);	
		return;
	case RTNORM:
		layer_lock(ename);
		islocked = true;
	}

	switch(type) {
	case EXTEND:
		extend();
		break;
	case FILLET:
		fillet();
		break;
	case TRIM:
		trim();
	}

	if(islocked) layer_unlock(ename);
	if(isErase) {
		ads_name result;
		ads_entlast(result);
		ads_entdel(result);
		isErase = false;
	}
	set_var_int(_T("CMDECHO"), 1);	
	ads_redraw(NULL, 0);
}

void multi_extend() {multi_main(_T("\n>> 다중 연장 (Multi Extend).."), EXTEND);}	
void multi_fillet() {multi_main(_T("\n>> 다중 모깎기 (Multi Fillet).."), FILLET);}	
void multi_trim() {multi_main(_T("\n>> 다중 자르기 (Multi Trim).."), TRIM);}	
//void multi_stretch2() {multi_main("\n>> 다중 신축 2 (Multi Stretch 2)..", STRETCH);}
void multi_stretch2()
{
	if(!CHK_LOCK()) return;
	ads_printf(_T("\n>> 다중 신축 2 (Multi Stretch 2).."));	

	set_var_int(_T("CMDECHO"), 0);	

//	struct resbuf rb;
//	rb.restype = RTSHORT;
//	ads_getvar("PDMODE", &rb);
//	set_var_int("PDMODE", 0);

	//stretch2();
	stretch();

//	ads_setvar("PDMODE", &rb);

	set_var_int(_T("CMDECHO"), 1);	
}



