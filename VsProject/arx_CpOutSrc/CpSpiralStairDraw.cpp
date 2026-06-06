#include "stdafx.h"	//-- by iknow... 2004.01.28 --//
#include "CpSpiralStairDlg.h"
#include <math.h>

#define HANDLE_THICK 50
#define HANDLE_OFFSET 20

extern "C" // added by lado
void SpiralStairDraw()
{
	//-- by iknow... 2005.7.6 --//
	if (!CheckFunction()) return;

	CAcModuleResourceOverride thisResource;	//-- by iknow... 2003.10.09 --//
	CpSpiralStairDlg dlg;
	if(dlg.DoModal()!=IDOK) return;
	
	CpSpiralStairData stair;
	dlg.GetStairInfo(stair);

	if(stair.m_nCutType==0){
		stair.m_bCut=FALSE;
	}
	xacInit();
	stair.Draw();		
	xacReset();
}


CpSpiralStairData::CpSpiralStairData()
{
	m_Scale=xacGetVirScale();
}

void CpSpiralStairData::Draw()
{
	AcGePoint3d cpt,wpt1,wpt2,spt,ept;

	if(!GetPoint(cpt,wpt1,wpt2,spt)) return;
	xacSetVarInt(_T("OSMODE"),XAC_OS_NONE);	

	SetStairData(cpt,wpt1,wpt2,spt);	

	DrawArrowMark();
	DrawCutMark();
	DrawTread();
	DrawHandle();
	DrawText();		
}

BOOL CpSpiralStairData::GetPoint(AcGePoint3d& cpt,AcGePoint3d& wpt1,AcGePoint3d& wpt2,AcGePoint3d& spt)
{
	AcGePoint3d apt1,apt2,lpt1,lpt2;	
	
	int nType;
	AcDbObjectId idArc1,idArc2,idLine1,idLine2;

	if(!xacSelectEntity(_T("\n>> 계단의 안쪽 기준선을 선택하시오:"),idArc1,apt1)) return FALSE;		

	nType=xacGetEntityType(idArc1);
	if(nType!=XAC_ARC && nType!=XAC_CIRCLE){
		xacPrintf(_T("\n원이나 호를 선택하여야 합니다!"));	
		return FALSE;
	}

	if(!xacSelectEntity(_T("\n>> 계단의 바깥쪽 기준선을 선택하시오:"),idArc2,apt2)) return FALSE;		

	nType=xacGetEntityType(idArc2);
	if(nType!=XAC_ARC && nType!=XAC_CIRCLE){
		xacPrintf(_T("\n원이나 호를 선택하여야 합니다!"));	
		return FALSE;
	}

	if(!xacSelectEntity(_T("\n>> 계단의 시작 기준선을 선택하시오:"),idLine1,lpt1)) return FALSE;		

	nType=xacGetEntityType(idLine1);
	if(nType!=XAC_LINE){
		xacPrintf(_T("\n선분(LINE)을 선택하여야 합니다!"));	
		return FALSE;
	}
/*
	if(!xacSelectEntity("\n>> 계단의 끝 기준선을 선택하시오:",idLine2,lpt2)) return FALSE;	

	nType=xacGetEntityType(idLine2);
	if(nType!=XAC_LINE){
		xacPrintf("\n선분(LINE)을 선택하여야 합니다!");
		return FALSE;
	}
*/

	if(!GetInters(idArc1,idLine1,lpt1,wpt1)) return FALSE;
	spt=wpt1;

	if(!GetInters(idArc2,idLine1,lpt1,wpt2)) return FALSE;
	//if(!GetInters(idArc1,idLine2,lpt2,ept)) return FALSE;

	AcDbEntity* pEnt=NULL;
	if(acdbOpenObject(pEnt, idArc1, AcDb::kForRead)!= Acad::eOk)  return FALSE;


	cpt=((AcDbArc*)pEnt)->center();
	pEnt->close();

	return TRUE;
}

