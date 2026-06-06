#include "stdafx.h"
#include "ApGradientDlg.h"
#include "ApCommonVars.h"
#include "ApAlphaImage.h"
#include "ApXdata.h"
#include "ApRasterImage.h"
#include "ApGradientHatchInfo.h"

void ApCmdGradientImage();
void ApAddImageGradientXdata(AcDbObjectId imageId,CString& strName,int nOpacity);
void ApAddHatchGradientXdata(AcDbObjectId imageId,APGRADIENTHATCHINFO& hi,int nOpacity);
void ApSelectExMode(AcGePoint3dArray& pa);
void ApImageGradientMode(CApGradientDlg& dlg,AcGePoint3dArray pa);
void ApHatchGradientMode(CApGradientDlg& dlg,AcGePoint3dArray pa);
BOOL ApCreateGradientHatch(APGRADIENTHATCHINFO& hi,AcDbObjectId& hatchId);
CString	ApGetGradientName(int nType);


void ApGetPolyPoints(AcDbObjectId eid,AcGePoint3dArray& pa);
void ApGetBoundBoxInfo(AcGePoint3dArray pa,AcGePoint3dArray& boundBox,double& boundWidth,double& boundHeight);
void ApGetArcPoints(AcGePoint3d pt1,AcGePoint3d pt2,AcGePoint3d cpt,double bulge,AcGePoint3dArray& ptArr);

extern void ApInternalPointMode(AcGePoint3dArray& pa);
extern void ApBoxMode(AcGePoint3dArray& pa);
extern void ApPolylineMode(AcGePoint3dArray& pa);
extern void ApHatchImageStretch(AcGePoint3dArray pa);
extern BOOL ApCheckZoom(AcGePoint3dArray boundBox);

extern BOOL ApGetZoomBox(AcGePoint3dArray pa,AcGePoint3dArray& zoomBox);
extern void ApSetEntityVisibility(AcDbObjectIdArray idArr,BOOL bVisible);
extern BOOL ApGetObjectList(AcGePoint3d pt1,AcGePoint3d pt2,AcDbObjectIdArray& eidArr);

void ApCmdGradientImage()
{
	//-- by iknow... 2005.7.6 --//
	if (!CheckFunction())	return;

	CAcModuleResourceOverride useThis;	//-- by iknow... 2006.6.21 --//

	CApGradientDlg dlg;
	if(dlg.DoModal()!=IDOK) return;
	
	int nType=dlg.GetType();

	for(;;){
		xacInit();
		AcGePoint3dArray pa;

		switch(nType){
			case 0: //내부점
				ApInternalPointMode(pa);
				break;
			case 1: //사각형
				ApBoxMode(pa);
				break;
			case 2: //폴리선
				ApPolylineMode(pa);
				break;
			case 3: //객체선택
				ApSelectExMode(pa);
				break;
		}

		if(pa.length()==0){
			xacReset();
			return;
		}

		AcGePoint3dArray boundBox,zoomBox;
		double boundWidth,boundHeight;
		
		ApGetBoundBoxInfo(pa,boundBox,boundWidth,boundHeight);

		AcDbObjectIdArray idArr;

		ApGetObjectList(boundBox[0],boundBox[0],idArr);	
		ApGetObjectList(boundBox[1],boundBox[1],idArr);
		ApGetObjectList(boundBox[2],boundBox[2],idArr);
		ApGetObjectList(boundBox[3],boundBox[3],idArr);

		if(idArr.length()>0) ApSetEntityVisibility(idArr,FALSE);

		BOOL bZoom=ApGetZoomBox(pa,zoomBox);
		if(bZoom) xacZoomWindow(zoomBox[0],zoomBox[2]);	

		//--> ryu code 2008-01-03 :동적입력의 잔상이 남는 문제를 해결하기 위해 추가
		int dynMode = xacGetVarInt(_T("DYNMODE")); 
		xacSetVarInt(_T("DYNMODE"), 0);
		acedGetAcadDwgView()->UpdateWindow();		
		//[20120719]JGKang_오토캐드2013 useoldcommandline 환경변수 추가시 
		//acedGetAcadDockCmdLine 함수가 NULL을 반환하는 버그 때문에 방식을 변경
		//acedGetAcadDockCmdLine()->SetFocus();
		acedGetAcadDwgView()->SetFocus();

		switch(dlg.GetGradType()){
			case 0: ApImageGradientMode(dlg,pa); break;
			case 1: ApHatchGradientMode(dlg,pa); break;
		}

		xacSetVarInt(_T("DYNMODE"), dynMode);

		if(idArr.length()>0) ApSetEntityVisibility(idArr,TRUE);

		if(bZoom) xacZoomPrevious();

//-- by iknow... 2005.7.4 --//
		IMAGE_FRAME_CMD(1);
//		ads_command(RTSTR,"IMAGEFRAME",RTSTR,"ON",RTNONE);

		xacReset();

		if(nType!=0 && nType!=3) break;	
	}

}

