// KcSweDraw.cpp
//

#include "stdafx.h"			//-- by iknow... 2004.01.28 --//
#include <math.h>
#include "CpSectDlg.h"
#include "CpSectDraw.h"
#include "CpWall.h"
//#include "CpOsmode.h"


extern "C" 
void WindowSectionDraw(void)
{
	//-- by iknow... 2005.7.6 --//
	if (!CheckFunction()) return;

	CpSectDlg dlg;	

	if(dlg.DoModal() != IDOK) return;
	
	CpSectWindowData winData;
	dlg.GetWindowInfo(winData);	

	winData.Draw();	

	
}

void CpSectWindowData::Draw()
{
	CpWall wall;
	AcGePoint3d pt,bpt;
	
//-- by iknow... 2004.02.09 --// 사용자 요구사항으로 osnap, ortho 등을 일괄 초기화 처리에서 제외.
//	xacInit();
	struct resbuf cecolor, celtype, clayer;
	CpOsMode::GetPtr()->initialize();
	xacSetVarInt(_T("CMDECHO"), 0);  
	ads_command(RTSTR,_T("undo"),RTSTR,_T("group"),RTNONE);  
	ads_getvar(_T("CECOLOR"), &cecolor);  
	ads_getvar(_T("CELTYPE"), &celtype);  
	ads_getvar(_T("CLAYER"), &clayer); 
//

	if(m_bWallBreak){
		if(GetOneSize()){ 	
			if(GetOpenData()){				
				GetFrame();
				if(m_Wall.OpenWall()){
					DrawSectFrame();
					DrawSill();
					DrawWindowType();
				}
			}
		}
	}
	else{
		if(GetPoint3p(m_OpenPt)){ 
			SetBaseData();
			if(GetOneSize()){ 			
				GetFrame();
				DrawSectFrame();
				DrawSill();
				DrawWindowType();
			}
		}		
	}	
//-- by iknow... 2004.02.09 --// 사용자 요구사항으로 osnap, ortho 등을 일괄 초기화 처리에서 제외.
//	xacReset();
	ads_setvar(_T("CECOLOR"), &cecolor);  
	ads_setvar(_T("CELTYPE"), &celtype);  
	ads_setvar(_T("CLAYER"), &clayer);  
	ads_command(RTSTR,_T("undo"),RTSTR,_T("end"),RTNONE);  
	xacSetVarInt(_T("CMDECHO"), 1);  
	CpOsMode::GetPtr()->restore();
//
}

void CpSectWindowData::SetBaseData()
{
	m_BaseAng = xacAngle(m_OpenPt[0],m_OpenPt[2]);
	m_FrameAng= xacAngle(m_OpenPt[0],m_OpenPt[1]);
	m_Size	  = m_OpenPt[0].distanceTo(m_OpenPt[2]);
}

