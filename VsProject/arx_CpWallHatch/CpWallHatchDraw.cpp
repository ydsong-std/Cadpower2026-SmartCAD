#include "stdafx.h"		//-- by iknow... 2004.01.28 --//
#include <math.h>
#include "CpWallHatchDraw.h"
#include "CpWallHatchDlg.h"
#include "rxmfcapi.h"
#include <dbregion.h>


//-- by iknow... 2004.12.13 --//	refactoring...
//#ifdef ACAD2000
//#include <dbapserv.h>
//#include <migrtion.h>
//#endif


#define streq(s,t) (_tcscmp((s),(t))==0) 
#define Point2d(pt) AcGePoint2d(pt.x,pt.y)

void WallHatchDraw2();
void test();
void test1();


void WallHatchDraw2()
{
//	test1();
//	return;

	ads_printf(_T("\n>>벽 해치 그리기2"));

	CpWallHatchDlg dlg;

	CAcModuleResourceOverride useThis;	//-- by iknow... 2007.4.19 --//
	if(dlg.DoModal()!=IDOK) return;

	CpWallHatchData whd;
	dlg.GetWallHatchInfo(whd);

	xacInit();
	whd.Draw();
	xacReset();	
}

void test()
{	
	return ;
}

void test1()
{
	AcGePoint3d pt;
	AcDbObjectId eid;
	
	AcDbCurve* pCurve;

	if(xacSelectEntity(_T("\nselect:"),eid,pt)!=TRUE) return; 
	if(acdbOpenObject(pCurve, eid, AcDb::kForRead)!= Acad::eOk)  return;	


	AcDbVoidPtrArray curves;
    pCurve->getOffsetCurves(-100, curves);
	pCurve->close();


	AcDbEntity* pEnt1=(AcDbEntity*)curves[0];

	AcDbBlockTable *pBlockTable;
    AcDbBlockTableRecord *pSpaceRecord;

    acdbHostApplicationServices()->workingDatabase()
        ->getSymbolTable(pBlockTable, AcDb::kForRead);

    pBlockTable->getAt(ACDB_MODEL_SPACE, pSpaceRecord,
        AcDb::kForWrite);

    pBlockTable->close();

	AcDbObjectId objId;
    pSpaceRecord->appendAcDbEntity(objId, pEnt1);

    pEnt1->close();
    pSpaceRecord->close();

}

void CpWallHatchData::Draw()
{
	AcGePoint3d bpt,pt;
	AcGePoint3dArray pa;
	AcGeDoubleArray bulArr;

	int rc;
	TCHAR kwd[20]; 	

	xacSetVarInt(_T("OSMODE"),XAC_OS_INT+XAC_OS_END); 
	if(xacGetPoint(_T("\n>> 시작점:"),bpt)!=RTNORM) return ; 	
	pa.append(bpt);	
	bulArr.append(0.0);

	xacSetVarInt(_T("OSMODE"),XAC_OS_INT+XAC_OS_END+XAC_OS_NEA); 

	for(;;){
		xacSetVarInt(_T("ORTHOMODE"), 1); 		
		rc=xacGetPoint(bpt,_T("\n>> Undo/호(A)/<다음점>:"),_T("Undo Arc"),pt,kwd);	 

		if(rc==RTNORM){			
			bpt=pt;
			pa.append(pt);
			bulArr.append(0.0);
		}		
		else if(rc==RTKWORD){
			if(streq(kwd, _T("Undo"))){ 
				if(pa.length()>1){
					pa.removeLast();				

					bpt=pa.last();								
				}	
			}
			else if(streq(kwd, _T("Arc"))){ 
				xacSetVarInt(_T("ORTHOMODE"), 0); 
				
				AcGePoint3d apt1,apt2;

				rc=xacGetPoint(bpt,_T("\n>> Undo/선(L)/<호의 두번째점>:"), _T("Undo Line"), apt1, kwd);
				if(rc==RTNORM){					
					rc=xacGetPoint(apt1,_T("\n>> 호의 끝점:"),apt2); 
					if(rc==RTNORM){
						double bul;

						bul=xacGetBulge(bpt,apt1,apt2);

						bpt=apt2;
						pa.append(apt2);

						bulArr[bulArr.length()-1]=bul;
						bulArr.append(0.0);
					}
				}
				else if(rc==RTKWORD){
					if(streq(kwd, _T("Undo"))){ 
						if(pa.length()>1){
							pa.removeLast();				

							bpt=pa.last();								
						}

					}
					else if(streq(kwd, _T("Line"))) continue; 
				}
				else if(rc==RTCAN) return;	
				else break;
			}
		}
		else if(rc==RTCAN) return;
		else break;
	}
	
	
	if(pa.length()>1) DrawWallHatch(pa,bulArr);
	
}

