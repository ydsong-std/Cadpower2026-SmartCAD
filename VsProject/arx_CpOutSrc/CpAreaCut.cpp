#include "stdafx.h"	//-- by iknow... 2004.01.28 --//
#include "CpAreaCutDlg.h"
#include <math.h>


//-- by iknow... 2004.12.13 --//	refactoring...
//#ifdef ACAD2000
//#include <dbapserv.h>
//#include <migrtion.h>
//#endif


#define streq(s,t) (_tcscmp((s),(t))==0) 

int actMode=0;

extern "C" // added by lado
void AreaCut();
BOOL actBoxMode(AcDbObjectId& eid,AcGePoint3dArray& pa);
BOOL actDrawMode(AcDbObjectId& eid,AcGePoint3dArray& pa);
BOOL actSelectMode(AcDbObjectId& eid,AcGePoint3dArray& pa);
void actGetPolyPoints(AcDbObjectId eid,AcGePoint3dArray& pa);
void actGetCirPoints(AcDbObjectId eid,AcGePoint3dArray& pa);
void actExplodeEnt(AcDbObjectId beId,AcGePoint3dArray pa,AcDbObjectIdArray& idArr);
void actGetEntList(AcDbObjectId beId,AcGePoint3dArray pa,AcDbObjectIdArray& idArr);
void actTrimEntList(AcDbObjectId beId,AcGePoint3dArray bpa,AcDbObjectIdArray idArr,int nSide,int nAction,
					AcDbObjectIdArray& tidArr);
void actSplitEntity(AcDbCurve* pCurve,AcGePoint3dArray bpa,AcGePoint3dArray rpa,
					int nSide,int nAction,AcDbObjectIdArray& tidArr);
BOOL actGetIntPoints(AcDbEntity* pEnt,AcDbObjectId beId,AcGePoint3dArray& rpa);
AcGePoint3d actGetMidPoint(AcDbCurve* pCurve);
AcDbObjectId actAddEntity(AcDbCurve* pCurve,AcDbCurve* pBaseCurve);
void actMoveEntity(AcDbObjectIdArray tidArr,AcGePoint3d bpt,AcGePoint3d pt);
void actSortPoints(AcGePoint3dArray& ptArr,AcGePoint3d bspt);

void AreaCut()
{
	//-- by iknow... 2005.7.6 --//
	if (!CheckFunction()) return;

	CAcModuleResourceOverride thisResource;	//-- by iknow... 2003.10.09 --//

	CpAreaCutDlg dlg;
	AcGePoint3dArray bpa;
	AcDbObjectId beId;

	if(dlg.DoModal()!=IDOK) return;
	
	xacInit();

	switch(dlg.m_nType){
	case 0: 
		if(!actBoxMode(beId,bpa)){ 
			xacReset();
			return;
		}
		break;
	case 1: 
		if(!actDrawMode(beId,bpa)){ 
			xacReset();
			return;
		}
		break;
	case 2:
		if(!actSelectMode(beId,bpa)){
			xacReset();
			return;
		}
		break;
	default: return;
	}
	xacSetVarInt(_T("OSMODE"),XAC_OS_NONE); 
	
	AcDbObjectIdArray idArr;
	actExplodeEnt(beId,bpa,idArr);
	actGetEntList(beId,bpa,idArr);

	if(idArr.length()>0){
		AcDbObjectIdArray tidArr;
		AcGePoint3d bpt,tpt;

		if(dlg.m_nAction<2){
			xacSetVarInt(_T("OSMODE"),XAC_OS_INT+XAC_OS_END); 

			if(xacGetPoint(_T("\n>> 기준점을 입력하세요:"),bpt)!=RTNORM){ 
				if(dlg.m_nType<2) xacEraseEntity(beId);
				xacReset();	
				return ;
			}
			if(xacGetPoint(bpt,_T("\n>> 다음점을 입력하세요:"),tpt)!=RTNORM){ 
				if(dlg.m_nType<2) xacEraseEntity(beId);
				xacReset();
				return ;
			}
		}
		xacSetVarInt(_T("OSMODE"),XAC_OS_NONE); 
		actTrimEntList(beId,bpa,idArr,dlg.m_nSide,dlg.m_nAction,tidArr);	

		if(dlg.m_nAction<2){
			actMoveEntity(tidArr,bpt,tpt);
		}
	}	

	if(dlg.m_nType<2) xacEraseEntity(beId);
	ads_redraw(NULL,1);
	xacReset();
}

