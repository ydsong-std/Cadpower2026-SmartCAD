#include "stdafx.h"	//-- by iknow... 2004.01.28 --//
#include "CpDoorSectDlg.h"

extern "C" 
void DoorSectionDraw();

void DoorSectionDraw()
{
	//-- by iknow... 2005.7.6 --//
	if (!CheckFunction()) return;

	CpDoorSectDlg dlg;	

	CAcModuleResourceOverride useThis;	//-- by iknow... 2007.4.19 --//
	if(dlg.DoModal()!=IDOK) return;

	CpDoorSectData doorData;
	dlg.GetDoorInfo(doorData);	

	doorData.Draw();	
}


void CpDoorSectData::Draw()
{
	CpWall wall;
	AcGePoint3d pt,bpt;
	
//-- by iknow... 2004.01.28 --//
	struct resbuf cecolor, celtype, clayer;
	CpOsMode::GetPtr()->initialize();
	xacSetVarInt(_T("CMDECHO"), 0);	
	ads_command(RTSTR,_T("undo"),RTSTR,_T("group"),RTNONE);	
	ads_getvar(_T("CECOLOR"), &cecolor);	
	ads_getvar(_T("CELTYPE"), &celtype);	
	ads_getvar(_T("CLAYER"), &clayer);	
//	xacInit();

	if(m_bWallBreak){		
		if(GetOpenData()){				
			GetFrame();
			if(m_Wall.OpenWall()){
				DrawSectFrame();
				DrawSill();
				DrawDoorType();
			}
		}		
	}
	else{
		if(GetPoint3p(m_OpenPt)){ 
			SetBaseData();		
			GetFrame();
			DrawSectFrame();
			DrawSill();
			DrawDoorType();
			
		}		
	}
//-- by iknow... 2004.01.28 --//
	ads_setvar(_T("CECOLOR"), &cecolor);	
	ads_setvar(_T("CELTYPE"), &celtype);	
	ads_setvar(_T("CLAYER"), &clayer);	
	ads_command(RTSTR,_T("undo"),RTSTR,_T("end"),RTNONE);	
	xacSetVarInt(_T("CMDECHO"), 1);	
	CpOsMode::GetPtr()->restore();
//	xacReset();
}

void CpDoorSectData::SetBaseData()
{
	m_BaseAng = xacAngle(m_OpenPt[0],m_OpenPt[2]);
	m_FrameAng= xacAngle(m_OpenPt[0],m_OpenPt[1]);
	m_Size	  = m_OpenPt[0].distanceTo(m_OpenPt[2]);
}

BOOL CpDoorSectData::GetPoint3p(AcGePoint3dArray& pa)
{
	AcGePoint3d spt,ept,hpt,hpt1;
	double ang,len;

//-- by iknow... 2004.01.28 --//
	CpOsMode::GetPtr()->addMask(CpOsMode::kEnd|CpOsMode::kMid|CpOsMode::kInt|CpOsMode::kPerp);
//	xacSetVarInt("OSMODE",XAC_OS_END + XAC_OS_INT );
	xacSetVarInt(_T("ORTHOMODE"),1);	

	if(xacGetPoint(_T("\n>> 문의 기준점을 선택하세요:"),spt)!=RTNORM) return FALSE;	
	if(xacGetPoint(spt,_T("\n>> 문의 반대편의 점을 선택하세요:"),ept)!=RTNORM) return FALSE;	
	if(xacGetPoint(spt,_T("\n>> 벽체 반대편의 점을 선택하세요:"),hpt)!=RTNORM) return FALSE;	
	
//-- by iknow... 2004.01.28 --//
	CpOsMode::GetPtr()->CpOsMode::GetPtr()->subMask(CpOsMode::kBITALL);
//	xacSetVarInt("OSMODE",XAC_OS_NONE );

	xacSetVarInt(_T("ORTHOMODE"),0);	
	
	ang=xacAngle(spt,ept);
	len=spt.distanceTo(ept);

	xacPolar(hpt,ang,len,hpt1);

	pa.append(spt);
	pa.append(hpt);
	pa.append(ept);
	pa.append(hpt1);

	return TRUE;
}



void CpDoorSectData::GetFrame()
{
	AcGePoint3d tspt,tept;

	GetFrameAlignData(m_OpenPt[0],m_OpenPt[1],tspt,tept);
	if(m_bBottomFrame)	GetOneFrame(tspt,tept,m_BaseAng, m_Frame1,m_nFrameType);
	else				GetOneFrame(tspt,tept,m_BaseAng, m_Frame1,-1);
	

	GetFrameAlignData(m_OpenPt[2],m_OpenPt[3],tspt,tept);
	if(m_bFix){
		GetOneFrame(tspt,tept,m_BaseAng+XDTR(180.0),m_Frame3,-2);
		xacPolar(tspt,m_BaseAng+XDTR(180.0),m_nFixHeight,tspt);
		xacPolar(tept,m_BaseAng+XDTR(180.0),m_nFixHeight,tept);		
	}
	GetOneFrame(tspt,tept,m_BaseAng+XDTR(180.0),m_Frame2,m_nFrameType);
	
}


