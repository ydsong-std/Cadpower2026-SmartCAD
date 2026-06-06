#include "stdafx.h"
#include "ApShadeDlg.h"
#include "ApCommonVars.h"
#include "ApAlphaImage.h"
#include "ApXdata.h"
#include "ApRasterImage.h"

#define streq(s,t) (_tcscmp((s),(t))==0)	

void ApCmdShadeImage();
void ApDrawShadeImage(CApShadeDlg& dlg,AcGePoint3dArray pa);
void ApAddShadeImageXdata(AcDbObjectId imageId,COLORREF col,int nOpacity);
BOOL ApGetZoomBox(AcGePoint3dArray pa,AcGePoint3dArray& zoomBox);
BOOL ApCheckZoom(AcGePoint3dArray boundBox);
BOOL ApGetObjectList(AcGePoint3d pt1,AcGePoint3d pt2,AcDbObjectIdArray& eidArr);
void ApPolylineMode(AcGePoint3dArray& pa);
void ApBoxMode(AcGePoint3dArray& pa);
void ApSelectExMode(AcGePoint3dArray& pa);
void ApInternalPointMode(AcGePoint3dArray& pa);
BOOL ApFindBoundary(AcGePoint3d bpt,AcDbObjectId& bId);
AcDbObjectId ApGetEntLast();

extern void ApGetPolyPoints(AcDbObjectId eid,AcGePoint3dArray& pa);
extern void ApHatchImageStretch(AcGePoint3dArray pa);
extern void ApGetBoundBoxInfo(AcGePoint3dArray pa,AcGePoint3dArray& boundBox,double& boundWidth,double& boundHeight);
extern void ApSetEntityVisibility(AcDbObjectIdArray idArr,BOOL bVisible);

int		CompareDescending(const void *a, const void *b);
int		CompareAscending(const void *a, const void *b);

int CompareAscending(const void *a, const void *b)
{
  CString *pA = (CString*)a;
  CString *pB = (CString*)b;
  return (pA->Compare(*pB));
}

int CompareDescending(const void *a, const void *b)
{
  CString *pA = (CString*)a;
  CString *pB = (CString*)b;
  return (-1 * (pA->Compare(*pB)));
}



void ApCmdShadeImage()
{
	//-- by iknow... 2005.7.6 --//
	if (!CheckFunction())	return;

	CApShadeDlg dlg;

	CAcModuleResourceOverride useThis;	//-- by iknow... 2007.4.19 --//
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


		ApDrawShadeImage(dlg,pa);

		if(bZoom) xacZoomPrevious();
		
		if(idArr.length()>0) ApSetEntityVisibility(idArr,TRUE);
//-- by iknow... 2005.7.4 --//
		IMAGE_FRAME_CMD(1);
//		ads_command(RTSTR,"IMAGEFRAME",RTSTR,"ON",RTNONE);
		xacReset();

		if(nType!=0 && nType!=3) break;	
	}

}

BOOL ApGetObjectList(AcGePoint3d pt1,AcGePoint3d pt2,AcDbObjectIdArray& eidArr)
{
	ads_name ename;
	ads_name  ss;
	long  i = 0L;

	if(ads_ssget(_T("C"), asDblArray(pt1), asDblArray(pt2), NULL, ss) != RTNORM) return FALSE;	

	while(ads_ssname(ss, i, ename) == RTNORM){
		AcDbObjectId  objId;
		if(acdbGetObjectId (objId, ename)!=Acad::eOk){
			ads_ssfree(ss);
			return FALSE;    
		}
		
		if(xacGetEntityType(objId)!=XAC_IMAGE)	eidArr.append(objId);
		
  		i++;
	}
	ads_ssfree(ss);
	return TRUE;
}