void CpWallHatchData::DrawWallHatch(AcGePoint3dArray pa,AcGeDoubleArray bulArr)
{
	AcGePoint3d mpt;	
	double cang,dist;	
	AcGePoint3dArray offsetPointArr;	
	
	xacSetVarInt(_T("OSMODE"),XAC_OS_NONE); 
	xacSetVarInt(_T("ORTHOMODE"), 0); 

	AddWallLayer(_T("C02")); 
	AddWallLayer(_T("C03")); 
	AddWallLayer(_T("C04")); 
	AddWallLayer(_T("C05")); 
	AddWallLayer(_T("C06")); 

	GetCheckInfo(pa[0],pa[1],bulArr[0],mpt,cang);
	GetWallOffsetInfo(mpt,cang,offsetPointArr);
	
	m_nWallLines=offsetPointArr.length();

	AcDbPolyline* pBase=CreateTempPolyline(pa,bulArr);	
	if(pBase==NULL) return;

	int side;
	int i;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
	for(i=0;i<m_nWallLines;i++)
	{
		dist=xacDistance(mpt,offsetPointArr[i]);

		if(dist<0.0001) m_tempArr.append(pBase);
		else{
			if(bulArr[0]==0) side=xacCheckSide(pa[0],pa[1],offsetPointArr[i]);			
			else 			 side=CheckArcSide(pa[0],pa[1],bulArr[0],offsetPointArr[i]);			

			AcDbPolyline* pPoly=NULL;
			pPoly=OffsetEntity(pBase,dist,side);
			if(pPoly!=NULL) m_tempArr.append(pPoly);
		}
	}
	

	CString strHatchName,strLayer;
	int nColor;
	double scale;
	
	m_bInsulData=FALSE;

	for(i=0;i<m_nWallLines-1;i++){		
		if(GetHatchInfo(i,strHatchName,strLayer,nColor,scale)){			
			if(strHatchName.CompareNoCase(_T("$VOID"))==0) continue; 
			else if(strHatchName.CompareNoCase(_T("$단열재1"))==0){ 
				m_nInsulType=0;
				DrawInsul((AcDbPolyline*)m_tempArr[i],(AcDbPolyline*)m_tempArr[i+1],strLayer,nColor,pa[0],pa.last());
			}
			else if(strHatchName.CompareNoCase(_T("$단열재2"))==0){  
				m_nInsulType=1;
				DrawInsul((AcDbPolyline*)m_tempArr[i],(AcDbPolyline*)m_tempArr[i+1],strLayer,nColor,pa[0],pa.last());				
			}
			else{
				DrawHatch((AcDbPolyline*)m_tempArr[i],(AcDbPolyline*)m_tempArr[i+1],strHatchName,strLayer,nColor,scale,pa[0],pa.last());
			}
		}
	}


	for(i=0;i<m_tempArr.length();i++){
		AcDbPolyline* pPoly=(AcDbPolyline*)m_tempArr[i];
		if(pPoly!=NULL)	delete pPoly;
	}
}


int CpWallHatchData::CheckArcSide(AcGePoint3d pt1,AcGePoint3d pt2,double bul,AcGePoint3d tpt)
{
	AcGeCircArc2d arc(Point2d(pt1),Point2d(pt2),bul,Adesk::kFalse);		
	AcGePoint3d cpt(arc.center().x,arc.center().y,0.0);

	double radius=arc.radius();
	double dist=xacDistance(cpt,tpt);
	
	if(arc.isClockWise()){ // 시계방향				
		if(dist<radius) return XAC_RIGHT_SIDE;
		else			return XAC_LEFT_SIDE;		
	}
	else{  // 반시계 방향
		if(dist<radius) return XAC_LEFT_SIDE;
		else			return XAC_RIGHT_SIDE;		
	}
}


void CpWallHatchData::AddWallLayer(CString strCode)
{
	CString strLayer;

	strLayer=CpGetDefaultLayer(strCode);
	if(strLayer.GetLength()>0){
		m_wallLayerList.AddTail(strLayer);
	}
}


AcDbPolyline* CpWallHatchData::CreateTempPolyline(AcGePoint3dArray ptArr,AcGeDoubleArray bulArr)
{
	AcDbPolyline *pNewPline=new AcDbPolyline();
	
	for(int i=0;i<ptArr.length();i++){
		AcGePoint2d pt(ptArr.at(i).x,ptArr.at(i).y);
		pNewPline->addVertexAt(i,pt,bulArr[i]);		
	}
	
	pNewPline->close();
	return pNewPline;
}

