#include "stdafx.h"	//-- by iknow... 2004.01.28 --//
#include <math.h>

#define PTM(py)  ( 3.305778512*py )  // 평(PY)->평방미터(M2)
#define MTP(m2)  ( 0.302500605*m2 )  // 평방미터(M2)->평(PY)

#define streq(s,t) (_tcscmp((s),(t))==0) 

extern "C" // added by lado
void AreaStretch();
BOOL SelPolylineList(AcGePoint3d pt1,AcGePoint3d pt2,AcDbObjectIdArray& idArr);
BOOL CheckInnerBox(AcGePoint3d pt1,AcGePoint3d pt2,AcDbObjectId eid);
BOOL IsPointInnerBox(AcGePoint3d pt1,AcGePoint3d pt2,AcGePoint3d pt);
double GetPolyArea(AcDbObjectId eid);
BOOL GetNewArea(double baseArea,double& newArea);
void ScalePolyline(AcDbObjectId eid,AcGePoint3d bpt,double baseArea,double newArea);
void StretchPolyline(AcDbObjectId eid,AcGePoint3d pt1,AcGePoint3d pt2,double dang,double baseArea,double newArea);
AcDbPolyline* GetTempPolyline(AcDbObjectId eid);
void GetStretchPoint(AcDbPolyline* pPoly,AcGePoint3d pt1,AcGePoint3d pt2,AcGePoint3dArray& ptArr,AcGeIntArray& posArr);
int ResetInterval(AcDbPolyline* pPoly,AcGePoint3dArray ptArr,AcGeIntArray posArr,double baseArea,double dang,double& dis1,double& dis2);
double GetTempArea(AcDbPolyline* pPoly,AcGePoint3dArray ptArr,AcGeIntArray posArr,double dang,double dist);
int CheckArea(double base,double tarea);
void ResetPolyline(AcDbObjectId eid,AcGeIntArray posArr,double dang,double dist);
BOOL SelectLineList(const TCHAR* msg,AcDbObjectIdArray& eidArr); 
BOOL ConvToPolyline(AcDbObjectIdArray tempArr);
BOOL GetEntProp(AcDbObjectId eid,CString& strLayer,int& nColor);
BOOL ShowPolylineArea(const TCHAR* msg); 

void AreaStretch()
{
	//-- by iknow... 2005.7.6 --//
	if (!CheckFunction()) return;

	AcGePoint3d pt1,pt2,bpt,bspt,bept;	
	AcDbObjectIdArray idArr,tempArr;
	TCHAR kwd[50]; 
	int mode=0;
	double dang;
	
	xacInit();

	xacSetVarInt(_T("OSMODE"),XAC_OS_NONE); 	
	xacSetVarInt(_T("ORTHOMODE"),1); 
	
	for(;;){
		ads_initget(0,_T("T A")); 
		int rc=xacGetPoint(_T("\n\n>> 폴리선변환(T)/면적확인(A)/<신축할 부분 선택>: "),pt1); 
		if(rc==RTNORM){
			if(xacGetCorner(pt1,_T("\n>> 반대구석지정:"),pt2)!=RTNORM){ 
				xacReset();
				return;
			}
			break;
		}
		else if(rc==RTKWORD){
			ads_getinput(kwd);
			if(streq(kwd, _T("T"))){ 
				if(!SelectLineList(_T("\n>> 폴리선으로 변환할 선분들을 선택하세요.:"),tempArr)){ 
					xacReset();
					return;
				}
				if(tempArr.length()==0){
					ads_printf(_T("\n선택된 선분들이 없습니다.")); 					
				}
				else if(!ConvToPolyline(tempArr)){
					ads_printf(_T("\n폴리선으로 변환할수 없습니다.")); 
				}
				continue;
			}
			else if(streq(kwd, _T("A"))){ 
				ShowPolylineArea(_T("\n>> 폴리선을 선택하세요:")); 
				continue;
			}
		}
		else{
			xacReset();
			return;
		}
	}

	

	if(!SelPolylineList(pt1,pt2,idArr)){
		xacReset();
		return;
	}
//-- by iknow... 2005.12.9 --//	원, 타원등이 선택될 경우 다운돼는 현상..
	if(idArr.length()==0){
		xacReset();
		ads_printf(_T("\n선택된 폴리선이 없습니다.")); 
		return;
	}	
//
	if(idArr.length()>1){
		xacReset();
		ads_printf(_T("\n폴리선을 1개만 선택하세요.")); 
		return;
	}	
	
	if(CheckInnerBox(pt1,pt2,idArr[0])){
		if(xacGetPoint(_T("\n>> 기준점 :"),bpt)!=RTNORM){ 
			xacReset();
			return;
		}
		mode=1;
	}
	else{
		if(xacGetPoint(_T("\n>> 기준점 :"),bspt)!=RTNORM){ 
			xacReset();
			return;
		}
		if(xacGetPoint(bspt,_T("\n>> 두번째 점 :"),bept)!=RTNORM){ 
			xacReset();
			return;
		}
		dang=xacAngle(bspt,bept);
		mode=2;
	}
	
	double baseArea,newArea;
	baseArea=GetPolyArea(idArr[0]);
	if(baseArea==0){
		xacReset();
		return;
	}

	if(!GetNewArea(baseArea,newArea)){
		xacReset();
		return;
	}

	switch(mode){
	case 1: ScalePolyline(idArr[0],bpt,baseArea,newArea); break;
	case 2: StretchPolyline(idArr[0],pt1,pt2,dang,baseArea,newArea); break;
	}

	xacReset();

}

