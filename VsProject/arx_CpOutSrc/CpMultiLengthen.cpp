#include "stdafx.h"	//-- by iknow... 2004.01.28 --//
#include <math.h>

#define streq(s,t) (_tcscmp((s),(t))==0)	

extern "C" // added by lado
void MultiLengthen();

BOOL GetIncValue(double& len);
BOOL GetPersentValue(double& persent);
BOOL GetTotalValue(double& total);
BOOL SelObjectList(AcGePoint3d pt1,AcGePoint3d pt2,AcDbObjectIdArray& idArr);
void LengthenIncrease(AcGePoint3d pt1,AcGePoint3d pt2,AcDbObjectIdArray idArr,double& incVal);
void LengthenPersent(AcGePoint3d pt1,AcGePoint3d pt2,AcDbObjectIdArray idArr,double& perVal);
void LengthenTotal(AcGePoint3d pt1,AcGePoint3d pt2,AcDbObjectIdArray idArr,double& totVal);
BOOL GetBaseCurvePoint(AcDbCurve* pCurve,AcGePoint3d pt1,AcGePoint3d pt2,AcGePoint3d& bpt,int& pos);
void IncreaseCommand(AcDbObjectId eid,AcGePoint3d pt,double incVal);
BOOL IsInnerBox(AcGePoint3d pt1,AcGePoint3d pt2,AcGePoint3d pt);
BOOL GetCurvePoint(AcDbObjectId eid,AcGePoint3d& bpt,int pos);
void PersentCommand(AcDbObjectId eid,AcGePoint3d pt,double perVal);
void TotalCommand(AcDbObjectId eid,AcGePoint3d pt,double totVal);

double incVal=0.0;
double perVal=100;
double totVal=0.0;

void MultiLengthen()
{
	//-- by iknow... 2005.7.6 --//
	if (!CheckFunction()) return;

	TCHAR kw[20];	
	int rc;
	int mode=0;	

    ads_initget(0, _T("DE P T"));	
	rc = ads_getkword(_T("\n>> 증분(DE)/퍼센트(P)/합계(T): "), kw);	
    if (rc == RTNONE || rc != RTNORM) return;            
	
	if(streq(kw, _T("DE"))){	
		if(!GetIncValue(incVal)) return;
		mode=1;
	}
	else if(streq(kw, _T("P"))){	
		if(!GetPersentValue(perVal)) return;
		mode=2;
	}
	else if(streq(kw, _T("T"))){	
		if(!GetTotalValue(totVal)) return;
		mode=3;
	}
	else return;

	AcGePoint3d pt1,pt2;
	AcGePoint3dArray pa;
	AcDbObjectIdArray idArr;

	if(xacGetPoint(_T("\n>> 객체들을 선택하세요(첫번째 코너점):"),pt1)!=RTNORM) return;	
	if(xacGetCorner(pt1,_T("\n>> 객체들을 선택하세요(첫번째 코너점):"),pt2)!=RTNORM) return; 
	
	if(!SelObjectList(pt1,pt2,idArr)) return;
		
	switch(mode){
	case 1: LengthenIncrease(pt1,pt2,idArr,incVal); break;
	case 2: LengthenPersent(pt1,pt2,idArr,perVal); break;
	case 3:	LengthenTotal(pt1,pt2,idArr,totVal); break;
	}
		
}

BOOL GetIncValue(double& len)
{
	double tlen;
	TCHAR msg[100];	
	int ret;

	tlen=len;
	_stprintf(msg,_T("\n>> 증분길이 입력<%s> : "),xacStrFtos(tlen));  		

	ret=ads_getreal(msg,&tlen);
	if(ret!=RTNONE && ret!=RTNORM) return FALSE;	

	if(tlen>0){
		len=tlen;
		return TRUE;
	}
	return FALSE;
}

BOOL GetPersentValue(double& persent)
{
	double val;
	TCHAR msg[100];	
	int ret;

	val=persent;
	_stprintf(msg,_T("\n>> 퍼센트 길이 입력<%s> : "),xacStrFtos(val));		

	ret=ads_getreal(msg,&val);
	if(ret!=RTNONE && ret!=RTNORM) return FALSE;	

	if(val>0){
		persent=val;
		return TRUE;
	}
	return FALSE;
}