void ApImageGradientMode(CApGradientDlg& dlg,AcGePoint3dArray pa)
{
	xacSetVarInt(_T("OSMODE"),XAC_OS_NONE);	
//-- by iknow... 2005.7.4 --//
		IMAGE_FRAME_CMD(0);
//		ads_command(RTSTR,"IMAGEFRAME",RTSTR,"OFF",RTNONE);

	AcGePoint3dArray boundBox;
	double boundWidth,boundHeight;

	ApGetBoundBoxInfo(pa,boundBox,boundWidth,boundHeight);

	CApAlphaImage image;
	AcDbObjectId imageId;

	image.SetBoxInfo(boundBox[0],boundBox[2]);

	if(dlg.GetApplyOpacity())	image.SetImage(dlg.GetImageFile(),dlg.GetOpacity()); 
	else						image.SetImage(dlg.GetImageFile(),100); 

	image.SetClipBoundary(pa); 
	image.Draw(imageId);
	
	//xacChangeLayer(imageId,AP_GIMG_LAYER);

	if(dlg.GetApplyOpacity())	ApAddImageGradientXdata(imageId,dlg.GetImageFile(),dlg.GetOpacity());
	else						ApAddImageGradientXdata(imageId,dlg.GetImageFile(),-1);
}

void ApHatchGradientMode(CApGradientDlg& dlg,AcGePoint3dArray pa)
{
#if !defined (_ACR15)

	xacSetVarInt(_T("OSMODE"),XAC_OS_NONE);	
//-- by iknow... 2005.7.4 --//
		IMAGE_FRAME_CMD(0);
//		ads_command(RTSTR,"IMAGEFRAME",RTSTR,"OFF",RTNONE);

	APGRADIENTHATCHINFO hi;

	hi.gradientType = dlg.GetGradNumber();
	hi.hatchLoop    = pa;
	hi.startColor   = dlg.GetStartColor();
	hi.endColor     = dlg.GetEndColor();
	hi.angle        = dlg.GetAngle();
	hi.bShift       = !dlg.GetIsCenter();
	hi.hueVal       = dlg.GetHueValue();


	if(dlg.GetApplyOpacity()){
		AcGePoint3dArray boundBox;
		double boundWidth,boundHeight;

		ApGetBoundBoxInfo(pa,boundBox,boundWidth,boundHeight);

		CApAlphaImage image;
		AcDbObjectId imageId;

		image.SetBoxInfo(boundBox[0],boundBox[2]);
		image.SetHatchInfo(hi,dlg.GetOpacity());
		image.SetClipBoundary(pa); 
		image.Draw(imageId);

		//xacChangeLayer(imageId,AP_GIMG_LAYER);

		ApAddHatchGradientXdata(imageId,hi,dlg.GetOpacity());

	}
	else{		
		AcDbObjectId eid;
		ApCreateGradientHatch(hi,eid);
		ApAddHatchGradientXdata(eid,hi,-1);
	}

#endif//_ACR15
}

void ApSelectExMode(AcGePoint3dArray& pa)
{
	AcDbObjectId eid;
	AcGePoint3d pt;
	
//-- by iknow... 2005.7.4 --//
		IMAGE_FRAME_CMD(1);
//		ads_command(RTSTR,"IMAGEFRAME",RTSTR,"ON",RTNONE);

		if(!xacSelectEntity(_T("\n>> 경계선(Polyline) 또는 이미지 선택:"),eid,pt)) return;			
	
	switch(xacGetEntityType(eid)){
		case XAC_POLYLINE: ApGetPolyPoints(eid,pa); break;
		case XAC_IMAGE :   ApRasterImage::getClipBoundary(eid,pa); break;
	}	
}