AcDbPolyline* CpWallHatchData::OffsetEntity(AcDbPolyline* pPline,double dist,int side)
{	
	AcDbVoidPtrArray curves;
	AcDbCurve* pCurve=(AcDbCurve*)pPline;

	if(pCurve==NULL) return NULL;
	
	if(side==XAC_LEFT_SIDE) pCurve->getOffsetCurves(-dist, curves);
	else					pCurve->getOffsetCurves(dist, curves);
	
	pCurve->close();

	if(curves.length()==1){
		AcDbPolyline* pTempPoly=(AcDbPolyline*)curves[0];
		pTempPoly->close();
		return pTempPoly;
	}

	return NULL;	
}

void CpWallHatchData::GetCheckInfo(AcGePoint3d spt,AcGePoint3d ept,double bulge,AcGePoint3d& mpt,double& cang)
{
	double ang;

	if(bulge==0){
		xacMidPoint(spt,ept,mpt);

		ang=xacAngle(spt,ept);
		cang=ang+XDTR(90);		
	}
	else{
		AcGeCircArc2d arc(AcGePoint2d(spt.x,spt.y),AcGePoint2d(ept.x,ept.y),bulge,Adesk::kFalse);

		AcGePoint3d cpt;
		AcGePoint2dArray tpa;		

		arc.getSamplePoints(3,tpa);

		mpt.set(tpa[1].x,tpa[1].y,0.0);		
		cpt.set(arc.center().x,arc.center().y,0.0);

		cang=xacAngle(mpt,cpt);
	}
}


BOOL CpWallHatchData::GetWallOffsetInfo(AcGePoint3d pt,double ang,AcGePoint3dArray& offsetPointArr)
{
	AcGePoint3d tpt1,tpt2;		

	xacPolar(pt, ang,			MAX_WALL_WIDTH,tpt1);
	xacPolar(pt, ang+XDTR(180),	MAX_WALL_WIDTH,tpt2);	


	SelWallEntList(tpt1,tpt2,offsetPointArr);
	
	if(offsetPointArr.length()<2) return FALSE;		
	
	SortPoints(offsetPointArr,pt);

	return TRUE;
}



BOOL CpWallHatchData::SelWallEntList(AcGePoint3d pt1,AcGePoint3d pt2,AcGePoint3dArray& offsetPointArr)
{
	
	AcDbDatabase *pDb = acdbCurDwg();    

    AcDbBlockTable *pBlkTbl;
    pDb->getBlockTable(pBlkTbl, AcDb::kForRead);

    AcDbBlockTableRecord *pBlkTblRcd;
    pBlkTbl->getAt(ACDB_MODEL_SPACE, pBlkTblRcd, AcDb::kForRead);
    pBlkTbl->close();

    AcDbBlockTableRecordIterator *pBlkTblRcdItr;
    pBlkTblRcd->newIterator(pBlkTblRcdItr);

    AcDbEntity *pEnt;
	
    for (pBlkTblRcdItr->start(); !pBlkTblRcdItr->done(); pBlkTblRcdItr->step())
    {
        pBlkTblRcdItr->getEntity(pEnt,AcDb::kForRead);
		if(pEnt!=NULL){			
			CString strLayer=xacGetLayerName(pEnt->objectId());

			AcGePoint3d rpt;
			if(m_wallLayerList.Find(strLayer)!=NULL){
				if (pEnt->isKindOf(AcDbLine::desc())){
					if(CheckSelCurve(pEnt,pt1,pt2,rpt)) offsetPointArr.append(rpt);				
				}
				else if(pEnt->isKindOf(AcDbArc::desc())){
					if(CheckSelCurve(pEnt,pt1,pt2,rpt)) offsetPointArr.append(rpt);				
				}
				else if(pEnt->isKindOf(AcDbPolyline::desc())){
					if(CheckSelCurve(pEnt,pt1,pt2,rpt)) offsetPointArr.append(rpt);				
				}
			}		
				
			pEnt->close();
		}
        
    }	

    pBlkTblRcd->close();
    delete pBlkTblRcdItr;

	return TRUE;
}

BOOL CpWallHatchData::CheckSelCurve(AcDbEntity* pBaseEntity,AcGePoint3d spt,AcGePoint3d ept,AcGePoint3d& rpt)
{
	AcGePoint3dArray rpa;
	
	AcDbLine* pLine=new AcDbLine(spt,ept);	
	pBaseEntity->intersectWith(pLine,AcDb::kOnBothOperands,rpa);	
	pBaseEntity->close();
	
	delete pLine;

	if(rpa.length()==1){ 
		rpt=rpa[0];
		return TRUE;
	}

	return	FALSE;
}


