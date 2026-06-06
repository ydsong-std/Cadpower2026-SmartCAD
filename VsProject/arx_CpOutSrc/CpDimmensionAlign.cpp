#include "stdafx.h"	//-- by iknow... 2004.01.28 --//
#include <math.h>

#define streq(s,t) (_tcscmp((s),(t))==0) 

extern "C"
void DimensionAlign();

extern "C"				
void DimensionLengthenModify();		//-- by iknow... 2004.07.23 --//



BOOL SelectDimList(const TCHAR* msg,AcDbObjectIdArray& eidArr); 
BOOL SelectBaseDimension(const TCHAR* msg,AcDbObjectId& baseDim,AcGePoint3d& basePt); 
void AlignDimensionBaseMode(AcDbObjectIdArray dimArr,AcDbObjectId baseDim,AcGePoint3d basePt);
void AlignDimensionPointMode(AcDbObjectIdArray dimArr,AcDbObjectId baseDim,AcGePoint3d basePt);
BOOL GetDimensionPoint(AcDbObjectId baseDim,AcGePoint3d& bspt,AcGePoint3d& bept,AcGePoint3d& bhpt);
void ResetDimPoint(AcDbObjectId eid,AcGePoint3d spt,AcGePoint3d ept);
AcGePoint3d GetDimLinePoint(AcGePoint3d spt,AcGePoint3d ept,AcGePoint3d hpt);
void TrimDimLine(AcDbObjectId dimId,AcGePoint3d trimSpt,AcGePoint3d trimEpt);
void ChangeDimTextPos(AcDbObjectIdArray dimArr);


//-- by iknow... 2004.12.13 --//	refactoring...
//struct resbuf *dxf(struct resbuf *rchain, int code)
//{
//    while((rchain != NULL) && (rchain->restype != code))
//        rchain = rchain->rbnext;
//    return rchain;
//}



void DimensionLengthenModify()		// 치수선 간격이 좁아 화살이 반대로 서는걸 막는 기능. dxf 코드 참조.
{	
	ads_printf(_T("\n>> 치수선 연장길이 정리")); 

	//-- by iknow... 2005.7.6 --//
	if (!CheckFunction()) return;

	struct resbuf *filter;
	ads_name ssname;
	int success;

	filter = ads_buildlist(RTDXF0, _T("DIMENSION"), NULL); 
	if (!filter) {		
		ads_fail(_T("\n <*ERROR*> 필터 생성 실패!\n")); 
		return;
	}
	success = ads_ssget(NULL, NULL, NULL, filter, ssname);
	ads_relrb(filter);
	if (success == RTCAN) return;
	
	long count;
	ads_name ename;
	if (ads_sslength(ssname, (Adesk::Int32*)&count)!=RTNORM) 
		return;

	struct resbuf *rb, *ls;
	for (int i=0; i<count; i++) {
		ads_ssname(ssname, i, ename);				
		rb = ads_entget(ename);
		if (rb) {
			ls = dxf(rb, 70);				//color
			if (ls)
				ls->resval.rint = 160;
			ads_entmod(rb);
		}
	}
	ads_ssfree(ssname);
}


void DimensionAlign()
{
	//-- by iknow... 2005.7.6 --//
	if (!CheckFunction()) return;

	AcDbObjectIdArray dimArr;
	AcDbObjectId baseDim;
	AcGePoint3d basePt;
	int mode=0;
	
	if(SelectDimList(_T("\n>> 정렬하고자 하는 치수선들을 선택하세요:"),dimArr)==FALSE) return; 	
	
	if(dimArr.length()==0){
		ads_printf(_T("\n선택된 치수선이 없습니다.")); 
		return;
	}

	ads_initget(0,_T("D")); 
	int rc=xacGetPoint(_T("\n\n>> 기준 치수선 선택(D)/<기준점 선택>: "),basePt); 
	if(rc==RTNORM){
		mode=1;		
		baseDim=dimArr[0];
	}
	else if(rc==RTKWORD){
		TCHAR kwd[20]; 

		ads_getinput(kwd);
		if(streq(kwd, _T("D"))){ 
			if(SelectBaseDimension(_T("\n>> 기준 치수선을 선택하세요:"),baseDim,basePt)==FALSE) return;	 		
			mode=2;
		}
		else return;
	}
	else return;	
	

	xacInit();	
	switch(mode){
	case 1: AlignDimensionPointMode(dimArr,baseDim,basePt); break;
	case 2: AlignDimensionBaseMode(dimArr,baseDim,basePt); break;
	}
	
	xacReset();

}


