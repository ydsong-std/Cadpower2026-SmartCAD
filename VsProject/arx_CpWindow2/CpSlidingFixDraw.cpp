// KcSweDraw.cpp
//

#include "stdafx.h"			//-- by iknow... 2004.01.28 --//
#include "CpSlidingFixDlg.h"
#include "CpSlidingFixDraw.h"


const int CENTER_EXTEND = 200;

extern "C" 
void WindowSlidingFixElevDraw(void)
{
	//-- by iknow... 2005.7.6 --//
	if (!CheckFunction()) return;

	CpSlidingFixDlg dlg;
	if (dlg.DoModal() == IDOK) {
		CpSlidingFixData dat;

		dat.SetType(dlg.GetType());
		dat.SetSlidingPos(dlg.GetSlidingPos());
		dat.SetIsOpenMark(dlg.GetIsOpenMark());
		dat.SetIsFrameSpace(dlg.GetIsFrameSpace());
		dat.SetFrameSpace(dlg.GetFrameSpace());
		dat.SetFrameSize(dlg.GetFrameSize());		
		dat.SetIsOpenWidth(dlg.GetIsOpenWidth());
		dat.SetOpenWidth(dlg.GetOpenWidth());
		dat.SetIsOpenHeight(dlg.GetIsOpenHeight());
		dat.SetOpenHeight(dlg.GetOpenHeight());
		dat.SetSlidingSize(dlg.GetSlidingSize());
		dat.SetLeftSize(dlg.GetLeftSize());
		dat.SetRightSize(dlg.GetRightSize());
		dat.SetFixSize(dlg.GetFixSize());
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


void CpSlidingFixData::Draw()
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

void CpSlidingFixData::DrawWindow(AcGePoint3d bpt)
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
	
	xacSetEntProp(GetLayer(), GetFrameColor());
	
	double oneLeftWidth=GetLeftSize()-GetFrameSize()*1.5;
	double oneRightWidth=GetRightSize()-GetFrameSize()*1.5;
	double oneHeight=GetOpenHeight()-GetFrameSize()*2;
	
	AcGePoint3dArray tmpBox;
	AcGePoint3d	lpt,rpt;	

	lpt=winBox[0];
	rpt=winBox[1];


	switch(GetType()){
	case 0:
		xacSetEntProp(GetLayer(), GetFrameColor());	
		if(GetSlidingPos()==0 || GetSlidingPos()==2){
			xacGetBoxData(winBox[0],0.0,oneLeftWidth,oneHeight,tmpBox);			
			xacCreatePolyline(tmpBox,TRUE,TRUE);	
			DrawSlidingWindow(tmpBox,FALSE);
			xacPolar(tmpBox[1],0.0,GetFrameSize(),lpt);
		}
		xacSetEntProp(GetLayer(), GetFrameColor());	
		if(GetSlidingPos()==1 || GetSlidingPos()==2){
			xacGetBoxData(winBox[1],XDTR(180),oneRightWidth,-oneHeight,tmpBox);			
			xacCreatePolyline(tmpBox,TRUE,TRUE);	
			DrawSlidingWindow(tmpBox,FALSE);
			xacPolar(tmpBox[1],XDTR(180),GetFrameSize(),rpt);
		}
		xacGetBoxData(lpt,0.0,xacDistance(lpt,rpt),oneHeight,tmpBox);					
		xacSetEntProp(GetLayer(), GetFrameColor());	
		xacCreatePolyline(tmpBox,TRUE,TRUE);	
		break;
	case 1:
		xacCreatePolyline(winBox,TRUE,TRUE);
		xacSetEntProp(GetLayer(), GetFrameColor());	
		if(GetSlidingPos()==0 || GetSlidingPos()==2){			
			xacGetBoxData(winBox[0],0.0,oneLeftWidth,oneHeight,tmpBox);			
			DrawSlidingWindow(tmpBox,TRUE);
			xacPolar(tmpBox[1],0.0,GetFrameSize(),lpt);

		}
		xacSetEntProp(GetLayer(), GetFrameColor());	
		if(GetSlidingPos()==1 || GetSlidingPos()==2){			
			xacGetBoxData(winBox[1],XDTR(180),oneRightWidth,-oneHeight,tmpBox);			
			DrawSlidingWindow(tmpBox,TRUE);
			xacPolar(tmpBox[1],XDTR(180),GetFrameSize(),rpt);
		}

		break;
	}
}


void CpSlidingFixData::DrawSlidingWindow(AcGePoint3dArray& sbox,BOOL mode)
{
	double ang;
	AcGePoint3dArray pa;
	AcGePoint3d tpt,mpt,pt1,pt2;

	ang=xacAngle(sbox[0],sbox[1]);
	xacPolar(sbox[1],XDTR(90),GetSlidingSize()/2.0,tpt);
	pa.append(tpt);

	xacPolar(sbox[0],ang,GetSlidingSize()/2.0,tpt);
	xacPolar(tpt,XDTR(90),GetSlidingSize()/2.0,tpt);
	pa.append(tpt);

	xacPolar(sbox[3],ang,GetSlidingSize()/2.0,tpt);
	xacPolar(tpt,XDTR(-90),GetSlidingSize()/2.0,tpt);
	pa.append(tpt);

	xacPolar(sbox[2],XDTR(-90),GetSlidingSize()/2.0,tpt);
	pa.append(tpt);
	
	xacSetEntProp(GetLayer(), GetWinColor());	
	xacCreatePolyline(pa,TRUE,mode);

	if(mode){
		xacPolar(sbox[1],ang,GetSlidingSize(),pt1);
		xacPolar(sbox[2],ang,GetSlidingSize(),pt2);
		xacCreateLine(pt1,pt2,TRUE);
	}

	xacMidPoint(pa[0],pa[3],mpt);
	
	if(GetIsOpenMark()){
		OpenMarkDraw(mpt,ang+XDTR(180));
	}

}

void CpSlidingFixData::OpenMarkDraw(AcGePoint3d cpt,double ang)							 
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

void CpSlidingFixData::DrawCenterLine(AcGePoint3dArray& winBox)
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
