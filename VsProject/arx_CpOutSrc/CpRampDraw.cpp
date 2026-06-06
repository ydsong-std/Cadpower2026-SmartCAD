#include "stdafx.h"	//-- by iknow... 2004.01.28 --//
#include <math.h>

double drpOffsetDist=50.0;

extern "C" // added by lado
void	RampDraw();
void	DrawLineRamp(AcDbObjectId idEnt1,AcDbObjectId idEnt2);
void	DrawLineOneRamp(AcGePoint3d spt1,AcGePoint3d ept1,AcGePoint3d spt2,AcGePoint3d ept2);
void	DrawArcRamp(AcDbObjectId idEnt1,AcDbObjectId idEnt2);
void	DrawPlineRamp(AcDbObjectId idEnt1,AcDbObjectId idEnt2);
double	GetOneRampAngle(AcGePoint3d cpt,double radius,double width,double offset);
BOOL	GetInters(AcDbEntity* entArc,AcGePoint3d spt,AcGePoint3d ept,AcGePoint3d& rpt);

void RampDraw()
{
	//-- by iknow... 2005.7.6 --//
	if (!CheckFunction()) return;

	AcGePoint3d pt1,pt2;
	AcDbObjectId idEnt1,idEnt2;
	int ret,nType1,nType2;	
	TCHAR msg[100];		

	if(!xacSelectEntity(_T("\n>> 첫번째 객체를 선택하세요:"),idEnt1,pt1)) return ;		
	if(!xacSelectEntity(_T("\n>> 두번째 객체를 선택하세요:"),idEnt2,pt2)) return ;	

	double doff=drpOffsetDist;
	
	_stprintf(msg,_T("\n>> 램프 간격을 입력하시오<%s>:"),(LPCTSTR)xacStrFtos(doff));					

	ret=ads_getreal(msg,&doff);
	if(ret!=RTNONE && ret!=RTNORM) return ;
	if(doff>0) drpOffsetDist=doff;

	nType1=xacGetEntityType(idEnt1);
	nType2=xacGetEntityType(idEnt2);

	if(nType1==XAC_LINE && nType2==XAC_LINE){	
		xacInit();
		xacSetVarInt(_T("OSMODE"),XAC_OS_NONE);	
		DrawLineRamp(idEnt1,idEnt2);
		xacReset();
	}
	if(nType1==XAC_POLYLINE && nType2==XAC_POLYLINE){		
		xacInit();
		xacSetVarInt(_T("OSMODE"),XAC_OS_NONE);	
		DrawPlineRamp(idEnt1,idEnt2);
		xacReset();
	}
	else if(nType1==XAC_ARC && nType2==XAC_ARC ){
		xacInit();
		xacSetVarInt(_T("OSMODE"),XAC_OS_NONE);	
		DrawArcRamp(idEnt1,idEnt2);
		xacReset();
	}
}

void DrawLineRamp(AcDbObjectId idEnt1,AcDbObjectId idEnt2)
{
	AcDbEntity* pEnt1=NULL;
	AcDbEntity* pEnt2=NULL;
	AcDbLine* pLine1,*pLine2;
	

	if(acdbOpenObject(pEnt1, idEnt1, AcDb::kForRead)!= Acad::eOk)  return ;
	if(acdbOpenObject(pEnt2, idEnt2, AcDb::kForRead)!= Acad::eOk)  return ;
	
	pLine1=(AcDbLine*)pEnt1;
	pLine2=(AcDbLine*)pEnt2;
	
	DrawLineOneRamp(pLine1->startPoint(),pLine1->endPoint(),pLine2->startPoint(),pLine2->endPoint());
	
	pEnt1->close();
	pEnt2->close();
}

void DrawLineOneRamp(AcGePoint3d spt1,AcGePoint3d ept1,AcGePoint3d spt2,AcGePoint3d ept2)
{
	AcGePoint3d tspt,tept;
	double dang,dist,dsum;

	dang=xacAngle(spt1,ept1);
	dist=xacDistance(spt1,ept1);
	
	dsum=0.0;
	tspt=spt1;
	while(dsum<=dist){
		xacPolar(tspt,dang+XDTR(90),100,tept);
		if(xacInters(spt2,ept2,tspt,tept,0,tept)!=RTNORM) break;
		xacCreateLine(tspt,tept);
		xacPolar(tspt,dang,drpOffsetDist,tspt);
		dsum+=drpOffsetDist;
	}

}