BOOL GetTotalValue(double& total)
{
	double val;	
	int ret;

	ret=ads_getreal(_T("\n>> 전체 길이 지정 : "),&val);	
	if(ret!=RTNONE && ret!=RTNORM) return FALSE;	

	if(val>0){
		total=val;
		return TRUE;
	}
	return FALSE;
}



//길이조정할 객체들을 선택한다.
BOOL SelObjectList(AcGePoint3d pt1,AcGePoint3d pt2,AcDbObjectIdArray& idArr)
{
	ads_name eset,ename;
	Adesk::Int32 sslen;
	AcDbObjectId oid;	
	int type;

	if(ads_ssget(_T("C"), asDblArray(pt1), asDblArray(pt2), NULL, eset)!=RTNORM) return FALSE;	
	
	if (ads_sslength(eset, &sslen) != RTNORM) return FALSE;

	for (long in=0; in<sslen; in++){
		if (ads_ssname(eset, in, ename) != RTNORM) continue;
		if(acdbGetObjectId(oid, ename)==Acad::eOk){
			type=xacGetEntityType(oid);
			if(type==XAC_LINE || type==XAC_POLYLINE) idArr.append(oid);
			
		}
	}

	ads_ssfree(eset);
	ads_ssfree(ename);

	return TRUE;
}


void LengthenIncrease(AcGePoint3d pt1,AcGePoint3d pt2,AcDbObjectIdArray idArr,double& incVal)
{	
	AcGePoint3dArray ptArr;
	AcDbObjectIdArray tidArr;
	AcGeIntArray posArr;
	AcGePoint3d bpt;
	int pos=0;
	int nCount=0;

	int i;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
	for(i=0;i<idArr.length();i++){
		AcDbEntity* pEnt=NULL;
		if(acdbOpenObject(pEnt, idArr[i], AcDb::kForWrite)!=Acad::eOk) return;			
		if(pEnt==NULL)	return ;					

		if(pEnt->isKindOf(AcDbLine::desc()) ||
		   pEnt->isKindOf(AcDbPolyline::desc())){
			if(GetBaseCurvePoint((AcDbCurve*)pEnt,pt1,pt2,bpt,pos)){
				tidArr.append(idArr[i]);
				ptArr.append(bpt);
				posArr.append(pos);
			}
		}
		
		pEnt->close();
	}
	
	for(;;){
		for(i=0;i<tidArr.length();i++){
			if(nCount==0){
				IncreaseCommand(tidArr[i],ptArr[i],incVal);
			}
			else{
				if(GetCurvePoint(tidArr[i],bpt,posArr[i])){
					IncreaseCommand(tidArr[i],bpt,incVal);
				}					
			}
		}

		if(!GetIncValue(incVal)) return;

		nCount++;
	}
}


BOOL GetBaseCurvePoint(AcDbCurve* pCurve,AcGePoint3d pt1,AcGePoint3d pt2,AcGePoint3d& bpt,int& pos)
{
	AcGePoint3d spt,ept;

	pCurve->getStartPoint(spt);
	pCurve->getEndPoint(ept);
	
	if(IsInnerBox(pt1,pt2,spt)){
		bpt=spt;
		pos=1;
		return TRUE;
	}
	else if(IsInnerBox(pt1,pt2,ept)){
		bpt=ept;
		pos=2;
		return TRUE;
	}
	return FALSE;
}

BOOL GetCurvePoint(AcDbObjectId eid,AcGePoint3d& bpt,int pos)
{
	AcDbCurve* pCurve=NULL;
	if(acdbOpenObject(pCurve, eid, AcDb::kForRead)!=Acad::eOk) return FALSE;			
	if(pCurve==NULL)	return FALSE;		
	
	if(pos==1)		pCurve->getStartPoint(bpt);
	else if(pos==2) pCurve->getEndPoint(bpt);
	
	pCurve->close();
	return TRUE;
}

