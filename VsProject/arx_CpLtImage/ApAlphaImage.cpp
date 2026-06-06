#include "stdafx.h"
#include "Rpcdce.h"
#include "ApAlphaImage.h"
//#include "xImage.h"		//-- by iknow... 2005.7.4 --//
#include "ApCommonVars.h"
#include "ApRasterImage.h"

//-- by iknow... 2005.7.4 --//
#if !defined (_ACR15) && !defined (_ACR19) && !defined (_ACR23)
	#include "AcGradThumbEng.h"
#endif


extern void ApGetBoundBoxInfo(AcGePoint3dArray pa,AcGePoint3dArray& boundBox,double& boundWidth,double& boundHeight);

CApAlphaImage::CApAlphaImage()
{
	m_nMode=0;
	m_fillColor=RGB(255,255,255);
	m_nOpacity=255;
}

void CApAlphaImage::SetBoxInfo(AcGePoint3d pt1,AcGePoint3d pt2)
{
	acedDwgPoint ptIn1,ptIn2;
	CPoint ptOut1,ptOut2;	
	int minx,miny,maxx,maxy;
	
	for(int i=0;i<3;i++){
		double temp1, temp2;
		temp1 = pt1[i]; temp2 = pt2[i];
		ptIn1[i]=temp1;
		ptIn2[i]=temp2;	
	}
	
	acedCoordFromWorldToPixel(2,ptIn1,ptOut1);
	acedCoordFromWorldToPixel(2,ptIn2,ptOut2);	

	minx = ptOut1.x<ptOut2.x ? ptOut1.x:ptOut2.x;
	miny = ptOut1.y<ptOut2.y ? ptOut1.y:ptOut2.y;
	maxx = ptOut1.x>ptOut2.x ? ptOut1.x:ptOut2.x;
	maxy = ptOut1.y>ptOut2.y ? ptOut1.y:ptOut2.y;
	
	m_xpos=minx;
	m_ypos=miny;
	m_nWidth=maxx-minx;
	m_nHeight=maxy-miny;	
	

}


// angle:: degree
void CApAlphaImage::SetImageHatchBoxInfo(AcGePoint3d pt1,AcGePoint3d pt2,double angle)
{
	SetBoxInfo(pt1,pt2);	

	double ratio=m_nHeight/(double)m_nWidth;
	
	double twidth=fabs(pt2.x-pt1.x);
	double theight = fabs(pt2.y-pt1.y);
	
	if(ratio<1){
		if(twidth>24000)		m_nWidth = 4800;
		else if(twidth>12000 )	m_nWidth = 2400;
		else if(twidth>6000)	m_nWidth = 1200;
		else if(twidth>3000)	m_nWidth = 600; 
		else					m_nWidth = 300;

		m_nHeight=(int)(m_nWidth*ratio);	
		m_dAspect=m_nWidth/twidth;	

	}
	else{
		if(theight>24000)		m_nHeight = 4800;
		else if(theight>12000 )	m_nHeight = 2400;
		else if(theight>6000)	m_nHeight = 1200;
		else if(theight>3000)	m_nHeight = 600; 
		else					m_nHeight = 300;

		m_nWidth=(int)(m_nHeight/ratio);	
		m_dAspect=m_nHeight/theight;	
	}

	m_angle=angle;	

	m_nvWidth=fabs(m_nHeight*sin(XDTR(angle)))+fabs(m_nWidth*cos(XDTR(angle)));
	m_nvHeight=fabs(m_nWidth*sin(XDTR(angle)))+fabs(m_nHeight*cos(XDTR(angle)));

}

/*
void CApAlphaImage::SetTileBoxInfo(AcGePoint3d pt1,AcGePoint3d pt2)
{

}
*/

void CApAlphaImage::SetImage(CString strImageFile,int opacity)
{
	m_nMode=1;
	m_strImageFile=strImageFile;
	m_strImageFile.MakeUpper();

	//m_nOpacity=opacity;
	opacity=(100-opacity)+1;
	m_nOpacity=255-(int)((opacity-1)*255/99.0);

}

void CApAlphaImage::SetFillColor(COLORREF color,int opacity)
{
	m_nMode=0;
	m_fillColor=color;

	opacity=(100-opacity)+1;
	m_nOpacity=255-(int)((opacity-1)*255/99.0);
}

