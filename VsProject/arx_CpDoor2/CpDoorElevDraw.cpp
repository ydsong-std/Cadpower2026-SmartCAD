#include "stdafx.h"	//-- by iknow... 2004.01.28 --//
#include "CpDoorElevDlg.h"

#define	DOD_THICK			45.0
#define	DOD_XDIST			110.0
#define	DOD_YDIST			150.0
#define	DOD_OFFSET			100.0
#define	DOD_HINGE_OFFSET1	300.0
#define	DOD_HINGE_OFFSET2	250.0
#define DOD_HINGE_WIDTH		100.0
#define	DOD_HINGE_THICK		10.0

extern "C" 
void DoorElevDraw();
void DrawMain(CpDoorElevDlg& dlg,AcGePoint3d bpt);
void dodCreateBox(AcGePoint3d bpt,double width,double height,BOOL mode);
void DrawOpenLine(AcGePoint3d bpt1,AcGePoint3d bpt2,AcGePoint3d bpt3,AcGePoint3d bpt4,int nType,int nDir,int nHandle);
void DrawDashLine(AcGePoint3d spt,AcGePoint3d ept);
void DrawLoopLine(AcGePoint3d bpt,double ang,double width,double height);




void DoorElevDraw()
{
	//-- by iknow... 2005.7.6 --//
	if (!CheckFunction()) return;

	CAcModuleResourceOverride useThis;	//-- by iknow... 2007.4.19 --//

	CpDoorElevDlg dlg;	
	
	if(dlg.DoModal()!=IDOK) return;
	
	CpDoorElevData door;
	dlg.GetDoorInfo(door);
	door.Draw();		
}


void CpDoorElevData::Draw()
{
	AcGePoint3d bpt,tbpt;

//-- by iknow... 2004.02.09 --//	사용자 요구사항으로 osnap, ortho 등을 일괄 초기화 처리에서 제외.
	struct resbuf cecolor, celtype, clayer;
	CpOsMode::GetPtr()->initialize();
	CpOsMode::GetPtr()->addMask(CpOsMode::kEnd|CpOsMode::kMid|CpOsMode::kInt|CpOsMode::kPerp);
	xacSetVarInt(_T("CMDECHO"), 0);	
	ads_command(RTSTR,_T("undo"),RTSTR,_T("group"),RTNONE);	
	ads_getvar(_T("CECOLOR"), &cecolor);	
	ads_getvar(_T("CELTYPE"), &celtype);	
	ads_getvar(_T("CLAYER"), &clayer);	

	if(xacGetPoint(_T("\n>> 기준점을 입력하세요:"),bpt)==RTNORM){	
		xacDelta(bpt,0.0,m_dXpos,m_dYpos,tbpt);
		DrawMain(tbpt);
	}

	ads_setvar(_T("CECOLOR"), &cecolor);	
	ads_setvar(_T("CELTYPE"), &celtype);	
	ads_setvar(_T("CLAYER"), &clayer);	
	ads_command(RTSTR,_T("undo"),RTSTR,_T("end"),RTNONE);	
	xacSetVarInt(_T("CMDECHO"), 1);	
	CpOsMode::GetPtr()->restore();
//

//	xacSetVarInt("OSMODE",XAC_OS_END+XAC_OS_INT); // end+int
//	if(xacGetPoint("\n>> 기준점을 입력하세요:",bpt)==RTNORM){
//		xacInit();		
//		xacDelta(bpt,0.0,m_dXpos,m_dYpos,tbpt);
//		DrawMain(tbpt);
//		xacReset();
//	}
}

