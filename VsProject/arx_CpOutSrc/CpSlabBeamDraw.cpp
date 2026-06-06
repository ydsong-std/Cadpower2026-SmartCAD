// KcSlbDraw.cpp
//

#include "stdafx.h"	//-- by iknow... 2004.01.28 --//
#include "CpSlabBeamDlg.h"
#include "CpSlabBeamDraw.h"
#include <math.h>

const int SLB_HORZ_MODE = 0;
const int SLB_VERT_MODE = 1;
const int SLB_LEFT_DIR = 0;
const int SLB_RIGHT_DIR = 1;

extern "C" // added by lado
void SlabBeamDraw();
void SlabBeamDraw()
{
	//-- by iknow... 2005.7.6 --//
	if (!CheckFunction()) return;

	CAcModuleResourceOverride thisResource;	//-- by iknow... 2003.10.09 --//
	CpSlabBeamDlg dlg;
	if(dlg.DoModal()!=IDOK) return;

	CpSlabBeamData dat;
	
	dat.SetSlabThick(dlg.GetSlabThick());
	dat.SetSlabPos(dlg.GetSlabPos());
	dat.SetOBeamThick(dlg.GetOBeamThick());
	dat.SetOBeamHeight(dlg.GetOBeamHeight());
	dat.SetOBeamOffset(dlg.GetOBeamOffset());
	dat.SetIsCBeam(dlg.GetIsCBeam());
	dat.SetCBeamThick(dlg.GetCBeamThick());
	dat.SetCBeamHeight(dlg.GetCBeamHeight());
	dat.SetCBeamOffset(dlg.GetCBeamOffset());
	dat.SetIBeamThick(dlg.GetIBeamThick());
	dat.SetIBeamHeight(dlg.GetIBeamHeight());
	dat.SetIBeamOffset(dlg.GetIBeamOffset());
	dat.SetLayer(dlg.GetLayer());
	dat.SetColor(dlg.GetColor());

	dat.Draw();

}

void CpSlabBeamData::Draw()
{
	AcDbObjectIdArray slabArr,beamArr;
	AcGePoint3d spt,ept,bspt,bept;

	if(!GetEntList(_T("\n>> 슬라브가 위치할 중심선들을 선택하세요:"),slabArr)) return;	
	if(!GetEntList(_T("\n>> 슬라브와 교차되는 중심선들을 선택하세요(2개이상):"),beamArr)) return;	
	
	if(beamArr.length()<2){
		ads_printf(_T("\n슬라브와 교차되는 중심선의 갯수는 2개 이상이어야 합니다."));	
		return;
	}

	xacInit();
	xacSetVarInt(_T("OSMODE"),XAC_OS_NONE);	

	for(int i=0;i<slabArr.length();i++){
		AcDbEntity* pEnt=NULL;
		AcGePoint3dArray ptArr;

		if(acdbOpenObject(pEnt, slabArr.at(i), AcDb::kForRead)!= Acad::eOk)  break;
		if(pEnt==NULL) break;

		AcDbLine* pLine=(AcDbLine*)pEnt;

		spt=pLine->startPoint();
		ept=pLine->endPoint();		
		pEnt->close();

		GetBasePt(spt,ept,bspt,bept);	
		GetIntersPoint(spt,ept,beamArr,ptArr);		

		if(ptArr.length()<2){
			ads_printf(_T("\n그리기에 부적합한 경우입니다."));	
			break;
		}

		SortPoints(ptArr,bspt);
		DrawOneSlab(ptArr,bspt,bept);
	}
	xacReset();
}

BOOL CpSlabBeamData::GetEntList(const TCHAR* msg,AcDbObjectIdArray& eidArr)	
{
	ads_name ename;
	ads_name  ss;
	long  i = 0L;

	ads_printf(msg);	
	if(ads_ssget(NULL, NULL, NULL, NULL, ss) != RTNORM) return FALSE;

	while(ads_ssname(ss, i, ename) == RTNORM){
		AcDbObjectId  objId;
		if(acdbGetObjectId (objId, ename)!=Acad::eOk){
			ads_ssfree(ss);
			return FALSE;    
		}
		if(xacGetEntityType(objId)==XAC_LINE){
			eidArr.append(objId);
		}
  		i++;
	}
	ads_ssfree(ss);
	return TRUE;
}

