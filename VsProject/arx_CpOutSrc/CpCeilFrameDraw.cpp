#include "stdafx.h"	//-- by iknow... 2004.01.28 --//
#include "CpCeilFrameDlg.h"
#include <math.h>


extern "C" // added by lado
void CeilFrameDraw();


void CeilFrameDraw()
{
	//-- by iknow... 2005.7.6 --//
	if (!CheckFunction()) return;


	CAcModuleResourceOverride thisResource;	//-- by iknow... 2003.10.09 --//
	CpCeilFrameDlg dlg;
	
	if(dlg.DoModal()!=IDOK) return;

	CpCeilFrameData ceil;
	dlg.GetCeilFrameInfo(ceil);

//-- by iknow... 2004.01.28 --// 사용자 요구사항으로 osnap, ortho 등을 일괄 초기화 처리에서 제외.
	struct resbuf cecolor, celtype, clayer;
	CpOsMode::GetPtr()->initialize();
	xacSetVarInt(_T("CMDECHO"), 0); 
	ads_command(RTSTR,_T("undo"),RTSTR,_T("group"),RTNONE); 
	ads_getvar(_T("CECOLOR"), &cecolor); 
	ads_getvar(_T("CELTYPE"), &celtype); 
	ads_getvar(_T("CLAYER"), &clayer); 

	ceil.Draw();

	ads_setvar(_T("CECOLOR"), &cecolor); 
	ads_setvar(_T("CELTYPE"), &celtype); 
	ads_setvar(_T("CLAYER"), &clayer); 
	ads_command(RTSTR,_T("undo"),RTSTR,_T("end"),RTNONE); 
	xacSetVarInt(_T("CMDECHO"), 1); 
	CpOsMode::GetPtr()->restore();

//	xacInit();
//	ceil.Draw();
//	xacReset();

}

void CpCeilFrameData::Draw()
{
	AcGePoint3d spt,ept,tpt,hpt,lspt,lept,tspt,tept;
	TCHAR kwd[100]; 
	int rc;
	double dist,ang;
	AcDbObjectId idCeil;

	if(xacGetPoint(_T("\n>> 시작점을 입력하세요:"),spt)!=RTNORM) return; 
	if(xacGetPoint(spt,_T("\n>> 끝점을 입력하세요:"),ept)!=RTNORM) return; 
	
	rc=xacGetPoint(ept,_T("\n>> <달대높이점 입력>/천정선택(S):"),_T("Select"),hpt,kwd); 
//-- by iknow... 2004.01.28 --//
	CpOsMode::GetPtr()->subMask(CpOsMode::kBITALL);
//	xacSetVarInt("OSMODE",XAC_OS_NONE);
	
	if(spt.x>ept.x){
		dist=xacDistance(ept,hpt);
		ang=xacAngle(ept,hpt);

		tpt=spt;
		spt=ept;
		ept=tpt;
		
		xacPolar(ept,ang,dist,hpt);
	}

	if(rc==RTNORM){
		dist=xacDistance(ept,hpt);
		m_ceilAng=xacAngle(ept,hpt);
		m_drawAng=xacAngle(spt,ept);

		xacPolar(spt,m_ceilAng,dist,m_ceilSpt);
		xacPolar(ept,m_ceilAng,dist,m_ceilEpt);		

		m_bDalDraw=TRUE;
	}
	else if(rc==RTKWORD){
		if(!xacSelectEntity(_T("\n>> 천정을 선택하시오:"),idCeil,tpt)) return ;	 		
		if(xacGetEntityType(idCeil)!=XAC_LINE){
			xacPrintf(_T("\n선분(LINE)을 선택하여야 합니다!")); 
			return ;
		}

		AcDbEntity* pEnt=NULL;
		if(acdbOpenObject(pEnt, idCeil, AcDb::kForRead)!= Acad::eOk)  return ;		
		if(pEnt==NULL) return ;

		AcDbLine* pLine=(AcDbLine*)pEnt;
		lspt=pLine->startPoint();
		lept=pLine->endPoint();
		pEnt->close();
		
		ang=xacAngle(spt,ept);
		xacPolar(spt,ang+XDTR(90),100,tspt);
		xacPolar(spt,ang+XDTR(90),200,tept);
		if(xacInters(lspt,lept,tspt,tept,0,m_ceilSpt)!=RTNORM) return ;

		xacPolar(ept,ang+XDTR(90),100,tspt);
		xacPolar(ept,ang+XDTR(90),200,tept);
		if(xacInters(lspt,lept,tspt,tept,0,m_ceilEpt)!=RTNORM) return ;
		
		m_ceilAng=xacAngle(spt,m_ceilSpt);
		m_drawAng=ang;
		m_bDalDraw=TRUE;
	}
	else{
		m_bDalDraw=FALSE;
		m_drawAng=xacAngle(spt,ept);
		m_ceilAng=XDTR(90);
	}

	DrawCeilFrame(spt,ept);

}