BOOL actBoxMode(AcDbObjectId& eid,AcGePoint3dArray& pa)
{
	AcGePoint3d bpt,pt,mpt;
	double dx,dy;

	xacSetVarInt(_T("OSMODE"),XAC_OS_INT+XAC_OS_END); 

	if(xacGetPoint(_T("\n>> 시작점을 입력하세요:"),bpt)!=RTNORM) return FALSE; 
	if(xacGetCorner(bpt,_T("\n>> 다음점을 입력하세요:"),pt)!=RTNORM) return FALSE; 
	
	xacMidPoint(bpt,pt,mpt);

	dx=fabs(pt.x-bpt.x);
	dy=fabs(pt.y-bpt.y);
	
	xacCalBox(mpt,dx,dy,pa);
	eid=xacCreatePolyline(pa,FALSE,TRUE);
	xacGrLine(pa[0],pa[1],7);
	xacGrLine(pa[1],pa[2],7);
	xacGrLine(pa[2],pa[3],7);
	xacGrLine(pa[3],pa[0],7);

	return TRUE;	
}

BOOL actDrawMode(AcDbObjectId& eid,AcGePoint3dArray& pa)
{
	AcGePoint3d bpt,pt;
	TCHAR kwd[50]; 
	int rc;

	xacSetVarInt(_T("OSMODE"),XAC_OS_INT+XAC_OS_END); 

	if(xacGetPoint(_T("\n>> 시작점을 입력하세요:"),bpt)!=RTNORM) return FALSE; 
	pa.append(bpt);

	for(;;){
	
		rc=xacGetPoint(bpt,_T("\n>> Undo/<다음점을 입력하세요>:"),_T("Undo"),pt,kwd); 	
		if(rc==RTNORM){
			pa.append(pt);
			xacGrLine(bpt,pt,7);
			bpt=pt;
		}
		else if(rc==RTKWORD){
			if(pa.length()>1){
				pa.removeLast();
				bpt=pa.last();
				ads_redraw(NULL,1);
				for(int i=1;i<pa.length();i++){
					xacGrLine(pa[i-1],pa[i],7);
				}
			}			
		}
		else break;

		//if(xacGetPoint(bpt,"\n>> 다음점을 입력하세요:",pt)!=RTNORM) break;
		
	}
	xacGrLine(bpt,pa[0],7);

	if(pa.length()<=2){
		ads_printf(_T("\n입력한 점은 최소한 3개 이상이어야 합니다.")); 
		return FALSE;
	}	
	
	eid=xacCreatePolyline(pa,FALSE,TRUE);
	return TRUE;
}

BOOL actSelectMode(AcDbObjectId& eid,AcGePoint3dArray& pa)
{
	AcGePoint3d pt;
	int nType;

	if(!xacSelectEntity(_T("\n>> 경계선(Polyline,Circle)을 선택하시오:"),eid,pt)) return FALSE;	 
	xacSetVarInt(_T("OSMODE"),XAC_OS_NONE); 

	nType=xacGetEntityType(eid);

	if(nType==XAC_POLYLINE)		actGetPolyPoints(eid,pa);
	else if(nType==XAC_CIRCLE)	actGetCirPoints(eid,pa);
	else{
		ads_printf(_T("\n선택한 객체는 Polyline이나 Circle이 아닙니다.")); 
		return FALSE;
	}

	return TRUE;
}