BOOL CpSpiralStairData::GetInters(AcDbObjectId idArc,AcDbObjectId idLine,AcGePoint3d& bpt,AcGePoint3d& rpt)
{
	AcGePoint3dArray pa;	
	double dis1,dis2;

	AcDbEntity* entArc=NULL;
    if(acdbOpenObject(entArc, idArc, AcDb::kForRead)!= Acad::eOk)  return FALSE;

	AcDbEntity* entLine=NULL;
    if(acdbOpenObject(entLine, idLine, AcDb::kForRead)!= Acad::eOk)  return NULL;	

	entArc->intersectWith(entLine,AcDb::kOnBothOperands,pa);
	if(pa.length()==1){
		rpt=pa[0];
		entArc->close();
		entLine->close();
		return TRUE;
	}
	else if(pa.length()==2){
		dis1=bpt.distanceTo(pa[0]);
		dis2=bpt.distanceTo(pa[1]);

		if(dis1<dis2) rpt=pa[0];
		else rpt=pa[1];

		entArc->close();
		entLine->close();

		return TRUE;
	}
	entArc->close();
	entLine->close();
	return FALSE;
}

void CpSpiralStairData::SetStairData(AcGePoint3d& cpt,AcGePoint3d& wpt1,AcGePoint3d& wpt2,AcGePoint3d& spt)
{
	m_CenPt=cpt;
	m_StairWidth=wpt1.distanceTo(wpt2);
	m_StartAng=xacAngle(cpt,spt);
	//m_EndAng=xacAngle(cpt,ept);
	m_StartPt1=spt;
	//m_EndPt1=ept;  
	

	if(m_nStairNum<2) return;

	if(m_nStairDir){ // 반시계방향		
		GetThreadAngle();
		m_EndAng=m_StartAng+m_TreadAng*(m_nStairNum-1);
		if(m_EndAng<m_StartAng) m_EndAng+=2*XPI;
	}
	else{ // 시계방향		
		GetThreadAngle();
		m_EndAng=m_StartAng-m_TreadAng*(m_nStairNum-1);
		if(m_EndAng>m_StartAng) m_StartAng+=2*XPI;
	}

	xacPolar(m_CenPt,m_EndAng,xacDistance(m_CenPt,spt),m_EndPt1);
	xacPolar(m_StartPt1,m_StartAng,m_StairWidth,m_StartPt2);
	xacPolar(m_EndPt1,m_EndAng,  m_StairWidth,m_EndPt2);
}

void CpSpiralStairData::GetThreadAngle()
{
	double dd,rr,ang;
	AcGePoint3d mpt;

	rr=m_CenPt.distanceTo(m_StartPt1)+m_StairWidth/2;
	dd=m_nStairWidth;

	ang=acos(dd/(2*rr));

	m_TreadAng=XDTR(180)-2*ang;
}

void CpSpiralStairData::DrawArrowMark()
{
	AcGePoint3d spt,ept;
	int sun,sln;
	double len;

	GetMidNum(sun,sln);
	xacMidPoint(m_StartPt1,m_StartPt2,spt);
	len=m_CenPt.distanceTo(spt);
	
	if(m_nStairDir)	xacPolar(m_CenPt,m_StartAng+sun*m_TreadAng,len,ept);
	else xacPolar(m_CenPt,m_StartAng-sun*m_TreadAng,len,ept);

	DrawArrow(spt,ept,1);

	if(!m_bCut){
		xacMidPoint(m_EndPt1,m_EndPt2,spt);
		len=m_CenPt.distanceTo(spt);

		if(m_nStairDir) xacPolar(m_CenPt,m_EndAng-sln*m_TreadAng,len,ept);
		else xacPolar(m_CenPt,m_EndAng+sln*m_TreadAng,len,ept);
		DrawArrow(spt,ept,0);
	}
}

void CpSpiralStairData::GetMidNum(int& upp,int& lww)
{
	upp=(int)(m_nStairNum-1)/2;
	if(m_nStairNum%2==1) lww=upp-1;
	else lww=upp;
}