BOOL SelectDimList(const TCHAR* msg,AcDbObjectIdArray& eidArr) 
{
	ads_name ename;
	ads_name  ss;
	long  i = 0L;

	ads_printf(msg);	
	if(ads_ssget(NULL, NULL, NULL, NULL, ss) != RTNORM) return FALSE;

	while(ads_ssname(ss, i, ename) == RTNORM){
		AcDbObjectId  objId;
		if(acdbGetObjectId (objId, ename)!=Acad::eOk){
			ads_ssfree(ss);
			return FALSE;    
		}

		AcDbEntity* pEnt=NULL;
		if(acdbOpenObject(pEnt, objId, AcDb::kForRead)!=Acad::eOk){
			ads_ssfree(ss);
			return FALSE;
		}
		if(pEnt==NULL){
			ads_ssfree(ss);
			return FALSE;	
		}
		
		if(pEnt->isKindOf(AcDbRotatedDimension::desc()))		eidArr.append(objId);					
		else if(pEnt->isKindOf(AcDbAlignedDimension::desc()))	eidArr.append(objId);	
		
		pEnt->close();
		
  		i++;
	}
	ads_ssfree(ss);
	return TRUE;
}

BOOL SelectBaseDimension(const TCHAR* msg,AcDbObjectId& baseDim,AcGePoint3d& basePt) 
{
	AcDbObjectId eid;
	AcGePoint3d pt;

	for(;;){
		if(!xacSelectEntity(msg,eid,pt)) return FALSE;

		AcDbEntity* pEnt=NULL;
		if(acdbOpenObject(pEnt, eid, AcDb::kForRead)!= Acad::eOk)  return FALSE;
		if(pEnt==NULL) return FALSE;

		if(xacGetEntityType(pEnt)==XAC_DIMENSION){
			baseDim=eid;
			basePt=pt;

			pEnt->close();
			return TRUE;
		}
		pEnt->close();
		ads_printf(_T("\n선택한 엔터티는 치수선이 아닙니다.")); 
	}
	return FALSE;
}

void AlignDimensionBaseMode(AcDbObjectIdArray dimArr,AcDbObjectId baseDim,AcGePoint3d basePt)
{
	AcGePoint3d bspt,bept,bhpt,blpt;
	AcGePoint3d trimSpt,trimEpt;
	double hang,dis1,dis2;

	xacSetVarInt(_T("OSMODE"),XAC_OS_NONE);	 

	if(!GetDimensionPoint(baseDim,bspt,bept,bhpt)) return;

	hang=xacAngle(bept,bhpt);
	blpt=GetDimLinePoint(bspt,bept,bhpt);
	
	dis1=xacDistance(basePt,bspt);
	dis2=xacDistance(basePt,bept);

	if(dis1<dis2){
		xacPolar(bspt,hang+XDTR(90),100,trimSpt);
		xacPolar(bspt,hang-XDTR(90),100,trimEpt);
	}
	else{
		xacPolar(bept,hang+XDTR(90),100,trimSpt);
		xacPolar(bept,hang-XDTR(90),100,trimEpt);
	}

	TrimDimLine(baseDim,trimSpt,trimEpt);	

	for(int i=0;i<dimArr.length();i++){
		TrimDimLine(dimArr[i],trimSpt,trimEpt);
	}
}

void AlignDimensionPointMode(AcDbObjectIdArray dimArr,AcDbObjectId baseDim,AcGePoint3d basePt)
{
	AcGePoint3d bspt(0,0,0),bept(0,0,0),bhpt(0,0,0);
	AcGePoint3d trimSpt(0,0,0),trimEpt(0,0,0);
	double hang;

	xacSetVarInt(_T("OSMODE"),XAC_OS_NONE); 	 

	if(!GetDimensionPoint(baseDim,bspt,bept,bhpt)) return;

	hang=xacAngle(bept,bhpt);

	xacPolar(basePt,hang+XDTR(90),100,trimSpt);
	xacPolar(basePt,hang-XDTR(90),100,trimEpt);


	TrimDimLine(baseDim,trimSpt,trimEpt);	

	for(int i=0;i<dimArr.length();i++){
		if(dimArr[i]!=baseDim){
			TrimDimLine(dimArr[i],trimSpt,trimEpt);
		}
	}
}