void ApAddImageGradientXdata(AcDbObjectId imageId,CString& strName,int nOpacity)
{
	ApXdata xd;

	xd.SetAppName(AP_APP_NAME);
	xd.SetObjectId(imageId);

	xd.Open(ApXdata::kForWrite);
	xd.RemoveXdata();
	xd.AddXdata(_T("AP_GRADIENT_IMAGE"));	
	xd.AddXdata((LPCTSTR)strName);
	xd.AddXdata(nOpacity);	
	xd.Close();
}

void ApAddHatchGradientXdata(AcDbObjectId imageId,APGRADIENTHATCHINFO& hi,int nOpacity)
{
	ApXdata xd;

	xd.SetAppName(AP_APP_NAME);
	xd.SetObjectId(imageId);

	xd.Open(ApXdata::kForWrite);
	xd.RemoveXdata();
	xd.AddXdata(_T("AP_GRADIENT_HATCH"));	
	xd.AddXdata(nOpacity);  // -1:투명도설정안함, 0>=0:투명도 설정
	
	CString strVal;
	strVal.Format(_T("%d"),hi.startColor);	
	xd.AddXdata(strVal);
	
	strVal.Format(_T("%d"),hi.endColor);	
	xd.AddXdata(strVal);
	
	xd.AddXdata(hi.gradientType);
	xd.AddXdata(hi.angle);
	xd.AddXdata(hi.bShift);
	xd.AddXdata(hi.hueVal);

	xd.Close();
}

BOOL ApCreateGradientHatch(APGRADIENTHATCHINFO& hi,AcDbObjectId& hatchId)	
{

#if !defined (_ACR15)

	AcDbHatch* pHatch = new AcDbHatch();

	//pHatch->setLayer((LPCTSTR)strLayer);
    
	AcGeVector3d normal(0.0, 0.0, 1.0);
    pHatch->setNormal(normal);
    pHatch->setElevation(0.0);

    // Set non associative hatch
    //
    pHatch->setAssociative(Adesk::kFalse);

	pHatch->setHatchObjectType(AcDbHatch::kGradientObject);	

	CString strName=ApGetGradientName(hi.gradientType);
	pHatch->setGradient(AcDbHatch::kPreDefinedGradient,(LPCTSTR)strName);

	AcCmColor col[2];
	col[0].setRGB(GetRValue(hi.startColor),GetGValue(hi.startColor),GetBValue(hi.startColor));	
	col[1].setRGB(GetRValue(hi.endColor),GetGValue(hi.endColor),GetBValue(hi.endColor));
		
	float val[2];
	
	val[0]=0.0;
	val[1]=1.0;

	pHatch->setGradientColors(2,col,val);	
	pHatch->setGradientAngle(XDTR(hi.angle));

	if(hi.bShift) pHatch->setGradientShift(1.0);
	else				 pHatch->setGradientShift(0.0);

	pHatch->setHatchStyle(AcDbHatch::kNormal);

	AcGePoint2dArray loop;
	AcGeDoubleArray vertexBulges;    

	int i;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
	for(i=0;i<hi.hatchLoop.length();i++)
	{
		AcGePoint3d tpt=hi.hatchLoop[i];
		loop.append(AcGePoint2d(tpt.x,tpt.y));	
	}
	
	
	if(loop.first()!=loop.last()) loop.append(loop[0]);

    for(i = 0; i < loop.length(); i++)  vertexBulges.append(0.0);    

    pHatch->appendLoop(AcDbHatch::kExternal, loop, vertexBulges); 	

	AcDbBlockTable *pBlockTable;
	AcDbDatabase* pDataBase;

	pDataBase = acdbHostApplicationServices()->workingDatabase();		
	if(pDataBase == NULL) return FALSE;		

    pDataBase->getBlockTable(pBlockTable,AcDb::kForRead);

    AcDbBlockTableRecord *pBlockTableRecord;
    pBlockTable->getAt(ACDB_MODEL_SPACE, pBlockTableRecord,AcDb::kForWrite);
    pBlockTable->close();

    pBlockTableRecord->appendAcDbEntity(hatchId, pHatch);

    pBlockTableRecord->close();
    pHatch->close();

#endif//_ACR15

	return TRUE;
}