void actGetPolyPoints(AcDbObjectId eid,AcGePoint3dArray& pa)
{
	AcDbEntity* pEnt1=NULL;	
	AcDbPolyline* pLine1;	
	AcGePoint3d pt,pt1,cpt;
	double bul,sang,eang,tang,rad;				

	if(acdbOpenObject(pEnt1, eid, AcDb::kForRead)!= Acad::eOk)  return ;	
	pLine1=(AcDbPolyline*)pEnt1;

	
	for(int i=0;i<(int)(pLine1->numVerts());i++){				
		pLine1->getPointAt(i,pt);
		pLine1->getPointAt((i+1)%pLine1->numVerts(),pt1);
		
		pLine1->getBulgeAt(i,bul);
		if(bul==0) pa.append(pt);
		else{			
			AcGeCircArc3d arc;	
			if(pLine1->getArcSegAt(i,arc)!=Acad::eOk) continue;
			
			cpt=arc.center();	
			rad=xacDistance(cpt,pt);

			if(bul>0){
				sang=xacAngle(cpt,pt);
				eang=xacAngle(cpt,pt1);
			}
			else{
				sang=xacAngle(cpt,pt1);
				eang=xacAngle(cpt,pt);
			}

			if(eang<sang) eang+=2*XPI;

			tang=sang;
			while(tang<=eang){
				xacPolar(cpt,tang,rad,pt);
				pa.append(pt);        
				tang+=XDTR(2);
			}			
			
		}

	}
	if(pa.first()==pa.last()){
		pa.removeLast();
	}


	pEnt1->close();
}

void actGetCirPoints(AcDbObjectId eid,AcGePoint3dArray& pa)
{
	double tang;
	AcDbEntity* pEnt1=NULL;	
	AcDbCircle* pCircle;	
	AcGePoint3d pt;

	if(acdbOpenObject(pEnt1, eid, AcDb::kForRead)!= Acad::eOk)  return ;	
	pCircle=(AcDbCircle*)pEnt1;

	tang=0.0;	
	while(tang<2*XPI){
		xacPolar(pCircle->center(),tang,pCircle->radius(),pt);
		pa.append(pt);        
		tang+=XDTR(2);
	}
	pEnt1->close();
}