void CApAlphaImage::SetHatchInfo(APGRADIENTHATCHINFO& hi,int opacity)
{
	m_nMode=2;

	opacity=(100-opacity)+1;
	m_nOpacity=255-(int)((opacity-1)*255/99.0);

	m_hi.angle        = hi.angle;
	m_hi.bShift       = hi.bShift;
	m_hi.endColor     = hi.endColor;
	m_hi.gradientType = hi.gradientType;
	m_hi.hatchLoop    = hi.hatchLoop ;
	m_hi.hueVal       = hi.hueVal ;
	m_hi.startColor   = hi.startColor;	
}

void CApAlphaImage::SetImageHatchInfo(double xoff,double yoff,double width,double height)
{
	m_nMode=3;
	
	/*
	m_xpos=(int)xoff;
	m_ypos=(int)yoff;
	m_hwidth=(int)width;
	m_hheight=(int)height;
	*/
	
	m_xpos=(int)(xoff*m_dAspect);
	m_ypos=(int)(yoff*m_dAspect);
	m_hwidth=(int)(width*m_dAspect);
	m_hheight=(int)(height*m_dAspect);
		
}

void CApAlphaImage::SetClipBoundary(AcGePoint3dArray pa)
{
	m_clipBoundary=pa;
}

void CApAlphaImage::Draw()
{
	if(m_nMode<3){
		CreateImage();
		SaveToBmp();
	}
	else{
		CreateTileImage();
		
	}
}


void CApAlphaImage::Draw(AcDbObjectId& imageId)
{
	if(m_nMode==3){
		CreateTileImage();		
	}
	else{
		CreateImage();
		SaveToBmp();
	}

	gapImageInfo.szImagePath=m_strTempFile;	
	gapImageInfo.imageWidth =0;
	gapImageInfo.imageHeight =0;
	gapImageInfo.xOffset =0;
	gapImageInfo.yOffset =0;

	
	AcGePoint3dArray boundBox;
	double boundWidth,boundHeight;	

	ApGetBoundBoxInfo(m_clipBoundary,boundBox,boundWidth,boundHeight);

	ApRasterImage rImage;
	
	rImage.setImagePath(gapImageInfo.szImagePath);
	rImage.setWidth(boundWidth);
	rImage.setHeight(boundHeight);
	rImage.setOrigin(boundBox[0]);

	if(boundBox==m_clipBoundary){
		rImage.attach(imageId);
	}
	else{	
		rImage.setClipBoundary(m_clipBoundary);
		rImage.attach(imageId);
	}	
}

void CApAlphaImage::CreateTileImage()
{
	CView* pView=acedGetAcadDwgView();
	CDC* pDC=pView->GetDC();
	
	CBitmap bitmap;
	CDC srcDC;	
	
	srcDC.CreateCompatibleDC(pDC);		

	bitmap.CreateCompatibleBitmap(pDC,m_nvWidth,m_nvHeight);
	CBitmap* pOldBitmap=srcDC.SelectObject(&bitmap);	

	DrawTileImage(&srcDC);

	CFileFind finder;

	for(;;){
		m_strTempFile=GetTempJpgFileName();
		if(!finder.FindFile(m_strTempFile)) break;
	}

	
	CxImage image;

	image.CreateFromHBITMAP((HBITMAP)bitmap);

	image.Rotate(-m_angle);


	/*
	int left,top;

	left=(int)(image.GetWidth()/4);
	top= (int)(image.GetHeight()/4);	

	image.Crop(left,top,left+left*2,top+top*2);
	*/

	int left,top;

	left=(int)((image.GetWidth()-m_nWidth)/2);
	top=(int)((image.GetHeight()-m_nHeight)/2);

	//-- by iknow... 2006.5.24 --// MBCS lib 를 함께 사용하려....
	USES_CONVERSION;

//ads_printf("\n%d,%d,%d,%d",m_nvWidth,m_nvHeight,m_nWidth,m_nHeight);
	image.Crop(left,top,left+m_nWidth,top+m_nHeight);
	image.Save(CT2A(m_strTempFile), CXIMAGE_FORMAT_JPG);

	srcDC.SelectObject(pOldBitmap);		
	if(bitmap.m_hObject) bitmap.DeleteObject();	
	DeleteDC(srcDC);	
}