BOOL ShowPolylineArea(const TCHAR* msg) 
{
	AcDbObjectId eid;
	AcGePoint3d pt;

	for(;;){
		if(!xacSelectEntity(msg,eid,pt)) return FALSE;

		AcDbEntity* pEnt=NULL;
		if(acdbOpenObject(pEnt, eid, AcDb::kForRead)!= Acad::eOk)  return FALSE;
		if(pEnt==NULL) return FALSE;

		if(xacGetEntityType(pEnt)==XAC_POLYLINE){
			AcDbPolyline* pPoly=(AcDbPolyline*)pEnt;
			
			double area,val;
			pPoly->getArea(area);

			CString strArea1,strArea2;
	
			val=area/1000000;
			xacStrFtos(val,2,strArea1);
			xacStrFtos(MTP(val),2,strArea2);
			
			ads_printf(_T("\n현재면적 = %sM2(%s평)"),(LPCTSTR)strArea1,(LPCTSTR)strArea2);	

			pEnt->close();
			return TRUE;
		}
		pEnt->close();
		ads_printf(_T("\n선택한 엔터티는 폴리선이 아닙니다."));	
	}
	return FALSE;
}


BOOL SelectLineList(const TCHAR* msg,AcDbObjectIdArray& eidArr) 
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
		
		if(pEnt->isKindOf(AcDbLine::desc())) eidArr.append(objId);					
		
		
		pEnt->close();
		
  		i++;
	}
	ads_ssfree(ss);
	return TRUE;
}


double GetPolyArea(AcDbObjectId eid)
{
	double area;

	AcDbPolyline* pPoly=NULL;
	if(acdbOpenObject(pPoly, eid, AcDb::kForRead)!=Acad::eOk) return 0;
	if(pPoly==NULL) return 0;

	pPoly->getArea(area);
	pPoly->close();

	return area;	
}

BOOL GetNewArea(double baseArea,double& newArea)
{
	double val;
	TCHAR kwd[100]; 
	int ret;
	CString strArea1,strArea2;
	
	val=baseArea/1000000;
	xacStrFtos(val,2,strArea1);
	xacStrFtos(MTP(val),2,strArea2);
	
	ads_printf(_T("\n현재면적 = %sM2(%s평)"),(LPCTSTR)strArea1,(LPCTSTR)strArea2);	 

	ads_initget(0,_T("P")); 
	ret=ads_getreal(_T("\n>>평으로 입력(P)/<면적 입력> : "),&val); 
	if(ret==RTNORM){
		if(val>0){
			newArea=val*1000000;
			return TRUE;
		}
	}
	else if(ret==RTKWORD){
		ads_getinput(kwd);
		if(streq(kwd, _T("P"))){ 
			val=MTP(val);
			ret=ads_getreal(_T("\n>>면적 입력 : "),&val); 
			if(ret==RTNORM){
				newArea=PTM(val)*1000000;
				return TRUE;
			}
		}
	}
	
	return FALSE;
}

//길이조정할 객체들을 선택한다.
BOOL SelPolylineList(AcGePoint3d pt1,AcGePoint3d pt2,AcDbObjectIdArray& idArr)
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

			if(type==XAC_POLYLINE){
				AcDbPolyline* pPoly=NULL;
				if(acdbOpenObject(pPoly, oid, AcDb::kForRead)==Acad::eOk){
					if(pPoly!=NULL){
						if(pPoly->isClosed()==Adesk::kTrue) idArr.append(oid);
						else{
							AcGePoint3d spt,ept;
							pPoly->getStartPoint(spt);
							pPoly->getEndPoint(ept);

							if(xacDistance(spt,ept)<0.0001) idArr.append(oid);
						}
						pPoly->close();
					}
				}
			}			
		}
	}

	ads_ssfree(eset);
	ads_ssfree(ename);

	return TRUE;
}