void CpWallHatchData::SortPoints(AcGePoint3dArray& ptArr,AcGePoint3d bspt)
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


void CpWallHatchData::GetOneGroup(AcDbObjectIdArray wallArr,int nPos,AcDbObjectIdArray& oneArr)
{
	for(int i=0;i<m_nWallCount;i++){
		oneArr.append(wallArr[m_nWallLines*i+nPos]);
		oneArr.append(wallArr[m_nWallLines*i+nPos+1]);
	}
}

void CpWallHatchData::DrawHatch(AcDbPolyline* pPoly1,AcDbPolyline* pPoly2,CString strHatchName,CString strLayer,int nColor,double scale,AcGePoint3d pt1,AcGePoint3d pt2)
{
	int nCount;
	AcGePoint3d rpt1,rpt2;	
	AcGePoint3dArray tpa1,tpa2;	
	AcGeDoubleArray  bul1,bul2;	

	GetPointArray(pPoly1,tpa1,bul1);
	GetPointArray(pPoly2,tpa2,bul2);

	nCount=tpa1.length();

	ResetFirstPoint(pPoly1,pt1,tpa1,bul1);
	ResetFirstPoint(pPoly2,pt1,tpa2,bul2);

	ResetLastPoint(pPoly1,pt2,tpa1,bul1);
	ResetLastPoint(pPoly2,pt2,tpa2,bul2);

	tpa2.reverse();
	tpa1.append(tpa2);
	
	bul2.reverse();

	for(int i=0;i<bul2.length()-1;i++){
		if(bul2[i+1]==0) bul2[i]=bul2[i+1];
		else			 bul2[i]=bul2[i+1]*(-1); 
	}
	
	bul1[nCount-1]=0.0;
	bul1.append(bul2);
	bul1[bul1.length()-1]=0.0;

	AcDbObjectId eid;
	
	eid=xacCreatePolyline(tpa1, &bul1, TRUE, TRUE);		//-- by iknow... 2006.5.25 --//  &추가. xac.cpp 통합...

	xacSetEntProp(strLayer,nColor);
	xacHatch(strHatchName,eid,scale,0.0,TRUE);

	xacEraseEntity(eid);
}

void CpWallHatchData::ResetFirstPoint(AcDbPolyline* pPoly,AcGePoint3d bpt,AcGePoint3dArray& pa,AcGeDoubleArray& bul)
{
	AcGePoint3d opt;

	pPoly->getClosestPointTo(bpt,opt,Adesk::kTrue);

	if(bul[0]==0){
		pa[0]=opt;
	}
	else{
		AcGeCircArc2d arc(Point2d(pa[0]),Point2d(pa[1]),bul[0],Adesk::kFalse);		
		AcGePoint3d cpt(arc.center().x,arc.center().y,0.0);

		double sang=xacAngle(cpt,opt);
		double eang=xacAngle(cpt,pa[1]);
		
		double rbulge;
		if(arc.isClockWise()){ // 시계방향				
			if(sang<eang) sang+=XDTR(360);
			rbulge = -tan((sang-eang)/4);
			
		}
		else{  // 반시계 방향
			if(eang<sang) eang+=XDTR(360);
			rbulge = tan((eang - sang)/ 4);
		}
		pa[0]=opt;
		bul[0]=rbulge;
	}	
}

void CpWallHatchData::ResetLastPoint(AcDbPolyline* pPoly,AcGePoint3d bpt,AcGePoint3dArray& pa,AcGeDoubleArray& bul)
{
	AcGePoint3d opt;
	int nCount;

	pPoly->getClosestPointTo(bpt,opt,Adesk::kTrue);
	
	nCount=pa.length();
	if(bul[nCount-2]==0){
		pa[nCount-1]=opt;
	}
	else{
		AcGeCircArc2d arc(Point2d(pa[nCount-2]),Point2d(pa[nCount-1]),bul[nCount-2],Adesk::kFalse);		
		AcGePoint3d cpt(arc.center().x,arc.center().y,0.0);

		double sang=xacAngle(cpt,pa[nCount-2]);
		double eang=xacAngle(cpt,opt);
		
		double rbulge;
		if(arc.isClockWise()){ // 시계방향				
			if(sang<eang) sang+=XDTR(360);
			rbulge = -tan((sang-eang)/4);
			
		}
		else{  // 반시계 방향
			if(eang<sang) eang+=XDTR(360);
			rbulge = tan((eang - sang)/ 4);
		}
		
		pa[nCount-1]=opt;
		bul[nCount-2]=rbulge;
	}	
}