AcGePoint3d GetDimLinePoint(AcGePoint3d spt,AcGePoint3d ept,AcGePoint3d hpt)
{
	AcGePoint3d tpt,lpt;
	double hang,dist;

	hang=xacAngle(ept,hpt);
	xacPerPoint(ept,hpt,spt,tpt);
	dist=xacDistance(spt,tpt);

	if(xacCheckSide(ept,hpt,spt)==XAC_LEFT_SIDE) 
		xacPolar(hpt,hang+XDTR(90),dist,lpt);
	else 
		xacPolar(hpt,hang-XDTR(90),dist,lpt);
	
	return lpt;
}

BOOL GetDimensionPoint(AcDbObjectId baseDim,AcGePoint3d& bspt,AcGePoint3d& bept,AcGePoint3d& bhpt)
{
	AcDbDimension* pDim=NULL;
	if(acdbOpenObject(pDim, baseDim, AcDb::kForRead)!= Acad::eOk)  return FALSE;
	if(pDim==NULL) return FALSE;	
	
	if(pDim->isKindOf(AcDbRotatedDimension::desc())){
		AcDbRotatedDimension* pRotDim=(AcDbRotatedDimension*)pDim;
		bspt=pRotDim->xLine1Point();
		bept=pRotDim->xLine2Point();
		bhpt=pRotDim->dimLinePoint();
		
		pDim->close();
		return TRUE;
	}
	else if(pDim->isKindOf(AcDbAlignedDimension::desc())){		
		AcDbAlignedDimension* pAlignDim=(AcDbAlignedDimension*)pDim;
		bspt=pAlignDim->xLine1Point();
		bept=pAlignDim->xLine2Point();
		bhpt=pAlignDim->dimLinePoint();
		
		pDim->close();
		return TRUE;
	}

	pDim->close();
	return FALSE;
}



void ResetDimPoint(AcDbObjectId eid,AcGePoint3d spt,AcGePoint3d ept)
{
	AcDbEntity* pEnt=NULL;
	if(acdbOpenObject(pEnt, eid, AcDb::kForWrite)!=Acad::eOk)  return;
	if(pEnt==NULL) return;	
	
	if(pEnt->isKindOf(AcDbRotatedDimension::desc())){
		AcDbRotatedDimension* pRotDim=(AcDbRotatedDimension*)pEnt;

		pRotDim->setXLine1Point(spt);
		pRotDim->setXLine2Point(ept);		
	}
	else if(pEnt->isKindOf(AcDbAlignedDimension::desc())){		
		AcDbAlignedDimension* pAlignDim=(AcDbAlignedDimension*)pEnt;

		pAlignDim->setXLine1Point(spt);
		pAlignDim->setXLine2Point(ept);
		
	}

	pEnt->close();
}

void TrimDimLine(AcDbObjectId dimId,AcGePoint3d trimSpt,AcGePoint3d trimEpt)
{
	AcGePoint3d bspt(0,0,0),bept(0,0,0),bhpt(0,0,0),blpt(0,0,0);
	AcGePoint3d tspt(0,0,0),tept(0,0,0);
	double bang,dang;

	if(!GetDimensionPoint(dimId,bspt,bept,bhpt)) return;

	blpt=GetDimLinePoint(bspt,bept,bhpt);

	bang=xacAngle(trimSpt,trimEpt);
	dang=xacAngle(blpt,bhpt);
	
	trimSpt.z = trimEpt.z = bspt.z = bept.z = blpt.z = bhpt.z = 0.0;
	if(RTNORM != xacInters(trimSpt,trimEpt,bspt,blpt,0,tspt))
		return;
	if(RTNORM != xacInters(trimSpt,trimEpt,bept,bhpt,0,tept))
		return;

	ResetDimPoint(dimId,tspt,tept);
}