void actGetEntList(AcDbObjectId beId,AcGePoint3dArray pa,AcDbObjectIdArray& idArr)
{   	
	Resbuf *plist,*tlist,*clist;
	ads_name sname,ename;

	plist=ads_buildlist(RTPOINT,asDblArray(pa[0]),0);
	clist=plist;
	for(int i=1;i<pa.length();i++){
		tlist=ads_buildlist(RTPOINT,asDblArray(pa[i]),0);
		clist->rbnext=tlist;
		clist=tlist;
	}
    clist->rbnext=NULL;

	if(ads_ssget(_T("CP"),plist,NULL,NULL,sname)!=RTNORM) return;     
    
	long  index = 0L;
	while(ads_ssname(sname, index, ename) == RTNORM){
		AcDbObjectId  objId;
		if(acdbGetObjectId (objId, ename)!=Acad::eOk){
			ads_ssfree(sname);
			return ;    
		}
		int nType=xacGetEntityType(objId);
		if(objId==beId){
			index++;
			continue;
		}

		if(nType==XAC_TEXT || nType==XAC_LINE || nType==XAC_ARC || nType==XAC_CIRCLE || nType==XAC_POLYLINE || nType==XAC_2DPOLYLINE || nType==XAC_3DPOLYLINE 
			|| nType==XAC_HATCH || nType==XAC_DIMENSION || nType==XAC_BLOCK || nType==XAC_IMAGE // 2007.3.13 hana
			|| nType==XAC_POINT || nType==XAC_SPLINE || nType==XAC_SOLID || nType==XAC_MTEXT){	// 2007.3.13 hana
			idArr.append(objId);
		}
		
  		index++;
	}

	ads_relrb(plist);
	ads_ssfree(sname);
}
////////////////////////////////////////////////////////////////////////////////
// 2007.3.15 hana
static Acad::ErrorStatus postToDatabase(AcDbVoidPtrArray eSet)
{

	Acad::ErrorStatus es;
	AcDbBlockTable *pBtbl;
	AcDbBlockTableRecord *pBtblr;
	es =acdbHostApplicationServices()->workingDatabase()
		->getSymbolTable(pBtbl, AcDb::kForRead);
	if (es != Acad::eOk)
	{
		acutPrintf(_T("\nFailed to open block table"));
		return es;
	}
	es=pBtbl->getAt(ACDB_MODEL_SPACE, pBtblr,AcDb::kForWrite);
	if (es != Acad::eOk)
	{
		acutPrintf(_T("\nFailed to open block table record"));
		es =pBtbl->close();
		if (es != Acad::eOk)
		{
			acutPrintf(_T("\nFailed to close block table"));
		}
		return es;
	}

	es =pBtbl->close();
	if (es != Acad::eOk)
	{
		acutPrintf(_T("\nFailed to close block table"));
		return es;
	}

	for(int i=0; i < eSet.length(); i++)
	{
		AcDbObjectId ObjId;
		AcDbEntity *pNewEnt=AcDbEntity::cast((AcRxObject*)eSet[i]);
		es=pBtblr->appendAcDbEntity(ObjId, pNewEnt);
		if (es != Acad::eOk)
		{
			acutPrintf(_T("\nFailed to append entity"));
		}

		es=pNewEnt->close();
		if (es != Acad::eOk)
		{
			acutPrintf(_T("\nFailed to close entity"));
		}
	}

	es=pBtblr->close();
	if (es != Acad::eOk)
	{
		acutPrintf(_T("\nFailed to close block table record"));
	}
	return es;
}
// 2007.3.15 hana
Acad::ErrorStatus ExplodeEntity(AcDbObjectId objId)
{
	AcDbEntity* pEnt;
	acdbOpenAcDbEntity(pEnt,objId,AcDb::kForWrite);
	AcDbVoidPtrArray eSet;
	Acad::ErrorStatus es=pEnt->explode(eSet);
	if (es == Acad::eOk) 
	{	
		pEnt->close();
		//delete the original entity
		es=postToDatabase(eSet); 
		if (es != Acad::eOk)
		{
			acutPrintf(_T("\nFailed to append entites to database"));
			return es;
		}
		return es;
	}
	else//self
	{
		pEnt->close();
		return es;
	}
}
/////////////////////////////////////////////////////////////////////////////////
void actExplodeEnt(AcDbObjectId beId,AcGePoint3dArray pa,AcDbObjectIdArray& idArr)
{   	
	Resbuf *plist,*tlist,*clist;
	ads_name sname,ename;

	plist=ads_buildlist(RTPOINT,asDblArray(pa[0]),0);
	clist=plist;
	for(int i=1;i<pa.length();i++){
		tlist=ads_buildlist(RTPOINT,asDblArray(pa[i]),0);
		clist->rbnext=tlist;
		clist=tlist;
	}
    clist->rbnext=NULL;

	if(ads_ssget(_T("CP"),plist,NULL,NULL,sname)!=RTNORM) return;     
    
	long  index = 0L;
	while(ads_ssname(sname, index, ename) == RTNORM){
		AcDbObjectId  objId;
		if(acdbGetObjectId (objId, ename)!=Acad::eOk){
			ads_ssfree(sname);
			return ;    
		}
		int nType=xacGetEntityType(objId);
		if(objId==beId){
			index++;
			continue;
		}

		//if(nType==XAC_POLYLINE || nType==XAC_2DPOLYLINE || nType==XAC_3DPOLYLINE){	// 2007.3.15 hana
		//	ads_command(RTSTR,_T("EXPLODE"),RTENAME,ename,RTNONE); 
		//}

		// 2007.3.19 hana - trim되어질 폴리라인만 explode시킨다.
		if(nType==XAC_POLYLINE || nType==XAC_2DPOLYLINE || nType==XAC_3DPOLYLINE){	
			AcDbEntity* pEnt=NULL;		
			AcGePoint3dArray rpa;
			if(acdbOpenObject(pEnt, objId, AcDb::kForWrite)== Acad::eOk)
			{
				if(actGetIntPoints(pEnt,beId,rpa)){
					pEnt->close();
					if(rpa.length()>0){
						Acad::ErrorStatus es = ExplodeEntity(objId);
						if (es == Acad::eOk)
							acdbEntDel(ename);
					}
				}
			}
		}
		index++;
	}

	ads_relrb(plist);
	ads_ssfree(sname);
}


