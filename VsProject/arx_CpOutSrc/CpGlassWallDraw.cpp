#include "stdafx.h"	//-- by iknow... 2004.01.28 --//
#include "CpGlassWallDlg.h"
#include <math.h>


//-- by iknow... 2004.12.13 --//	refactoring...
//#ifdef ACAD2000
//#include <dbapserv.h>
//#include <migrtion.h>
//#endif

#define streq(s,t) (_tcscmp((s),(t))==0)	

double  gwdFrameOffset=200;
int		gwdFrameNum=2;
int		gwdFrameMode;


extern "C"		//-- by iknow... 2003.07.29 --//
void GlassWallDraw2();


void GlassWallDraw2()
{
	//-- by iknow... 2005.7.6 --//
	if (!CheckFunction()) return;

	CAcModuleResourceOverride thisResource;	//-- by iknow... 2003.10.09 --//
	CpGlassWallDlg dlg;
	
	if(dlg.DoModal()!=IDOK) return;

	CpGlassWallData glass;
	dlg.GetGlassInfo(glass);
	
	glass.GetGrColor();	

	xacInit();
	glass.Draw();	
	xacReset();

}


void CpGlassWallData::GetGrColor()
{
	if(m_nGlassColor==256) 
		m_gGlassColor=GetLayerColor(m_strGlassLayer);
	else
		m_gGlassColor=m_nGlassColor;

	if(m_nFrameColor==256) 
		m_gFrameColor=GetLayerColor(m_strFrameLayer);
	else
		m_gFrameColor=m_nFrameColor;

	if(m_nSillColor==256) 
		m_gSillColor=GetLayerColor(m_strSillLayer);
	else
		m_gSillColor=m_nSillColor;

}

void CpGlassWallData::Draw()
{
	xacSetVarInt(_T("ORTHOMODE"), 1);	

	switch(m_nDrawType){
	case 0: PointMode(); break;
	case 1: SelectMode(); break;
	}
}

void CpGlassWallData::PointMode()
{
	AcGePoint3d bpt,pt;
	AcGePoint3dArray pa;
	AcDbIntArray modeArr;
	AcGeDoubleArray valArr;
	int rc;
	TCHAR kwd[20];	

	xacSetVarInt(_T("OSMODE"),XAC_OS_INT+XAC_OS_END);	
	if(xacGetPoint(_T("\n>> 시작점을 입력하세요:"),bpt)!=RTNORM) return ;		
	pa.append(bpt);	

	for(;;){
		xacSetVarInt(_T("OSMODE"),XAC_OS_INT+XAC_OS_END);	
		rc=xacGetPoint(bpt,_T("\n>> Undo/<다음점을 입력하세요>:"),_T("Undo"),pt,kwd);		
		if(rc==RTNORM){
			if(GetDistInfo()==FALSE) return;
		
			modeArr.append(gwdFrameMode);
			if(gwdFrameMode==0) valArr.append(gwdFrameOffset);
			else valArr.append((double)gwdFrameNum);

			pa.append(pt);	
			ads_redraw(NULL,1);		

			DrawWallLine(pa,modeArr,valArr,0);

			bpt=pt;
		}		
		else if(rc==RTKWORD){
			if(pa.length()>1){
				pa.removeLast();
				modeArr.removeLast();
				valArr.removeLast();

				bpt=pa.last();
				ads_redraw(NULL,1);		
				DrawWallLine(pa,modeArr,valArr,0);
				continue;				
			}			
		}
		else break;		
	}
	ads_redraw(NULL,1);
	DrawWallLine(pa,modeArr,valArr,1);	
	
}

