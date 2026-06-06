#include "stdafx.h"
//#include "..\\RG_Header.h"


//--- PickBox 크기를 얻는다.

double rg_getPickBoxSize()
{
	double viewr;
	RgPoint screenpt;
	rg_getSysVar(_T("VIEWSIZE"), viewr);
	rg_getSysVar(_T("SCREENSIZE"), screenpt);
	
	return (viewr / screenpt.m_y)*5;
}

//--- 현재 화면의 Min/Max를 얻는다.

void rg_getScreenMBox(RgPoint& min, RgPoint& max)
{
	RgPoint pcen, pst;
	double scrnx, scrny;
	double vwszx, vwszy;

	rg_getSysVar(_T("VIEWCTR"), pcen);      // view center
	rg_getSysVar(_T("SCREENSIZE"), pst);    // 

	scrnx=pst.m_x;
	scrny=pst.m_y;
	rg_getSysVar(_T("VIEWSIZE"), vwszy);
	vwszx = (scrnx * vwszy)/scrny;

	min.Set(pcen.m_x - (vwszx/2.0), pcen.m_y - (vwszy/2.0));
	max.Set(pcen.m_x + (vwszx/2.0), pcen.m_y + (vwszy/2.0));
}


void rg_DrawLine(RgPoint p1, RgPoint p2, int color, BOOL bHightLight)
{
	acedGrDraw(rg_xAdspt(p1), rg_xAdspt(p2), color, bHightLight);
}


COLORREF gf_getRGB(int color)
{
	switch(color){
		case 0:  return  RGB(0,0,0);		// BLACK
		case 1:  return  RGB(255,0,0);		// RED
		case 2:  return  RGB(255,255,0);	// YELLOW
		case 3:  return  RGB(0,255,0);		// GREEN
		case 4:  return  RGB(0,255,255);	// CYAN
		case 5:  return  RGB(0,0,255);		// BLUE
		case 6:  return  RGB(255,0,255);	// MAGENTA
		case 7:  return  RGB(255,255,255);	// WHITE
		case 8:	 return  0xa9a9a9;			// 회색
		}
	return RGB(0,0,0);
}

CPoint gf__getScreenPoint(RgPoint pt)
{
	int iWinNnum = acedGetWinNum(0, 0);

	CPoint ptOut;
	acedCoordFromWorldToPixel(iWinNnum, rg_xAdspt(pt), ptOut);
	return ptOut;
}

void gf__DrawLineDC(RgPoint ps, RgPoint pe, int color, int penthk)
{
	CPoint p1,p2;
	p1 = gf__getScreenPoint(ps);
	p2 = gf__getScreenPoint(pe);

	CPen pNewPen(PS_SOLID, penthk, gf_getRGB(color));
	CDC* pDC = (CDC*)acedGetAcadDwgView()->GetDC();

	CPen *pOldPen;
	pOldPen=pDC->SelectObject(&pNewPen);

	pDC->MoveTo(p1);
	pDC->LineTo(p2);

	pDC->SelectObject(pOldPen);
}

//--- 지정하는 화일이 현재 open되어 있으면 해당하는 pDocument를 리턴한다.

AcApDocument* rg_getDocument(LPCTSTR lpsDwgFile)
{
	CString sFileName;
    AcApDocument* pDoc= NULL;
    AcApDocumentIterator* pDocIter = acDocManager->newAcApDocumentIterator();
    for ( ; !pDocIter->done(); pDocIter->step()) 
	{
        pDoc = pDocIter->document();
		sFileName = pDoc->fileName();  sFileName.MakeUpper();
		if (sFileName==lpsDwgFile)
			break;
		pDoc= NULL;
    }
    delete pDocIter;

	return pDoc;
}


//----------------------------------------------------------------
// 현재 도면에서 pt를 중심으로 width, height만큼 zoom한다.
//----------------------------------------------------------------
void rg_SetZoomView(ads_point pt, double width, double height)
{
	AcDbViewTableRecord view;
	struct resbuf rb;
	struct resbuf wcs, dcs, ccs; // acedTrans coord system flags
	ads_point vpDir;
	ads_point ptmax;
	AcGeVector3d viewDir;
	AcGePoint2d cenPt;
	ads_real lenslength, viewtwist, frontz, backz;
	ads_point target;
	int /*viewmode,*/tilemode, cvport; // Get window to zoom to:
	//double mgnf = width > height ? width : height;

	wcs.restype = RTSHORT; // WORLD coord system flag
	wcs.resval.rint = 0;
	ccs.restype = RTSHORT; // CURRENT coord system flag
	ccs.resval.rint = 1;
	dcs.restype = RTSHORT; // DEVICE coord system flag
	dcs.resval.rint = 2; // Get the 'VPOINT' direction vector

	acedGetVar(_T("VIEWDIR"), &rb);
	acedTrans(rb.resval.rpoint, &ccs, &wcs, 0, vpDir);
	viewDir.set(vpDir[X], vpDir[Y], vpDir[Z]);
	acedTrans(pt, &ccs, &dcs, 0, ptmax);

	// set center point of view
	cenPt[X] = ptmax[X];
	cenPt[Y] = ptmax[Y];
	view.setCenterPoint(cenPt);
	view.setViewDirection(viewDir);

	//ads_point pp;
	//rg_VarGetPoint(_T("SCREENSIZE"), pp);	

	view.setHeight(height);
	view.setWidth(width);

	// get and set other properties
	acedGetVar(_T("LENSLENGTH"), &rb);
	lenslength = rb.resval.rreal;
	view.setLensLength(lenslength);

	acedGetVar(_T("VIEWTWIST"), &rb);
	viewtwist = rb.resval.rreal;
	view.setViewTwist(viewtwist);

	acedGetVar(_T("FRONTZ"), &rb);
	frontz = rb.resval.rreal;

	acedGetVar(_T("BACKZ"), &rb);
	backz = rb.resval.rreal;

	view.setPerspectiveEnabled(false);
	view.setFrontClipEnabled(false);
	view.setBackClipEnabled(false);
	view.setFrontClipAtEye(false);

	acedGetVar(_T("TILEMODE"), &rb);
	tilemode = rb.resval.rint;

	acedGetVar(_T("CVPORT"), &rb);
	cvport = rb.resval.rint;

	// Paperspace flag
	bool paperspace = ((tilemode == 0) && (cvport == 1)) ? Adesk::kTrue :Adesk::kFalse;
	view.setIsPaperspaceView(paperspace);
	if (Adesk::kFalse == paperspace) {
		view.setFrontClipDistance(frontz);
		view.setBackClipDistance(backz);
	}
	else {
		view.setFrontClipDistance(0.0);
		view.setBackClipDistance(0.0);
	}

	acedGetVar(_T("TARGET"), &rb);
	acedTrans(rb.resval.rpoint, &ccs, &wcs, 0, target);
	view.setTarget(AcGePoint3d(target[X], target[Y], target[Z]));

	// update view
	acedSetCurrentView( &view, NULL );
}