BOOL ApCheckZoom(AcGePoint3dArray boundBox)
{
	Resbuf rb;
	ads_getvar(_T("SCREENSIZE"), &rb);	

	double screenWidth,screenHeight;

	screenWidth=rb.resval.rpoint[0];
	screenHeight=rb.resval.rpoint[1];

	AcGePoint3d pt1,pt2;
	acedDwgPoint ptIn1,ptIn2;
	CPoint ptOut1,ptOut2;	
	int minx,miny,maxx,maxy;
	
	pt1=boundBox[0];
	pt2=boundBox[2];

	for(int i=0;i<3;i++){
		ptIn1[i]=pt1[i];
		ptIn2[i]=pt2[i];	
	}
	
	acedCoordFromWorldToPixel(2,ptIn1,ptOut1);
	acedCoordFromWorldToPixel(2,ptIn2,ptOut2);	

	minx = ptOut1.x<ptOut2.x ? ptOut1.x:ptOut2.x;
	miny = ptOut1.y<ptOut2.y ? ptOut1.y:ptOut2.y;
	maxx = ptOut1.x>ptOut2.x ? ptOut1.x:ptOut2.x;
	maxy = ptOut1.y>ptOut2.y ? ptOut1.y:ptOut2.y;

	if(minx<0 || maxx>screenWidth) return TRUE;
	if(miny<0 || maxy>screenHeight) return TRUE;

	return FALSE;
}

BOOL ApGetZoomBox(AcGePoint3dArray pa,AcGePoint3dArray& zoomBox)
{
	AcGePoint3dArray boundBox;
	double boundWidth,boundHeight,boundLen;

	ApGetBoundBoxInfo(pa,boundBox,boundWidth,boundHeight);
	
	if(!ApCheckZoom(boundBox)) return FALSE;

	if(boundWidth>boundHeight) boundLen = boundWidth;
	else					   boundLen = boundHeight;

	boundBox[0]+=AcGeVector3d(-boundLen,-boundLen,0.0);
	boundBox[3]+=AcGeVector3d(-boundLen,boundLen,0.0);
	boundBox[1]+=AcGeVector3d(boundLen,-boundLen,0.0);
	boundBox[2]+=AcGeVector3d(boundLen,boundLen,0.0);

	zoomBox=boundBox;	

	return TRUE;
}


void ApDrawShadeImage(CApShadeDlg& dlg,AcGePoint3dArray pa)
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

	if(dlg.GetApplyOpacity()) image.SetFillColor(dlg.GetColor(),dlg.GetOpacity()); 	
	else                      image.SetFillColor(dlg.GetColor(),100); 	

	image.SetClipBoundary(pa); 
	image.Draw(imageId);
	
	//xacChangeLayer(imageId,AP_CIMG_LAYER);

	if(dlg.GetApplyOpacity())	ApAddShadeImageXdata(imageId,dlg.GetColor(),dlg.GetOpacity());
	else						ApAddShadeImageXdata(imageId,dlg.GetColor(),-1);
}

void ApAddShadeImageXdata(AcDbObjectId imageId,COLORREF col,int nOpacity)
{
	ApXdata xd;

	xd.SetAppName(AP_APP_NAME);
	xd.SetObjectId(imageId);

	xd.Open(ApXdata::kForWrite);
	xd.RemoveXdata();
	xd.AddXdata(_T("AP_SHADE_IMAGE"));	

	CString strVal;
	strVal.Format(_T("%d"),col);	
	xd.AddXdata((LPCTSTR)strVal);
	xd.AddXdata(nOpacity);	
	xd.Close();
}

void ApBoxMode(AcGePoint3dArray& pa)
{
	AcGePoint3d pt1,pt2;

	xacSetVarInt(_T("OSMODE"),XAC_OS_INT+XAC_OS_END);

	if(xacGetPoint(_T("\n>> 시작점 입력:"),pt1)!=RTNORM) return;	
	if(xacGetCorner(pt1,_T("\n>> 코너점 입력:"),pt2)!=RTNORM) return;	
	
	double minx,miny,maxx,maxy;

	minx = pt1.x<pt2.x ? pt1.x:pt2.x;
	miny = pt1.y<pt2.y ? pt1.y:pt2.y;
	maxx = pt1.x>pt2.x ? pt1.x:pt2.x;
	maxy = pt1.y>pt2.y ? pt1.y:pt2.y;

	pa.append(AcGePoint3d(minx,miny,0.0));
	pa.append(AcGePoint3d(maxx,miny,0.0));
	pa.append(AcGePoint3d(maxx,maxy,0.0));
	pa.append(AcGePoint3d(minx,maxy,0.0));
}