void CpWallHatchData::GetPointArray(AcDbPolyline* pPoly,AcGePoint3dArray& pa,AcGeDoubleArray& bul)
{	
	AcGePoint3d tpt;
	double tbul;

	for(int i=0;i<(int)pPoly->numVerts();i++){
		pPoly->getPointAt(i,tpt);
		pPoly->getBulgeAt(i,tbul);

		pa.append(tpt);
		bul.append(tbul);
	}	
}


BOOL CpWallHatchData::GetCurvePoint(AcDbObjectId eid,AcGePoint3d bpt,AcGePoint3d& spt,AcGePoint3d& ept)
{
	AcDbCurve* pCurve=NULL;	
	AcGePoint3d tspt,tept;

    if(acdbOpenObject(pCurve, eid, AcDb::kForRead)!= Acad::eOk)  return FALSE;
	if(pCurve!=NULL){
		pCurve->getStartPoint(tspt);
		pCurve->getEndPoint(tept);

		if(xacDistance(bpt,tspt)<xacDistance(bpt,tept)){
			spt=tspt;
			ept=tept;
		}
		else{
			spt=tept;
			ept=tspt;
		}

		pCurve->close();
		return TRUE;
	}
	return FALSE;
}

BOOL CpWallHatchData::GetHatchInfo(int nIndex,CString& strHatchName,CString& strLayer,int& nColor,double& scale)
{
	if(nIndex>=m_hatchList.GetCount()) return FALSE;

	POSITION pos;
	pos=m_hatchList.FindIndex(nIndex);
	if(pos==NULL) return FALSE;

	CHatchInfo* pInfo=(CHatchInfo*)m_hatchList.GetAt(pos);
	if(pInfo!=NULL){
		strHatchName=pInfo->m_strHatchName;
		strLayer=pInfo->m_strLayer;
		nColor=pInfo->m_nColor;
		scale=pInfo->m_dScale;
		return TRUE;
	}

	return FALSE;
}

void CpWallHatchData::DrawInsul(AcDbPolyline* pPoly1,AcDbPolyline* pPoly2,CString strLayer,int nColor,AcGePoint3d pt1,AcGePoint3d pt2)
{
	int nCount;
	AcGePoint3dArray tpa1,tpa2;	
	AcGeDoubleArray  bul1,bul2;	

	if(!m_bInsulData) GetInsulData();

	GetPointArray(pPoly1,tpa1,bul1);
	GetPointArray(pPoly2,tpa2,bul2);

	nCount=tpa1.length();
	
	xacSetEntProp(strLayer,nColor);

	for(int i=0;i<nCount-1;i++){
		if(bul1[i]==0){
			if(bul1[i+1]==0){
				AcGePoint3d box[4];

				GetBoxData(tpa1[i],tpa1[i+1],tpa2[i],tpa2[i+1],box);
				DrawLineInsul(box[0],box[1],box[2],box[3]);
			}
			else DrawLineInsul(tpa1[i],tpa1[i+1],tpa2[i],tpa2[i+1]);
			
		}
		else{
			DrawArcInsul(tpa1[i],tpa1[i+1],tpa2[i],tpa2[i+1],bul1[i]);
		}
	}
}


void CpWallHatchData::SwapPoint(AcGePoint3d& spt,AcGePoint3d& ept)
{
	double ang;
	AcGePoint3d tpt;

	ang=xacAngle(spt,ept);	
	
	if(xacCheckSide(spt,ept,m_ptTemp)==XAC_RIGHT_SIDE){
		tpt=spt;
		spt=ept;
		ept=tpt;
	}
}

void CpWallHatchData::DrawLineInsul(AcGePoint3d spt1,AcGePoint3d ept1,AcGePoint3d spt2,AcGePoint3d ept2)
{
	int side;
	double dang,hang;
	double thick,hthick,tlen,dsum;
	AcGePoint3d tpt,mpt1,mpt2,bspt,bept;
	AcGePoint3dArray ptArr,npa1,npa2;
	AcGeDoubleArray  bulArr,nbul1,nbul2;
	
	side=xacCheckSide(spt1,spt2,ept1);
	xacPerPoint(spt1,ept1,spt2,tpt);

	thick=xacDistance(spt2,tpt);
	hthick=thick/2;	
	
	dang=xacAngle(spt1,ept1);
	hang=xacAngle(tpt,spt2);
	tlen=xacDistance(spt1,ept1);
	
	dsum=0.0;
	for(;;){		
		xacPolar(spt1,dang,dsum,bspt);		

		CalInsulSeg(bspt,dang,hang,thick,side,ptArr,bulArr);
		if(dsum>=tlen) break;
		dsum+=m_dInsulOffset*thick;  				
	}
	
	TrimLeftPolyline(ptArr,bulArr,spt1,spt2,npa1,nbul1);
	TrimRightPolyline(npa1,nbul1,ept1,ept2,npa2,nbul2);

	xacCreatePolyline(npa2, &nbul2, TRUE);		//-- by iknow... 2006.5.25 --//  &추가. xac.cpp 통합...

}