void CpSpiralStairData::DrawArrow(AcGePoint3d& spt,AcGePoint3d& ept,int mode) //mode:0-UP, 1-DN
{
	double ang,radius,sang,eang,len;
	
	xacSetEntProp(m_strSymLayer,m_nSymColor);
	len=m_CenPt.distanceTo(spt);
	sang=xacAngle(m_CenPt,spt);
	eang=xacAngle(m_CenPt,ept);
	
	if(mode){
		if(m_nStairDir) xacCreateArc(m_CenPt,len,sang,eang,TRUE);
		else xacCreateArc(m_CenPt,len,eang,sang,TRUE);
	}
	else{
		if(m_nStairDir) xacCreateArc(m_CenPt,len,eang,sang,TRUE);
		else xacCreateArc(m_CenPt,len,sang,eang,TRUE);
	}
	
	radius=m_dDotSize*m_Scale;

	AcDbObjectId eId;
	eId=xacCreateCircle(spt,radius/2.0,TRUE);
	if(m_nDotType==1){
		xacSolidHatch(_T("SOLID"),eId,TRUE);	
		xacEraseEntity(eId);
	}

	ang=xacAngle(m_CenPt,ept);
	if(mode){
		if(m_nStairDir) ang+=XDTR(90);
		else ang-=XDTR(90);
	}
	else{
		if(m_nStairDir) ang-=XDTR(90);
		else ang+=XDTR(90);
	}

	switch(m_nArrowType){
		case 0: DrawArrowType1(ept,ang); break;
		case 1: DrawArrowType2(ept,ang); break;
	}
}


void CpSpiralStairData::DrawArrowType1(AcGePoint3d& bpt,double ang)
{
	double len;
	AcGePoint3dArray tpa;
	AcGePoint3d tpt;

	tpa.append(bpt);

	len=m_Scale*m_dArrowSize;
	
    xacPolar(bpt,ang-XDTR(135.0),len,    tpt); tpa.append(tpt);
    xacPolar(tpt,ang+XDTR(135.0),len/4,  tpt); tpa.append(tpt);
    xacPolar(tpt,ang+XDTR(45.0), 3*len/4,tpt); tpa.append(tpt);
    xacPolar(tpt,ang+XDTR(135.0),3*len/4,tpt); tpa.append(tpt);
    xacPolar(tpt,ang+XDTR(45.0), len/4,  tpt); tpa.append(tpt);

	xacCreatePolyline(tpa,TRUE,TRUE);
}

void CpSpiralStairData::DrawArrowType2(AcGePoint3d& bpt,double ang)
{
	double len;
	AcGePoint3dArray tpa;
	AcGePoint3d tpt1,tpt2;

	len=m_Scale*m_dArrowSize;

	xacPolar(bpt,ang+XDTR(150.0),len, tpt1);
    xacPolar(bpt,ang-XDTR(150.0),len, tpt2);
	
	tpa.append(tpt1);
	tpa.append(bpt);
	tpa.append(tpt2);

	xacCreateSolid(tpt1,bpt,tpt2,TRUE);
}


void CpSpiralStairData::DrawCutMark()
{
	AcGePoint3d spt,ept;
	int sun,sln;
	double rad;

	GetMidNum(sun,sln);
	rad=m_CenPt.distanceTo(m_StartPt1);

	if(m_nStairDir)	xacPolar(m_CenPt,m_StartAng+(sun-0.5)*m_TreadAng,rad,spt);
	else xacPolar(m_CenPt,m_StartAng-(sun-0.5)*m_TreadAng,rad,spt);
	
	rad=m_CenPt.distanceTo(m_StartPt2);
	
	if(m_nStairDir) xacPolar(m_CenPt,m_EndAng-(sln+0.25)*m_TreadAng,rad,ept);
	else xacPolar(m_CenPt,m_EndAng+(sln+0.25)*m_TreadAng,rad,ept);

	DrawCutting(spt,ept,spt);
}