BOOL CheckInnerBox(AcGePoint3d pt1,AcGePoint3d pt2,AcDbObjectId eid)
{
	AcDbPolyline* pPoly=NULL;
	if(acdbOpenObject(pPoly, eid, AcDb::kForRead)!=Acad::eOk) return FALSE;
	if(pPoly==NULL) return FALSE;

	for(int i=0;i<pPoly->numVerts();i++){
		AcGePoint3d pt;
		pPoly->getPointAt(i,pt);
		if(IsPointInnerBox(pt1,pt2,pt)==FALSE){
			pPoly->close();	
			return FALSE;
		}
	}
	pPoly->close();
	return TRUE;
}

BOOL IsPointInnerBox(AcGePoint3d pt1,AcGePoint3d pt2,AcGePoint3d pt)
{
	double dx1,dx2,dy1,dy2;

	dx1=pt.x-pt1.x;
	dx2=pt.x-pt2.x;

	dy1=pt.y-pt1.y;
	dy2=pt.y-pt2.y;

	if((dx1*dx2)<=0 && (dy1*dy2)<=0) return TRUE;

	return FALSE;
}

void ScalePolyline(AcDbObjectId eid,AcGePoint3d bpt,double baseArea,double newArea)
{
	double ratio;
	AcGeMatrix3d xform;

	ratio=sqrt(newArea/baseArea);

	xform.setToScaling(ratio,bpt);

	AcDbPolyline* pPoly=NULL;
	if(acdbOpenObject(pPoly, eid, AcDb::kForWrite)!=Acad::eOk) return;

	if(pPoly==NULL) return;

	pPoly->transformBy(xform);
	pPoly->close();

}

void StretchPolyline(AcDbObjectId eid,AcGePoint3d pt1,AcGePoint3d pt2,double dang,double baseArea,double newArea)
{
	AcDbPolyline* pTemp=NULL;
	AcGeIntArray posArr;
	AcGePoint3dArray ptArr;
	double dis1,dis2,tdist;	
	
	if(baseArea==newArea) return;

	pTemp=GetTempPolyline(eid);		
	if(pTemp==NULL) return;

	GetStretchPoint(pTemp,pt1,pt2,ptArr,posArr);
	if(posArr.length()==0){
		delete pTemp;
		return;
	}
	
	dis1=10;
	dis2=1000;
	
	int mode;
	for(;;){
		mode=ResetInterval(pTemp,ptArr,posArr,newArea,dang,dis1,dis2);

		if(mode==0) continue;
		else{
			if(mode==1) tdist=dis1;
			else if(mode==2) tdist=dis2;

			break;
		}				
	}
	
	delete pTemp;

	ResetPolyline(eid,posArr,dang,tdist);
}

int ResetInterval(AcDbPolyline* pPoly,AcGePoint3dArray ptArr,AcGeIntArray posArr,double baseArea,double dang,double& dis1,double& dis2)
{
	double area1,area2;
	int rc1,rc2;

	area1=GetTempArea(pPoly,ptArr,posArr,dang,dis1);
	area2=GetTempArea(pPoly,ptArr,posArr,dang,dis2);

	rc1=CheckArea(baseArea,area1);
	rc2=CheckArea(baseArea,area2);	

	if(rc1==0) return 1;
	if(rc2==0) return 2;

	if(rc1<0){		//첫번째 계산면적이 원면적보다 작을때
		if(rc2<0){  //두번째 계산면적이 원면적보다 작을때
			dis1=dis2;
			dis2+=1000;
		}
		else{		//두번째 계산면적이 원면적보다 클대
			dis2=dis1+(dis2-dis1)/2;
		}
	}
	else{		//첫번째 계산면적이 원면적보다 클때
		dis2=dis1;
		dis1-=1000;
	}	
	return 0;
}

int CheckArea(double base,double tarea)
{
	if(fabs(tarea-base)<0.0001) return 0;

	if(tarea>base) return 1;

	return -1;
}