void CApAlphaImage::DrawTileImage(CDC* pDC)
{
	//-- by iknow... 2006.5.24 --// MBCS lib 를 함께 사용하려....
	USES_CONVERSION;

	CxImage image;
	if(m_strImageFile.Find(_T(".BMP"))>0)		image.Load(CT2A(m_strImageFile), CXIMAGE_FORMAT_BMP);
	else if(m_strImageFile.Find(_T(".JPG"))>0)	image.Load(CT2A(m_strImageFile), CXIMAGE_FORMAT_JPG);
	else if(m_strImageFile.Find(_T(".PNG"))>0)	image.Load(CT2A(m_strImageFile), CXIMAGE_FORMAT_PNG);
	else if(m_strImageFile.Find(_T(".TIF"))>0)  image.Load(CT2A(m_strImageFile), CXIMAGE_SUPPORT_TIF);
	
	int tx,ty;

	tx=m_xpos;
	ty=m_nvHeight-m_ypos;

	CRect srcRect(m_xpos,m_nvHeight-m_ypos,m_xpos+m_hwidth,m_nvHeight-m_ypos-m_hheight);

	int hsum=m_nvHeight-m_ypos;
	for(;;){
		for(;;){
			CRect rect(tx,ty-m_hheight,tx+m_hwidth,ty);
			if(tx>m_nvWidth) break;
			image.Stretch(pDC->m_hDC ,rect);
			tx+=m_hwidth;			
		}
		tx=m_xpos;
		
		ty-=m_hheight;
		if(ty<0) break;		
	}
}

void CApAlphaImage::CreateImage()
{	
	CView* pView=acedGetAcadDwgView();
	CDC* pDC=pView->GetDC();
	
	CRect rect(0,0,m_nWidth,m_nHeight);

	CBitmap bitmap;
	CDC srcDC;	
	
	srcDC.CreateCompatibleDC(pDC);		
	
	bitmap.CreateCompatibleBitmap(pDC,m_nWidth,m_nHeight);
	CBitmap* pOldBitmap=srcDC.SelectObject(&bitmap);	
	
	if(m_nMode==0){
		CBrush	brBackground(m_fillColor);		
		srcDC.FillRect(rect, &brBackground);
	}
	else if(m_nMode==1){
		DrawImage(m_strImageFile,srcDC.m_hDC ,rect);
	}
	else if(m_nMode==2){		
		DrawHatchImage(&srcDC);
	}
	

	BLENDFUNCTION blendFunc = {AC_SRC_OVER, 0, m_nOpacity, 0 };
	AlphaBlend(pDC->m_hDC,m_xpos,m_ypos,m_nWidth,m_nHeight, srcDC.m_hDC,0,0,m_nWidth,m_nHeight,blendFunc);	
			
	srcDC.SelectObject(pOldBitmap);		
	if(bitmap.m_hObject) bitmap.DeleteObject();	
	DeleteDC(srcDC);	
	
}


void CApAlphaImage::DrawImage(CString filename,HDC& hDC,CRect rect)   
{	
	//-- by iknow... 2006.5.24 --// MBCS lib 를 함께 사용하려....
	USES_CONVERSION;

	CxImage  image;	
	if(filename.Find(_T(".BMP"))>0)			image.Load(CT2A(filename), CXIMAGE_FORMAT_BMP);
	else if(filename.Find(_T(".JPG"))>0)	image.Load(CT2A(filename), CXIMAGE_FORMAT_JPG);
	else if(filename.Find(_T(".PNG"))>0)	image.Load(CT2A(filename), CXIMAGE_FORMAT_PNG);
	else if(filename.Find(_T(".TIF"))>0)    image.Load(CT2A(filename), CXIMAGE_SUPPORT_TIF);

	if(image.IsValid()){
		image.Stretch(hDC,rect);		
	}
}

void CApAlphaImage::DrawHatchImage(CDC* pDC)   
{

#if !defined (_ACR15) && !defined (_ACR19) && !defined (_ACR23)

	CAcGradientThumbnailEngine* pGrad;

	pGrad=createGradientThumbnailEngine();
	pGrad->gradientThumbnailsSetStartColor(ConvertToACEC(m_hi.startColor));		
	pGrad->gradientThumbnailsSetStopColor(ConvertToACEC(m_hi.endColor));
	pGrad->gradientThumbnailsSetRotation(m_hi.angle);		

	if(m_hi.bShift) pGrad->gradientThumbnailsSetShift(true);		
	else	        pGrad->gradientThumbnailsSetShift(false);		

	pGrad->gradientThumbnailsRender();	

	CBitmap bitmap;
	CDC srcDC;	
	
	srcDC.CreateCompatibleDC(pDC);		
	
	bitmap.CreateCompatibleBitmap(pDC,56,56);
	CBitmap* pOldBitmap=srcDC.SelectObject(&bitmap);	
	
	pGrad->gradientThumbnailsDrawBitmap(m_hi.gradientType,srcDC.m_hDC ,1,1); 			
	
	// ryu code -> 좌측에 수직으로 조금 덜 그려지는 것을 해결하기 위해
	//pDC->StretchBlt(1, 0, m_nWidth, m_nHeight, &srcDC, 1, 1, 54,54,SRCCOPY);		
	pDC->StretchBlt(0, 0, m_nWidth, m_nHeight, &srcDC, 2, 1, 54,54,SRCCOPY);

	srcDC.SelectObject(pOldBitmap);		
	if(bitmap.m_hObject) bitmap.DeleteObject();	
	DeleteDC(srcDC);	

#endif//_ACR15

}

