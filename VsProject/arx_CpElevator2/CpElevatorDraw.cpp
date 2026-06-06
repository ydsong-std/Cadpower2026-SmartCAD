#include "stdafx.h"		//-- by iknow... 2004.01.28 --//
#include <math.h>
#include "CpElevatorDraw.h"
#include "CpElevatorDlg.h"
#include "dbgroup.h"
#include "rxmfcapi.h"


//-- by iknow... 2004.12.13 --//	refactoring...
//#ifdef ACAD2000
//#include <dbapserv.h>
//#include <migrtion.h>
//#endif

void ElevatorDraw2();


void ElevatorDraw2()
{
	CpElevatorDlg dlg;

	CAcModuleResourceOverride useThis;	//-- by iknow... 2006.7.7 --// 미사용시 리소스 에러...
	if(dlg.DoModal()!=IDOK) return;
	
	CpElevatorData elev;
	dlg.GetElevInfo(elev);	

	xacInit();
	elev.Draw();
	xacReset();	
	
}


void CpElevatorData::Draw()
{
	AcGePoint3d bspt,bept,pt;	
	double dOffset,tempDist;	

	if(m_nMethod==1){		
		if(!SelectBaseLine(bspt,bept)) return ;	
	}
	
	xacSetVarInt(_T("OSMODE"),XAC_OS_NEA + XAC_OS_INT+XAC_OS_MID );		
	if(xacGetPoint(_T("\n>> 벽체를 선택하세요:"),pt)!=RTNORM) return;	
	xacSetVarInt(_T("OSMODE"),XAC_OS_NONE );	
	
	double oneWidth;
	if(m_nElevNum>1) oneWidth=(m_nOutWidth-(m_nElevNum-1)*m_nOffset)/(double)m_nElevNum;	
	else			 oneWidth=(double)m_nOutWidth;
	
	dOffset=(double)m_nDist-m_nWidth/2.0-60;
	
	if(m_nMethod==1){
		for(int i=0;i<m_nElevNum;i++){		
			if(GetOpenData(bspt,bept,pt,(int)dOffset)){				
				GetFrame();
				if(m_Wall.OpenWall()){
					DrawFrame();
					DrawGuide();
					ElevDrawMain();
					MakeGroup();
					ElevDrawWallBox(oneWidth);

					dOffset=dOffset+oneWidth+m_nOffset;
					xacPolar(m_OpenPt[2],m_BaseAng,oneWidth+m_nOffset,pt);
				}
				else break;
			}
			else break;
		}
	}
	else{
		if(GetOpenData(bspt,bept,pt,(int)dOffset)){	
			if(m_Wall.GetLength()<=(double)m_nOutWidth){
				ads_printf(_T("\n벽의 길이가 너무 짧습니다."));	
				return;
			}
			if(m_nElevNum>1){
				tempDist=m_nOutWidth/2.0-oneWidth/2.0;

				m_Wall.Translate(m_BaseAng+XDTR(180),tempDist);
				Translate(m_BaseAng+XDTR(180),tempDist);
			}

			GetFrame();
			for(int i=0;i<m_nElevNum;i++){
				if(m_Wall.OpenWall()){
					DrawFrame();
					DrawGuide();
					ElevDrawMain();
					MakeGroup();
					ElevDrawWallBox(oneWidth);

					m_Wall.Translate(m_BaseAng,oneWidth+m_nOffset);
					Translate(m_BaseAng,oneWidth+m_nOffset);
					GetFrame();					
				}
				else break;
			}
		}
	}	
}

void CpElevatorData::Translate(double dAng,double dist)
{
	AcGePoint3d tpt;

	for(int i=0;i<m_OpenPt.length();i++){
		xacPolar(m_OpenPt[i],dAng,dist,tpt);
		m_OpenPt[i]=tpt;
	}
}