double GetTempArea(AcDbPolyline* pPoly,AcGePoint3dArray ptArr,AcGeIntArray posArr,double dang,double dist)
{
	for(int i=0;i<posArr.length();i++){
		AcGePoint3d tpt;
		
		if(dist>0)	xacPolar(ptArr[i],dang,dist,tpt);
		else		xacPolar(ptArr[i],dang+XDTR(180),fabs(dist),tpt);

		pPoly->setPointAt(posArr[i],AcGePoint2d(tpt.x,tpt.y));
	}
		
	double area;

	pPoly->getArea(area);
	return area;	
}


void GetStretchPoint(AcDbPolyline* pPoly,AcGePoint3d pt1,AcGePoint3d pt2,AcGePoint3dArray& ptArr,AcGeIntArray& posArr)
{
	for(int i=0;i<pPoly->numVerts();i++){
		AcGePoint3d pt;
		pPoly->getPointAt(i,pt);
		if(IsPointInnerBox(pt1,pt2,pt)){
			ptArr.append(pt);
			posArr.append(i);			
		}
	}
}


AcDbPolyline* GetTempPolyline(AcDbObjectId eid)
{
	AcDbPolyline* pPoly=NULL;
	if(acdbOpenObject(pPoly, eid, AcDb::kForRead)!=Acad::eOk) return NULL;
	if(pPoly==NULL) return NULL;
	
	AcGePoint3dArray pa;	
	AcGeDoubleArray bulArr;

	AcDbPolyline* pTempPoly=new AcDbPolyline;
	for(int i=0;i<pPoly->numVerts();i++){
		AcGePoint3d pt;
		double bul;

		pPoly->getPointAt(i,pt);
		pPoly->getBulgeAt(i,bul);		
		
		pTempPoly->addVertexAt(i,AcGePoint2d(pt.x,pt.y),bul);
	}	
	
	if(pPoly->isClosed()) pTempPoly->setClosed(Adesk::kTrue);

	pPoly->close();
	pTempPoly->close();

	return pTempPoly;
}

void ResetPolyline(AcDbObjectId eid,AcGeIntArray posArr,double dang,double dist)
{
	AcDbPolyline* pPoly=NULL;
	if(acdbOpenObject(pPoly, eid, AcDb::kForWrite)!=Acad::eOk) return;
	if(pPoly==NULL) return;

	for(int i=0;i<posArr.length();i++){
		AcGePoint3d pt,tpt;
		
		pPoly->getPointAt(posArr[i],pt);

		if(dist>0)	xacPolar(pt,dang,dist,tpt);
		else		xacPolar(pt,dang+XDTR(180),fabs(dist),tpt);

		pPoly->setPointAt(posArr[i],AcGePoint2d(tpt.x,tpt.y));
	}
		
	pPoly->close();
}

BOOL ConvToPolyline(AcDbObjectIdArray tempArr)
{
	AcGePoint3dArray pa,bpa;	
		
	int i;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
	for(i=0;i<tempArr.length();i++){
		AcDbLine* pLine=NULL;
		if(acdbOpenObject(pLine, tempArr[i], AcDb::kForRead)!=Acad::eOk) return FALSE;
		if(pLine==NULL) return FALSE;

		pa.append(pLine->startPoint());
		pa.append(pLine->endPoint());	

		pLine->close();	
	}

	if(pa.length()<6) return FALSE;
	
	AcGePoint3d bpt;

	bpa.append(pa[0]);
	bpa.append(pa[1]);	
	bpt=pa[1];

	pa.removeSubArray(0,1);

	while(pa.length()>0){
		int index;
		if(pa.find(bpt,index)==Adesk::kTrue){
			if(index%2==0){
				bpa.append(pa[index+1]);
				bpt=pa[index+1];
				pa.removeSubArray(index,index+1);
			}
			else{
				bpa.append(pa[index-1]);				
				bpt=pa[index-1];
				pa.removeSubArray(index-1,index);
			}
		}	
		else{
			break;
		}		
	}
	if(pa.length()==0){		
		CString strLayer;
		int nColor;
		
		if(GetEntProp(tempArr[0],strLayer,nColor)){
			xacSetEntProp(strLayer,nColor);
			xacCreatePolyline(bpa,TRUE,TRUE);

			for(i=0;i<tempArr.length();i++) xacEraseEntity(tempArr[i]);
			return TRUE;
		}
		
	}
	return FALSE;
}


BOOL GetEntProp(AcDbObjectId eid,CString& strLayer,int& nColor)
{
	AcDbEntity* pEnt=NULL;
	acdbOpenObject(pEnt, eid, AcDb::kForRead);

	if(pEnt==NULL) return FALSE;

	strLayer = pEnt->layer(); 	// x64...
	nColor=pEnt->colorIndex();
	pEnt->close();

	return TRUE;
}