AcCmEntityColor CApAlphaImage::ConvertToACEC(COLORREF col)
{
	AcCmEntityColor rcol;	
	rcol.setRGB(GetRValue(col), GetGValue(col), GetBValue(col));
	/*rcol.setRed(GetRValue(col));
	rcol.setGreen(GetGValue(col));
	rcol.setBlue(GetBValue(col));*/

	return rcol;
}


BOOL CApAlphaImage::SaveToBmp()
{
	CView* pView=acedGetAcadDwgView();
	CDC* pDC=pView->GetDC();

	CFileFind finder;
	for(;;){
		m_strTempFile=GetTempBmpFileName();
		if(!finder.FindFile(m_strTempFile)) break;
	}

	
	CBitmap 	bitmap;	
	CDC 		memDC;	

	memDC.CreateCompatibleDC(pDC); 

	bitmap.CreateCompatibleBitmap(pDC, m_nWidth,m_nHeight);	
	CBitmap* pOldBitmap = memDC.SelectObject(&bitmap);

	//memDC.StretchBlt(0, 0, m_nWidth,m_nHeight, pDC, m_xpos+1, m_ypos, m_nWidth,m_nHeight,SRCCOPY); 
	memDC.BitBlt(0, 0, m_nWidth,m_nHeight, pDC, m_xpos, m_ypos, SRCCOPY); 

	CxImage image;

	//-- by iknow... 2006.5.24 --// MBCS lib 를 함께 사용하려....
	USES_CONVERSION;

	image.CreateFromHBITMAP((HBITMAP)bitmap);
	image.Save(CT2A(m_strTempFile), CXIMAGE_FORMAT_BMP);

	memDC.SelectObject(pOldBitmap);	
	if(bitmap.m_hObject) bitmap.DeleteObject();	
	DeleteDC(memDC);	

	return TRUE;
}


CString CApAlphaImage::GenGUID()
{
	GUID guid;
	CoCreateGuid(&guid);

#if defined(_UNICODE) || defined(UNICODE)	//-- by iknow... 2006.5.24 --//
	RPC_WSTR str;
#else
	LPBYTE str;
#endif

	UuidToString((UUID*)&guid, &str);
	
	CString unique((LPTSTR)str);

	RpcStringFree(&str);

	unique.Replace(_T("-"), _T(""));
		
	unique.MakeUpper();
	return unique;
}

CString CApAlphaImage::GetTempBmpFileName()
{
	/*
	char szTempFileName[256];	

	CTime t = CTime::GetCurrentTime();
	CString s = t.Format( "%y%m%d%H%M%S" );
	DWORD time=atol((LPCTSTR)s);
	
	ltoa(time,szTempFileName,16);
	
	CString strTemp;
	strTemp.Format("%s\\_AP%s.bmp",gapImageTempPath,strupr(szTempFileName));
	*/
	CString strTemp;
	strTemp.Format(_T("%s\\_AP%s.bmp"),gapImageTempPath,GenGUID());	

	return strTemp;
}

CString CApAlphaImage::GetTempJpgFileName()
{
	/*
	char szTempFileName[256];

	CTime t = CTime::GetCurrentTime();
	CString s = t.Format( "%y%m%d%H%M%S" );
	DWORD time=atol((LPCTSTR)s);
	
	ltoa(time,szTempFileName,16);

	CString strTemp;
	strTemp.Format("%s\\_AP%s.jpg",gapImageTempPath,strupr(szTempFileName));
	*/
	CString strTemp;
	strTemp.Format(_T("%s\\_AP%s.jpg"),gapImageTempPath,GenGUID());	

	return strTemp;
}