void CpSpiralStairData::DrawTread()
{
	AcGePoint3d spt,ept,mpt;
	double radius1,radius2,dang;
	int sun,sln;
	short side;
	TCHAR szTemp[10];	

	GetMidNum(sun,sln);

	spt=m_StartPt1;	ept=m_StartPt2;
	radius1=m_CenPt.distanceTo(m_StartPt1);
	radius2=m_CenPt.distanceTo(m_StartPt2);
    
	if(m_nStairDir) side=XAC_RIGHT_SIDE;
	else side=XAC_LEFT_SIDE;

	for(int i=0;i<m_nStairNum;i++){
		dang=xacAngle(m_CenPt,spt);
		if(m_nStairDir) dang-=XDTR(90);
		else dang+=XDTR(90);
		
		if(m_bCut && i>sun && m_nCutType!=0) break;
		DrawOneNons(spt,ept,dang,side,1); 
		
		if(m_nStairDir){ 
			xacPolar(m_CenPt,m_StartAng+m_TreadAng*(i+1),radius1,spt);
			xacPolar(m_CenPt,m_StartAng+m_TreadAng*(i+1),radius2,ept);
			xacPolar(m_CenPt,m_StartAng+m_TreadAng*(i+1)-m_TreadAng*0.7,radius2-200,mpt);

		}
		else{
			xacPolar(m_CenPt,m_StartAng-m_TreadAng*(i+1),radius1,spt);
			xacPolar(m_CenPt,m_StartAng-m_TreadAng*(i+1),radius2,ept);
			xacPolar(m_CenPt,m_StartAng-m_TreadAng*(i+1)+m_TreadAng*0.7,radius2-200,mpt);
		}

		if(m_bNumText){	
			double txtHeight=m_Scale*m_nTextHeight*0.7;

			xacSetEntProp(m_strSymLayer,m_nSymColor);
			xacCreateCircle(mpt,txtHeight*0.8,TRUE);

			_stprintf(szTemp,_T("%d"),i+1);		
			xacSetEntProp(m_strTxtLayer,m_nTxtColor);
			xacSetTextStyle(m_strTextStyle);
			xacCreateText(mpt,szTemp,txtHeight,0.0,TRUE,AcDb::kTextMid,AcDb::kTextVertMid);
		}
	}
}

void CpSpiralStairData::DrawHandle()
{
	double len1,len2,offAng,ang1,ang2;
	AcGePoint3d spt,ept,rspt1,rspt2,rept1,rept2;	
	AcGePoint3d rpt1,rpt2,rpt3,rpt4;
	
	if(m_nStairDir==1){
		OffsetPoint(m_StartPt1,m_StartPt2,-1,HANDLE_THICK,rspt1,rspt2);	
		if(m_bCut){
			rept1=m_CutPt[0];
			rept2=m_CutPt[m_CutPt.length()-1];
		}
		else{
			OffsetPoint(m_EndPt1,m_EndPt2,1,HANDLE_THICK,rept1,rept2);
		}
	}
	else{
		OffsetPoint(m_StartPt1,m_StartPt2,1,HANDLE_THICK,rspt1,rspt2);
		if(m_bCut){
			rept1=m_CutPt[0];
			rept2=m_CutPt[m_CutPt.length()-1];
		}
		else{
			OffsetPoint(m_EndPt1,m_EndPt2,-1,HANDLE_THICK,rept1,rept2);
		}
		
	}

	len1=xacDistance(m_CenPt,m_StartPt1)+HANDLE_OFFSET;
	len2=xacDistance(m_CenPt,m_StartPt2)-HANDLE_OFFSET;

	xacSetEntProp(m_strStairLayer,m_nStairColor);
	
	if(m_nStairDir==1) offAng=XDTR(5);
	else			   offAng=-XDTR(5);

	if(m_nHandPos==1 || m_nHandPos==3){
		GetIntPoint(m_CenPt,len1,rspt1,rspt2,rpt1);
		GetIntPoint(m_CenPt,len1,rept1,rept2,rpt2);

		GetIntPoint(m_CenPt,len1+HANDLE_THICK,rspt1,rspt2,rpt3);
		GetIntPoint(m_CenPt,len1+HANDLE_THICK,rept1,rept2,rpt4);
		
		ang1=xacAngle(m_CenPt,rpt1);
		ang2=xacAngle(m_CenPt,rpt2);

		if(m_nStairDir==1)  xacCreateArc(m_CenPt,len1,ang1,ang2,TRUE);
		else				xacCreateArc(m_CenPt,len1,ang2,ang1,TRUE);

		ang1=xacAngle(m_CenPt,rpt3);
		ang2=xacAngle(m_CenPt,rpt4);

		if(m_nStairDir==1)  xacCreateArc(m_CenPt,len1+HANDLE_THICK,ang1,ang2,TRUE);
		else				xacCreateArc(m_CenPt,len1+HANDLE_THICK,ang2,ang1,TRUE);

		xacCreateLine(rpt1,rpt3,TRUE);
		if(!m_bCut)	xacCreateLine(rpt2,rpt4,TRUE);

	}
	if(m_nHandPos==2 || m_nHandPos==3){
		GetIntPoint(m_CenPt,len2,rspt1,rspt2,rpt1);
		GetIntPoint(m_CenPt,len2,rept1,rept2,rpt2);

		GetIntPoint(m_CenPt,len2-HANDLE_THICK,rspt1,rspt2,rpt3);
		GetIntPoint(m_CenPt,len2-HANDLE_THICK,rept1,rept2,rpt4);
		
		ang1=xacAngle(m_CenPt,rpt1);
		ang2=xacAngle(m_CenPt,rpt2);

		if(m_nStairDir==1)  xacCreateArc(m_CenPt,len2,ang1,ang2,TRUE);
		else				xacCreateArc(m_CenPt,len2,ang2,ang1,TRUE);

		ang1=xacAngle(m_CenPt,rpt3);
		ang2=xacAngle(m_CenPt,rpt4);

		if(m_nStairDir==1)  xacCreateArc(m_CenPt,len2-HANDLE_THICK,ang1,ang2,TRUE);
		else				xacCreateArc(m_CenPt,len2-HANDLE_THICK,ang2,ang1,TRUE);

		xacCreateLine(rpt1,rpt3,TRUE);
		if(!m_bCut) xacCreateLine(rpt2,rpt4,TRUE);		
	}

}