void CpWallHatchData::DrawArcInsul(AcGePoint3d spt1,AcGePoint3d ept1,AcGePoint3d spt2,AcGePoint3d ept2,double bulge)
{
	int side;
	double thick,radius;	
	double sang,eang,asum,iang;
	AcGePoint3d cpt,bspt,bept,pt1;
	AcGePoint3dArray ptArr,npa1,npa2;
	AcGeDoubleArray  bulArr,nbul1,nbul2;

	AcGeCircArc2d arc1(Point2d(spt1),Point2d(ept1),bulge,Adesk::kFalse);		
	AcGeCircArc2d arc2(Point2d(spt2),Point2d(ept2),bulge,Adesk::kFalse);		
	
	thick=fabs(arc1.radius()-arc2.radius());
	cpt.set(arc1.center().x,arc1.center().y,0.0);	

	side=XAC_LEFT_SIDE;

	if(arc1.radius()<arc2.radius()){
		bspt=spt1;
		bept=ept1;
		radius=arc1.radius();		
	}
	else{
		bspt=spt2;
		bept=ept2;
		radius=arc2.radius();
	}

	sang=xacAngle(cpt,bspt);
	eang=xacAngle(cpt,bept);
	
	iang=GetIncAngle(radius,m_dInsulOffset*thick);
	if(XRTD(iang)<0.001) return;

	if(arc1.isClockWise()){ // 시계방향				
		if(sang<eang) sang+=XDTR(360);

		asum=sang;
		for(;;){
			xacPolar(cpt,asum,radius,pt1);			
			CalArcInsulSeg(cpt,radius,pt1,asum,asum-iang/2,asum-iang,thick,XAC_RIGHT_SIDE,ptArr,bulArr);	
			if(asum<eang) break;
			asum-=iang;			
		}		
	}
	else{  // 반시계 방향
		if(eang<sang) eang+=XDTR(360);	
		asum=sang;

		for(;;){
			xacPolar(cpt,asum,radius,pt1);			
			CalArcInsulSeg(cpt,radius,pt1,asum,asum+iang/2,asum+iang,thick,XAC_LEFT_SIDE,ptArr,bulArr);	
			if(asum>eang) break;
			asum+=iang;			
		}
	}

	TrimLeftPolyline(ptArr,bulArr,spt1,spt2,npa1,nbul1);
	TrimRightPolyline(npa1,nbul1,ept1,ept2,npa2,nbul2);

	xacCreatePolyline(npa2, &nbul2, TRUE);	//-- by iknow... 2006.5.25 --//  &추가. xac.cpp 통합...
}

double CpWallHatchData::GetIncAngle(double radius,double dist)
{	
	double ang,dd,a,b,c;
	
	a=c=radius;
	b=dist;

	dd=(a*a+c*c-b*b)/(2*a*c);
	
	if(dd>1.0) dd=1.0;
	if(dd<-1.0) dd=-1.0;
	

	ang=acos(dd);
	return ang;
}


void CpWallHatchData::CalInsulSeg(AcGePoint3d bspt,double dang,double hang,double thick,int side,
	 AcGePoint3dArray& ptArr,AcGeDoubleArray& bulArr)
{
	AcGePoint3d cpt1,cpt2,cpt3,tpt,mpt;
	double radius;
	AcGePoint3dArray tpa1,tpa2;
	AcGeDoubleArray tbul1,tbul2;

	radius=m_dInsulRadius*thick;
	xacPolar(bspt,hang,radius,cpt1);
	
	xacPolar(bspt,dang,(m_dInsulOffset/2)*thick,tpt);
	xacPolar(tpt,hang,thick-thick*m_dInsulRadius,cpt2);	
	xacPolar(cpt1,dang,m_dInsulOffset*thick,cpt3);
	
	if(side==XAC_RIGHT_SIDE){
		GetInsulSegInfo(cpt1,cpt2,radius,hang,hang,XAC_RIGHT_SIDE,tpa1,tbul1);
		GetInsulSegInfo(cpt2,cpt3,radius,hang+XDTR(180),hang+XDTR(180),XAC_LEFT_SIDE,tpa2,tbul2);
	}
	else{
		GetInsulSegInfo(cpt1,cpt2,radius,hang,hang,XAC_LEFT_SIDE,tpa1,tbul1);
		GetInsulSegInfo(cpt2,cpt3,radius,hang+XDTR(180),hang+XDTR(180),XAC_RIGHT_SIDE,tpa2,tbul2);
	}
	
	ptArr.append(tpa1);
	ptArr.append(tpa2);

	bulArr.append(tbul1);
	bulArr.append(tbul2);
}