BOOL CpElevatorData::GetOpenData(AcGePoint3d bspt,AcGePoint3d bept,AcGePoint3d pt,int nOffset)
{	
	BOOL status;

	switch(m_nMethod){
		case 0: status=GetSimpleOpenData(pt); break;
		case 1: status=GetDetailOpenData(bspt,bept,pt,nOffset); break;
	}
	if(status) SetBaseData();

	return status;
}
BOOL CpElevatorData::GetDetailOpenData(AcGePoint3d bspt,AcGePoint3d bept,AcGePoint3d pt,int nOffset)
{	
	m_Wall.SetBaseLineInfo(bspt,bept);
	m_Wall.SetOpenSize((double)(m_nWidth+120));
	m_Wall.SetCenter(TRUE);
	m_Wall.SetCenLayer(_T("CEN"));	
	m_Wall.SetWallOpenType(0);
	m_Wall.SetCapDist(70);
	m_Wall.SetOffset(nOffset);

	if(!m_Wall.GetWallInfo(pt)) return FALSE;

	xacResetPointArray(m_OpenPt);

	m_OpenPt=m_Wall.GetOpenPt();		

	return TRUE;
}

BOOL CpElevatorData::GetSimpleOpenData(AcGePoint3d pt)
{	
	m_Wall.SetOpenSize((double)(m_nWidth+120));
	m_Wall.SetCenter(TRUE);
	m_Wall.SetCenLayer(_T("CEN"));	
	m_Wall.SetWallOpenType(0);
	m_Wall.SetCapDist(70);

	if(!m_Wall.GetWallInfo(pt)) return FALSE;

	xacResetPointArray(m_OpenPt);

	m_OpenPt=m_Wall.GetOpenPt();
	
	return TRUE;
}


void CpElevatorData::SetBaseData()
{
	m_BaseAng = xacAngle(m_OpenPt[0],m_OpenPt[2]);
	m_FrameAng= xacAngle(m_OpenPt[0],m_OpenPt[1]);
	m_Size	  = m_OpenPt[0].distanceTo(m_OpenPt[2]);
	
}


BOOL CpElevatorData::SelectBaseLine(AcGePoint3d& spt,AcGePoint3d& ept)
{
	AcDbEntity* pEnt=NULL;

	pEnt=xacSelectEntity(_T("\n>> 기준선을 선택하세요:"));	
	if(pEnt==NULL) return FALSE;

	if (!pEnt->isKindOf(AcDbLine::desc())){
		ads_printf(_T("\n 선분을 선택하여야 합니다."));	
		pEnt->close();
		return FALSE;
	}	

	spt=((AcDbLine*)pEnt)->startPoint();
	ept=((AcDbLine*)pEnt)->endPoint();

	pEnt->close();	


	return TRUE;
}

void CpElevatorData::GetFrame(void)
{
	xacResetPointArray(m_Frame1);
	xacResetPointArray(m_Frame2);

	GetOneFrame(m_OpenPt[0],m_OpenPt[1],m_BaseAng,            m_Frame1);
	GetOneFrame(m_OpenPt[2],m_OpenPt[3],m_BaseAng+XDTR(180.0),m_Frame2);
}

void CpElevatorData::GetOneFrame(AcGePoint3d& spt,AcGePoint3d& ept,double inAng,AcGePoint3dArray& pa)
{
	AcGePoint3d tpt,tpt1;

	xacPolar(spt,m_FrameAng+XDTR(180.0),30.0,tpt); pa.append(tpt);
	xacPolar(tpt,inAng,           60.0,tpt); pa.append(tpt);
	xacPolar(tpt,m_FrameAng,      30.0,tpt); pa.append(tpt);
	xacPolar(ept,m_FrameAng,      30.0,tpt);
	xacPolar(tpt,inAng,           30.0,tpt1);pa.append(tpt1);
	pa.append(tpt);
}

void CpElevatorData::DrawFrame(void)
{	
	AcDbObjectId oid;

	xacSetEntProp(m_strElevLayer,m_nElevColor);
	
	oid=xacCreatePolyline(m_Frame1,TRUE,TRUE); 
	m_objArr.append(oid);

	oid=xacCreatePolyline(m_Frame2,TRUE,TRUE);
	m_objArr.append(oid);

}