void actTrimEntList(AcDbObjectId beId,AcGePoint3dArray bpa,AcDbObjectIdArray idArr,int nSide,int nAction,
					AcDbObjectIdArray& tidArr)
{	

	for(int i=0;i<idArr.length();i++){
		AcDbEntity* pEnt=NULL;		
		AcGePoint3dArray rpa;
		if(idArr.at(i)==beId) continue;

		if(acdbOpenObject(pEnt, idArr.at(i), AcDb::kForWrite)!= Acad::eOk)  break;
		if(pEnt==NULL) break;		

		if(actGetIntPoints(pEnt,beId,rpa)){
			if(rpa.length()>0){
				//actSplitEntity((AcDbCurve*)pEnt,bpa,rpa,nSide,nAction,tidArr);
				////////////////////////////////////////////////////////////////
				//2007.3.14 hana 
				int nType;
				nType=xacGetEntityType(pEnt);
				if( nType==XAC_LINE || nType==XAC_CIRCLE || nType==XAC_ARC || nType==XAC_POLYLINE 
					|| nType==XAC_2DPOLYLINE || nType==XAC_3DPOLYLINE || nType==XAC_SPLINE)
					actSplitEntity((AcDbCurve*)pEnt,bpa,rpa,nSide,nAction,tidArr);
				/////////////////////////////////////////////////////////////////
			}
			else{
				if(nSide==0){					
					if(nAction==0){ // 복사
						
						AcDbEntity* pClone = AcDbEntity::cast(pEnt->clone());
						if(pClone!=NULL){
							AcDbObjectId eId=actAddEntity((AcDbCurve*)pClone,(AcDbCurve*)pEnt);
							pClone->close();
							tidArr.append(eId);							
						}
						
					}
					else if(nAction==1){ // 이동
						tidArr.append(idArr.at(i));	
					}
					else if(nAction==2) pEnt->erase();//삭제
				}
			}

		}
		pEnt->close();		
	}
}


BOOL actGetIntPoints(AcDbEntity* pEnt,AcDbObjectId beId,AcGePoint3dArray& rpa)
{	
	AcDbEntity* pBaseEnt=NULL;
    if(acdbOpenObject(pBaseEnt, beId, AcDb::kForRead)!= Acad::eOk)  return FALSE;
	
	pBaseEnt->intersectWith(pEnt,AcDb::kOnBothOperands,rpa);	
	pBaseEnt->close();
	return TRUE;
}

