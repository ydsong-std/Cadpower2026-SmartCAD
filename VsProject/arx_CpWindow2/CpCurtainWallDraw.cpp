// KcSweDraw.cpp
//

#include "stdafx.h"			//-- by iknow... 2004.01.28 --//
#include "CpCurtainWallDlg.h"
#include "CpCurtainWallDraw.h"


const int CENTER_EXTEND = 200;

extern "C" 
void WindowCurtainWallElevDraw(void)
{
	//-- by iknow... 2005.7.6 --//
	if (!CheckFunction()) return;

	CpCurtainWallDlg dlg;
	if (dlg.DoModal() == IDOK) {
		CpCurtainWallData dat;

		dat.SetType(dlg.GetType());		
		dat.SetIsFrameSpace(dlg.GetIsFrameSpace());
		dat.SetFrameSpace(dlg.GetFrameSpace());
		dat.SetFrameSize(dlg.GetFrameSize());
		dat.SetHorFrameSize(dlg.GetHorFrameSize());
		dat.SetVerFrameSize(dlg.GetVerFrameSize());		
		dat.SetHorWinNum(dlg.GetHorWinNum());
		dat.SetVerWinNum(dlg.GetVerWinNum());
		dat.SetIsOpenWidth(dlg.GetIsOpenWidth());
		dat.SetOpenWidth(dlg.GetOpenWidth());
		dat.SetIsOpenHeight(dlg.GetIsOpenHeight());
		dat.SetOpenHeight(dlg.GetOpenHeight());		
		dat.SetXpos(dlg.GetXpos());
		dat.SetYpos(dlg.GetYpos());		
		dat.SetLayer(dlg.GetLayer());
		dat.SetFrameColor(dlg.GetFrameColor());
		dat.SetHorWinColor(dlg.GetHorWinColor());
		dat.SetVerWinColor(dlg.GetVerWinColor());		
		dat.SetCenterColor(dlg.GetCenterColor());
		
		dat.Draw();

	}
}


void CpCurtainWallData::Draw()
{
	AcGePoint3d bpt,tbpt;	

//-- by iknow... 2004.02.09 --// 사용자 요구사항으로 osnap, ortho 등을 일괄 초기화 처리에서 제외.
	struct resbuf cecolor, celtype, clayer;
	CpOsMode::GetPtr()->initialize();
	CpOsMode::GetPtr()->addMask(CpOsMode::kEnd|CpOsMode::kMid|CpOsMode::kInt|CpOsMode::kPerp);
	xacSetVarInt(_T("CMDECHO"), 0); 
	ads_command(RTSTR,_T("undo"),RTSTR,_T("group"),RTNONE); 
	ads_getvar(_T("CECOLOR"), &cecolor); 
	ads_getvar(_T("CELTYPE"), &celtype); 
	ads_getvar(_T("CLAYER"), &clayer); 

	if(xacGetPoint(_T("\n>> 기준점을 입력하세요:"),bpt)!=RTNORM) return;	 	
	xacDelta(bpt,0.0,m_nXpos,m_nYpos,tbpt);	
	DrawWindow(tbpt);

	ads_setvar(_T("CECOLOR"), &cecolor); 
	ads_setvar(_T("CELTYPE"), &celtype); 
	ads_setvar(_T("CLAYER"), &clayer); 
	ads_command(RTSTR,_T("undo"),RTSTR,_T("end"),RTNONE); 
	xacSetVarInt(_T("CMDECHO"), 1); 
	CpOsMode::GetPtr()->restore();
//

//	if(xacGetPoint("\n>> 기준점을 입력하세요:",bpt)!=RTNORM) return;		
//	xacDelta(bpt,0.0,m_nXpos,m_nYpos,tbpt);	
//	xacInit();	
//	DrawWindow(tbpt);
//	xacReset();
}

void CpCurtainWallData::DrawWindow(AcGePoint3d bpt)
{
	AcGePoint3dArray winBox;
	AcGePoint3d tbpt,tpt;
	
	xacSetEntProp(GetLayer(), GetFrameColor());
	xacGetBoxData(bpt,0.0,GetOpenWidth(),GetOpenHeight(),winBox);
	xacCreatePolyline(winBox,TRUE,TRUE);
		
	if(GetIsFrameSpace()){		
		DrawCenterLine(winBox);		
	}

	xacDecreaseBox(winBox,GetFrameSize());		
	
	if(GetType()<2){
		xacSetEntProp(GetLayer(), GetFrameColor());
		xacCreatePolyline(winBox,TRUE,TRUE);
	}

	switch(GetType()){
	case 0: DrawHorType(winBox); break;
	case 1: DrawVerType(winBox); break;
	case 2: DrawPlanType(winBox); break;
	}
}