void CpSpiralStairData::OffsetPoint(AcGePoint3d spt,AcGePoint3d ept,int mode,double dist,AcGePoint3d& rspt,AcGePoint3d& rept)
{
	double ang;
	
	ang=xacAngle(spt,ept)+XDTR(90)*mode;
	xacPolar(spt,ang,dist,rspt);
	xacPolar(ept,ang,dist,rept);
}

void CpSpiralStairData::GetIntPoint(AcGePoint3d cpt,double rad,AcGePoint3d spt,AcGePoint3d ept,AcGePoint3d& rpt)
{
	AcDbCircle gCir(cpt,xacNormalVector(),rad);
	AcDbLine gLine(spt,ept);
	AcGePoint3dArray pa;
	double dis1,dis2;

	gCir.intersectWith(&gLine,AcDb::kExtendBoth	,pa);
	if(pa.length()==2){
		dis1=spt.distanceTo(pa[0]);
		dis2=spt.distanceTo(pa[1]);

		if(dis1<dis2) rpt=pa[0];
		else rpt=pa[1];
	}
}

void CpSpiralStairData::DrawText()
{
	AcGePoint3d ipt;
	double dang,tsize;
	
	tsize=m_Scale*m_nTextHeight;
	xacMidPoint(m_StartPt1,m_StartPt2,ipt);
	
	if(m_nStairDir) dang=m_StartAng-XDTR(90.0);
	else dang=m_StartAng+XDTR(90.0);

	xacPolar(ipt,dang,tsize*2,ipt);
	DrawOneText(ipt,m_StartAng,_T("DN"));	
	if(!m_bCut){
		xacMidPoint(m_EndPt1,m_EndPt2,ipt);
	
		if(m_nStairDir) dang=m_EndAng+XDTR(90.0);
		else dang=m_EndAng-XDTR(90.0);

		xacPolar(ipt,dang,tsize*2,ipt);
		DrawOneText(ipt,m_EndAng,_T("UP"));	
	}
}