CString	ApGetGradientName(int nType)
{
	CString strName;
	
	switch(nType){
		case 0: strName=_T("LINEAR"); break;	
		case 1: strName=_T("CYLINDER"); break;	
		case 2: strName=_T("INVCYLINDER"); break;	
		case 3: strName=_T("SPHERICAL"); break;	
		case 4: strName=_T("INVSPHERICAL"); break;	
		case 5: strName=_T("HEMISPHERICAL"); break;	
		case 6: strName=_T("INVHEMISPHERICAL"); break;	
		case 7: strName=_T("CURVED"); break;	
		case 8: strName=_T("INVCURVED"); break;	
	}

	return strName;	
}

void ApGetBoundBoxInfo(AcGePoint3dArray pa,AcGePoint3dArray& boundBox,double& boundWidth,double& boundHeight)
{
	double minx,miny,maxx,maxy;
	
	for(int i=0;i<pa.length();i++){
		if(i==0){
			minx=pa[i].x; miny=pa[i].y;
			maxx=pa[i].x; maxy=pa[i].y;
		}
		else{
			if(pa[i].x<minx) minx=pa[i].x;
			if(pa[i].y<miny) miny=pa[i].y;
			if(pa[i].x>maxx) maxx=pa[i].x;
			if(pa[i].y>maxy) maxy=pa[i].y;
		}
	}
	boundBox.append(AcGePoint3d(minx,miny,0.0));
	boundBox.append(AcGePoint3d(maxx,miny,0.0));
	boundBox.append(AcGePoint3d(maxx,maxy,0.0));
	boundBox.append(AcGePoint3d(minx,maxy,0.0));

	boundWidth  = xacDistance(boundBox[0],boundBox[1]);
	boundHeight = xacDistance(boundBox[1],boundBox[2]);
}

void ApGetPolyPoints(AcDbObjectId eid,AcGePoint3dArray& pa)
{
	AcDbEntity* pEnt1=NULL;	
	AcDbPolyline* pLine1;	
	AcGePoint3d pt,pt1;
	double bul;

	if(xacGetEntityType(eid)!=XAC_POLYLINE) return;
	
	if(acdbOpenObject(pEnt1, eid, AcDb::kForRead)!= Acad::eOk)  return ;	
	pLine1=(AcDbPolyline*)pEnt1;


	for(int i=0;i<(int)(pLine1->numVerts());i++){				
		pLine1->getPointAt(i,pt);
		pLine1->getPointAt((i+1)%pLine1->numVerts(),pt1);
		
		pLine1->getBulgeAt(i,bul);
	
		if(bul==0) pa.append(pt);
		else{	
			AcGeCircArc3d arc;
				
			pLine1->getArcSegAt(i,arc);			
			ApGetArcPoints(pt,pt1,arc.center(),bul,pa);			
		}
	}
	if(pa.length()>2){
		if(pa.first()==pa.last()){
			pa.removeLast();
		}
	}	

	pEnt1->close();
}

void ApGetArcPoints(AcGePoint3d pt1,AcGePoint3d pt2,AcGePoint3d cpt,double bulge,AcGePoint3dArray& ptArr)
{
	double radius,sang,eang,asum;
	
	radius=xacDistance(cpt,pt1);
	sang=xacAngle(cpt,pt1);
	eang=xacAngle(cpt,pt2);
	
	if(bulge<0){ // 시계방향				
		if(sang<eang) sang+=XDTR(360);

		asum=sang;
		for(;;){
			AcGePoint3d tpt;
			xacPolar(cpt,asum,radius,tpt);	
			if(!ptArr.contains(tpt)) ptArr.append(tpt);						
			asum-=XDTR(2);	

			if(XRTD(asum)-XRTD(eang)<2) break;
			
		}			
	}
	else{  // 반시계 방향
		if(eang<sang) eang+=XDTR(360);	
		asum=sang;

		for(;;){
			AcGePoint3d tpt;
			xacPolar(cpt,asum,radius,tpt);			
			if(!ptArr.contains(tpt)) ptArr.append(tpt);				
			asum+=XDTR(2);	
			if(XRTD(eang)-XRTD(asum)<2) break;
		}
	}
}