void CpGlassWallData::SelectMode()
{
	AcGePoint3d pt;
	AcDbObjectId eid;
	int nType;

	if(!xacSelectEntity(_T("\n>> 참조객체(Polyline)를 선택하시오:"),eid,pt)) return;	
	xacSetVarInt(_T("OSMODE"),XAC_OS_NONE);	

	nType=xacGetEntityType(eid);
	
	if(nType==XAC_POLYLINE){
		AcGePoint3dArray pa;
		AcDbIntArray modeArr;
		AcGeDoubleArray valArr;

		if(!GetPolyPoints(eid,pa)) return;

		for(int i=1;i<pa.length();i++){
			ads_redraw(NULL,1);
			ads_grdraw(asDblArray(pa[i-1]),asDblArray(pa[i]),2,1);

			if(GetDistInfo()==FALSE) return;
		
			modeArr.append(gwdFrameMode);
			if(gwdFrameMode==0) valArr.append(gwdFrameOffset);
			else valArr.append((double)gwdFrameNum);
		}
		ads_redraw(NULL,1);
		DrawWallLine(pa,modeArr,valArr,1);	
		xacEraseEntity(eid);

	}
	else{
		ads_printf(_T("\n선택한 객체는 Polyline이 아닙니다."));		
	}	
}

BOOL CpGlassWallData::GetPolyPoints(AcDbObjectId eid,AcGePoint3dArray& pa)
{
	AcDbEntity* pEnt1=NULL;	
	AcDbPolyline* pLine1;	
	AcGePoint3d pt,pt1,cpt;
	double bul;				

	if(acdbOpenObject(pEnt1, eid, AcDb::kForRead)!= Acad::eOk)  return FALSE;	
	pLine1=(AcDbPolyline*)pEnt1;
	
	for(int i=0;i<(int)(pLine1->numVerts());i++){				
		pLine1->getPointAt(i,pt);
		pLine1->getPointAt((i+1)%pLine1->numVerts(),pt1);
		
		pLine1->getBulgeAt(i,bul);
		if(bul==0) pa.append(pt);
		else{			
			pEnt1->close();
			ads_printf(_T("\n직선으로 이루어진 폴리라인이어야 합니다."));	
			return FALSE;
		}

	}
	if(pa.first()==pa.last()){
		pa.removeLast();
	}

	pEnt1->close();
	return TRUE;
}


AcDbObjectId CpGlassWallData::AddEntity(AcDbCurve* pCurve,AcDbCurve* pBaseCurve)
{
	//-- by iknow... 2004.03.02 --// 추후 객체 저장시 postToDb 사용 권장...
	AcDbBlockTable *pBlockTable;
	acdbCurDwg()->getBlockTable(pBlockTable,AcDb::kForWrite);

	AcDbBlockTableRecord *pBlockTableRecord;
	pBlockTable->getAt(ACDB_MODEL_SPACE, pBlockTableRecord,AcDb::kForWrite);
	pBlockTable->close();

	AcDbObjectId eId;

	pCurve->setLayer(pBaseCurve->layer());
	pCurve->setColorIndex(pBaseCurve->colorIndex());
	pCurve->setLinetype(pBaseCurve->linetype());

	pBlockTableRecord->appendAcDbEntity(eId, pCurve);
	pBlockTableRecord->close();

	return eId;
}

BOOL CpGlassWallData::GetDistInfo()
{
    TCHAR kw[20],msg[100];	
	int rc,ret;
	double dist;
	int num;

    ads_initget(0, _T("Dist Number"));	
	rc = ads_getkword(_T("\n>> 프레임 간격입력(D)/갯수입력(N): "), kw);	
    if (rc == RTNONE) {
        _tcscpy(kw, _T("Dist"));	
        rc = RTNORM;
    }
    if (rc != RTNORM)  return FALSE;
	
	if (streq(kw, _T("Dist"))) {	
		dist=gwdFrameOffset;
		_stprintf(msg,_T("\n>> 프레임 사이의 간격을 입력하세요<%s>:"),xacStrFtos(dist));		

		ret=ads_getreal(msg,&dist);
		if(ret!=RTNONE && ret!=RTNORM) return FALSE;	

		if(dist>0) gwdFrameOffset=dist;
		gwdFrameMode=0;
	}
	else{
		num=gwdFrameNum;
		_stprintf(msg,_T("\n>> 갯수를 입력하시오<%d>:"),num);			

		ret=ads_getint(msg,&num);
		if(ret!=RTNONE && ret!=RTNORM) return FALSE;	

		if(num>1) gwdFrameNum=num;		
		gwdFrameMode=1;
	}
	return TRUE;
}