void CpElevatorData::DrawGuide(void)
{
	AcGePoint3d spt,ept;
    
	xacSetEntProp(m_strElevLayer,m_nElevColor);
	DrawOneGuide(m_Frame1[0],m_Frame1[1],spt);
	DrawOneGuide(m_Frame2[0],m_Frame2[1],ept);

	xacMidPoint(spt,ept,m_InsPt);
}

void CpElevatorData::DrawOneGuide(AcGePoint3d& spt,AcGePoint3d& ept,AcGePoint3d& pt)
{
	AcGePoint3dArray pa;
	AcGePoint3d tspt,tept;
	AcDbObjectId oid;

	xacPolar(spt, m_FrameAng+XDTR(180.0),30.0,tspt); pa.append(tspt);
	xacPolar(ept, m_FrameAng+XDTR(180.0),30.0,tept); pa.append(tept);
	
	xacPolar(tept,m_FrameAng+XDTR(180.0),50.0,tept); pa.append(tept);
	xacPolar(tspt,m_FrameAng+XDTR(180.0),50.0,tspt); pa.append(tspt);
	
	oid=xacCreatePolyline(pa,TRUE);
	m_objArr.append(oid);

	xacPolar(tspt,m_FrameAng+XDTR(180.0),10.0,pt);
}


void CpElevatorData::ElevDrawMain()
{
	AcGePoint3d bpt,bpt1,bpt2,bpt3,bpt4,bpt5;
	AcGePoint3d tpt1,tpt2,tcpt,tspt,tept;
	double dAng;
	AcDbObjectId oid;

	dAng=m_FrameAng+XDTR(180);
	bpt=m_InsPt; 
	
	xacPolar(bpt,  dAng,53,bpt1);
	xacPolar(bpt,  dAng,75,bpt2);
	xacPolar(bpt2, dAng,53,bpt3);
	xacPolar(bpt1,dAng,m_nInDepth+90,bpt4);
	xacPolar(bpt1,dAng,m_nInDepth,bpt5);

	ElevDrawOneBox(bpt, dAng,m_nWidth+120*2,40);
	ElevDrawOneBox(bpt2,dAng,m_nWidth+110*2,40);
	
	xacPolar(bpt1,dAng+XDTR(90),m_nWidth/2+60,tpt1);
	xacPolar(bpt1,dAng-XDTR(90),m_nWidth/2+60,tpt2);

	ElevDrawMainBox1(bpt1,tpt1,tpt2,dAng);

	xacPolar(bpt3,dAng+XDTR(90),m_nWidth/2+60,tpt1);
	xacPolar(bpt3,dAng-XDTR(90),m_nWidth/2+60,tpt2);

	ElevDrawMainBox2(bpt3,tpt1,tpt2,dAng);

	//Draw Tail
	double twid,tthk;
	twid=850;
	tthk=150;

	xacPolar(bpt4,dAng,tthk/2.0,tcpt);
	if(m_nType==0) ElevDrawOneBox(bpt4,dAng,twid,tthk);
	else{		
		//TRUNK SIZE는 가로는 800mm로 동일하고, 세로 SIZE는 13인승 까지는 750
        //15인승 이상은 600으로 그려지면 된다.
		if(m_nMan>=15){
			ElevDrawOneTrunk(bpt5,dAng,800,600);
			ElevDrawOneTrunk(bpt5,dAng,750,575);
		}
		else{
			ElevDrawOneTrunk(bpt5,dAng,800,750);
			ElevDrawOneTrunk(bpt5,dAng,750,725);
		}
	}

	xacPolar(tcpt,dAng+XDTR(90),twid/2+160,tspt);
	xacPolar(tcpt,dAng-XDTR(90),twid/2+160,tept);

	if(m_nType==0){
		oid=xacCreateLine(tspt,tept,TRUE);
		m_objArr.append(oid);
	}
	
	xacPolar(tcpt,dAng+XDTR(90),twid/2+60,tpt1);
	xacPolar(tcpt,dAng-XDTR(90),twid/2+60,tpt2);

	if(m_nType==0){
		ElevDrawOneLine(tpt1,tthk,dAng);
		ElevDrawOneLine(tpt2,tthk,dAng);
	}

}

