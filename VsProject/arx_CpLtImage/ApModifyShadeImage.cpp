#include "stdafx.h"
#include "ApShadeDlg.h"
#include "ApCommonVars.h"
#include "ApAlphaImage.h"
#include "ApXdata.h"
#include "ApRasterImage.h"

#define streq(s,t) (_tcscmp((s),(t))==0)	

void ApCmdModifyShadeImage();
BOOL ApGetShadeInfo(AcDbObjectId imageId,int& nColor,int& nOpacity);
BOOL ApShadeModifyMode(int& mode);
void ApModifyShadeImage(AcDbObjectId imageId,int nColor,int nOpacity);
void ApRedrawShadeImage(AcDbObjectId imageId,int nColor,int nOpacity);

void ApHilightEntity(AcDbObjectId eid,BOOL mode);
BOOL ApSelectImage(AcDbObjectId& imageId);
extern void ApGetBoundBoxInfo(AcGePoint3dArray pa,AcGePoint3dArray& boundBox,double& boundWidth,double& boundHeight);
extern void ApAddShadeImageXdata(AcDbObjectId imageId,COLORREF col,int nOpacity);
extern void ApSetEntityVisibility(AcDbObjectId eId,BOOL bVisible);
extern BOOL ApGetObjectList(AcGePoint3d pt1,AcGePoint3d pt2,AcDbObjectIdArray& eidArr);
extern BOOL ApCheckZoom(AcGePoint3dArray boundBox);
extern BOOL ApGetZoomBox(AcGePoint3dArray pa,AcGePoint3dArray& zoomBox);
extern void ApSetEntityVisibility(AcDbObjectIdArray idArr,BOOL bVisible);

void ApCmdModifyShadeImage()
{
	//-- by iknow... 2005.7.6 --//
	if (!CheckFunction())	return;

	AcDbObjectId imageId;	
	int nOpacity;
	int nColor;
	int nMode;

	if(!ApSelectImage(imageId)) return;		
	
	ApHilightEntity(imageId,TRUE);

	if(!ApGetShadeInfo(imageId,nColor,nOpacity)){
		ApHilightEntity(imageId,FALSE);
		ads_printf(_T("\n 그림자 이미지가 아닙니다."));	
		return;
	}
	xacInit();
	if(!ApShadeModifyMode(nMode)){
		ApHilightEntity(imageId,FALSE);
		xacReset();
		return;
	}
	
	AcGePoint3dArray pa;

	ApRasterImage::getClipBoundary(imageId,pa);
	ApHilightEntity(imageId,FALSE);

	AcGePoint3dArray boundBox;
	double boundWidth,boundHeight;

	ApGetBoundBoxInfo(pa,boundBox,boundWidth,boundHeight);	
	
	AcGePoint3dArray zoomBox;
	AcDbObjectIdArray idArr;

	ApGetObjectList(boundBox[0],boundBox[0],idArr);	
	ApGetObjectList(boundBox[1],boundBox[1],idArr);
	ApGetObjectList(boundBox[2],boundBox[2],idArr);
	ApGetObjectList(boundBox[3],boundBox[3],idArr);

	if(idArr.length()>0) ApSetEntityVisibility(idArr,FALSE);
	
	BOOL bZoom=ApGetZoomBox(pa,zoomBox);
	if(bZoom){
		xacZoomWindow(zoomBox[0],zoomBox[2]);	
	}

	switch(nMode){
		case 1: ApModifyShadeImage(imageId,nColor,nOpacity); break;
		case 2: ApRedrawShadeImage(imageId,nColor,nOpacity); break;
	}
	if(idArr.length()>0) ApSetEntityVisibility(idArr,TRUE);

	
	
	xacReset();
//-- by iknow... 2005.7.4 --//
		IMAGE_FRAME_CMD(1);
//		ads_command(RTSTR,"IMAGEFRAME",RTSTR,"ON",RTNONE);
}

BOOL ApGetShadeInfo(AcDbObjectId imageId,int& nColor,int& nOpacity)
{
	ApXdata xd;	

	xd.SetAppName(AP_APP_NAME);	
	xd.SetObjectId(imageId);		
	xd.Open(ApXdata::kForRead);	
	
	if(xd.IsExistXdata()){
		CString strVal;

		xd.GetXdata(1,strVal);

		if(strVal==_T("AP_SHADE_IMAGE")){			
			CString strVal;
			
			xd.GetXdata(2,strVal);
			nColor=_ttoi((LPCTSTR)strVal);	

			xd.GetXdata(3,nOpacity);
			xd.Close();
			return TRUE;			
		}		
	}	
	xd.Close();
	return FALSE;
}