void CpDoorSectData::GetOneFrame(AcGePoint3d& tspt,AcGePoint3d& tept,double inAng,AcGePoint3dArray& pa,int nFrameType)
{
	AcGePoint3d tpt;
	double len;	
	
	len=tspt.distanceTo(tept);

	pa.append(tspt);
	xacPolar(tspt,inAng,m_nFrameThk,tpt);	

	if(nFrameType==3){		
		pa.append(tpt);
		xacPolar(tpt,m_FrameAng,FRAME_EXT_WID,tpt); pa.append(tpt);
		xacPolar(tpt,m_FrameAng,len-FRAME_EXT_WID*2,tpt); pa.append(tpt);
		xacPolar(tpt,m_FrameAng,FRAME_EXT_WID,tpt); pa.append(tpt);
		//pa.append(tpt);
	}
	else if(nFrameType==-1){ // 문틀 바닥이 없을때		
		xacPolar(tspt,m_FrameAng,FRAME_EXT_WID,tpt); pa.append(tpt);
		xacPolar(tpt,m_FrameAng,len-FRAME_EXT_WID*2,tpt); pa.append(tpt);		

	}
	else if(nFrameType==-2){ // 고정창
		pa.append(tpt);
		xacPolar(tpt,m_FrameAng,len,tpt); pa.append(tpt);	
	}
	else{
		pa.append(tpt);
		xacPolar(tpt,m_FrameAng,FRAME_EXT_WID,tpt); pa.append(tpt);
		xacPolar(tpt,inAng,     FRAME_EXT_THK,tpt); pa.append(tpt);
		switch(nFrameType){
			case 0: xacPolar(tpt,m_FrameAng, len-FRAME_EXT_WID*2,tpt); pa.append(tpt);
				    xacPolar(tpt,inAng+XDTR(180.0),FRAME_EXT_THK,      tpt); pa.append(tpt);
					xacPolar(tpt,m_FrameAng, FRAME_EXT_WID,      tpt); pa.append(tpt);
					break;
			case 1: xacPolar(tpt,m_FrameAng, len-FRAME_EXT_WID*2,tpt); pa.append(tpt);
				    xacPolar(tpt,inAng+XDTR(180.0),FRAME_EXT_THK,      tpt); 
					xacPolar(tpt,m_FrameAng, FRAME_EXT_WID,      tpt); pa.append(tpt);
					break;
			case 2: xacPolar(tpt,m_FrameAng, len-FRAME_EXT_WID,  tpt); pa.append(tpt);
				    break;
		}
	}
	pa.append(tept);
	
}

void CpDoorSectData::GetFrameAlignData(AcGePoint3d& spt,AcGePoint3d& ept,AcGePoint3d& tspt,AcGePoint3d& tept)
{
	double len;
	AcGePoint3d tpt1,tpt2;
	
	len=spt.distanceTo(ept);

	// 0:자동, 1:안쪽, 2:바깥쪽, 3:가운데
	switch(m_nFrameAlign){
		case 0: xacPolar(spt,m_FrameAng+XDTR(180.0),m_nFrameExt,tpt1);
				xacPolar(ept,m_FrameAng,      m_nFrameExt,tpt2);
				tspt=tpt1;
			    tept=tpt2;
				break;
		case 1: xacPolar(spt,m_FrameAng+XDTR(180.0),m_nFrameExt,tpt1);
				xacPolar(tpt1,m_FrameAng,m_nFrameWidth,tpt2);
				tspt=tpt1;
				tept=tpt2;
				break;
		case 2: xacPolar(ept,m_FrameAng,m_nFrameExt,tpt1);
			    xacPolar(tpt1,m_FrameAng+XDTR(180.0),m_nFrameWidth,tpt2);
				tspt=tpt2;
				tept=tpt1;
				break;
		case 3: xacPolar(spt,m_FrameAng,len/2.0,tpt1);
				xacPolar(tpt1,m_FrameAng+XDTR(180.0),m_nFrameWidth/2.0,tpt1);
				xacPolar(tpt1,m_FrameAng,m_nFrameWidth,tpt2);
				tspt=tpt1;
				tept=tpt2;
				break;
	}

}