void CpGlassWallData::ResetPoint(AcGePoint3d bpt,AcGePoint3d& pt)
{
	double dist,owid,ang;
	int nNum;

	dist=xacDistance(bpt,pt);
	ang=xacAngle(bpt,pt);

	switch(m_nFrameMode){
	case 0: // 간격
		owid=m_nFrameThick+m_nFrameOffset;
		nNum=(int)(dist/owid);	
		xacPolar(bpt,ang,nNum*owid,pt);
		break;
	case 1: // 갯수 
		break;
	}

}

void CpGlassWallData::DrawWallLine(AcGePoint3dArray pa,AcDbIntArray modeArr,AcGeDoubleArray valArr,int mode)
{
	AcGePoint3dArray bpa,lpa,rpa;
	AcGePoint3d bpt,mspt,mept,flpt1,frpt1,flpt2,frpt2;
	AcGeDoubleArray angArr;
	int vNum;
	double dang;
	BOOL bFrame=FALSE;
	
	xacSetVarInt(_T("OSMODE"),XAC_OS_NONE);	

	switch(m_nDrawPos){
	case 0: GetOffsetPoint(pa,m_nFrameWidth/2.0,bpa); break;
	case 1: bpa=pa; break;
	case 2: GetOffsetPoint(pa,-m_nFrameWidth/2.0,bpa); break;
	}
	
	GetAngleArr(bpa,angArr);
	GetOffsetPoint(bpa, m_nFrameWidth/2.0,lpa);
	GetOffsetPoint(bpa,-m_nFrameWidth/2.0,rpa);

	DrawOutGlassLine(lpa,rpa,mode);

	vNum=bpa.length();

	for(int i=0;i<vNum-1;i++){
		dang=xacAngle(bpa[i],bpa[i+1]);
		
		if(i==0){
			DrawFrameBox(bpa[i],dang,mode,mspt);			
		}
		else {
			GetBasePoint(lpa[i],lpa[i+1],rpa[i],rpa[i+1],angArr[i],dang,bpt);			
			
			xacPolar(bpt,dang+XDTR(90),m_nFrameWidth/2.0,flpt1);
			xacPolar(bpt,dang-XDTR(90),m_nFrameWidth/2.0,frpt1);
			
			if(bFrame){
				DrawFrameBox(flpt2,lpa[i],flpt1,frpt1,rpa[i],frpt2,mode);
				bFrame=FALSE;
			}
			
			mspt=bpt;
		}
		

		if(i==vNum-2){
			DrawFrameBox(bpa.last(),dang+XDTR(180),mode,mept);		
		}
		else{
			GetBasePoint(lpa[i+1],lpa[i],rpa[i+1],rpa[i],angArr[i+1],dang+XDTR(180),bpt);			
			
			xacPolar(bpt,dang+XDTR(90),m_nFrameWidth/2.0,flpt2);
			xacPolar(bpt,dang-XDTR(90),m_nFrameWidth/2.0,frpt2);

			bFrame=TRUE;

			//DrawFrameLine(bpt,dang+XDTR(180),mode);
			mept=bpt;
		}

		DrawOneWall(mspt,mept,modeArr[i],valArr[i],mode);

	}

}