void CpCeilFrameData::DrawCeilFrame(AcGePoint3d spt,AcGePoint3d ept)
{
	xacSetEntProp(m_strLayer,m_nColor);
	DrawCurBox(spt,ept);
	
	if(m_bDalDraw){
		DrawDalDae();
	}
}

void CpCeilFrameData::DrawCurBox(AcGePoint3d spt,AcGePoint3d ept)
{
	AcGePoint3dArray cpa;
	AcGePoint3d lcpt1,lcpt2,lcpt3;
	AcGePoint3d rcpt1,rcpt2,rcpt3;
	AcGePoint3d cspt,cept,bspt,bept;


	if(m_bCurLeft){
		xacPolar(spt,  m_ceilAng,m_nCurVer,lcpt1); cpa.append(lcpt1);
		xacPolar(lcpt1,m_drawAng,m_nCurHor,lcpt2); cpa.append(lcpt2);
		xacPolar(spt,  m_drawAng,m_nCurHor,lcpt3); cpa.append(lcpt3);	
		cspt=lcpt3;

		if(m_bCurThick){	
			xacPolar(cspt,m_drawAng,m_nCurThick,cspt);
			DrawCurBoxThick(lcpt1,lcpt2,lcpt3,m_ceilAng,m_drawAng);
		}

	}
	else{
		cpa.append(spt);
		cspt=spt;
	}	

	if(m_bCurRight){
		xacPolar(ept,  m_drawAng+XDTR(180),m_nCurHor,rcpt3); cpa.append(rcpt3);	
		xacPolar(rcpt3,m_ceilAng,          m_nCurVer,rcpt2); cpa.append(rcpt2);
		xacPolar(ept,  m_ceilAng,          m_nCurVer,rcpt1); cpa.append(rcpt1);		
		cept=rcpt3;

		if(m_bCurThick){
			xacPolar(cept,m_drawAng+XDTR(180),m_nCurThick,cept);
			DrawCurBoxThick(rcpt1,rcpt2,rcpt3,m_ceilAng,m_drawAng+XDTR(180));
		}
	}
	else{
		cpa.append(ept);
		cept=ept;
	}
	m_dalSpt=cspt;
	m_dalEpt=cept;	
	
	xacCreatePolyline(cpa,TRUE,FALSE);
	
	
	if(m_nType==0){
		xacPolar(cspt,m_ceilAng,m_nFinThick,cspt);
		xacPolar(cept,m_ceilAng,m_nFinThick,cept);
		DrawCeilLine(cspt,cept);	
	}
	else{
		xacPolar(cspt,m_ceilAng,10,cspt);
		xacPolar(cept,m_ceilAng,10,cept);

		if(m_nBanSize2>m_nFinThick) 
			DrawCeilLine(cspt,cept);
		else		
			xacCreateLine(cspt,cept,TRUE);

		xacPolar(cspt,m_ceilAng,m_nFinThick,cspt);
		xacPolar(cept,m_ceilAng,m_nFinThick,cept);


		if(m_nBanSize2>m_nFinThick) 
			DrawCeilLine(cspt,cept);
		else		
			xacCreateLine(cspt,cept,TRUE);
		
	}	
}

void CpCeilFrameData::DrawCeilLine(AcGePoint3d cspt,AcGePoint3d cept)
{
	double dsum,dist;
	AcGePoint3d tpt,tspt,tept,rspt,rept;

	dsum=0;
	

	dist=xacDistance(m_dalSpt,m_dalEpt);
	dsum=m_nDalDist;
	
	tspt=cspt;
	while((dsum+m_nDalThick/2)<dist){
		xacPolar(m_dalSpt,m_drawAng,dsum,tpt);
		
		if(m_nType==0){
			if(m_nFinThick<=m_nBanSize1){
				if(m_nBanPos==0) xacPolar(tpt,m_drawAng+XDTR(180),m_nDalThick/2+m_nBanSize1,rspt);									
				else 			 xacPolar(tpt,m_drawAng+XDTR(180),m_nDalThick/2,rspt);
					
				xacPolar(rspt,m_ceilAng,100,rept);

				xacPerPoint(rspt,rept,tspt,tept);
				xacCreateLine(tspt,tept,TRUE);

				xacPolar(tept,m_drawAng,m_nDalThick+m_nBanSize1,tspt);

			}
			else{
				xacPolar(tpt,m_drawAng+XDTR(180),m_nDalThick/2,rspt);
				xacPolar(rspt,m_ceilAng,100,rept);

				xacPerPoint(rspt,rept,tspt,tept);
				xacCreateLine(tspt,tept,TRUE);

				xacPolar(tept,m_drawAng,m_nDalThick,tspt);

			}
		}
		else{			
			xacPolar(tpt,m_drawAng+XDTR(180),m_nBanSize1/2,rspt);
			xacPolar(rspt,m_ceilAng,100,rept);

			xacPerPoint(rspt,rept,tspt,tept);
			xacCreateLine(tspt,tept,TRUE);

			xacPolar(tept,m_drawAng,m_nBanSize1,tspt);
			
		}		

		dsum+=m_nDalOffset;
	}
	xacCreateLine(tspt,cept,TRUE);
}