void CpDoorSectData::DrawSectFrame()
{	
	xacSetEntProp(m_strDoorLayer,m_nFrameColor);

	//바닥 문틀 그리기
//	if(m_bBottomFrame){
		xacCreatePolyline(m_Frame1,TRUE,TRUE);
//	}

	xacCreatePolyline(m_Frame2,TRUE,TRUE);

	if(m_bFix){
		xacCreatePolyline(m_Frame3,TRUE,TRUE);
	}
}
	

void CpDoorSectData::DrawSill()
{
	AcGePoint3d rpt,tpt1,tpt2,tspt,tept;
	double ang;
	
	if(!m_bSill) return;

	ang=xacAngle(m_OpenPt[0],m_OpenPt[2]);

	xacSetEntProp(m_strDoorLayer,m_nSillColor);
	
	tspt=m_Frame2[0];
	tept=m_Frame2[m_Frame2.length()-1];
	
	if(xacInters(tspt,tept,m_OpenPt[0],m_OpenPt[2],1,rpt)!=RTNORM){
		/*
		if(m_bWallBreak){
			xacPolar(m_OpenPt[0],ang,            DEFAULT_FINNISH_THK,tpt1);
			xacPolar(m_OpenPt[2],ang+XDTR(180.0),DEFAULT_FINNISH_THK,tpt2);
			xacCreateLine(tpt1,tpt2,TRUE);
		}
		else 
			xacCreateLine(m_OpenPt[0],m_OpenPt[2],TRUE);
			*/
		xacCreateLine(m_OpenPt[0],m_OpenPt[2],TRUE);
	}

	if(xacInters(tspt,tept,m_OpenPt[1],m_OpenPt[3],1,rpt)!=RTNORM){
		/*
		if(m_bWallBreak){
			xacPolar(m_OpenPt[1],ang,            DEFAULT_FINNISH_THK,tpt1);
			xacPolar(m_OpenPt[3],ang+XDTR(180.0),DEFAULT_FINNISH_THK,tpt2);
			xacCreateLine(tpt1,tpt2,TRUE);
		}
		else 
			xacCreateLine(m_OpenPt[1],m_OpenPt[3],TRUE);
			*/
		xacCreateLine(m_OpenPt[1],m_OpenPt[3],TRUE);
	}
}


void CpDoorSectData::DrawDoorType()
{
	AcGePoint3dArray pa;
	AcGePoint3d bpt1,bpt2;
	AcGePoint3d tcpt,vspt1,vspt2,vspt3,vspt4;
	
	DrawSectLine();
	
	if(m_bFix){
		xacCreateLine(m_Frame2[0],m_Frame3[1],TRUE);
		xacCreateLine(m_Frame2[m_Frame2.length()-1],m_Frame3[2],TRUE);

		xacMidPoint(m_Frame2[0],m_Frame2[m_Frame2.length()-1],tcpt);
		xacPolar(tcpt,m_FrameAng,            SECT_TYPE3_THICK/2.0,vspt1);
		xacPolar(tcpt,m_FrameAng+XDTR(180.0),SECT_TYPE3_THICK/2.0,vspt2);

		xacMidPoint(m_Frame3[1],m_Frame3[2],tcpt);
		xacPolar(tcpt,m_FrameAng,            SECT_TYPE3_THICK/2.0,vspt3);
		xacPolar(tcpt,m_FrameAng+XDTR(180.0),SECT_TYPE3_THICK/2.0,vspt4);

		xacCreateLine(vspt1,vspt3,TRUE);
		xacCreateLine(vspt2,vspt4,TRUE);

	}

	if(m_bBottomFrame){
		pa.append(m_Frame1[1]);
		pa.append(m_Frame1[2]);
	}
	else{
		pa.append(m_Frame1[0]);
		pa.append(m_Frame1[1]);
	}
	pa.append(m_Frame2[2]);
	pa.append(m_Frame2[1]);

	xacSetEntProp(m_strDoorLayer,m_nDoorColor);
	xacCreatePolyline(pa,TRUE,TRUE);

	if(m_bHand){
		xacPolar(pa[0],m_BaseAng,m_nHandPos,bpt1);
		xacPolar(pa[1],m_BaseAng,m_nHandPos,bpt2);

		DrawSectDoorHand(bpt1,m_FrameAng+XDTR(180.0));
		DrawSectDoorHand(bpt2,m_FrameAng);
	}
}

void CpDoorSectData::DrawSectLine()
{
	int sIndex[4]={6,5,4,4},idx;
	
	idx=sIndex[m_nFrameType];

	xacSetEntProp(m_strDoorLayer,m_nFrameColor);

	if(m_bBottomFrame) xacCreateLine(m_Frame1[idx],m_Frame2[idx],TRUE);
	else xacCreateLine(m_Frame1[3],m_Frame2[idx],TRUE);
	
	if(m_nFrameType<2){
		if(m_bBottomFrame) xacCreateLine(m_Frame1[4],m_Frame2[4],TRUE);
		else xacCreateLine(m_Frame1[2],m_Frame2[4],TRUE);
	}
		
}