//dist>0: 왼쪽, dist<0:오른쪽
void CpGlassWallData::GetOffsetPoint(AcGePoint3dArray pa,double dist,AcGePoint3dArray& rpa)
{
	int i;
	double dang,oang;
	AcGePoint3dArray tpa;
	AcGePoint3d pt1,pt2,rpt;

	if(pa.length()<2) return;
	
	for(i=1;i<pa.length();i++){
		dang=xacAngle(pa[i-1],pa[i]);
		
		if(dist>0) oang=dang+XDTR(90);
		else       oang=dang-XDTR(90);
		
		xacPolar(pa[i-1],oang,fabs(dist),pt1);
		xacPolar(pa[i],  oang,fabs(dist),pt2);
		
	
		tpa.append(pt1);
		tpa.append(pt2);
	}

	if(pa.length()==2){
		rpa=tpa;
	}
	else{		
		rpa.append(tpa.first());
		for(i=1;i<tpa.length()/2;i++){
			if(xacInters(tpa[(i-1)*2],tpa[(i-1)*2+1],tpa[i*2],tpa[i*2+1],0,rpt)==RTNORM){
				rpa.append(rpt);				
			}			
		}
		rpa.append(tpa.last());		
	}
}

void CpGlassWallData::GetAngleArr(AcGePoint3dArray pa,AcGeDoubleArray& angArr)
{
	double pang,cang;

	pang=0.0;
	for(int i=0;i<pa.length()-1;i++){
		cang=xacAngle(pa[i],pa[i+1]);
		angArr.append(cang-pang);
		pang=cang;
	}
	angArr.append(pang);
}



void CpGlassWallData::DrawOneWall(AcGePoint3d bspt,AcGePoint3d bept,int distMode,double val,int mode)
{	
	AcGePoint3d bsp,bep,tpt;
	double dist,dang,dsum,offset;

	dang=xacAngle(bspt,bept);
	dist=xacDistance(bspt,bept);


	if(distMode==0) offset=val;
	else		    offset=(dist-m_nFrameThick*((int)val-1))/(int)val;		
	
	dsum=0.0;	
	
	bsp=bspt;
	
	for(;;){		
		xacPolar(bsp,dang,offset,bep);

		dsum+=(offset+m_nFrameThick);		
		if((dsum+m_nFrameThick*3)>=dist) break;
		DrawSillLine(bsp,bep,dang,mode);
		DrawInGlassLine(bsp,bep,dang,mode);
		DrawFrameBox(bep,dang,mode,bsp);		
	}
	if(xacDistance(bsp,bept)>0.0001){
		DrawSillLine(bsp,bept,dang,mode);
		DrawInGlassLine(bsp,bept,dang,mode);
	}
}

void CpGlassWallData::DrawFrameBox(AcGePoint3d bpt,double dang,int mode,AcGePoint3d& mrpt)
{
	AcGePoint3dArray pa;
	AcGePoint3d pt1,pt2,pt3,pt4;

	xacPolar(bpt,dang-XDTR(90),m_nFrameWidth/2,pt1);
	xacPolar(bpt,dang+XDTR(90),m_nFrameWidth/2,pt4);

	xacPolar(pt1,dang,m_nFrameThick,pt2);
	xacPolar(pt4,dang,m_nFrameThick,pt3);	

	xacPolar(bpt,dang,m_nFrameThick,mrpt);

	pa.append(pt1);
	pa.append(pt2);
	pa.append(pt3);
	pa.append(pt4);

	xacSetEntProp(m_strFrameLayer,m_nFrameColor);
	
	if(mode==1){		
		xacCreatePolyline(pa,TRUE,TRUE);
		if(m_nFrameType==1){ //목재
			xacCreateLine(pt1,pt3,TRUE);
		}
	}
	else{		
		xacGrLine(pa[0],pa[1],m_gFrameColor);
		xacGrLine(pa[1],pa[2],m_gFrameColor);
		xacGrLine(pa[2],pa[3],m_gFrameColor);
		xacGrLine(pa[3],pa[0],m_gFrameColor);		
		
		if(m_nFrameType==1){ //목재
			xacGrLine(pa[0],pa[2],m_gFrameColor);
		}
	}
}