void actSplitEntity(AcDbCurve* pCurve,AcGePoint3dArray bpa,AcGePoint3dArray rpa,
					int nSide,int nAction,AcDbObjectIdArray& tidArr)
{
	AcDbVoidPtrArray curveSegs;
	AcDbCurve* tmpCurve;
	AcGePoint3d mpt;
	AcDbObjectId eId;
	int nType;
	
	nType=xacGetEntityType(pCurve);

	if(nType==XAC_LINE){
		AcGePoint3d spt;
		pCurve->getStartPoint(spt);
		actSortPoints(rpa,spt);
	}

//	if(nType==XAC_POLYLINE || nType==XAC_2DPOLYLINE || nType==XAC_3DPOLYLINE || nType==XAC_SPLINE)
/*
	for(int j=0;j<rpa.length();j++){
		xacSetColor(j+1);
		xacCreateCircle(rpa[j],50,TRUE);
	}
*/
	if(pCurve->getSplitCurves(rpa, curveSegs)!=Acad::eOk) return;
	
    for (int i=0; i<curveSegs.length(); i++) {
		tmpCurve=NULL;
		tmpCurve = static_cast<AcDbCurve*>(curveSegs[i]);
		if(tmpCurve==NULL) continue;

		mpt=actGetMidPoint(tmpCurve);
		if(nSide==0){ //내부
			if(xacIsInner(bpa,mpt)>=0){		//	in
				if(nAction<2){				//복사, 이동
					eId=actAddEntity(tmpCurve,pCurve);
					tidArr.append(eId);
				}				
			}
			else{
				if(nAction != 0)
					actAddEntity(tmpCurve,pCurve);
			}
		}
		else{	//외부
			if(xacIsInner(bpa,mpt)<0){		//out		
				if(nAction<2){				//복사, 이동
					eId=actAddEntity(tmpCurve,pCurve);
					tidArr.append(eId);
				}
			}
			else{
				if(nAction != 0)
					actAddEntity(tmpCurve,pCurve);
			}
		}			
		tmpCurve->close();		
	}        
	if(nAction>0) pCurve->erase();	
}

AcDbObjectId actAddEntity(AcDbCurve* pCurve,AcDbCurve* pBaseCurve)
{
	AcDbBlockTable *pBlockTable;
	acdbCurDwg()->getBlockTable(pBlockTable,AcDb::kForRead);

	AcDbBlockTableRecord *pBlockTableRecord;
	pBlockTable->getAt(ACDB_MODEL_SPACE, pBlockTableRecord,AcDb::kForWrite);
	pBlockTable->close();

	AcDbObjectId eId;

	pCurve->setLayer(pBaseCurve->layer());
	pCurve->setColorIndex(pBaseCurve->colorIndex());
	pCurve->setLinetype(pBaseCurve->linetype());

	pBlockTableRecord->appendAcDbEntity(eId, pCurve);
	pBlockTableRecord->close();

	return eId;
}

AcGePoint3d actGetMidPoint(AcDbCurve* pCurve)
{
	AcGePoint3d mp,ept;
	double dist;
	
	pCurve->getEndPoint(ept);
	pCurve->getDistAtPoint(ept,dist);
	pCurve->getPointAtDist(dist/2.0,mp);
	return mp;
}

void actMoveEntity(AcDbObjectIdArray tidArr,AcGePoint3d bpt,AcGePoint3d pt)
{
	AcGeVector3d vec;
	AcGeMatrix3d mat;
	
	vec=pt-bpt;
	mat.setToTranslation(vec);

	for(int i=0;i<tidArr.length();i++){
		AcDbEntity* pEnt=NULL;				

		if(acdbOpenObject(pEnt, tidArr.at(i), AcDb::kForWrite)!= Acad::eOk)  break;
		if(pEnt==NULL) continue;		
		pEnt->transformBy(mat);		
		pEnt->close();		
	}
}

void actSortPoints(AcGePoint3dArray& ptArr,AcGePoint3d bspt)
{
	int i,j;
	double dis1,dis2;

	for(i=0;i<ptArr.length()-1;i++){
		for(j=ptArr.length()-1;j>i;--j){
			dis1=bspt.distanceTo(ptArr[j]);
			dis2=bspt.distanceTo(ptArr[j-1]);
			
			if(dis2>dis1){
				ptArr.swap(j,j-1);					
			}			
		}
	}
}