void CpElevatorData::ElevDrawMainBox1(AcGePoint3d bpt,AcGePoint3d bpt1,AcGePoint3d bpt2,double dAng)
{
	AcGePoint3dArray pa;
	AcGePoint3d pt1,pt2,spt1,spt2,tpt,ept1,ept2,mpt;
	double dist1,dist2;
	AcDbObjectId oid;

	xacPolar(bpt1,dAng,12,spt2);
	xacPolar(spt2,dAng+XDTR(90),12,spt1);
	pa.append(spt1);
	pa.append(spt2);
	pa.append(bpt1);
	
	dist1=xacDistance(bpt,bpt1);
	dist2=m_nInWidth/2.0-dist1;
	
	xacPolar(bpt1,dAng+XDTR(90),dist2,tpt);   pa.append(tpt);
	xacPolar(tpt,dAng,m_nInDepth,tpt);          pa.append(tpt);
	xacPolar(tpt,dAng-XDTR(90),m_nInWidth,tpt); pa.append(tpt);
	xacPolar(bpt2,dAng-XDTR(90),dist2,tpt);   pa.append(tpt);

	xacPolar(bpt2,dAng,12,ept2);
	xacPolar(ept2,dAng-XDTR(90),12,ept1);

	pa.append(bpt2);
	pa.append(ept2);
	pa.append(ept1);
	
	oid=xacCreatePolyline(pa,TRUE,FALSE);
	m_objArr.append(oid);
	
	oid=xacCreateLine(pa[3],pa[5],TRUE);
	m_objArr.append(oid);

	oid=xacCreateLine(pa[4],pa[6],TRUE);
	m_objArr.append(oid);

	xacMidPoint(pa[3],pa[5],mpt);

	ElevDrawOneLine(mpt,m_nInWidth+400,dAng+XDTR(90));
	if(m_nType==0)	ElevDrawOneLine(mpt,m_nInWidth+800,dAng);
	else{
		xacPolar(mpt,dAng,200,mpt);
		ElevDrawOneLine(mpt,m_nInWidth+1200,dAng);
	}


}

void CpElevatorData::ElevDrawMainBox2(AcGePoint3d bpt,AcGePoint3d bpt1,AcGePoint3d bpt2,double dAng)
{
	AcGePoint3dArray pa;
	AcGePoint3d pt1,pt2,pt;
	double dist1,dist2,depth,width;
	AcDbObjectId oid;

	dist1=xacDistance(bpt,bpt1);
	dist2=m_nInWidth/2.0-dist1-25;
	depth=m_nInDepth-(72+85+25);
	width=m_nInWidth-50;

	xacPolar(bpt1,dAng+XDTR(90),12,pt1); 
	pa.append(pt1);
	pa.append(bpt1);

	xacPolar(bpt1,dAng,85,pt2); 
	pa.append(pt2);

	xacPolar(pt2,dAng+XDTR(90),dist2,pt);
	pa.append(pt);

	xacPolar(pt,dAng,depth,pt); pa.append(pt);
	xacPolar(pt,dAng-XDTR(90),width,pt); pa.append(pt);
	xacPolar(pt,dAng+XDTR(180),depth,pt); pa.append(pt);

	xacPolar(bpt2,dAng-XDTR(90),12,pt1); 
	xacPolar(bpt2,dAng,85,pt2); 
	pa.append(pt2);
	pa.append(bpt2);
	pa.append(pt1);

	oid=xacCreatePolyline(pa,TRUE,FALSE);
	m_objArr.append(oid);
}