void DrawArcRamp(AcDbObjectId idEnt1,AcDbObjectId idEnt2)
{
	AcDbEntity* pEnt1=NULL;
	AcDbEntity* pEnt2=NULL;
	AcDbArc* pArc1,*pArc2;
	AcGePoint3d cpt,spt,ept;
	double sang,eang,radius,radius1,dang,oang;

	if(acdbOpenObject(pEnt1, idEnt1, AcDb::kForRead)!= Acad::eOk)  return ;
	if(acdbOpenObject(pEnt2, idEnt2, AcDb::kForRead)!= Acad::eOk)  return ;

	pArc1=(AcDbArc*)pEnt1;
	pArc2=(AcDbArc*)pEnt2;
	
	cpt=pArc1->center();
	
	sang=pArc1->startAngle();
	eang=pArc1->endAngle();

	if(eang<sang) eang+=2*XPI;

	radius=pArc1->radius();
	
	xacPolar(cpt,sang,radius,spt);

	if(GetInters(pEnt2,cpt,spt,ept)){
		oang=GetOneRampAngle(cpt,radius,xacDistance(spt,ept),drpOffsetDist);
		radius1=xacDistance(cpt,ept);
		dang=sang;

		while(dang<=eang){
			xacPolar(cpt,dang,radius,spt);
			xacPolar(cpt,dang,radius1,ept);
			xacCreateLine(spt,ept);
			dang+=oang;
		}
	}
	
	
	pEnt1->close();
	pEnt2->close();
}

BOOL GetInters(AcDbEntity* entArc,AcGePoint3d spt,AcGePoint3d ept,AcGePoint3d& rpt)
{
	AcGePoint3dArray pa;	
	double dis1,dis2;
	AcDbLine entLine(spt,ept);
	

	entArc->intersectWith(&entLine,AcDb::kExtendBoth,pa);
	if(pa.length()==1){
		rpt=pa[0];		
		return TRUE;
	}
	else if(pa.length()==2){
		dis1=ept.distanceTo(pa[0]);
		dis2=ept.distanceTo(pa[1]);

		if(dis1<dis2) rpt=pa[0];
		else rpt=pa[1];		

		return TRUE;
	}
	
	return FALSE;
}

double GetOneRampAngle(AcGePoint3d cpt,double radius,double width,double offset)
{
	double rr,ang,dang;
	AcGePoint3d mpt;

	rr=radius+width/2;
	ang=acos(offset/(2*rr));

	dang=XDTR(180)-2*ang;
	return dang;
}

void DrawPlineRamp(AcDbObjectId idEnt1,AcDbObjectId idEnt2)
{
	AcDbEntity* pEnt1=NULL;
	AcDbEntity* pEnt2=NULL;
	AcDbPolyline* pLine1,*pLine2;
	AcGePoint3d spt1,ept1,spt2,ept2;
	int nNum;
	double bul;

	if(acdbOpenObject(pEnt1, idEnt1, AcDb::kForRead)!= Acad::eOk)  return ;
	if(acdbOpenObject(pEnt2, idEnt2, AcDb::kForRead)!= Acad::eOk)  return ;

	pLine1=(AcDbPolyline*)pEnt1;
	pLine2=(AcDbPolyline*)pEnt2;

	if(pLine1->numVerts()!=pLine2->numVerts()){
		ads_printf(_T("\n두개의 Polyline의 형상이 다르므로 램프를 그릴수 없습니다."));	
		pEnt1->close();
		pEnt2->close();
		return;
	}
	nNum=pLine1->numVerts();
	for(int i=0;i<nNum-1;i++){
		pLine1->getBulgeAt(i,bul);
		
		pLine1->getPointAt(i,spt1);
		pLine1->getPointAt(i+1,ept1);

		pLine2->getPointAt(i,spt2);
		pLine2->getPointAt(i+1,ept2);
		
		if(bul==0){
			DrawLineOneRamp(spt1,ept1,spt2,ept2);
		}
		else{
			AcGeCircArc3d arc1,arc2;
			AcGePoint3d cpt,spt,ept;
			double sang,eang,dang,radius,oang,radius1;

			if(pLine1->getArcSegAt(i,arc1)!=Acad::eOk) break;
			if(pLine2->getArcSegAt(i,arc2)!=Acad::eOk) break;

			cpt=arc1.center();
			radius=xacDistance(cpt,spt1);

			if(bul>0){
				sang=xacAngle(cpt,spt1);
				eang=xacAngle(cpt,ept1);
			}
			else{
				sang=xacAngle(cpt,ept1);
				eang=xacAngle(cpt,spt1);
			}

			if(eang<sang) eang+=2*XPI;


	/*
			sang=arc1.startAng();
			eang=arc1.endAng();

			if(eang<sang) eang+=2*XPI;

			radius=arc1.radius();		
			*/
			xacPolar(cpt,sang,radius,spt);

			AcDbArc dbArc(arc2.center(),arc2.radius(),arc2.startAng(),arc2.endAng());

			if(GetInters(&dbArc,cpt,spt,ept)){
				oang=GetOneRampAngle(cpt,radius,xacDistance(spt,ept),drpOffsetDist);
				radius1=xacDistance(cpt,ept);
				dang=sang;

				while(dang<=eang){
					xacPolar(cpt,dang,radius,spt);
					xacPolar(cpt,dang,radius1,ept);
					xacCreateLine(spt,ept);
					dang+=oang;
				}
			}

		}
		
	}

	pEnt1->close();
	pEnt2->close();

}