void CpDoorElevData::DrawMain(AcGePoint3d bpt)
{
	AcGePoint3dArray dbox;
	AcGePoint3d tpt,tspt1,tspt2,tept1,tept2;
	double tWidth,tHeight;
	
	xacSetVarInt(_T("OSMODE"),XAC_OS_NONE);	

	xacSetEntProp(m_strDodLayer,m_nDodColor);


	if(m_nType<3){// 0,1,2번 문일경우
		if(m_bFixUpper || m_bFixLeft || m_bFixRight){

			tWidth=m_dWidth;
			tHeight=m_dHeight;

			if(m_bFixLeft) tWidth+=m_dFixWidth;
			if(m_bFixRight) tWidth+=m_dFixWidth;
			if(m_bFixUpper) tHeight+=m_dFixHeight;

			xacGetBoxData(bpt,0.0,tWidth,tHeight,dbox);
			xacCreatePolyline(dbox,TRUE,TRUE);

			if(m_bBottomDraw){ // 문틀을 그릴경우
				xacDecreaseBox(dbox,DOD_THICK);				
			}
			else{
				xacPolar(bpt,0.0,DOD_THICK,tpt);
				xacGetBoxData(tpt,0.0,m_dWidth-DOD_THICK*2,m_dHeight-DOD_THICK,dbox);
			}
			xacCreatePolyline(dbox,TRUE,TRUE);

			if(m_bFixUpper){
				xacPolar(dbox[3],XDTR(-90),m_dFixHeight-DOD_THICK,tspt1);
				xacPolar(tspt1,XDTR(-90),DOD_THICK,tspt2);

				xacPolar(dbox[2],XDTR(-90),m_dFixHeight-DOD_THICK,tept1);
				xacPolar(tept1,XDTR(-90),DOD_THICK,tept2);

				xacCreateLine(tspt1,tept1,TRUE);
				xacCreateLine(tspt2,tept2,TRUE);
					
				xacCreatePolyline(dbox,TRUE,TRUE);
				
				dbox[3]=tspt2;
				dbox[2]=tept2;
			}
			if(m_bFixLeft){
				xacPolar(dbox[0],0.0,m_dFixWidth-DOD_THICK,tspt1);
				xacPolar(tspt1,0.0,DOD_THICK,tspt2);

				xacPolar(dbox[3],0.0,m_dFixWidth-DOD_THICK,tept1);
				xacPolar(tept1,0.0,DOD_THICK,tept2);

				xacCreateLine(tspt1,tept1,TRUE);
				xacCreateLine(tspt2,tept2,TRUE);
					
				xacCreatePolyline(dbox,TRUE,TRUE);
				
				dbox[0]=tspt2;
				dbox[3]=tept2;
			}
			if(m_bFixRight){
				xacPolar(dbox[1],XDTR(180),m_dFixWidth-DOD_THICK,tspt1);
				xacPolar(tspt1,XDTR(180),DOD_THICK,tspt2);

				xacPolar(dbox[2],XDTR(180),m_dFixWidth-DOD_THICK,tept1);
				xacPolar(tept1,XDTR(180),DOD_THICK,tept2);

				xacCreateLine(tspt1,tept1,TRUE);
				xacCreateLine(tspt2,tept2,TRUE);
					
				xacCreatePolyline(dbox,TRUE,TRUE);
				
				dbox[1]=tspt2;
				dbox[2]=tept2;
			}

			DrawDoorBody(dbox);
			

		}
		else{ // 고정창이 없는 경우
			xacGetBoxData(bpt,0.0,m_dWidth,m_dHeight,dbox);
			xacCreatePolyline(dbox,TRUE,TRUE);

			if(m_bBottomDraw){ // 문틀을 그릴경우
				xacDecreaseBox(dbox,DOD_THICK);				
			}
			else{
				xacPolar(bpt,0.0,DOD_THICK,tpt);
				xacGetBoxData(tpt,0.0,m_dWidth-DOD_THICK*2,m_dHeight-DOD_THICK,dbox);
			}
			xacCreatePolyline(dbox,TRUE,TRUE);
			DrawDoorBody(dbox);
		}
	}
	else{ // 3,4,5,6,7번 문일경우
		if(m_nType==7) m_bFixUpper=FALSE;

		if(m_bFixUpper){ // 상부 고정창이 있는경우
			xacGetBoxData(bpt,0.0,m_dWidth,m_dHeight+m_dFixHeight,dbox);
			xacCreatePolyline(dbox,TRUE,TRUE);

			if(m_bBottomDraw){ // 문틀을 그릴경우
				xacDecreaseBox(dbox,DOD_THICK);				
			}
			else{
				xacPolar(bpt,0.0,DOD_THICK,tpt);
				xacGetBoxData(tpt,0.0,m_dWidth-DOD_THICK*2,m_dHeight+m_dFixHeight-DOD_THICK,dbox);
			}

			xacPolar(dbox[3],XDTR(-90),m_dFixHeight-DOD_THICK,tspt1);
			xacPolar(tspt1,XDTR(-90),DOD_THICK,tspt2);

			xacPolar(dbox[2],XDTR(-90),m_dFixHeight-DOD_THICK,tept1);
			xacPolar(tept1,XDTR(-90),DOD_THICK,tept2);

			xacCreateLine(tspt1,tept1,TRUE);
			xacCreateLine(tspt2,tept2,TRUE);
				
			xacCreatePolyline(dbox,TRUE,TRUE);

			dbox[3]=tspt2;
			dbox[2]=tept2;

			DrawDoorBody(dbox);
		}
		else{			
			xacGetBoxData(bpt,0.0,m_dWidth,m_dHeight,dbox);
			xacCreatePolyline(dbox,TRUE,TRUE);

			if(m_bBottomDraw){ // 문틀을 그릴경우
				xacDecreaseBox(dbox,DOD_THICK);				
			}
			else{
				xacPolar(bpt,0.0,DOD_THICK,tpt);
				xacGetBoxData(tpt,0.0,m_dWidth-DOD_THICK*2,m_dHeight-DOD_THICK,dbox);
			}
			xacCreatePolyline(dbox,TRUE,TRUE);
			DrawDoorBody(dbox);
		}
	}
}