void CpGlassWallData::DrawFrameBox(AcGePoint3d pt1,AcGePoint3d pt2,AcGePoint3d pt3,
	AcGePoint3d pt4,AcGePoint3d pt5,AcGePoint3d pt6,int mode)
{
	AcGePoint3dArray pa;

	pa.append(pt1);
	pa.append(pt2);
	pa.append(pt3);
	pa.append(pt4);
	pa.append(pt5);
	pa.append(pt6);

	xacSetEntProp(m_strFrameLayer,m_nFrameColor);
	DrawOnePolyline(pa,m_gFrameColor,TRUE,mode);

	if(m_nFrameType==1){ //목재
		if(mode==1){
			xacCreateLine(pt2,pt5,TRUE);
		}
		else{
			xacGrLine(pt2,pt5,m_gFrameColor);
		}
	}


}

void CpGlassWallData::DrawFrameLine(AcGePoint3d bpt,double dang,int mode)
{
	AcGePoint3d pt1,pt2;

	xacPolar(bpt,dang+XDTR(90),m_nFrameWidth/2.0,pt1);
	xacPolar(bpt,dang-XDTR(90),m_nFrameWidth/2.0,pt2);

	if(mode==1) xacCreateLine(pt1,pt2,TRUE);
	else xacGrLine(pt1,pt2,m_gFrameColor);
}

void CpGlassWallData::DrawOutGlassLine(AcGePoint3dArray lpa,AcGePoint3dArray rpa,int mode)
{
	BOOL bLeft,bRight;

	if(m_nType==0){
		if(m_nWinAlign==0){ //왼쪽
			bLeft=TRUE;
			bRight=FALSE;
		}
		else if(m_nWinAlign==1){ //중앙
			bLeft=FALSE;
			bRight=FALSE;
		}
		else{
			bLeft=FALSE;
			bRight=TRUE;
		}	
	}
	else if(m_nType==2){
		bLeft=TRUE;
		bRight=TRUE;
	}
	else{
		bLeft=FALSE;
		bRight=FALSE;
	}

	xacSetEntProp(m_strGlassLayer,m_nGlassColor);
	if(bLeft){
		if(m_nDetail==0){ //단순			
			DrawOnePolyline(lpa,m_gGlassColor,FALSE,mode);		
		}
		else{			
			AcGePoint3dArray tpa;
			GetOffsetPoint(lpa, m_nPanThick,tpa);

			DrawOnePolyline(lpa,m_gGlassColor,FALSE,mode);		
			DrawOnePolyline(tpa,m_gGlassColor,FALSE,mode);		
		}
	}
	if(bRight){
		if(m_nDetail==0){ //단순			
			DrawOnePolyline(rpa,m_gGlassColor,FALSE,mode);		
		}
		else{			
			AcGePoint3dArray tpa;
			GetOffsetPoint(rpa, -m_nPanThick,tpa);

			DrawOnePolyline(rpa,m_gGlassColor,FALSE,mode);		
			DrawOnePolyline(tpa,m_gGlassColor,FALSE,mode);		
		}
	}
}

void CpGlassWallData::DrawOnePolyline(AcGePoint3dArray pa,int gColor,BOOL closed,int mode)
{
	if(mode==1){
		xacCreatePolyline(pa,TRUE,closed);
	}
	else{
		for(int i=0;i<pa.length()-1;i++){
			xacGrLine(pa[i],pa[i+1],gColor);
		}
		if(closed){
			xacGrLine(pa[0],pa.last(),gColor);
		}
	}
}