void CpDoorSectData::DrawSectDoorHand(AcGePoint3d& bpt,double dang)
{
	AcGePoint3dArray pa,pa1;
	AcGePoint3d tpt,tpt1,bspt;

	xacPolar(bpt,m_BaseAng,      45.0,tpt); pa.append(tpt);
	xacPolar(bpt,m_BaseAng+XDTR(180.0),45.0,tpt1);
	xacPolar(tpt,dang,10.0,tpt);
	xacPolar(tpt,m_BaseAng+XDTR(180.0),10.0,tpt); pa.append(tpt);
	xacPolar(tpt,m_BaseAng+XDTR(180.0),70.0,tpt); pa.append(tpt);
	pa.append(tpt1);

	xacCreatePolyline(pa,TRUE);
	

	xacDelta(bpt, dang, 10.0,  15.0,bspt); pa1.append(bspt);
	xacDelta(bspt,dang, 20.0,  10.0,tpt);  pa1.append(tpt);
	xacDelta(tpt, dang, 40.0,   0.0,tpt);  pa1.append(tpt);
	xacDelta(tpt, dang,  0.0, -50.0,tpt);  pa1.append(tpt);
	xacDelta(tpt, dang,-40.0,   0.0,tpt);  pa1.append(tpt);
	xacDelta(tpt, dang,-20.0,  10.0,tpt);  pa1.append(tpt);
	
	xacCreatePolyline(pa1,TRUE);
}


BOOL CpDoorSectData::GetOpenData(BOOL msgOn)
{	
	BOOL status;

	switch(m_nSelect){
		case 0: status=GetSimpleOpenData(msgOn); break;
		case 1: status=GetDetailOpenData(msgOn); break;
	}
	if(status) SetBaseData();

	return status;
}

BOOL CpDoorSectData::GetSimpleOpenData(BOOL msgOn)
{
	AcGePoint3d pt;	
//	double dang;	

//-- by iknow... 2004.01.28 --//
	CpOsMode::GetPtr()->addMask(CpOsMode::kEnd|CpOsMode::kMid|CpOsMode::kInt|CpOsMode::kPerp);
//	xacSetVarInt("OSMODE",XAC_OS_NEA + XAC_OS_INT );	
	
	if(xacGetPoint(_T("\n>> 벽체를 선택하세요:"),pt)!=RTNORM) return FALSE;	

//-- by iknow... 2004.01.28 --//
	CpOsMode::GetPtr()->CpOsMode::GetPtr()->subMask(CpOsMode::kBITALL);
//	xacSetVarInt("OSMODE",XAC_OS_NONE );	

	m_Wall.SetOpenSize((double)m_nSize);
	m_Wall.SetCenter(m_bCenter);
	m_Wall.SetCenLayer(m_strCenLayer);
	m_Wall.SetWallOpenType(m_nWallType);
	m_Wall.SetCapDist(m_nCapDist);

	if(!m_Wall.GetWallInfo(pt)) return FALSE;

	m_OpenPt=m_Wall.GetOpenPt();
	
	return TRUE;
}

BOOL CpDoorSectData::GetDetailOpenData(BOOL msgOn)
{
	AcGePoint3d bspt,bept,pt;

	if(!SelectBaseLine(bspt,bept)) return FALSE;

//-- by iknow... 2004.01.28 --//
	CpOsMode::GetPtr()->addMask(CpOsMode::kEnd|CpOsMode::kMid|CpOsMode::kInt|CpOsMode::kPerp);
//	xacSetVarInt("OSMODE",XAC_OS_NEA + XAC_OS_INT );	
	
	if(xacGetPoint(_T("\n>> 벽체를 선택하세요:"),pt)!=RTNORM) return FALSE;	
	
//-- by iknow... 2004.01.28 --//
	CpOsMode::GetPtr()->CpOsMode::GetPtr()->subMask(CpOsMode::kBITALL);
//	xacSetVarInt("OSMODE",XAC_OS_NONE );	

	m_Wall.SetBaseLineInfo(bspt,bept);
	m_Wall.SetOpenSize((double)m_nSize);
	m_Wall.SetCenter(m_bCenter);
	m_Wall.SetCenLayer(m_strCenLayer);
	m_Wall.SetWallOpenType(m_nWallType);
	m_Wall.SetCapDist(m_nCapDist);
	m_Wall.SetOffset(m_nOffset);

	if(!m_Wall.GetWallInfo(pt)) return FALSE;

	m_OpenPt=m_Wall.GetOpenPt();

	return TRUE;
}

BOOL CpDoorSectData::SelectBaseLine(AcGePoint3d& spt,AcGePoint3d& ept)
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