void CpDoorElevData::DrawDoorBody(AcGePoint3dArray bbox)
{
	AcGePoint3dArray dbox;
	AcGePoint3d mspt,mept,tbpt;
	double inWidth,inHeight,tWidth,tHeight;

	inWidth=xacDistance(bbox[0],bbox[1]);
	inHeight=xacDistance(bbox[1],bbox[2]);

	if(m_nType==1 || m_nType==2){
		xacMidPoint(bbox[0],bbox[1],mspt);
		xacMidPoint(bbox[2],bbox[3],mept);		
		xacCreateLine(mspt,mept,TRUE);
	}
	
	if(m_nType<7){
		DrawOpenLine(bbox[0],bbox[1],bbox[2],bbox[3],m_nType,m_nDir,m_nHandle);
	}

	if(m_nType==2 || m_nType==5 || m_nType==6){
		xacDelta(bbox[0],0.0,DOD_XDIST,DOD_YDIST,tbpt);
		tWidth=inWidth-DOD_XDIST*2;
		tHeight=inHeight-DOD_YDIST*2;

		CreateBox(tbpt,tWidth,tHeight,TRUE);
		if(m_nType==5){
			DrawLoopLine(tbpt,XDTR(90),tWidth,tHeight);
		}
	}
	if(m_nType==3){
		tWidth=inWidth-DOD_XDIST*2;
		tHeight=750;
		xacDelta(bbox[3],0.0,DOD_XDIST,-1*(DOD_YDIST+tHeight),tbpt);		

		CreateBox(tbpt,tWidth,tHeight,TRUE);
	}
	if(m_nType==4){
		tWidth=inWidth-DOD_XDIST*2;
		tHeight=350;
		xacDelta(bbox[0],0.0,DOD_XDIST,DOD_YDIST,tbpt);		
		CreateBox(tbpt,tWidth,tHeight,TRUE);

		DrawLoopLine(tbpt,XDTR(90),tWidth,tHeight);
	}
	if(m_nType==7){		
		xacGetBoxData(bbox[0],0.0,inWidth/2+DOD_THICK/2,inHeight,dbox);
		xacDecreaseBox(dbox,DOD_THICK);	

		AcGePoint3dArray pa;

		pa.append(dbox[1]);
		pa.append(dbox[0]);
		pa.append(dbox[3]);
		pa.append(dbox[2]);	

		xacCreatePolyline(pa,TRUE,FALSE);
		
		xacPolar(bbox[1],XDTR(180),inWidth/2+DOD_THICK/2,tbpt);
		xacGetBoxData(tbpt,0.0,inWidth/2+DOD_THICK/2,inHeight,dbox);
		xacCreateLine(dbox[0],dbox[3],TRUE);
		xacDecreaseBox(dbox,DOD_THICK);	
		xacCreatePolyline(dbox,TRUE,TRUE);
	}
}