BOOL ApShadeModifyMode(int& mode)
{
	TCHAR kw[20];	
	int rc;

	ads_initget(0, _T("A R"));	
	rc = ads_getkword(_T("\n>> 그림자 속성 변경(A)/<다시 그리기(R)>: "), kw);	
	if (rc == RTNONE){
		mode=2;
		return TRUE;            
	}
    else if (rc != RTNORM) return FALSE;            
	
	if(streq(kw, _T("A"))){ 		
		mode=1;
		return TRUE;
	}
	else if(streq(kw, _T("R"))){		
		mode=2;
		return TRUE;
	}
	
	return FALSE;
}

void ApModifyShadeImage(AcDbObjectId imageId,int nColor,int nOpacity)
{
	CApShadeDlg dlg;	
	
	dlg.SetColor((COLORREF)nColor);
	
	if(nOpacity<0) dlg.SetApplyOpacity(FALSE);
	else{
		dlg.SetApplyOpacity(TRUE);
		dlg.SetOpacity(nOpacity);
	}
	
	CAcModuleResourceOverride useThis;	//-- by iknow... 2007.4.19 --//
	if(dlg.DoModal()!=IDOK) return;

	if(dlg.GetApplyOpacity())	ApRedrawShadeImage(imageId,dlg.GetColor(),dlg.GetOpacity());
	else						ApRedrawShadeImage(imageId,dlg.GetColor(),-1);;
	
}

void ApRedrawShadeImage(AcDbObjectId imageId,int nColor,int nOpacity)
{
	AcGePoint3dArray pa;

	if(!ApRasterImage::getClipBoundary(imageId,pa)){		
		return;
	}	
	
	ApSetEntityVisibility(imageId,FALSE);
	//ApRasterImage::detach(imageId);
	
	AcGePoint3dArray boundBox;
	double boundWidth,boundHeight;

	xacSetVarInt(_T("OSMODE"),XAC_OS_NONE);	
//-- by iknow... 2005.7.4 --//
		IMAGE_FRAME_CMD(0);
//		ads_command(RTSTR,"IMAGEFRAME",RTSTR,"OFF",RTNONE);

	ApGetBoundBoxInfo(pa,boundBox,boundWidth,boundHeight);	

	CApAlphaImage image;
	AcDbObjectId newImageId;

	image.SetBoxInfo(boundBox[0],boundBox[2]);

	if(nOpacity==-1) image.SetFillColor((COLORREF)nColor,100);
	else             image.SetFillColor((COLORREF)nColor,nOpacity);
	
	image.Draw();	
	ApSetEntityVisibility(imageId,TRUE);

	pa.removeLast();

	ApRasterImage::changeImage(imageId,image.GetOutFileName(),boundBox[0],boundWidth,boundHeight,pa);			
	ApAddShadeImageXdata(imageId,nColor,nOpacity);		
	ApRasterImage::clipImage(imageId,pa);
	
}

BOOL ApSelectImage(AcDbObjectId& imageId)
{
	AcDbObjectId eid;
	AcGePoint3d pt;
	short ret;

//-- by iknow... 2005.7.4 --//
		IMAGE_FRAME_CMD(1);
//		ads_command(RTSTR,"IMAGEFRAME",RTSTR,"ON",RTNONE);
	
	for(;;){
		if(xacSelectEntity(_T("\n>> 이미지 선택:"),eid,pt,ret)){	
			AcDbEntity* pEnt=NULL;
			if(acdbOpenObject(pEnt, eid, AcDb::kForRead)!= Acad::eOk)  return FALSE;
			if(pEnt==NULL) return FALSE;

			if(pEnt->isKindOf(AcDbRasterImage::desc())){
				imageId=eid;
				pEnt->close();
				return TRUE;
			}
			pEnt->close();
			ads_printf(_T("\n선택한 엔터티는 이미지가  아닙니다."));	
		}
		else{
			if(ret==RTCAN) return FALSE;
		}
	}
	return FALSE;
}


// 엔테티를 Hilight/Unhilight 시킨다.
void ApHilightEntity(AcDbObjectId eid,BOOL mode)
{
	AcDbEntity* pEnt=NULL;
	if(acdbOpenObject(pEnt, eid, AcDb::kForWrite)!=Acad::eOk) return;
	if(pEnt==NULL) return;

	if(mode) pEnt->highlight();
	else pEnt->unhighlight();

	pEnt->close();
}