void CpElevatorData::ElevDrawOneBox(AcGePoint3d bpt,double dAng,double dWidth,double dThick)
{
	AcGePoint3dArray pa;
	AcGePoint3d pt;
	AcDbObjectId oid;

	xacPolar(bpt,dAng+XDTR(90),dWidth/2.0,pt); pa.append(pt);
	xacPolar(pt, dAng,         dThick,pt);     pa.append(pt);
	xacPolar(pt, dAng-XDTR(90),dWidth,pt);     pa.append(pt);
	xacPolar(pt, dAng+XDTR(180),dThick,pt);    pa.append(pt);

	oid=xacCreatePolyline(pa,TRUE,TRUE);
	m_objArr.append(oid);
}

void CpElevatorData::ElevDrawOneTrunk(AcGePoint3d bpt,double dAng,int tWidth,int tDepth)
{	
	AcGePoint3dArray pa;
	AcGePoint3d pt1,pt2,pt3,pt4;
	AcDbObjectId oid;

	xacPolar(bpt,dAng+XDTR(90),tWidth/2.0,pt1); pa.append(pt1);
	xacPolar(pt1,dAng,tDepth,pt2);				pa.append(pt2);

	xacPolar(bpt,dAng-XDTR(90),tWidth/2.0,pt4); 
	xacPolar(pt4,dAng,tDepth,pt3);
	pa.append(pt3);
	pa.append(pt4);

	oid=xacCreatePolyline(pa,TRUE,TRUE);
	m_objArr.append(oid);	
}

void CpElevatorData::ElevDrawOneLine(AcGePoint3d cpt,double thick,double dang)
{
	AcGePoint3d spt,ept;
	AcDbObjectId oid;

	xacPolar(cpt,dang,thick/2.0,spt);
	xacPolar(cpt,dang+XDTR(180),thick/2.0,ept);

	oid=xacCreateLine(spt,ept,TRUE);
	m_objArr.append(oid);
}

void CpElevatorData::MakeGroup()
{
	CString strName;

	strName=GetGroupName();

	AcDbGroup       *pGroup = new AcDbGroup;
	AcDbObjectId     groupObjectId;
	AcDbDictionary  *pGroupDict = NULL;

	acdbCurDwg()->getGroupDictionary(pGroupDict, AcDb::kForWrite);
	pGroupDict->setAt((LPCTSTR)strName, pGroup, groupObjectId);
	pGroupDict->close();
	
	for(int i=0;i<m_objArr.length();i++){
		pGroup->append(m_objArr.at(i));  
	}	

	pGroup->close();
}

CString CpElevatorData::GetGroupName()
{
	AcDbDictionary *pGroupDict;
    acdbCurDwg()->getGroupDictionary(pGroupDict,AcDb::kForRead);
	
	int count=0;
	CString strName;

	for(;;){
		strName.Format(_T("ELEV0%d"),count);	
		if(pGroupDict->has((LPCTSTR)strName)== Adesk::kFalse ) break;
		count++;		
	} 
    pGroupDict->close();

	return strName;
}

void CpElevatorData::ElevDrawWallBox(double nWidth)
{
	double dAng;
	AcGePoint3dArray pa;
	AcGePoint3d pt1,pt2,pt3,pt4,mpt;

	dAng=m_FrameAng+XDTR(180);

	xacMidPoint(m_OpenPt[0],m_OpenPt[2],mpt);

	xacPolar(mpt,m_BaseAng,nWidth/2.0,pt1);
	xacPolar(pt1,dAng,m_nOutDepth,pt2);
	xacPolar(mpt,m_BaseAng+XDTR(180),nWidth/2.0,pt4);
	xacPolar(pt4,dAng,m_nOutDepth,pt3);

	
	pa.append(pt1);
	pa.append(pt2);
	pa.append(pt3);
	pa.append(pt4);

	xacSetEntProp(m_strWallLayer,m_nWallColor);
	xacCreatePolyline(pa,TRUE,FALSE);	
}