void CpDoorElevData::DrawOpenLine(AcGePoint3d bpt1,AcGePoint3d bpt2,AcGePoint3d bpt3,AcGePoint3d bpt4,int nType,int nDir,int nHandle)
{
	AcGePoint3d mpt1,mpt2,mpt3,mpt4,tpt,cpt;
	CString strBlockName,strBlockName1;

	xacMidPoint(bpt1,bpt2,mpt1);
	xacMidPoint(bpt2,bpt3,mpt2);
	xacMidPoint(bpt3,bpt4,mpt3);
	xacMidPoint(bpt1,bpt4,mpt4);
	
	strBlockName.Format(_T("%s\\handle%d.dwg"),acpxDataLocation(8)+_T("\\Symb"),nHandle+1);	
	if(nHandle==2){
		strBlockName1.Format(_T("%s\\handle%dr.dwg"),acpxDataLocation(8)+_T("\\Symb"),nHandle+1);	
	}

	if(nType==1 || nType==2){
		DrawDashLine(mpt1,mpt2);
		DrawDashLine(mpt2,mpt3);
		DrawDashLine(mpt3,mpt4);
		DrawDashLine(mpt4,mpt1);

		xacMidPoint(mpt1,mpt3,cpt);
		xacPolar(cpt,0.0,DOD_THICK*2,tpt);
		xacInsertBlock(strBlockName,tpt,1,1,0.0,FALSE,TRUE);

		xacPolar(cpt,XPI,DOD_THICK*2,tpt);
		if(nHandle==2) xacInsertBlock(strBlockName1,tpt,1,1,0.0,FALSE,TRUE);
		else xacInsertBlock(strBlockName,tpt,1,1,XPI,FALSE,TRUE);

		if(m_bHinge){
			DrawHinge(bpt2,bpt3,1);
			DrawHinge(bpt1,bpt4,0);
		}
	}
	else{
		if(nDir==0){ //왼쪽
			DrawDashLine(bpt1,mpt2);
			DrawDashLine(bpt4,mpt2);

			xacMidPoint(bpt1,bpt4,cpt);
			xacPolar(cpt,0.0,DOD_THICK*2,tpt);
			xacInsertBlock(strBlockName,tpt,1,1,0.0,FALSE,TRUE);
			if(m_bHinge) DrawHinge(bpt2,bpt3,1);
		}
		else{ //오른쪽
			DrawDashLine(bpt2,mpt4);
			DrawDashLine(bpt3,mpt4);

			xacMidPoint(bpt2,bpt3,cpt);
			xacPolar(cpt,XPI,DOD_THICK*2,tpt);

			if(nHandle==2) xacInsertBlock(strBlockName1,tpt,1,1,0.0,FALSE,TRUE);
			else xacInsertBlock(strBlockName,tpt,1,1,XPI,FALSE,TRUE);
			if(m_bHinge) DrawHinge(bpt1,bpt4,0);	
		}
	}
}