void CpSpiralStairData::DrawCutting(AcGePoint3d& spt,AcGePoint3d& ept,AcGePoint3d& mpt)
{
	double ang,len,size;
	AcGePoint3d cpt,tpt1,tpt2;

	xacSetEntProp(m_strSymLayer,m_nSymColor);
	size=m_Scale*m_dArrowSize/2;
	
	switch(m_nCutType){
		case 1: xacCreateLine(spt,ept,TRUE); 
			    m_CutPt.append(spt);
				m_CutPt.append(ept);
			    break;
		case 2: ang=xacAngle(spt,ept);
				len=spt.distanceTo(ept);
				m_CutPt.append(spt);
				xacMidPoint(mpt,ept,cpt);

				xacPolar(cpt,ang+XDTR(180.0),size/2,tpt1); 
				xacPolar(tpt1,ang-XDTR(90.0),size/2,tpt2);
				m_CutPt.append(tpt1);
				m_CutPt.append(tpt2);

				xacPolar(cpt,ang,size/2,tpt1); 
				xacPolar(tpt1,ang+XDTR(90.0),size/2,tpt2);
				m_CutPt.append(tpt2);
				m_CutPt.append(tpt1);
				m_CutPt.append(ept);
				xacCreatePolyline(m_CutPt,TRUE);
				break;
	}
}

void CpSpiralStairData::DrawOneNons(AcGePoint3d& spt,AcGePoint3d& ept,double dang,short side,short mode)
{
	AcGePoint3d tspt1,tept1,tspt2,tept2,tcpt1,tcpt2;
	double ang;

	ang=xacAngle(spt,ept);

	ClipLine(spt,ept,side,mode,TRUE);

	if(m_nNonsType){
		xacPolar(spt,  ang,				m_nNonsDist,tspt1);
		xacPolar(tspt1,dang,			m_nNonsThk, tept1);
		xacPolar(ept,  ang+XDTR(180.0), m_nNonsDist,tspt2);
		xacPolar(tspt2,dang,			m_nNonsThk, tept2);

		ClipLine(tspt1,tept1,side,mode);
		ClipLine(tspt2,tept2,side,mode);
		ClipLine(tept1,tept2,side,mode);
		if(m_nNonsType==2){
			xacMidPoint(tspt1,tept1,tcpt1);
			xacMidPoint(tspt2,tept2,tcpt2);
			ClipLine(tcpt1,tcpt2,side,mode);
		}
	}

}

void CpSpiralStairData::ClipLine(AcGePoint3d& spt,AcGePoint3d& ept,short side,short mode,BOOL isBase)
{
	AcGePoint3d rpt;
	AcGePoint3dArray rpa;
	int count;
	short tside;

	xacSetEntProp(m_strStairLayer,m_nStairColor);
	if(m_bCut && m_nCutType!=0 && mode==1){
		for(int i=0;i<m_CutPt.length()-1;i++)
			if(xacInters(spt,ept,m_CutPt[i],m_CutPt[i+1],1,rpt)==RTNORM) rpa.append(rpt);
		
		count=rpa.length();

		switch(count){
			case 0:	tside=xacCheckSide(m_CutPt[0],m_CutPt.last(),spt);
					if(tside==side){
						if(isBase) CreateSegLine(spt,ept,2);
						else xacCreateLine(spt,ept,TRUE);
					}
					break;
			case 1: tside=xacCheckSide(m_CutPt[0],m_CutPt.last(),spt);
					if(tside==side){
						if(isBase) CreateSegLine(spt,rpa[0],0);
						else xacCreateLine(spt,rpa[0],TRUE);
					}
					else{
						if(isBase) CreateSegLine(rpa[0],ept,1);
						else xacCreateLine(ept,rpa[0],TRUE);
					}
					break;
			case 2: tside=xacCheckSide(m_CutPt[0],m_CutPt.last(),spt);
					if(tside==side){
						if(isBase) CreateSegLine(spt,rpa[0],0);
						else xacCreateLine(spt,rpa[0],TRUE);
					}

					tside=xacCheckSide(m_CutPt[0],m_CutPt.last(),ept);
					if(tside==side){
						if(isBase) CreateSegLine(rpa[1],ept,1);
						else xacCreateLine(ept,rpa[1],TRUE);
					}
					break;
			case 3: tside=xacCheckSide(m_CutPt[0],m_CutPt.last(),spt);
					if(tside==side){ 
						if(isBase) CreateSegLine(spt,rpa[0],0);
						else xacCreateLine(spt,rpa[0],TRUE);

						xacCreateLine(rpa[1],rpa[2],TRUE);
					}
					else{
						if(isBase) CreateSegLine(rpa[2],ept,1);
						else xacCreateLine(ept,rpa[2],TRUE);
						xacCreateLine(rpa[0],rpa[1],TRUE);
					}
					break;
		}
	}
	else{
		if(isBase) CreateSegLine(spt,ept,2);
		else xacCreateLine(spt,ept,TRUE);
	}
}


