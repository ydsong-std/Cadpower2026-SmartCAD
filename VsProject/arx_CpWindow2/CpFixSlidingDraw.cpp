// KcSweDraw.cpp
//

#include "stdafx.h"			//-- by iknow... 2004.01.28 --//
#include "CpFixSlidingDlg.h"
#include "CpFixSlidingDraw.h"


const int CENTER_EXTEND = 200;

extern "C" 
void WindowFixSlidingElevDraw(void)
{
	//-- by iknow... 2005.7.6 --//
	if (!CheckFunction()) return;

	CpFixSlidingDlg dlg;
	if (dlg.DoModal() == IDOK) {
		CpFixSlidingData dat;
		
		dat.SetIsOpenMark(dlg.GetIsOpenMark());
		dat.SetIsFrameSpace(dlg.GetIsFrameSpace());
		dat.SetFrameSpace(dlg.GetFrameSpace());
		dat.SetFrameSize(dlg.GetFrameSize());		
		dat.SetWinNum(dlg.GetWinNum());
		dat.SetIsOpenWidth(dlg.GetIsOpenWidth());
		dat.SetOpenWidth(dlg.GetOpenWidth());
		dat.SetIsOpenHeight(dlg.GetIsOpenHeight());
		dat.SetOpenHeight(dlg.GetOpenHeight());		
		dat.SetSlidingSize(dlg.GetSlidingSize());		
		dat.SetSlidingHeight(dlg.GetSlidingHeight());		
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


void CpFixSlidingData::Draw()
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

void CpFixSlidingData::DrawWindow(AcGePoint3d bpt)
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
	double prjHeight=GetSlidingHeight()-GetFrameSize()*1.5;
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

void CpFixSlidingData::DrawProjectWindow(AcGePoint3dArray& pbox)
{
	double dist,oneWidth,height;
	AcGePoint3d bpt,mpt,mpt1,mpt2;
	AcGePoint3dArray tmpBox,tmpBox1;

	xacSetEntProp(GetLayer(), GetFrameColor());
	xacCreatePolyline(pbox,TRUE,TRUE);

	dist=xacDistance(pbox[0],pbox[1]);
	height=xacDistance(pbox[1],pbox[2]);
	oneWidth=(dist-GetFrameSize()*(GetWinNum()-1))/GetWinNum();
	
	bpt=pbox[0];

	xacSetEntProp(GetLayer(), GetWinColor());

	xacGetBoxData(bpt,0.0,dist/2.0,height,tmpBox);
	xacGetBoxData(tmpBox[1],0.0,dist/2.0,height,tmpBox1);
	
	xacPolar(tmpBox[1],0.0,GetFrameSize()/2.0,mpt1);
	xacPolar(tmpBox[2],0.0,GetFrameSize()/2.0,mpt2);
	xacCreateLine(mpt1,mpt2,TRUE);

	xacDecreaseBox(tmpBox,GetFrameSize()/2.0);
	xacDecreaseBox(tmpBox1,GetFrameSize()/2.0);
	xacCreatePolyline(tmpBox,TRUE,TRUE);
	xacCreatePolyline(tmpBox1,TRUE,FALSE);
	
	if(GetIsOpenMark()){
		xacMidPoint(tmpBox[1],tmpBox[2],mpt1);
		OpenMarkDraw(mpt1,XDTR(180));

		xacMidPoint(tmpBox1[0],tmpBox1[3],mpt2);
		OpenMarkDraw(mpt2,XDTR(0));
	}
}

void CpFixSlidingData::DrawCenterLine(AcGePoint3dArray& winBox)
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

void CpFixSlidingData::OpenMarkDraw(AcGePoint3d cpt,double ang)							 
{
	AcGePoint3dArray pa;
	AcGePoint3d pt1,pt2,pt3;

	xacPolar(cpt,ang,80,pt1);
	xacDelta(pt1,ang,75,-75,pt2);
	xacDelta(pt1,ang,75,75,pt3);
	
	pa.append(pt1);
	pa.append(pt2);
	pa.append(pt3);

	xacSetEntProp(GetLayer(), GetMarkColor());	
	xacCreatePolyline(pa,TRUE,TRUE);
}