void CpGlassWallData::DrawInGlassLine(AcGePoint3d bsp,AcGePoint3d bep,double dang,int mode)
{
	AcGePoint3d spt1,spt2,ept1,ept2;

	xacSetEntProp(m_strGlassLayer,m_nGlassColor);
	if(m_nType==1 || (m_nType==0 && m_nWinAlign==1)){  // 강화유리벽
		if(m_nDetail==0){ //단순
			if(mode==1) xacCreateLine(bsp,bep,TRUE);
			else xacGrLine(bsp,bep,m_gGlassColor);
		}
		else{ //상세
			xacPolar(bsp,dang+XDTR(90),m_nPanThick/2.0,spt1);
			xacPolar(bsp,dang-XDTR(90),m_nPanThick/2.0,spt2);

			xacPolar(bep,dang+XDTR(90),m_nPanThick/2.0,ept1);
			xacPolar(bep,dang-XDTR(90),m_nPanThick/2.0,ept2);

			if(mode==1){
				xacCreateLine(spt1,ept1,TRUE);
				xacCreateLine(spt2,ept2,TRUE);
			}
			else{
				xacGrLine(spt1,ept1,m_gGlassColor);
				xacGrLine(spt2,ept2,m_gGlassColor);
			}
		}
	}
}

void CpGlassWallData::DrawSillLine(AcGePoint3d bsp,AcGePoint3d bep,double dang,int mode)
{
	AcGePoint3d spt1,spt2,ept1,ept2;
	BOOL bLeft,bRight;

	if(!m_bSill) return;

	xacPolar(bsp,dang+XDTR(90),m_nFrameWidth/2.0,spt1);
	xacPolar(bsp,dang-XDTR(90),m_nFrameWidth/2.0,spt2);

	xacPolar(bep,dang+XDTR(90),m_nFrameWidth/2.0,ept1);
	xacPolar(bep,dang-XDTR(90),m_nFrameWidth/2.0,ept2);
	
	switch(m_nType){
	case 0: //커튼월
		if(m_nWinAlign==0){ //왼쪽
			bLeft=FALSE;
			bRight=TRUE;
		}
		else if(m_nWinAlign==1){ //중앙
			bLeft=TRUE;
			bRight=TRUE;
		}
		else{
			bLeft=TRUE;
			bRight=FALSE;
		}	
		
		break;
	case 1: //강화유리벽
		bLeft=TRUE;
		bRight=TRUE;
		break;
	default:
		bLeft=FALSE;
		bRight=FALSE;
		break;
	}
	xacSetEntProp(m_strSillLayer,m_nSillColor);
	if(mode==1){
		if(bLeft)  xacCreateLine(spt1,ept1,TRUE);
		if(bRight) xacCreateLine(spt2,ept2,TRUE);
	}
	else{
		if(bLeft)  xacGrLine(spt1,ept1,m_gSillColor);
		if(bRight) xacGrLine(spt2,ept2,m_gSillColor);
	}

}


void CpGlassWallData::GetBasePoint(AcGePoint3d lspt,AcGePoint3d lept,AcGePoint3d rspt,AcGePoint3d rept,
	 double iang,double dang,AcGePoint3d& rpt)
{
	AcGePoint3d tpt;

	xacPerPoint(lspt,lept,rspt,tpt);
	if(xacInLine(lspt,lept,tpt)){
		xacMidPoint(rspt,tpt,rpt);
		if(fabs(cos(iang))>0.0001){
			xacPolar(rpt,dang,m_nFrameThick,rpt);
		}
		return;
	}
	xacPerPoint(rspt,rept,lspt,tpt);
	xacMidPoint(lspt,tpt,rpt);
	if(fabs(cos(iang))>0.0001){
		xacPolar(rpt,dang,m_nFrameThick,rpt);
	}

}


int CpGlassWallData::GetLayerColor(CString& strLayer)
{
	AcDbLayerTable *pLayerTable;
	AcDbLayerTableRecord *pLayerTableRecord;
	AcDbObjectId layerObjId;   
	
	acdbCurDwg()->getLayerTable(pLayerTable,AcDb::kForRead);
	
	pLayerTable->getAt((LPCTSTR)strLayer, pLayerTableRecord,AcDb::kForRead,Adesk::kFalse);

	AcCmColor col=pLayerTableRecord->color();
	
	pLayerTableRecord->close();
	pLayerTable->close();	
	
    return col.colorIndex();
}