BOOL CpSectWindowData::GetPoint3p(AcGePoint3dArray& pa)
{
	AcGePoint3d spt,ept,hpt,hpt1;
	double ang,len;
	
//-- by iknow... 2004.02.09 --//
//	xacSetVarInt("OSMODE",XAC_OS_END + XAC_OS_INT );
	CpOsMode::GetPtr()->addMask(CpOsMode::kEnd|CpOsMode::kMid|CpOsMode::kInt|CpOsMode::kPerp);
//
	xacSetVarInt(_T("ORTHOMODE"),1);  

	if(xacGetPoint(_T("\n>> 창문의 기준점을 선택하세요:"),spt)!=RTNORM) return FALSE;  
	if(xacGetPoint(spt,_T("\n>> 창문의 반대편의 점을 선택하세요:"),ept)!=RTNORM) return FALSE;  
	if(xacGetPoint(spt,_T("\n>> 벽체 반대편의 점을 선택하세요:"),hpt)!=RTNORM) return FALSE;  

//-- by iknow... 2004.02.09 --//
//	xacSetVarInt("OSMODE",XAC_OS_NONE );
	CpOsMode::GetPtr()->subMask(CpOsMode::kBITALL);
//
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

BOOL CpSectWindowData::GetOneSize()
{
	int size,num,ret;
	TCHAR msg[100];	  
	
	m_Size=m_nSize;
	switch(m_nType){
		case 2:
		case 3: num=3;
				m_nWinNum=3;
				_stprintf(msg,_T("\n>> 창문의 갯수를 입력하시오<%d>:"),num);  			

				ret=ads_getint(msg,&num);
				if(ret!=RTNONE && ret!=RTNORM) return FALSE;	

				if(num>1) m_nWinNum=num;
				break;
		case 5:
		case 4: size=(int)(m_Size/3.0);
				m_HalfSize=m_Size/3.0;
				
				_stprintf(msg,_T("\n>> 열릴 창문의 크기를 입력하시오<%d>:"),size);	  

				ret=ads_getint(msg,&size);
				if(ret!=RTNONE && ret!=RTNORM) return FALSE;	

				if(size>0) m_HalfSize=(double)size;
				break;
		
		default: m_HalfSize=m_Size/3.0;
			    break;

	}
	return TRUE;
}


void CpSectWindowData::GetFrame()
{
	CalFrameWidth();
	
	GetOneFrame(m_OpenPt[0],m_OpenPt[1],m_BaseAng,			  m_Frame1);
	GetOneFrame(m_OpenPt[2],m_OpenPt[3],m_BaseAng+XDTR(180.0),m_Frame2);
}

void CpSectWindowData::CalFrameWidth()
{
	switch(m_nType){
		case 1 :
		case 3 : m_nFrameWidth=m_nFrameWidth1+m_nFrameWidth2; break;
		default: if(m_nFrameType==0) m_nFrameWidth=m_nFrameWidth1;
			     else                m_nFrameWidth=m_nFrameWidth2;
				 break;
	}
}

void CpSectWindowData::GetOneFrame(AcGePoint3d& spt,AcGePoint3d& ept,double inAng,AcGePoint3dArray& pa)
{
	AcGePoint3d tpt,tspt,tept,tpt1,tpt2;
	double len;
	
	GetFrameAlignData(spt,ept,tspt,tept);
	len=tspt.distanceTo(tept);
	
	xacPolar(tspt,inAng,m_nFrameThk,tpt1);
	xacPolar(tept,inAng,m_nFrameThk,tpt2);

	pa.append(tspt);
	pa.append(tpt1);
	pa.append(tpt2);
	pa.append(tept);
}

void CpSectWindowData::GetFrameAlignData(AcGePoint3d& spt,AcGePoint3d& ept,AcGePoint3d& tspt,AcGePoint3d& tept)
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


void CpSectWindowData::DrawSectFrame()
{	
	xacSetEntProp(m_strWindowLayer,m_nFrameColor);
	
	xacCreatePolyline(m_Frame1,TRUE,TRUE);
	xacCreatePolyline(m_Frame2,TRUE,TRUE);
	xacCreateLine(m_Frame1[1],m_Frame2[1],TRUE);

	if(m_nType!=3) xacCreateLine(m_Frame1[2],m_Frame2[2],TRUE);

	if(m_nType==1 || m_nType==3){
		DrawFrameLine(m_Frame1,m_FrameSpt);
		DrawFrameLine(m_Frame2,m_FrameEpt);
	}
}

void CpSectWindowData::DrawFrameLine(AcGePoint3dArray& frame,AcGePoint3d& pt)
{
	AcGePoint3d spt,ept;

	xacPolar(frame[0],m_FrameAng,m_nFrameWidth1,spt);
	xacPolar(frame[1],m_FrameAng,m_nFrameWidth1,ept);
	xacCreateLine(spt,ept,TRUE);
	pt=spt;
}
	

void CpSectWindowData::DrawSill()
{
	AcGePoint3d rpt,tpt1,tpt2;
	double ang;
	
	if(!m_bSill) return;

	ang=xacAngle(m_OpenPt[0],m_OpenPt[2]);

	xacSetEntProp(m_strWindowLayer,m_nSillColor);

	if(xacInters(m_Frame1[1],m_Frame1[2],m_OpenPt[0],m_OpenPt[2],1,rpt)!=RTNORM){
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

	if(xacInters(m_Frame1[1],m_Frame1[2],m_OpenPt[1],m_OpenPt[3],1,rpt)!=RTNORM){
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

void CpSectWindowData::DrawWindowType()
{
	int i,dir;
	double len,width,thick,wang,dang;
	AcGePoint3d spt,ept,tspt,tept,tcpt,vspt1,vspt2,vept1,vept2,bspt;	

	wang=xacAngle(m_Frame1[1],m_Frame2[1]);
	dang=xacAngle(m_Frame1[1],m_Frame1[2]);

	GetSectWindowData(width,thick);
	
	if(m_nType==1 || m_nType==3){
		xacPerPoint(m_Frame1[1],m_Frame1[2],m_FrameSpt,spt);
		xacPerPoint(m_Frame2[1],m_Frame2[2],m_FrameEpt,ept);
	}

	xacSetEntProp(m_strWindowLayer,m_nWindowColor);
	switch(m_nType){
		case 0: DrawSectOnePart(m_Frame1[1],m_Frame1[2],m_Frame2[1],m_Frame2[2],width,thick);
			    break;
		case 1: DrawSectOnePart(m_Frame1[1],spt,m_Frame2[1],ept,SECT_WOOD_WIDTH, SECT_WOOD_THICK);
			    DrawSectOnePart(spt,m_Frame1[2],ept,m_Frame2[2],SECT_STEEL_WIDTH,SECT_STEEL_THICK);
				break;
		case 2: if(m_nWinNum<2) return;
				len=(m_Frame1[1].distanceTo(m_Frame2[1])-width*(m_nWinNum-1))/m_nWinNum;
				tspt=m_Frame1[1];
				tept=m_Frame1[2];
				xacMidPoint(tspt,tept,tcpt);
				xacPolar(tcpt,dang,            SECT_TYPE3_THICK/2.0,vspt1);
				xacPolar(tcpt,dang+XDTR(180.0),SECT_TYPE3_THICK/2.0,vspt2);

				for(i=0;i<m_nWinNum;i++){
					xacPolar(tspt,wang,len,tspt);
					xacPolar(tept,wang,len,tept);
					xacPolar(vspt1,wang,len,vept1);	
					xacPolar(vspt2,wang,len,vept2);	
					
					if(i<m_nWinNum-1){ 
						xacCreateLine(tspt,tept,TRUE);
					}
					
					xacCreateLine(vspt1,vept1,TRUE);
					xacCreateLine(vspt2,vept2,TRUE);					
					
					xacPolar(tspt,wang,width,tspt);
					xacPolar(tept,wang,width,tept);

					if(i<m_nWinNum-1){ 
						xacCreateLine(tspt,tept,TRUE);
					}
					
					xacMidPoint(tspt,tept,tcpt);
					xacPolar(tcpt,dang,            SECT_TYPE3_THICK/2.0,vspt1);
					xacPolar(tcpt,dang+XDTR(180.0),SECT_TYPE3_THICK/2.0,vspt2);
				}
				break;
		case 3: xacCreateLine(spt,ept,TRUE);

				xacPolar(spt,dang+XDTR(180.0),SECT_TYPE4_THICK,tspt);
				xacPolar(ept,dang+XDTR(180.0),SECT_TYPE4_THICK,tept);
				
				xacCreateLine(tspt,tept,TRUE);

				if(m_nWinNum<2) return;
				len=(m_Frame1[1].distanceTo(m_Frame2[1]))/m_nWinNum;
				tspt=spt;

				for(i=0;i<m_nWinNum-1;i++){
					xacPolar(tspt,wang,len,tspt);
					DrawWinBox(tspt,dang+XDTR(180.0));
				}
				break;
		case 4: xacMidPoint(m_Frame1[1],m_Frame1[2],tcpt);
				xacPolar(tcpt,dang,            SECT_TYPE3_THICK/2.0,vspt1);
				xacPolar(tcpt,dang+XDTR(180.0),SECT_TYPE3_THICK/2.0,vspt2);

				xacPolar(m_Frame1[1],wang,m_HalfSize,tspt);
				xacPolar(m_Frame1[2],wang,m_HalfSize,tept);
				
				xacCreateLine(tspt,tept,TRUE);

				bspt=tept;

				xacPerPoint(tspt,tept,vspt1,vept1);
				xacPerPoint(tspt,tept,vspt2,vept2);
				
				xacCreateLine(vspt1,vept1,TRUE);
				xacCreateLine(vspt2,vept2,TRUE);
				
				xacPolar(tspt,wang,m_nFrameThk,tspt);
				xacPolar(tept,wang,m_nFrameThk,tept);

				xacCreateLine(tspt,tept,TRUE);

				xacMidPoint(m_Frame2[1],m_Frame2[2],tcpt);
				xacPolar(tcpt,dang,            SECT_TYPE3_THICK/2.0,vspt1);
				xacPolar(tcpt,dang+XDTR(180.0),SECT_TYPE3_THICK/2.0,vspt2);
				
				xacPerPoint(tspt,tept,vspt1,vept1);
				xacPerPoint(tspt,tept,vspt2,vept2);
		
				xacCreateLine(vspt1,vept1,TRUE);
				xacCreateLine(vspt2,vept2,TRUE);				
				
				if(xacCheckSide(m_OpenPt[0],m_OpenPt[1],m_OpenPt[2])==XAC_RIGHT_SIDE) dir=-1;
				else dir=1;

				DrawOpenWindow(bspt,m_Frame1[2],SECT_TYPE4_THICK,XDTR(dir*45.0));
				break;
		case 5: xacMidPoint(m_Frame1[1],m_Frame1[2],tcpt);
				xacPolar(tcpt,dang,            SECT_TYPE3_THICK/2.0,vspt1);
				xacPolar(tcpt,dang+XDTR(180.0),SECT_TYPE3_THICK/2.0,vspt2);

				xacPolar(m_Frame1[1],wang,m_HalfSize,tspt);
				xacPolar(m_Frame1[2],wang,m_HalfSize,tept);
				
				xacCreateLine(tspt,tept,TRUE);

				bspt=tept;

				xacPerPoint(tspt,tept,vspt1,vept1);
				xacPerPoint(tspt,tept,vspt2,vept2);
				
				DrawSectOnePart(tspt,tept,m_Frame1[1],m_Frame1[2],width,thick);
								
				xacPolar(tspt,wang,m_nFrameThk,tspt);
				xacPolar(tept,wang,m_nFrameThk,tept);

				xacCreateLine(tspt,tept,TRUE);

				xacMidPoint(m_Frame2[1],m_Frame2[2],tcpt);
				xacPolar(tcpt,dang,            SECT_TYPE3_THICK/2.0,vspt1);
				xacPolar(tcpt,dang+XDTR(180.0),SECT_TYPE3_THICK/2.0,vspt2);
				
				xacPerPoint(tspt,tept,vspt1,vept1);
				xacPerPoint(tspt,tept,vspt2,vept2);
		
				xacCreateLine(vspt1,vept1,TRUE);
				xacCreateLine(vspt2,vept2,TRUE);				
				
				break;

		default: break;

	}
}

void CpSectWindowData::GetSectWindowData(double& width, double& thick)
{
	if(m_nFrameType==0){ // WOOD
		width=SECT_WOOD_WIDTH;
		thick=SECT_WOOD_THICK;
	}
	else{ // STEEL
		width=SECT_STEEL_WIDTH;
		thick=SECT_STEEL_THICK;
	}
}

void CpSectWindowData::DrawSectOnePart(AcGePoint3d& spt1,AcGePoint3d& ept1,AcGePoint3d& spt2,AcGePoint3d& ept2,
							   double width,double thick)
{
	AcGePoint3d cpt1,cpt2,tpt1,tpt2;
	double dang;

	dang=xacAngle(spt1,ept1);

	xacMidPoint(spt1,ept1,cpt1);
	xacMidPoint(spt2,ept2,cpt2);
	DrawOneWindow(cpt1,cpt2,dang,width,thick);
	
	xacPolar(cpt1,dang+XDTR(180.0),thick,tpt1);
	xacPolar(cpt2,dang+XDTR(180.0),thick,tpt2);
	xacCreateLine(tpt1,tpt2,TRUE);
}

void CpSectWindowData::DrawOneWindow(AcGePoint3d& spt,AcGePoint3d& ept,double dang,double width,double thick)
{
	AcGePoint3dArray pa;
	AcGePoint3d tspt,tept,lspt,lept,tcpt1,tcpt2;
	double ang;

	ang=xacAngle(spt,ept);
	
	xacPolar(spt,dang,thick,tspt); 
	xacPolar(ept,dang,thick,tept); 

	pa.append(tept);
	pa.append(tspt);
	pa.append(spt);
	pa.append(ept);
	
	xacCreatePolyline(pa,TRUE,TRUE);

	xacMidPoint(spt,tspt,tcpt1);
	xacMidPoint(ept,tept,tcpt2);
	
	xacPolar(spt, ang,width,lspt);
	xacPolar(tspt,ang,width,lept);
	
	xacCreateLine(lspt,lept,TRUE);
		
	xacPolar(ept, ang+XDTR(180.0),width,lspt);
	xacPolar(tept,ang+XDTR(180.0),width,lept);
		
	xacCreateLine(lspt,lept,TRUE);

	xacPolar(tcpt1,ang,      width,tcpt1);
	xacPolar(tcpt2,ang+XDTR(180.0),width,tcpt2);
	
	if(m_bDetail) xacCreateLine(tcpt1,tcpt2,TRUE);
	
}

void CpSectWindowData::DrawWinBox(AcGePoint3d& spt,double dang)
{
	AcGePoint3d ept,tspt1,tspt2,tept1,tept2;	
	AcGePoint3dArray pa;
	double ang;


	xacPolar(spt,dang,SECT_TYPE4_THICK,ept);	
	
	ang=xacAngle(spt,ept);
	xacPolar(spt,ang+XDTR(90.0),SECT_TYPE4_LINE_THICK/2.0,tspt1); pa.append(tspt1);
	xacPolar(spt,ang-XDTR(90.0),SECT_TYPE4_LINE_THICK/2.0,tspt2); pa.append(tspt2);
	xacPolar(ept,ang-XDTR(90.0),SECT_TYPE4_LINE_THICK/2.0,tept2); pa.append(tept2);
	xacPolar(ept,ang+XDTR(90.0),SECT_TYPE4_LINE_THICK/2.0,tept1); pa.append(tept1);

	HatchBox(pa);

	xacPolar(ept,dang+XDTR(90.0),m_nFrameThk/2.0,tspt1);
	xacPolar(ept,dang-XDTR(90.0),m_nFrameThk/2.0,tspt2);

	xacPerPoint(m_Frame1[1],m_Frame2[1],tspt1,tept1);
	xacPerPoint(m_Frame1[1],m_Frame2[1],tspt2,tept2);
	
	
	xacCreateLine(tspt1,tept1,TRUE);
	xacCreateLine(tspt2,tept2,TRUE);
	
}

void CpSectWindowData::HatchBox(AcGePoint3dArray pa)
{
	AcDbObjectId newId;
	ads_name last;	
	
	ads_command(RTSTR,_T("HATCH"),RTSTR,_T("SOLID"),RTSTR,_T(""),RTSTR,_T("N"),  
		        RTPOINT,asDblArray(pa[0]),
				RTPOINT,asDblArray(pa[1]),
				RTPOINT,asDblArray(pa[2]),
				RTPOINT,asDblArray(pa[3]),
				RTSTR,_T("C"),  
				RTSTR,_T(""),  
				RTNONE);		        

	ads_entlast(last);
	acdbGetObjectId(newId, last);
	
	xacChangeEntProp(newId,m_strWindowLayer,m_nWindowColor);	
}

void CpSectWindowData::DrawOpenWindow(AcGePoint3d& spt,AcGePoint3d& ept,double thick,double openAng)
{
	AcGePoint3d tpt;
	AcGePoint3dArray pa;
	double dang,fang,len;
	int flag;	
	
	dang=xacAngle(spt,ept);
	len=spt.distanceTo(ept);
	
	if(openAng>=0) flag=1;
	else flag=-1;

	fang=dang-flag*(XDTR(90.0)-fabs(openAng));

	pa.append(spt);
	xacPolar(spt,fang,        thick,tpt); pa.append(tpt);
	xacPolar(tpt,dang+openAng,len,tpt);   pa.append(tpt);
	xacPolar(tpt,fang+XDTR(180.0),  thick,tpt); pa.append(tpt);

	CString strEnvPath,strLinetypeFile;
	
	xacLoadLineType(_T("HIDDEN"));  
	xacSetLinetype(_T("HIDDEN"));  
	
	xacCreatePolyline(pa,TRUE,TRUE);

	xacPolar(spt,dang+openAng/2.0,len,tpt);	
	xacCreateArc(ept,tpt,pa[3],TRUE);

	xacSetLinetype(_T("Bylayer"));  
}

BOOL CpSectWindowData::GetOpenData(BOOL msgOn)
{	
	BOOL status;

	switch(m_nSelect){
		case 0: status=GetSimpleOpenData(msgOn); break;
		case 1: status=GetDetailOpenData(msgOn); break;
	}
	if(status) SetBaseData();

	return status;
}

BOOL CpSectWindowData::GetSimpleOpenData(BOOL msgOn)
{
	AcGePoint3d pt;	
//	double dang;	

//-- by iknow... 2004.02.09 --//
//	xacSetVarInt("OSMODE",XAC_OS_NEA + XAC_OS_INT );	
	CpOsMode::GetPtr()->addMask(CpOsMode::kEnd|CpOsMode::kMid|CpOsMode::kInt|CpOsMode::kPerp);
//
	
	if(xacGetPoint(_T("\n>> 벽체를 선택하세요:"),pt)!=RTNORM) return FALSE;  

//-- by iknow... 2004.02.09 --//	
//	xacSetVarInt("OSMODE",XAC_OS_NONE );
	CpOsMode::GetPtr()->subMask(CpOsMode::kBITALL);
//

	m_Wall.SetOpenSize((double)m_nSize);
	m_Wall.SetCenter(m_bCenter);
	m_Wall.SetCenLayer(m_strCenLayer);
	m_Wall.SetWallOpenType(m_nWallType);
	m_Wall.SetCapDist(m_nCapDist);

	if(!m_Wall.GetWallInfo(pt)) return FALSE;

	m_OpenPt=m_Wall.GetOpenPt();
	
	return TRUE;
}

BOOL CpSectWindowData::GetDetailOpenData(BOOL msgOn)
{
	AcGePoint3d bspt,bept,pt;

	if(!SelectBaseLine(bspt,bept)) return FALSE;

//-- by iknow... 2004.02.09 --//
	CpOsMode::GetPtr()->addMask(CpOsMode::kEnd|CpOsMode::kMid|CpOsMode::kInt|CpOsMode::kPerp);
//	xacSetVarInt("OSMODE",XAC_OS_NEA + XAC_OS_INT );	
//
	
	if(xacGetPoint(_T("\n>> 벽체를 선택하세요:"),pt)!=RTNORM) return FALSE;  
	
//-- by iknow... 2004.02.09 --//	
//	xacSetVarInt("OSMODE",XAC_OS_NONE );
	CpOsMode::GetPtr()->subMask(CpOsMode::kBITALL);
//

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

BOOL CpSectWindowData::SelectBaseLine(AcGePoint3d& spt,AcGePoint3d& ept)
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
