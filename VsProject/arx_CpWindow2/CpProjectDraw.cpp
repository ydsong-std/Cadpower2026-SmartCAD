// KcSweDraw.cpp
//

#include "stdafx.h"			//-- by iknow... 2004.01.28 --//
#include "CpProjectDlg.h"
#include "CpProjectDraw.h"


const int CENTER_EXTEND = 200;

extern "C" 
void WindowProjectElevDraw(void)
{
	//-- by iknow... 2005.7.6 --//
	if (!CheckFunction()) return;

	CpProjectDlg dlg;
	if (dlg.DoModal() == IDOK) {
		CpProjectData dat;

		dat.SetType(dlg.GetType());
		dat.SetIsOpenMark(dlg.GetIsOpenMark());
		dat.SetIsFrameSpace(dlg.GetIsFrameSpace());
		dat.SetFrameSpace(dlg.GetFrameSpace());
		dat.SetFrameSize(dlg.GetFrameSize());
		dat.SetWinSize(dlg.GetWinSize());
		dat.SetWinNum(dlg.GetWinNum());
		dat.SetIsOpenWidth(dlg.GetIsOpenWidth());
		dat.SetOpenWidth(dlg.GetOpenWidth());
		dat.SetIsOpenHeight(dlg.GetIsOpenHeight());
		dat.SetOpenHeight(dlg.GetOpenHeight());		
		dat.SetProjectNum(dlg.GetProjectNum());		
		dat.SetProjectHeight(dlg.GetProjectHeight());	
		dat.SetXpos(dlg.GetXpos());
		dat.SetYpos(dlg.GetYpos());
		dat.SetLayer(dlg.GetLayer());
		dat.SetFrameColor(dlg.GetFrameColor());
		dat.SetWinColor(dlg.GetWinColor());
		dat.SetMarkColor(dlg.GetMarkColor());
		dat.SetCenterColor(dlg.GetCenterColor());
		
		dat.Draw();

	}
}


void CpProjectData::Draw()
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

void CpProjectData::DrawWindow(AcGePoint3d bpt)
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
	
	double oneWidth=(GetOpenWidth()-GetFrameSize()*(GetWinNum()+1))/GetWinNum();
	double prjHeight=GetProjectHeight()-GetFrameSize()*1.5;
	double oneHeight=GetOpenHeight()-GetFrameSize()*3-prjHeight;
	xacDelta(bpt,0.0,GetFrameSize(),GetFrameSize(),tbpt);
	
	for(int i=0;i<GetWinNum();i++){
		AcGePoint3dArray projectBox,tmpBox;
		xacGetBoxData(tbpt,0.0,oneWidth,prjHeight,projectBox);

		DrawProjectWindow(projectBox);
		
		xacPolar(tbpt,XDTR(90),prjHeight+GetFrameSize(),tpt);				
		xacGetBoxData(tpt,0.0,oneWidth,oneHeight,tmpBox);
		xacSetEntProp(GetLayer(), GetFrameColor());
		xacCreatePolyline(tmpBox,TRUE,TRUE);

		xacPolar(tbpt,0.0,oneWidth+GetFrameSize(),tbpt);
	}	

}

void CpProjectData::DrawProjectWindow(AcGePoint3dArray& pbox)
{
	double dist,oneWidth,height;
	AcGePoint3d bpt,mpt;

	dist=xacDistance(pbox[0],pbox[1]);
	height=xacDistance(pbox[1],pbox[2]);
	oneWidth=(dist-GetFrameSize()*(GetProjectNum()-1))/GetProjectNum();
	
	bpt=pbox[0];
	for(int i=0;i<GetProjectNum();i++){
		AcGePoint3dArray tmpBox;
		
		xacGetBoxData(bpt,0.0,oneWidth,height,tmpBox);
		xacSetEntProp(GetLayer(), GetFrameColor());
		xacCreatePolyline(tmpBox,TRUE,TRUE);
		
		xacSetEntProp(GetLayer(), GetMarkColor());
		if(GetIsOpenMark()){
			switch(GetType()){
			case 0:
				xacMidPoint(tmpBox[0],tmpBox[1],mpt);
				xacCreateLine(tmpBox[3],mpt,TRUE);
				xacCreateLine(tmpBox[2],mpt,TRUE);
				break;
			case 1:
				xacMidPoint(tmpBox[2],tmpBox[3],mpt);
				xacCreateLine(tmpBox[0],mpt,TRUE);
				xacCreateLine(tmpBox[1],mpt,TRUE);
				break;
			}
		}
		xacDecreaseBox(tmpBox,GetFrameSize()/2.0);

		xacSetEntProp(GetLayer(), GetWinColor());
		xacCreatePolyline(tmpBox,TRUE,TRUE);

		xacPolar(bpt,0.0,oneWidth+GetFrameSize(),bpt);
	}

}

void CpProjectData::DrawCenterLine(AcGePoint3dArray& winBox)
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