void CpDoorElevData::CreateBox(AcGePoint3d bpt,double width,double height,BOOL mode)
{
	AcGePoint3dArray pa;
	AcGePoint3d tpt1,tpt2,tpt3;
	
	xacPolar(bpt,XDTR(90),height,tpt1);  
	xacPolar(bpt,0.0,width,tpt3);        
	xacPolar(tpt3,XDTR(90),height,tpt2); 

	pa.append(bpt);
	pa.append(tpt1);
	pa.append(tpt2);
	pa.append(tpt3);	

	xacCreatePolyline(pa,TRUE,mode);
}

void CpDoorElevData::DrawDashLine(AcGePoint3d spt,AcGePoint3d ept) 
{
	double ang,dotLen=0.2,spcLen=1.0;
	AcGePoint3d mpt,pt1,pt2,pt3,pt4;
	double ltscale;

	ltscale=xacGetVarDouble(_T("LTSCALE"));	

	ang=xacAngle(spt,ept);
	xacMidPoint(spt,ept,mpt);
	
	xacPolar(mpt,ang+XPI,(spcLen+dotLen/2.0)*ltscale,pt1);
	xacPolar(mpt,ang+XPI,dotLen*0.5*ltscale,pt2);
	xacPolar(mpt,ang,	 dotLen*0.5*ltscale,pt3);
	xacPolar(mpt,ang,    (spcLen+dotLen/2.0)*ltscale,pt4);

	xacCreateLine(spt,pt1,TRUE);
	xacCreateLine(pt2,pt3,TRUE);
	xacCreateLine(pt4,ept,TRUE);
}

void CpDoorElevData::DrawLoopLine(AcGePoint3d bpt,double ang,double width,double height)
{
	AcGePoint3d bspt,bept,tspt,tept;
	double hsum;

	hsum=0.0;
	bspt=bpt;
	xacPolar(bspt,0.0,width,bept);
	
	for(;;){
		hsum+=DOD_OFFSET;
		if(hsum>height) break;
		xacPolar(bspt,ang,hsum,tspt);
		xacPolar(bept,ang,hsum,tept);
		xacCreateLine(tspt,tept,TRUE);
	}
}

//nSide: 0-왼쪽,1-오른쪽
void CpDoorElevData::DrawHinge(AcGePoint3d spt,AcGePoint3d ept,int nSide)
{
	AcGePoint3dArray pa;
	AcGePoint3d cpt;

	xacPolar(spt,XDTR(90),DOD_HINGE_OFFSET1-DOD_HINGE_WIDTH/2,cpt);
	
	if(nSide==0) xacGetBoxData(cpt,0.0,DOD_HINGE_THICK,DOD_HINGE_WIDTH,pa);
	else xacGetBoxData(cpt,XDTR(180),DOD_HINGE_THICK,-DOD_HINGE_WIDTH,pa);
	
	xacCreatePolyline(pa,TRUE,FALSE);

	xacPolar(ept,XDTR(-90),DOD_HINGE_OFFSET2+DOD_HINGE_WIDTH/2,cpt);

	if(nSide==0) xacGetBoxData(cpt,0.0,DOD_HINGE_THICK,DOD_HINGE_WIDTH,pa);
	else xacGetBoxData(cpt,XDTR(180),DOD_HINGE_THICK,-DOD_HINGE_WIDTH,pa);

	xacCreatePolyline(pa,TRUE,FALSE);


	if(m_nHingeMode==1){
		xacPolar(cpt,XDTR(-90),DOD_HINGE_OFFSET1,cpt);

		if(nSide==0) xacGetBoxData(cpt,0.0,DOD_HINGE_THICK,DOD_HINGE_WIDTH,pa);
		else xacGetBoxData(cpt,XDTR(180),DOD_HINGE_THICK,-DOD_HINGE_WIDTH,pa);

		xacCreatePolyline(pa,TRUE,FALSE);
	}
}