void ApSelectMode(AcGePoint3dArray& pa)
{
	AcDbObjectId eid;
	AcGePoint3d pt;

	if(!xacSelectEntity(_T("\n>> 경계선(Polyline) 선택:"),eid,pt)) return;		
	
	if(xacGetEntityType(eid)!=XAC_POLYLINE){
		ads_printf(_T("\n폴리선이 아닙니다."));	
		return;
	}
	ApGetPolyPoints(eid,pa);
}


void ApPolylineMode(AcGePoint3dArray& pa)
{
	AcGePoint3dArray tpa;
	AcGePoint3d bpt,pt;
	TCHAR kwd[50];	
	int rc;

	xacSetVarInt(_T("OSMODE"),XAC_OS_INT+XAC_OS_END);

	if(xacGetPoint(_T("\n>> 시작점 입력:"),bpt)!=RTNORM) return ;	
	tpa.append(bpt);

	for(;;){	
		if(tpa.length()>2)
			rc=xacGetPoint(bpt,_T("\n>> Undo/닫기(C)/<다음점 입력:>:"),_T("Undo Close"),pt,kwd);	
		else
			rc=xacGetPoint(bpt,_T("\n>> Undo/<다음점 입력:>:"),_T("Undo"),pt,kwd);	

		if(rc==RTNORM){
			tpa.append(pt);
			xacGrLine(bpt,pt,7);
			bpt=pt;
		}
		else if(rc==RTKWORD){
			if(streq(kwd, _T("Undo"))){ 				
				if(tpa.length()>1){
					tpa.removeLast();
					bpt=tpa.last();
					ads_redraw(NULL,0);

					for(int i=1;i<tpa.length();i++){
						xacGrLine(tpa[i-1],tpa[i],7);
					}
				}
			}
			else if(streq(kwd, _T("Close"))){	
				break;
			}
		}
		else{
			pa.removeSubArray(0,pa.length()-1);
			ads_redraw(NULL,0);
			return;		
		}
	}
	xacGrLine(bpt,tpa[0],7);
	ads_redraw(NULL,0);

	if(tpa.length()<=2){
		ads_printf(_T("\n입력한 점은 최소한 3개 이상이어야 합니다."));	
		return;
	}	
	
	if(tpa.first()==tpa.last()){
		tpa.removeLast();
	}

	pa=tpa;
}

void ApInternalPointMode(AcGePoint3dArray& pa)
{
	AcGePoint3d ipt;
	AcDbObjectId eid;
	
	if(xacGetPoint(_T("\n>> 내부점 선택:"),ipt)!=RTNORM) return;	

	if(!ApFindBoundary(ipt,eid)){
		ads_printf(_T("\n경계선을 찾을수 없습니다."));	
		xacReset();
		return;
	}
	ApGetPolyPoints(eid,pa);	
	xacEraseEntity(eid);
}

BOOL ApFindBoundary(AcGePoint3d bpt,AcDbObjectId& bId)
{
	AcDbObjectId oldId,newId;

	oldId=ApGetEntLast();
	
	ads_command(RTSTR,_T("-boundary"),RTPOINT,asDblArray(bpt),RTSTR,_T(""),RTNONE);	

	newId=ApGetEntLast();
	if(oldId!=newId){
		bId=newId;
		return TRUE;
	}
	return FALSE;
}

AcDbObjectId ApGetEntLast()
{	
	ads_name last;
	AcDbObjectId newId;	
	
	ads_entlast(last);
	acdbGetObjectId(newId, last);

	return newId;
}