void CpSlabBeamData::GetBasePt(AcGePoint3d spt,AcGePoint3d ept,AcGePoint3d& bspt,AcGePoint3d& bept)
{
	if(fabs(spt.x-ept.x)<0.00001){ //수직선
		if(spt.y<ept.y){
			bspt=spt;
			bept=ept;
		}
		else{
			bspt=ept;
			bept=spt;
		}
	}	
	else{
		if(spt.x<ept.x){
			bspt=spt;
			bept=ept;
		}
		else{
			bspt=ept;
			bept=spt;
		}
	}

}

void CpSlabBeamData::GetIntersPoint(AcGePoint3d spt,AcGePoint3d ept,AcDbObjectIdArray beamArr,AcGePoint3dArray& ptArr)
{
	AcGePoint3d tspt,tept,rpt;

	for(int i=0;i<beamArr.length();i++){
		AcDbEntity* pEnt=NULL;		

		if(acdbOpenObject(pEnt, beamArr.at(i), AcDb::kForRead)!= Acad::eOk)  return ;
		if(pEnt==NULL) return;

		AcDbLine* pLine=(AcDbLine*)pEnt;

		tspt=pLine->startPoint();
		tept=pLine->endPoint();	
		pEnt->close();

		if(xacInters(spt,ept,tspt,tept,1,rpt)==RTNORM){
			ptArr.append(rpt);
		}
	}
}

void CpSlabBeamData::SortPoints(AcGePoint3dArray& ptArr,AcGePoint3d bspt)
{
	int i,j;
	double dis1,dis2;

	for(i=0;i<ptArr.length()-1;i++){
		for(j=ptArr.length()-1;j>i;--j){
			dis1=bspt.distanceTo(ptArr[j]);
			dis2=bspt.distanceTo(ptArr[j-1]);
			
			if(dis2>dis1){
				ptArr.swap(j,j-1);					
			}			
		}
	}
}

void CpSlabBeamData::DrawOneSlab(AcGePoint3dArray ptArr,AcGePoint3d bspt,AcGePoint3d bept)
{
	AcGePoint3d sspt1,sspt2,sept1,sept2,tpt;
	AcGePoint3dArray pa;
	double hh,dang;

	dang=xacAngle(bspt,bept);
	
	xacPolar(ptArr[0],			     dang+XDTR(90),GetSlabPos(),sspt1);
	xacPolar(ptArr[ptArr.length()-1],dang+XDTR(90),GetSlabPos(),sept1);
	

	xacPolar(sspt1,dang+XDTR(180),GetOBeamOffset(),sspt1);
	xacPolar(sept1,dang,          GetIBeamOffset(),sept1);

	GetOneBeamPos(sspt1,dang-XDTR(90),dang,GetOBeamHeight(),GetOBeamThick(),GetOBeamHeight()-GetSlabThick(),FALSE,pa);
	if(GetIsCBeam() && ptArr.length()>2 ){
		for(int i=1;i<ptArr.length()-1;i++){
			xacDelta(ptArr[i],dang+XDTR(180),GetCBeamOffset(),GetSlabThick()-GetSlabPos(),tpt);

			hh=GetCBeamHeight()-GetSlabThick();
			GetOneBeamPos(tpt,dang-XDTR(90),dang,hh,GetCBeamThick(),hh,FALSE,pa);

		}
	}
	GetOneBeamPos(sept1,dang-XDTR(90),dang+XDTR(180),GetOBeamHeight(),GetOBeamThick(),GetOBeamHeight()-GetSlabThick(),TRUE,pa);

	xacSetEntProp(GetLayer(),GetColor());
	xacCreatePolyline(pa,TRUE,TRUE);	

}

void CpSlabBeamData::GetOneBeamPos(AcGePoint3d bpt,double dang,double sang,double h1,double wid,double h2,BOOL bRev,AcGePoint3dArray& pa)
{
	AcGePoint3d tpt1,tpt2,tpt3;
	
	xacPolar(bpt,dang,h1,tpt1);  
	xacPolar(tpt1,sang,wid,tpt2); 	
	xacPolar(tpt2,dang+XDTR(180),h2,tpt3); 
	
	if(bRev){
		pa.append(tpt3);
		pa.append(tpt2);
		pa.append(tpt1);
		pa.append(bpt);
	}
	else{
		pa.append(bpt);
		pa.append(tpt1);
		pa.append(tpt2);
		pa.append(tpt3);
	}
}
