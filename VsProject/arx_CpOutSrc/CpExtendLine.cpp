#include "stdafx.h"	//-- by iknow... 2004.01.28 --//
#include <math.h>

#define streq(s,t) (_tcscmp((s),(t))==0)	

extern "C" // added by lado
void ExtendLine();
BOOL SelectBaseList(const TCHAR* msg,AcDbObjectIdArray& eidArr); 
void ExtendLineEnt(AcDbLine* pLine,AcGePoint3d bspt,AcGePoint3d bept);
void ExtendLineMode(AcDbObjectIdArray baseArr,AcGePoint3d bspt,AcGePoint3d bept);
void ExtendPolylineEnt(AcDbPolyline* pPoly,AcGePoint3d bspt,AcGePoint3d bept);
void ExtendEntityMode(AcDbObjectIdArray baseArr,AcDbObjectId baseId);
void ExtendPolylineMode(AcDbObjectIdArray baseArr,AcDbPolyline* pBasePoly);
void ExtendLinePolyEnt(AcDbLine* pLine,AcDbPolyline* pBasePoly);
void ExtendPolyPolyEnt(AcDbPolyline* pPoly,AcDbPolyline* pBasePoly);
void HilightEntity(AcDbObjectId eid,BOOL mode);

void ExtendLine()
{
	//-- by iknow... 2005.7.6 --//
	if (!CheckFunction()) return;

	int rc,mode=0;
	TCHAR kwd[20];	
	AcGePoint3d bspt,bept;
	AcDbObjectId baseId;
	AcDbObjectIdArray baseArr;
	
	xacInit();

	xacSetVarInt(_T("OSMODE"),XAC_OS_END+XAC_OS_INT);		

	ads_initget(0, _T("S")); 
	rc=xacGetPoint(_T("\n>> 경계선 선택(S)/<경계 시작점>:"),bspt); 	

	if(rc==RTNORM){
		if(xacGetPoint(bspt,_T("\n>> 경계 끝점:"),bept)!=RTNORM){ 
			xacReset();
			return;
		}
		mode=1;
	}
	else if(rc==RTKWORD){
		ads_getinput(kwd);

		if(streq(kwd, _T("S"))){ 
			if(!xacSelectEntity(_T("\n>> 경계선을 선택하세요:"),baseId)){ 
				xacReset();
				return;
			}
	
			HilightEntity(baseId,TRUE);
			mode=2;
		}
	}
	else{
		xacReset();
		return;
	}
	
	if(!SelectBaseList(_T("\n>> 연장할 객체들을 선택하세요:"),baseArr)){	
		xacReset();
		return;
	}
	
	if(mode==2) HilightEntity(baseId,FALSE);

	xacSetVarInt(_T("OSMODE"),XAC_OS_NONE);	
	
	switch(mode){
	case 1:	ExtendLineMode(baseArr,bspt,bept); break;
	case 2:	ExtendEntityMode(baseArr,baseId); break;
	}
	xacReset();


}

// 엔테티를 Hilight/Unhilight 시킨다.
void HilightEntity(AcDbObjectId eid,BOOL mode)
{
	AcDbEntity* pEnt=NULL;
	if(acdbOpenObject(pEnt, eid, AcDb::kForWrite)!=Acad::eOk) return;
	if(pEnt==NULL) return;

	if(mode) pEnt->highlight();
	else pEnt->unhighlight();

	pEnt->close();
}


//연장할 객체들을 선택한다.
BOOL SelectBaseList(const TCHAR* msg,AcDbObjectIdArray& eidArr) 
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
		
		if(pEnt->isKindOf(AcDbLine::desc()))			eidArr.append(objId);					
		else if(pEnt->isKindOf(AcDbPolyline::desc()))	eidArr.append(objId);	
		
		pEnt->close();
		
  		i++;
	}
	ads_ssfree(ss);
	return TRUE;
}

// 두점에 대해서 객체들을 연장한다.
void ExtendLineMode(AcDbObjectIdArray baseArr,AcGePoint3d bspt,AcGePoint3d bept)
{
	for(int i=0;i<baseArr.length();i++){
		AcDbEntity* pEnt=NULL;
		if(acdbOpenObject(pEnt, baseArr[i], AcDb::kForWrite)!=Acad::eOk) return;			
		if(pEnt==NULL)	return ;			
		
		if(pEnt->isKindOf(AcDbLine::desc()))			ExtendLineEnt((AcDbLine*)pEnt,bspt,bept);					
		else if(pEnt->isKindOf(AcDbPolyline::desc()))	ExtendPolylineEnt((AcDbPolyline*)pEnt,bspt,bept);
		
		pEnt->close();
	}
}

// 경계선(Entity)에 대해서 객체들을 연장한다. 
void ExtendEntityMode(AcDbObjectIdArray baseArr,AcDbObjectId baseId)
{
	int etype;
	AcGePoint3d spt,ept;

	etype=xacGetEntityType(baseId);
	
	AcDbEntity* pEnt=NULL;
	if(acdbOpenObject(pEnt, baseId, AcDb::kForRead)!=Acad::eOk) return;			
	if(pEnt==NULL)	return ;			
	
	switch(etype){
	case XAC_LINE:
		{		
		AcDbLine* pLine=(AcDbLine*)pEnt;
		spt=pLine->startPoint();
		ept=pLine->endPoint();
		pEnt->close();

		ExtendLineMode(baseArr,spt,ept);

		return;
		}
	case XAC_POLYLINE:
		ExtendPolylineMode(baseArr,(AcDbPolyline*)pEnt);
		pEnt->close();
		return;

	default:
		ads_printf(_T("\n경계선은 선이나 폴리선이어야 합니다."));	
		break;
	}	
	pEnt->close();
}