BOOL IsInnerBox(AcGePoint3d pt1,AcGePoint3d pt2,AcGePoint3d pt)
{
	double dx1,dx2,dy1,dy2;

	dx1=pt.x-pt1.x;
	dx2=pt.x-pt2.x;

	dy1=pt.y-pt1.y;
	dy2=pt.y-pt2.y;

	if((dx1*dx2)<=0 && (dy1*dy2)<=0) return TRUE;

	return FALSE;
}

void IncreaseCommand(AcDbObjectId eid,AcGePoint3d pt,double incVal)
{
	ads_name en;

	acdbGetAdsName(en,eid);
	
	ads_command(RTSTR,_T("LENGTHEN"),RTSTR,_T("DE"),RTREAL,incVal,	
		        RTLB,RTENAME,en,RTPOINT,asDblArray(pt),RTLE, RTSTR,_T(""),RTNONE);	
}

void PersentCommand(AcDbObjectId eid,AcGePoint3d pt,double perVal)
{
	ads_name en;

	acdbGetAdsName(en,eid);
	
	ads_command(RTSTR,_T("LENGTHEN"),RTSTR,_T("P"),RTREAL,perVal,	
		        RTLB,RTENAME,en,RTPOINT,asDblArray(pt),RTLE, RTSTR,_T(""),RTNONE);	
}

void TotalCommand(AcDbObjectId eid,AcGePoint3d pt,double totVal)
{
	ads_name en;

	acdbGetAdsName(en,eid);
	
	ads_command(RTSTR,_T("LENGTHEN"),RTSTR,_T("T"),RTREAL,totVal,	
		        RTLB,RTENAME,en,RTPOINT,asDblArray(pt),RTLE, RTSTR,_T(""),RTNONE);	
}

void LengthenPersent(AcGePoint3d pt1,AcGePoint3d pt2,AcDbObjectIdArray idArr,double& perVal)
{
	AcGePoint3dArray ptArr;
	AcDbObjectIdArray tidArr;
	AcGeIntArray posArr;
	AcGePoint3d bpt;
	int pos=0;
	int nCount=0;

	int i;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
	for(i=0;i<idArr.length();i++){
		AcDbEntity* pEnt=NULL;
		if(acdbOpenObject(pEnt, idArr[i], AcDb::kForWrite)!=Acad::eOk) return;			
		if(pEnt==NULL)	return ;					

		if(pEnt->isKindOf(AcDbLine::desc()) ||
		   pEnt->isKindOf(AcDbPolyline::desc())){
			if(GetBaseCurvePoint((AcDbCurve*)pEnt,pt1,pt2,bpt,pos)){
				tidArr.append(idArr[i]);
				ptArr.append(bpt);
				posArr.append(pos);
			}
		}
		
		pEnt->close();
	}
	
	for(;;){
		for(i=0;i<tidArr.length();i++){
			if(nCount==0){
				PersentCommand(tidArr[i],ptArr[i],perVal);
			}
			else{
				if(GetCurvePoint(tidArr[i],bpt,posArr[i])){
					PersentCommand(tidArr[i],bpt,perVal);
				}					
			}
		}

		if(!GetPersentValue(perVal)) return;

		nCount++;
	}

}

void LengthenTotal(AcGePoint3d pt1,AcGePoint3d pt2,AcDbObjectIdArray idArr,double& totVal)
{
	AcGePoint3dArray ptArr;
	AcDbObjectIdArray tidArr;
	AcGeIntArray posArr;
	AcGePoint3d bpt;
	int pos=0;	

	int i;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
	for(i=0;i<idArr.length();i++){
		AcDbEntity* pEnt=NULL;
		if(acdbOpenObject(pEnt, idArr[i], AcDb::kForWrite)!=Acad::eOk) return;			
		if(pEnt==NULL)	return ;					

		if(pEnt->isKindOf(AcDbLine::desc()) ||
		   pEnt->isKindOf(AcDbPolyline::desc())){
			if(GetBaseCurvePoint((AcDbCurve*)pEnt,pt1,pt2,bpt,pos)){
				tidArr.append(idArr[i]);
				ptArr.append(bpt);
				posArr.append(pos);
			}
		}
		
		pEnt->close();
	}
	
	
	for(i=0;i<tidArr.length();i++) TotalCommand(tidArr[i],ptArr[i],totVal);
			
}