void CpCeilFrameData::DrawCurBoxThick(AcGePoint3d pt1,AcGePoint3d pt2,AcGePoint3d pt3,double vang,double hang)
{
	AcGePoint3dArray pa;
	AcGePoint3d pt;

	xacPolar(pt1,vang,m_nCurThick,pt); pa.append(pt);
	xacPolar(pt2,vang,m_nCurThick,pt);
	xacPolar(pt,hang,m_nCurThick,pt); pa.append(pt);
	xacPolar(pt3,hang,m_nCurThick,pt); pa.append(pt);

	xacCreatePolyline(pa,TRUE,FALSE);
}


void CpCeilFrameData::DrawDalDae()
{
	double dist,dsum;
	AcGePoint3d tpt;

	if(m_nDalOffset<=0) return;

	dist=xacDistance(m_dalSpt,m_dalEpt);
	dsum=0;
	
	dsum=m_nDalDist;
	while((dsum+m_nDalThick/2)<dist){
		xacPolar(m_dalSpt,m_drawAng,dsum,tpt);
		DrawOneDalDaw(tpt);
		dsum+=m_nDalOffset;
	}
}

void CpCeilFrameData::DrawOneDalDaw(AcGePoint3d dpt)
{
	AcGePoint3d tpt,dspt,dept,rspt,rept,bspt;

	xacPolar(dpt,m_ceilAng,100,tpt);

	if(m_nType==0){
		xacPolar(dpt,m_drawAng+XDTR(180),m_nDalThick/2,dspt);
		xacPolar(tpt,m_drawAng+XDTR(180),m_nDalThick/2,dept);

		xacPolar(dpt,m_drawAng,m_nDalThick/2,rspt);
		xacPolar(tpt,m_drawAng,m_nDalThick/2,rept);

		xacInters(dspt,dept,m_ceilSpt,m_ceilEpt,0,dept);
		xacInters(rspt,rept,m_ceilSpt,m_ceilEpt,0,rept);

		xacCreateLine(dspt,dept,TRUE);
		xacCreateLine(rspt,rept,TRUE);	

		if(m_nBanPos==0) DrawHalfBox(dspt,m_nBanSize1,m_drawAng+XDTR(180),m_ceilAng); 
		else DrawHalfBox(rspt,m_nBanSize1,m_drawAng,m_ceilAng); 		
		
		if(m_nDalPos==0){
			GetDalBasePt(dspt,dept,m_drawAng+XDTR(180),bspt);
			DrawHalfBox(bspt,m_nDalSize,m_drawAng+XDTR(180),m_ceilAng+XDTR(180)); 
		}
		else{
			GetDalBasePt(rspt,rept,m_drawAng,bspt);
			DrawHalfBox(bspt,m_nDalSize,m_drawAng,m_ceilAng+XDTR(180)); 		
		}
	}
	else{
		xacInters(dpt,tpt,m_ceilSpt,m_ceilEpt,0,tpt);
		xacCreateLine(dpt,tpt,TRUE);

		DrawBanFrame(dpt);

	}

}

void CpCeilFrameData::DrawHalfBox(AcGePoint3d bpt,double size,double hang,double vang)
{
	AcGePoint3dArray pa;
	AcGePoint3d tpt;

	xacPolar(bpt,hang,size,tpt); pa.append(tpt);
	xacPolar(tpt,vang,size,tpt); pa.append(tpt);
	xacPolar(tpt,hang+XDTR(180),size,tpt); pa.append(tpt);

	xacCreatePolyline(pa,TRUE,TRUE);
}

void CpCeilFrameData::GetDalBasePt(AcGePoint3d spt,AcGePoint3d ept,double ang,AcGePoint3d& rpt)
{
	AcGePoint3d tspt,tept,tpt;

	xacPolar(spt,ang,m_nDalSize,tspt);
	xacPolar(ept,ang,m_nDalSize,tept);

	xacInters(tspt,tept,m_ceilSpt,m_ceilEpt,0,tpt);
	xacPolar(tpt,ang+XDTR(180),m_nDalSize,rpt);
}

void CpCeilFrameData::DrawBanFrame(AcGePoint3d bpt)
{
	AcGePoint3dArray pa;
	AcGePoint3d tpt,tspt,tept;

	xacPolar(bpt,m_drawAng+XDTR(180),m_nBanSize1/2,tpt); pa.append(tpt);
	xacPolar(tpt,m_ceilAng,m_nBanSize2,tpt); pa.append(tpt);
	xacPolar(tpt,m_drawAng,m_nBanSize1,tpt); pa.append(tpt);
	xacPolar(bpt,m_drawAng,m_nBanSize1/2,tpt); pa.append(tpt);

	xacCreatePolyline(pa,TRUE,FALSE);

	xacPolar(pa[1],m_ceilAng+XDTR(180),10,tspt);
	xacPolar(pa[2],m_ceilAng+XDTR(180),10,tept);

	xacCreateLine(tspt,tept,TRUE);

}
