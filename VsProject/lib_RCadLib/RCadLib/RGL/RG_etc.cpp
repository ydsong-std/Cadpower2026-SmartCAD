#include "stdafx.h"


//--- 현재 도면의 FullPath를 리턴한다.
CString rg_getCurDwgFile()
{
	CString sName, sPath;
	rg_VarGetString(_T("DWGNAME"), sName);
	rg_VarGetString(_T("DWGPREFIX"), sPath);

	return (sPath+sName);
}

CString rg_getCurDwgName()
{
	CString sName;
	rg_VarGetString(_T("DWGNAME"), sName);

	return sName;
}

CString rg_getProductName()
{
	CString productName;

	LPCTSTR pRegKey = NULL;
#if (defined(_ACR19)||defined(_ACR23))
	pRegKey = acdbHostApplicationServices()->getMachineRegistryProductRootKey();
#else
	pRegKey = acrxProductKey();
#endif

	rg_GetRegValue(HKEY_LOCAL_MACHINE, pRegKey, _T("ProductName"), productName);

	return productName;
}

//--- 화면을 Invalid 하게 한다.
void rg_acadInvalidate()
{
	CRect rect;
	GetWindowRect(adsw_acadMainWnd(), &rect);
	InvalidateRect(adsw_acadMainWnd(), &rect, false);
}

//--- 명령어를 set한다.
void rg_SetCommandString(LPCTSTR lpCommand, BOOL bRedraw)
{
	CString cmd = rg_SetStringSlash(lpCommand, false);
	COPYDATASTRUCT cmdMsg;
	cmdMsg.dwData = (DWORD)1;
	cmdMsg.cbData = (DWORD)_tcslen(cmd) + 1;
	cmdMsg.lpData = cmd.GetBuffer(cmd.GetLength()+1);

	SendMessage(adsw_acadMainWnd(), WM_COPYDATA, (WPARAM)adsw_acadMainWnd(), 
		(LPARAM)&cmdMsg);
	if (bRedraw)
		rg_acadInvalidate();
}

AcDb::LineWeight rg_GetLineWiehgt(CString str)
{
	if(str == _T("Default"))
		return AcDb::kLnWtByLwDefault;
	else if(str == _T("ByLayer"))
		return AcDb::kLnWtByLayer;
	else if(str == _T("ByBlock"))
		return AcDb::kLnWtByBlock;
	else if(str == _T("0.00"))
		return AcDb::kLnWt000;
	else if(str == _T("0.05"))
		return AcDb::kLnWt005;
	else if(str == _T("0.09"))
		return AcDb::kLnWt009;
	else if(str == _T("0.13"))
		return AcDb::kLnWt013;
	else if(str == _T("0.15"))
		return AcDb::kLnWt015;
	else if(str == _T("0.18"))
		return AcDb::kLnWt018;
	else if(str == _T("0.20"))
		return AcDb::kLnWt020;
	else if(str == _T("0.25"))
		return AcDb::kLnWt025;
	else if(str == _T("0.30"))
		return AcDb::kLnWt030;
	else if(str == _T("0.35"))
		return AcDb::kLnWt035;
	else if(str == _T("0.40"))
		return AcDb::kLnWt040;
	else if(str == _T("0.50"))
		return AcDb::kLnWt050;
	else if(str == _T("0.53"))
		return AcDb::kLnWt053;
	else if(str == _T("0.60"))
		return AcDb::kLnWt060;
	else if(str == _T("0.70"))
		return AcDb::kLnWt070;
	else if(str == _T("0.80"))
		return AcDb::kLnWt080;
	else if(str == _T("0.90"))
		return AcDb::kLnWt090;
	else if(str == _T("1.00"))
		return AcDb::kLnWt100;
	else if(str == _T("1.06"))
		return AcDb::kLnWt106;
	else if(str == _T("1.20"))
		return AcDb::kLnWt120;
	else if(str == _T("1.40"))
		return AcDb::kLnWt140;
	else if(str == _T("1.58"))
		return AcDb::kLnWt158;
	else if(str == _T("2.00"))
		return AcDb::kLnWt200;
	else if(str == _T("2.11"))
		return AcDb::kLnWt211;
	else
		return AcDb::kLnWtByLwDefault;
}

CString rg_GetLineWiehgt(AcDb::LineWeight acLW)
{
	switch(acLW)
	{
	case AcDb::kLnWtByLwDefault : return _T("Default");
	case AcDb::kLnWtByLayer : return _T("ByLayer");
	case AcDb::kLnWtByBlock : return _T("ByBlock");
	case AcDb::kLnWt000 : return _T("0.00");
	case AcDb::kLnWt005 : return _T("0.05");
	case AcDb::kLnWt009 : return _T("0.09");
	case AcDb::kLnWt013 : return _T("0.13");
	case AcDb::kLnWt015 : return _T("0.15");
	case AcDb::kLnWt018 : return _T("0.18");
	case AcDb::kLnWt020 : return _T("0.20");
	case AcDb::kLnWt025 : return _T("0.25");
	case AcDb::kLnWt030 : return _T("0.30");
	case AcDb::kLnWt035 : return _T("0.35");
	case AcDb::kLnWt040 : return _T("0.40");
	case AcDb::kLnWt050 : return _T("0.50");
	case AcDb::kLnWt053 : return _T("0.53");
	case AcDb::kLnWt060 : return _T("0.60");
	case AcDb::kLnWt070 : return _T("0.70");
	case AcDb::kLnWt080 : return _T("0.80");
	case AcDb::kLnWt090 : return _T("0.90");
	case AcDb::kLnWt100 : return _T("1.00");
	case AcDb::kLnWt106 : return _T("1.06");
	case AcDb::kLnWt120 : return _T("1.20");
	case AcDb::kLnWt140 : return _T("1.40");
	case AcDb::kLnWt158 : return _T("1.58");
	case AcDb::kLnWt200 : return _T("2.00");
	case AcDb::kLnWt211 : return _T("2.11");
	default: return _T("Default");
	}
}


//--- AcadCOlorDlg
//    defcolor : default color
//    bylayColor : bylayer color
int rg_GetAcadColor(short defcolor, short bylayColor)
{
	struct resbuf *arglist, *rslt=NULL; 
	short color=defcolor;

	arglist = ads_buildlist(RTSTR, _T("acad_colordlg"), 
		RTSHORT, defcolor, RTSHORT, bylayColor, 0);
	if (arglist != NULL)
	{
		int rc = ads_invoke(arglist, &rslt);
		if (rc == RTNORM && rslt!=NULL)
			color = rslt->resval.rint;

		ads_relrb(rslt);
		ads_relrb(arglist);
	}

	return color;
}

void rg_GetRGB(int color, int& R, int& G, int& B)
{
	unsigned long tmpColor = acedGetRGB(color);

	R = GetRValue(tmpColor);
	G = GetGValue(tmpColor);
	B = GetBValue(tmpColor);
}

COLORREF rg_GetRGB(int color)
{
	int r,g,b;
	rg_GetRGB(color,r,g,b);
	return RGB(r,g,b);
}

void rg_Agp2Ap(AcGePoint3d pt, ads_point& adsPt)
{
	adsPt[X] = pt.x;
	adsPt[Y] = pt.y;
	adsPt[Z] = pt.z;
}

void rg_Ap2Agp(ads_point adsPt, AcGePoint3d& pt)
{
	pt.x = adsPt[X];
	pt.y = adsPt[Y];
	pt.z = adsPt[Z];
}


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