void CpWallHatchData::CalArcInsulSeg(AcGePoint3d cpt,double brad,AcGePoint3d bspt,double bang,double hang,double nang,double thick,
	 int side,AcGePoint3dArray& ptArr,AcGeDoubleArray& bulArr)
{
	AcGePoint3d cpt1,cpt2,cpt3;
	double radius;
	AcGePoint3dArray tpa1,tpa2;
	AcGeDoubleArray tbul1,tbul2;

	radius=m_dInsulRadius*thick;
	xacPolar(cpt,bang,brad+radius,cpt1);
	xacPolar(cpt,hang,brad+thick-thick*m_dInsulRadius,cpt2);
	xacPolar(cpt,nang,brad+radius,cpt3);
	
	if(side==XAC_RIGHT_SIDE){
		GetInsulSegInfo(cpt1,cpt2,radius,bang,hang,XAC_RIGHT_SIDE,tpa1,tbul1);
		GetInsulSegInfo(cpt2,cpt3,radius,hang+XDTR(180),nang+XDTR(180),XAC_LEFT_SIDE,tpa2,tbul2);
	}
	else{
		GetInsulSegInfo(cpt1,cpt2,radius,bang,hang,XAC_LEFT_SIDE,tpa1,tbul1);
		GetInsulSegInfo(cpt2,cpt3,radius,hang+XDTR(180),nang+XDTR(180),XAC_RIGHT_SIDE,tpa2,tbul2);
	}
	
	ptArr.append(tpa1);
	ptArr.append(tpa2);

	bulArr.append(tbul1);
	bulArr.append(tbul2);
}

void CpWallHatchData::GetInsulSegInfo(AcGePoint3d cpt1,AcGePoint3d cpt2,double radius,double hang1,double hang2,int side,
	 AcGePoint3dArray& ptArr,AcGeDoubleArray& bulArr)
{	
	double cang,iang,tang,bul;
	AcGePoint3d pt1,pt2,pt3,pt4,tpt;
	
	cang=xacAngle(cpt1,cpt2);
	iang=GetTagentAngle(cpt1,cpt2,radius);
	tang=iang+XDTR(10);

	xacPolar(cpt1,hang1+XDTR(180),radius,pt1);
	xacPolar(cpt2,hang2,		  radius,pt4);

	ptArr.append(pt1);
	
	if(side==XAC_RIGHT_SIDE){
		iang*=-1;
		tang*=-1;
	}	

	xacPolar(cpt1,cang+iang,radius,pt2);	
	xacPolar(cpt1,cang+tang,radius,tpt);	
	
	bul=xacGetBulge(pt1,tpt,pt2);
	bulArr.append(bul);
	
	ptArr.append(pt2);
	bulArr.append(0.0);

	xacPolar(cpt2,cang+XDTR(180)+iang,radius,pt3);
	xacPolar(cpt2,cang+XDTR(180)+tang,radius,tpt);

	bul=xacGetBulge(pt3,tpt,pt4);

	ptArr.append(pt3);
	bulArr.append(bul);

	ptArr.append(pt4);
	bulArr.append(0.0);
}

double CpWallHatchData::GetTagentAngle(AcGePoint3d cpt1,AcGePoint3d cpt2,double radius)
{
	AcGePoint3d mpt;
	double dd,tt;
	double iang;

	xacMidPoint(cpt1,cpt2,mpt);
	dd=xacDistance(cpt1,mpt);
	
	tt=sqrt(dd*dd-radius*radius);
	iang=acos(tt/dd);
	
	return fabs(XDTR(90)-iang);
}


void CpWallHatchData::GetBoxData(AcGePoint3d spt1,AcGePoint3d ept1,AcGePoint3d spt2,AcGePoint3d ept2, AcGePoint3d box[4])
{
	AcGePoint3d hpt1,hpt2;

	xacPerPoint(spt1,ept1,spt2,hpt1);
	xacPerPoint(spt2,ept2,spt1,hpt2);

	if(xacInLine(spt1,ept1,hpt1)){
		box[0]=hpt1;
		box[2]=spt2;
	}
	else{
		box[0]=spt1;
		box[2]=hpt2;
	}

	xacPerPoint(spt1,ept1,ept2,hpt1);
	xacPerPoint(spt2,ept2,ept1,hpt2);

	if(xacInLine(spt1,ept1,hpt1)){
		box[1]=ept1;
		box[3]=hpt2;
	}
	else{
		box[1]=hpt1;
		box[3]=ept2;
	}
}

