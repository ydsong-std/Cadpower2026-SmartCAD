#include "stdafx.h"
#include "ApRasterImage.h"
#include "ApAlphaImage.h"
#include "ApCommonVars.h"
#include "ApXdata.h"
#include "ApGradientDlg.h"

#define streq(s,t) (_tcscmp((s),(t))==0)	

void ApCmdModifyGradientImage();
BOOL ApGetGradientInfo(AcDbObjectId imageId,CString& strGradientFile,int& nOpacity,APGRADIENTHATCHINFO& hi);
BOOL ApModifyMode(int& mode);
void ApModifyGradientHatch(AcDbObjectId imageId,int nOpacity,APGRADIENTHATCHINFO& hi);
void ApRedrawGradientHatch(AcDbObjectId imageId,int nOpacity,APGRADIENTHATCHINFO& hi);

void ApModifyGradientImage(AcDbObjectId imageId,CString strGradientFile,int nOpacity);
void ApRedrawGradientImage(AcDbObjectId imageId,CString strGradientFile,int nOpacity);
void ApModifyGradientImageInfo(AcDbObjectId imageId,CString strGradientFile,int nOpacity);

extern BOOL ApSelectImage(AcDbObjectId& imageId);
extern void ApHilightEntity(AcDbObjectId eid,BOOL mode);
extern void ApGetBoundBoxInfo(AcGePoint3dArray pa,AcGePoint3dArray& boundBox,double& boundWidth,double& boundHeight);
extern void ApAddImageGradientXdata(AcDbObjectId imageId,CString& strName,int nOpacity);
extern void ApAddHatchGradientXdata(AcDbObjectId imageId,APGRADIENTHATCHINFO& hi,int nOpacity);
extern BOOL ApCreateGradientHatch(APGRADIENTHATCHINFO& hi,AcDbObjectId& hatchId);
extern void ApSetEntityVisibility(AcDbObjectId eId,BOOL bVisible);
extern BOOL ApGetObjectList(AcGePoint3d pt1,AcGePoint3d pt2,AcDbObjectIdArray& eidArr);
extern BOOL ApCheckZoom(AcGePoint3dArray boundBox);
extern BOOL ApGetZoomBox(AcGePoint3dArray pa,AcGePoint3dArray& zoomBox);
extern void ApSetEntityVisibility(AcDbObjectIdArray idArr,BOOL bVisible);

extern void ApCmdImageInfo();

void ApCmdImageInfo()
{
	AcDbObjectId imageId;	
	
	xacInit();

	if(!ApSelectImage(imageId)){
		xacReset();
		return;		
	}

	ApXdata xd;	

	xd.SetAppName(AP_APP_NAME);	
	xd.SetObjectId(imageId);		
	xd.Open(ApXdata::kForRead);	
	
	if(xd.IsExistXdata()){
		CString strVal,strName;

		xd.GetXdata(1,strVal);

		if(strVal==_T("AP_TILE_IMAGE")){	
			double angle,width,height;
			CString strImageFile;

			xd.GetXdata(2,strImageFile);
			ads_printf(_T("\n이미지 파일:%s"),strImageFile);	

			xd.GetXdata(3,angle);		
			ads_printf(_T("\n각도: %d"),(int)angle);	

			xd.GetXdata(4,width);			
			xd.GetXdata(5,height);

			ads_printf(_T("\n크기: %d x %d"),(int)width,(int)height);					
		}
		else if(strVal == _T("AP_OBJECT_IMAGE")){	
			CString strImageFile;

			xd.GetXdata(2,strImageFile);
			ads_printf(_T("\n이미지 파일:%s"),strImageFile);	

		}
		
	}	
	xd.Close();
	xacReset();
}



void ApCmdModifyGradientImage()
{
	//-- by iknow... 2005.7.6 --//
	if (!CheckFunction())	return;


	AcDbObjectId imageId;	
	int nOpacity;
	CString strGradientFile;
	int nMode;
	APGRADIENTHATCHINFO hi;
	
	if(!ApSelectImage(imageId)) return;		
	
	ApHilightEntity(imageId,TRUE);

	if(!ApGetGradientInfo(imageId,strGradientFile,nOpacity,hi)){
		ApHilightEntity(imageId,FALSE);
		ads_printf(_T("\n 그라데이션 이미지가 아닙니다."));	
		return;
	}

	if(!ApModifyMode(nMode)){
		ApHilightEntity(imageId,FALSE);
		return;
	}
	
	xacInit();
	if(strGradientFile==_T("_HATCH_")){	
		switch(nMode){
			case 1: ApModifyGradientHatch(imageId,nOpacity,hi); break;
			case 2: ApRedrawGradientHatch(imageId,nOpacity,hi); break;
		}

	}
	else{
		switch(nMode){
			case 1: ApModifyGradientImage(imageId,strGradientFile,nOpacity); break;
			case 2: ApRedrawGradientImage(imageId,strGradientFile,nOpacity); break;
		}
	}
	ApHilightEntity(imageId,FALSE);
//-- by iknow... 2005.7.4 --//
		IMAGE_FRAME_CMD(1);
//		ads_command(RTSTR,"IMAGEFRAME",RTSTR,"ON",RTNONE);

	xacReset();
}