void CpCurtainWallData::DrawHorType(AcGePoint3dArray& pbox)
{
	double oneWidth,oneHeight,wdist,hdist;
	AcGePoint3d tspt1,tspt2,tspt3,tspt4;
	AcGePoint3d tept1,tept2,tept3,tept4;
	
	wdist=xacDistance(pbox[0],pbox[1]);
	hdist=xacDistance(pbox[1],pbox[2]);

	oneWidth=(wdist-GetVerFrameSize()*(GetVerWinNum()-1))/GetVerWinNum();
	oneHeight=(hdist-GetHorFrameSize()*(GetHorWinNum()-1))/GetHorWinNum();

	tspt1=pbox[0];
	tept1=pbox[1];

	for(int i=0;i<GetHorWinNum();i++){
		xacSetEntProp(GetLayer(), GetHorWinColor());
		if(i>0){
			xacCreateLine(tspt1,tept1,TRUE);
		}

		xacPolar(tspt1,XDTR(90),oneHeight,tspt2);
		xacPolar(tept1,XDTR(90),oneHeight,tept2);

		xacCreateLine(tspt2,tept2,TRUE);		
		
		tspt3=tspt1;
		tept3=tspt2;

		for(int j=0;j<GetVerWinNum();j++){
			xacSetEntProp(GetLayer(), GetVerWinColor());
			if(j>0){
				xacCreateLine(tspt3,tept3,TRUE);
			}
			xacPolar(tspt3,0,oneWidth,tspt4);
			xacPolar(tept3,0,oneWidth,tept4);		
			
			xacCreateLine(tspt4,tept4,TRUE);

			xacPolar(tspt4,0,GetVerFrameSize(),tspt3);
			xacPolar(tept4,0,GetVerFrameSize(),tept3);		
		}		

		xacPolar(tspt2,XDTR(90),GetHorFrameSize(),tspt1);
		xacPolar(tept2,XDTR(90),GetHorFrameSize(),tept1);

	}
}

void CpCurtainWallData::DrawVerType(AcGePoint3dArray& pbox)
{
	double oneWidth,oneHeight,wdist,hdist;
	AcGePoint3d tspt1,tspt2,tspt3,tspt4;
	AcGePoint3d tept1,tept2,tept3,tept4;
	
	wdist=xacDistance(pbox[0],pbox[1]);
	hdist=xacDistance(pbox[1],pbox[2]);

	oneWidth=(wdist-GetVerFrameSize()*(GetVerWinNum()-1))/GetVerWinNum();
	oneHeight=(hdist-GetHorFrameSize()*(GetHorWinNum()-1))/GetHorWinNum();

	tspt1=pbox[0];
	tept1=pbox[3];

	for(int i=0;i<GetVerWinNum();i++){
		xacSetEntProp(GetLayer(), GetVerWinColor());
		if(i>0){
			xacCreateLine(tspt1,tept1,TRUE);
		}

		xacPolar(tspt1,0,oneWidth,tspt2);
		xacPolar(tept1,0,oneWidth,tept2);

		xacCreateLine(tspt2,tept2,TRUE);		
		
		tspt3=tspt1;
		tept3=tspt2;

		for(int j=0;j<GetHorWinNum();j++){
			xacSetEntProp(GetLayer(), GetHorWinColor());
			if(j>0){
				xacCreateLine(tspt3,tept3,TRUE);
			}
			xacPolar(tspt3,XDTR(90),oneHeight,tspt4);
			xacPolar(tept3,XDTR(90),oneHeight,tept4);		
			
			xacCreateLine(tspt4,tept4,TRUE);

			xacPolar(tspt4,XDTR(90),GetHorFrameSize(),tspt3);
			xacPolar(tept4,XDTR(90),GetHorFrameSize(),tept3);		
		}		

		xacPolar(tspt2,0,GetVerFrameSize(),tspt1);
		xacPolar(tept2,0,GetVerFrameSize(),tept1);
	}
}

void CpCurtainWallData::DrawPlanType(AcGePoint3dArray& pbox)
{
	double oneWidth,oneHeight,wdist,hdist;
	AcGePoint3dArray tmpBox;
	AcGePoint3d bpt1,bpt2;
	
	wdist=xacDistance(pbox[0],pbox[1]);
	hdist=xacDistance(pbox[1],pbox[2]);

	oneWidth=(wdist-GetVerFrameSize()*(GetVerWinNum()-1))/GetVerWinNum();
	oneHeight=(hdist-GetHorFrameSize()*(GetHorWinNum()-1))/GetHorWinNum();
	
	bpt1=pbox[0];

	xacSetEntProp(GetLayer(), GetFrameColor());
	for(int i=0;i<GetHorWinNum();i++){
		bpt2=bpt1;
		for(int j=0;j<GetVerWinNum();j++){			
			xacGetBoxData(bpt2,0.0,oneWidth,oneHeight,tmpBox);
			xacCreatePolyline(tmpBox,TRUE,TRUE);
			xacPolar(bpt2,0.0,oneWidth+GetVerFrameSize(),bpt2);
		}
		xacPolar(bpt1,XDTR(90),oneHeight+GetHorFrameSize(),bpt1);
	}
}


void CpCurtainWallData::DrawCenterLine(AcGePoint3dArray& winBox)
{
	AcGePoint3d cpt1,cpt2;
	AcGePoint3dArray pa;

	pa=winBox;
	
	xacIncreaseBox(pa,GetFrameSpace());	

	xacSetEntProp(GetLayer(), GetCenterColor());	

	xacPolar(pa[0],XDTR(180),CENTER_EXTEND,cpt1);
	xacPolar(pa[1],XDTR(0),  CENTER_EXTEND,cpt2);
	xacCreateLine(cpt1, cpt2, TRUE);

	xacPolar(pa[1],XDTR(-90),CENTER_EXTEND,cpt1);
	xacPolar(pa[2],XDTR(90), CENTER_EXTEND,cpt2);
	xacCreateLine(cpt1, cpt2, TRUE);

	xacPolar(pa[3],XDTR(180),CENTER_EXTEND,cpt1);
	xacPolar(pa[2],XDTR(0),  CENTER_EXTEND,cpt2);
	xacCreateLine(cpt1, cpt2, TRUE);

	xacPolar(pa[0],XDTR(-90),CENTER_EXTEND,cpt1);
	xacPolar(pa[3],XDTR(90),  CENTER_EXTEND,cpt2);
	xacCreateLine(cpt1, cpt2, TRUE);

}