void CpWallHatchData::GetInsulData()
{	
	switch(m_nInsulType){
	case 0:
		m_dInsulOffset=0.44;
		m_dInsulRadius=0.19;		
		break;
	case 1:
		m_dInsulOffset=0.6;
		m_dInsulRadius=0.27;
	};

	m_bInsulData=TRUE;
}


BOOL CpWallHatchData::CheckInters(AcGePoint3d bspt,AcGePoint3d bept,AcGePoint3d pt1,AcGePoint3d pt2,int mode,double bulge,
     AcGePoint3d& rpt,double& rbulge)
{
	AcGePoint2d ipt1,ipt2;
	AcGeLineSeg2d bline(Point2d(bspt),Point2d(bept));

	if(bulge==0.0){
		AcGeLineSeg2d tline(Point2d(pt1),Point2d(pt2));		
		
		if(tline.intersectWith(bline,ipt1)==Adesk::kTrue){
			rpt.x=ipt1.x;
			rpt.y=ipt1.y;
			rbulge=0.0;
			return TRUE;
		}
	}
	else{
		AcGeCircArc2d arc(Point2d(pt1),Point2d(pt2),bulge,Adesk::kFalse);
		
		int intn;

		if(arc.intersectWith(bline,intn,ipt1,ipt2)==Adesk::kTrue){
			double dis1,dis2;

			if(intn==1){
				rpt.x=ipt1.x;
				rpt.y=ipt1.y;
			}
			else{
				AcGePoint2d tbpt;

				if(mode==1) tbpt.set(pt1.x,pt1.y);   // right 기준
				else        tbpt.set(pt2.x,pt2.y);   // left 기준

				dis1=tbpt.distanceTo(ipt1);
				dis2=tbpt.distanceTo(ipt2);

				if(dis1<dis2){
					rpt.x=ipt1.x;
					rpt.y=ipt1.y;
				}
				else{
					rpt.x=ipt2.x;
					rpt.y=ipt2.y;
				}
			}
			
			AcGePoint3d cpt(arc.center().x,arc.center().y,0.0);
			
			double sang,eang;
			
			if(mode==1){
				sang=xacAngle(cpt,pt1);
				eang=xacAngle(cpt,rpt);
			}
			else{
				sang=xacAngle(cpt,rpt);
				eang=xacAngle(cpt,pt2);
			}
			
			
			if(arc.isClockWise()){ // 시계방향				
				if(sang<eang) sang+=XDTR(360);
				rbulge = -tan((sang-eang)/4);
				
			}
			else{  // 반시계 방향
				if(eang<sang) eang+=XDTR(360);
				rbulge = tan((eang - sang)/ 4);
			}
				

			return TRUE;
		}
	}
	return FALSE;
}

void CpWallHatchData::TrimLeftPolyline(AcGePoint3dArray pa,AcGeDoubleArray bul,AcGePoint3d bspt,AcGePoint3d bept,
	 AcGePoint3dArray& npa,AcGeDoubleArray& nbul)									   
{	
	int plen=pa.length();

	for(int i=0;i<plen-1;i++){
		AcGePoint3d rpt;
		double rbul;

		if(CheckInters(bspt,bept,pa[plen-i-2],pa[plen-i-1],0,bul[plen-i-2],rpt,rbul)){

			npa.append(pa[plen-i-1]);
			nbul.append(bul[plen-i-1]);
			npa.append(rpt);
			nbul.append(rbul);	

			npa.reverse();
			nbul.reverse();
			return;
		}
		else{
			npa.append(pa[plen-i-1]);
			nbul.append(bul[plen-i-1]);			
		}
	}

	npa.append(pa[0]);
	nbul.append(bul[0]);

	npa.reverse();
	nbul.reverse();
}


void CpWallHatchData::TrimRightPolyline(AcGePoint3dArray pa,AcGeDoubleArray bul,AcGePoint3d bspt,AcGePoint3d bept,
	 AcGePoint3dArray& npa,AcGeDoubleArray& nbul)									   
{	
	int plen=pa.length();

	for(int i=0;i<plen-1;i++){
		AcGePoint3d rpt;
		double rbul;

		if(CheckInters(bspt,bept,pa[i],pa[i+1],1,bul[i],rpt,rbul)){
			npa.append(pa[i]);
			nbul.append(rbul);
			npa.append(rpt);
			nbul.append(0.0);	
			return;
		}
		else{
			npa.append(pa[i]);
			nbul.append(bul[i]);			
		}
	}

	npa.append(pa[0]);
	nbul.append(bul[0]);

	npa.reverse();
	nbul.reverse();
}