BOOL ApModifyMode(int& mode)
{
	TCHAR kw[20];	
	int rc;

	ads_initget(0, _T("A R"));	
	rc = ads_getkword(_T("\n>> 그라데이션 속성 변경(A)/<다시 그리기(R)>: "), kw);	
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

BOOL ApGetGradientInfo(AcDbObjectId imageId,CString& strGradientFile,int& nOpacity,APGRADIENTHATCHINFO& hi)
{
	ApXdata xd;	

	xd.SetAppName(AP_APP_NAME);	
	xd.SetObjectId(imageId);		
	xd.Open(ApXdata::kForRead);	

	if(xd.IsExistXdata()){
		CString strVal,strName;

		xd.GetXdata(1,strVal);

		if(strVal==_T("AP_GRADIENT_IMAGE")){			
			xd.GetXdata(2,strName);

			int nVal=-1;
			xd.GetXdata(3,nVal);
			if(nVal>=-1 && nVal<=255){
				strGradientFile=strName;
				nOpacity=nVal;
				xd.Close();
				return TRUE;
			}
			
		}
		else if(strVal==_T("AP_GRADIENT_HATCH")){	
			strGradientFile=_T("_HATCH_");	
			xd.GetXdata(2,nOpacity);

			CString strStart,strEnd;
			xd.GetXdata(3,strStart);
			xd.GetXdata(4,strEnd);

			hi.startColor = _ttoi((LPCTSTR)strStart);	
			hi.endColor = _ttoi((LPCTSTR)strEnd);	

			xd.GetXdata(5,hi.gradientType);
			xd.GetXdata(6,hi.angle);
			xd.GetXdata(7,hi.bShift);
			xd.GetXdata(8,hi.hueVal); 
			xd.Close();
			return TRUE;
		}
	}	
	xd.Close();
	return FALSE;
}

void ApModifyGradientImage(AcDbObjectId imageId,CString strGradientFile,int nOpacity)
{
	CApGradientDlg dlg;	

	dlg.SetGradType(0);
	dlg.SetImageFile(strGradientFile);
	if(nOpacity==-1){
		dlg.SetApplyOpacity(FALSE);
	}
	else{ 
		dlg.SetApplyOpacity(TRUE);
		dlg.SetOpacity(nOpacity);
	}

	
	CAcModuleResourceOverride useThis;	//-- by iknow... 2007.4.19 --//
	if(dlg.DoModal()!=IDOK) return;
	
	ApRedrawGradientImage(imageId,dlg.GetImageFile(),dlg.GetOpacity());
//	ApModifyGradientImageInfo(imageId,dlg.GetImageFile(),dlg.GetOpacity());

}

void ApModifyGradientHatch(AcDbObjectId imageId,int nOpacity,APGRADIENTHATCHINFO& hi)
{

#if !defined (_ACR15)

	CApGradientDlg dlg;	

	dlg.SetGradType(1);

	if(nOpacity==-1){
		dlg.SetApplyOpacity(FALSE);
	}
	else{ 
		dlg.SetApplyOpacity(TRUE);
		dlg.SetOpacity(nOpacity);
	}
	
	dlg.SetStartColor(hi.startColor);
	dlg.SetEndColor(hi.endColor);
	
	dlg.SetAngle(hi.angle);
	dlg.SetIsCenter(!hi.bShift);
	dlg.SetHueValue(hi.hueVal);
	dlg.SetGradNumber(hi.gradientType); 
	
	CAcModuleResourceOverride useThis;	//-- by iknow... 2007.4.19 --//
	if(dlg.DoModal()!=IDOK) return;
	
	APGRADIENTHATCHINFO thi;

	thi.gradientType = dlg.GetGradNumber();
	thi.startColor   = dlg.GetStartColor();
	thi.endColor     = dlg.GetEndColor();
	thi.angle        = dlg.GetAngle();
	thi.bShift       = !dlg.GetIsCenter();
	thi.hueVal       = dlg.GetHueValue();

	nOpacity=dlg.GetOpacity(); 
	if(!dlg.GetApplyOpacity()) nOpacity=-1;

	ApRedrawGradientHatch(imageId,nOpacity,thi);	

#endif//_ACR15
}

void ApRedrawGradientHatch(AcDbObjectId imageId,int nOpacity,APGRADIENTHATCHINFO& hi)
{
	AcGePoint3dArray pa;
	if(!ApRasterImage::getClipBoundary(imageId,pa)){		
		return;
	}	
	
	if(pa.length()<3) return;

	ApSetEntityVisibility(imageId,FALSE);
	//xacEraseEntity(imageId);		
	
	xacSetVarInt(_T("OSMODE"),XAC_OS_NONE);	
//-- by iknow... 2005.7.4 --//
		IMAGE_FRAME_CMD(0);
//		ads_command(RTSTR,"IMAGEFRAME",RTSTR,"OFF",RTNONE);
	

	if(nOpacity>=0){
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


		CApAlphaImage image;
		//AcDbObjectId imageId;

		image.SetBoxInfo(boundBox[0],boundBox[2]);
		image.SetHatchInfo(hi,nOpacity);
		image.SetClipBoundary(pa); 
		//image.Draw(imageId);
		image.Draw();
		ApSetEntityVisibility(imageId,TRUE);
		

		ApRasterImage::changeImage(imageId,image.GetOutFileName());
		//xacChangeLayer(imageId,AP_GIMG_LAYER);

		ApAddHatchGradientXdata(imageId,hi,nOpacity);

		if(idArr.length()>0) ApSetEntityVisibility(idArr,TRUE);

	}
	else{		

		xacEraseEntity(imageId);

		AcDbObjectId eid;
	
		hi.hatchLoop = pa;

		ApCreateGradientHatch(hi,eid);
		ApAddHatchGradientXdata(eid,hi,-1);

	}
}

void ApRedrawGradientImage(AcDbObjectId imageId,CString strGradientFile,int nOpacity)
{
	AcGePoint3dArray pa;
	if(!ApRasterImage::getClipBoundary(imageId,pa)){		
		return;
	}	
	
	if(pa.length()<3) return;	
	
	//ApRasterImage::detach(imageId);
	//xacEraseEntity(imageId);	
	ApSetEntityVisibility(imageId,FALSE);

	AcGePoint3dArray boundBox;
	double boundWidth,boundHeight;

	xacSetVarInt(_T("OSMODE"),XAC_OS_NONE);	
//-- by iknow... 2005.7.4 --//
		IMAGE_FRAME_CMD(0);
//		ads_command(RTSTR,"IMAGEFRAME",RTSTR,"OFF",RTNONE);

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

	CApAlphaImage image;
	AcDbObjectId newImageId;

	image.SetBoxInfo(boundBox[0],boundBox[2]);

	if(nOpacity==-1) image.SetImage(strGradientFile,100); 	
	else image.SetImage(strGradientFile,nOpacity);

	image.SetClipBoundary(pa); 

	//image.Draw(newImageId);
	image.Draw();
			
	ApSetEntityVisibility(imageId,TRUE);

	ApRasterImage::changeImage(imageId,image.GetOutFileName(),boundBox[0],boundWidth,boundHeight,pa);
	//xacChangeLayer(newImageId,AP_GIMG_LAYER);
	ApAddImageGradientXdata(imageId,strGradientFile,nOpacity);

	
	//if(bZoom) xacZoomPrevious();
		
	if(idArr.length()>0) ApSetEntityVisibility(idArr,TRUE);

	
}

void ApModifyGradientImageInfo(AcDbObjectId imageId,CString strGradientFile,int nOpacity)
{
	ApXdata xd;	

	xd.SetAppName(AP_APP_NAME);	
	xd.SetObjectId(imageId);		
	xd.Open(ApXdata::kForWrite);	
	xd.RemoveXdata();

	if(xd.IsExistXdata()){
		CString strVal;							

		xd.GetXdata(1,strVal);
		if(strVal==_T("AP_GRADIENT_IMAGE")){	
			xd.RemoveXdata();				
			
			xd.AddXdata(_T("AP_GRADIENT_IMAGE"));	
			xd.AddXdata((LPCTSTR)strGradientFile);
			xd.AddXdata(nOpacity);	
		}
	}
	
	xd.Close();
}