void CpSpiralStairData::CreateSegLine(AcGePoint3d spt,AcGePoint3d ept,int mode)
{
	double ang;
	AcGePoint3d tspt,tept;

	ang=xacAngle(spt,ept);

	if(m_nHandPos==1){
		if(mode==0 || mode==2){
			xacPolar(spt,ang,HANDLE_OFFSET,tspt);
			xacPolar(tspt,ang,HANDLE_THICK,tept);
			xacCreateLine(spt,tspt,TRUE);
			xacCreateLine(tept,ept,TRUE);
		}		
	}
	else if(m_nHandPos==2){
		if(mode==1 || mode==2){
			xacPolar(ept,ang+XDTR(180),HANDLE_OFFSET,tept);
			xacPolar(tept,ang+XDTR(180),HANDLE_THICK,tspt);
			xacCreateLine(spt,tspt,TRUE);
			xacCreateLine(tept,ept,TRUE);
		}		
	}
	else if(m_nHandPos==3){
		if(mode==0){
			xacPolar(spt,ang,HANDLE_OFFSET,tspt);
			xacPolar(tspt,ang,HANDLE_THICK,tept);
			xacCreateLine(spt,tspt,TRUE);
			xacCreateLine(tept,ept,TRUE);
		}
		else if(mode==1){
			xacPolar(ept,ang+XDTR(180),HANDLE_OFFSET,tept);
			xacPolar(tept,ang+XDTR(180),HANDLE_THICK,tspt);
			xacCreateLine(spt,tspt,TRUE);
			xacCreateLine(tept,ept,TRUE);
		}
		else if(mode==2){
			xacPolar(spt,ang,HANDLE_OFFSET,tspt);
			xacPolar(tspt,ang,HANDLE_THICK,tept);
			xacCreateLine(spt,tspt,TRUE);
			
			spt=tept;

			xacPolar(ept,ang+XDTR(180),HANDLE_OFFSET,tept);
			xacPolar(tept,ang+XDTR(180),HANDLE_THICK,tspt);
			xacCreateLine(spt,tspt,TRUE);
			xacCreateLine(tept,ept,TRUE);
		}
	}
	else{
		xacCreateLine(spt,ept,TRUE);
	}
}

void CpSpiralStairData::DrawOneText(AcGePoint3d& cenPt,double baseAng,TCHAR *text)	
{
	double ang,tsize;
	
	tsize=m_Scale*m_nTextHeight;

	xacSetEntProp(m_strTxtLayer,m_nTxtColor);
	xacSetTextStyle(m_strTextStyle);

	if(m_bAlign){
		ang=ModAngle(baseAng);		
		xacCreateText(cenPt,text,tsize,ang,TRUE,AcDb::kTextMid,AcDb::kTextVertMid);
	}
	else xacCreateText(cenPt,text,tsize,0.0,TRUE,AcDb::kTextMid,AcDb::kTextVertMid);
}

double CpSpiralStairData::ModAngle(double ang)
{
	double tang;
	
	tang=ang;
    if(fabs(tang-XDTR(180.0))<0.000001) tang=0.0;

    if((tang-XDTR(180.0))>0.000001) tang-=XDTR(180.0);
    if(tang>XDTR(90.0) && tang<=XDTR(270.0)) tang+=XDTR(180.0);

	return tang;
}