// 폴리라인에 대해서 객체들을 연장한다.
void ExtendPolylineMode(AcDbObjectIdArray baseArr,AcDbPolyline* pBasePoly)
{
	for(int i=0;i<baseArr.length();i++){
		AcDbEntity* pEnt=NULL;
		if(acdbOpenObject(pEnt, baseArr[i], AcDb::kForWrite)!=Acad::eOk) return;			
		if(pEnt==NULL)	return ;			
		
		if(pEnt->isKindOf(AcDbLine::desc()))			ExtendLinePolyEnt((AcDbLine*)pEnt,pBasePoly);					
		else if(pEnt->isKindOf(AcDbPolyline::desc()))	ExtendPolyPolyEnt((AcDbPolyline*)pEnt,pBasePoly);
		
		pEnt->close();
	}
}

// 두점에 대해서 선분을 연장한다.
void ExtendLineEnt(AcDbLine* pLine,AcGePoint3d bspt,AcGePoint3d bept)
{
	AcGePoint3d spt,ept,rpt;
	double dis1,dis2;

	spt=pLine->startPoint();
	ept=pLine->endPoint();

	if(xacInters(bspt,bept,spt,ept,0,rpt)!=RTNORM) return;

	dis1=xacDistance(rpt,spt);
	dis2=xacDistance(rpt,ept);

	if(dis1<dis2) pLine->setStartPoint(rpt);
	else		  pLine->setEndPoint(rpt);
}

// 두점에 대해서 폴리라인을 연장한다.
void ExtendPolylineEnt(AcDbPolyline* pPoly,AcGePoint3d bspt,AcGePoint3d bept)
{
	int nCount;
	AcGePoint3d spt,ept,hpt1,hpt2,tept,rpt;
	double sbul,ebul;
	double dis1,dis2;

	nCount=pPoly->numVerts();

	pPoly->getPointAt(0,spt);
	pPoly->getPointAt(nCount-1,ept);

	pPoly->getBulgeAt(0,sbul);
	pPoly->getBulgeAt(nCount-2,ebul);

	xacPerPoint(bspt,bept,spt,hpt1);
	xacPerPoint(bspt,bept,ept,hpt2);

	dis1=xacDistance(spt,hpt1);
	dis2=xacDistance(ept,hpt2);

	if(dis1<dis2){
		if(sbul==0.0){
			pPoly->getPointAt(1,tept);
			
			if(xacInters(bspt,bept,spt,tept,0,rpt)!=RTNORM) return;
			pPoly->setPointAt(0,AcGePoint2d(rpt.x,rpt.y));

			return;			
		}
	}
	else{
		if(ebul==0.0){
			pPoly->getPointAt(nCount-2,tept);
			
			if(xacInters(bspt,bept,ept,tept,0,rpt)!=RTNORM) return;
			pPoly->setPointAt(nCount-1,AcGePoint2d(rpt.x,rpt.y));

			return;			
		}
	}
}

// 폴라라인에 대해서 선분을 연장한다.
void ExtendLinePolyEnt(AcDbLine* pLine,AcDbPolyline* pBasePoly)
{
	AcGePoint3dArray rpa;
	AcGePoint3d spt,ept,rpt;
	double dis1,dis2;

	if(pBasePoly->intersectWith(pLine,AcDb::kExtendBoth,rpa)!=Acad::eOk) return;	

	if(rpa.length()!=1) return;
	rpt=rpa[0];

	spt=pLine->startPoint();
	ept=pLine->endPoint();

	dis1=xacDistance(rpt,spt);
	dis2=xacDistance(rpt,ept);

	if(dis1<dis2) pLine->setStartPoint(rpt);
	else		  pLine->setEndPoint(rpt);

}

//폴리라인에 대해서 폴리라인을 연장한다.
void ExtendPolyPolyEnt(AcDbPolyline* pPoly,AcDbPolyline* pBasePoly)
{
	AcGePoint3dArray rpa;	
	AcGePoint3d spt,ept,hpt1,hpt2,tept,rpt;
	double sbul,ebul;
	double dis1,dis2;
	int nCount;	


	if(pBasePoly->intersectWith(pPoly,AcDb::kExtendBoth,rpa)!=Acad::eOk) return;	

	if(rpa.length()!=1) return;
	rpt=rpa[0];

	nCount=pPoly->numVerts();

	pPoly->getPointAt(0,spt);
	pPoly->getPointAt(nCount-1,ept);

	pPoly->getBulgeAt(0,sbul);
	pPoly->getBulgeAt(nCount-2,ebul);	

	dis1=xacDistance(spt,rpt);
	dis2=xacDistance(ept,rpt);

	if(dis1<dis2){
		if(sbul==0.0){			
			pPoly->setPointAt(0,AcGePoint2d(rpt.x,rpt.y));
			return;			
		}
	}
	else{
		if(ebul==0.0){			
			pPoly->setPointAt(nCount-1,AcGePoint2d(rpt.x,rpt.y));
			return;			
		}
	}
}