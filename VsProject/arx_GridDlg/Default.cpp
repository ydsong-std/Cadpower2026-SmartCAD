// Default.cpp : Defines the initialization routines for the DLL.
//

#include "stdafx.h"
#include <afxdllx.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#include "AcExtensionModule.h"
#include "griddlg.h"


//-- by iknow... 2004.12.13 --//	refactoring...
//#include "aced.h"
//#include "swlock.h"
//#include "isActiveCmd.h"
//#include "CVar.h" // added by lado
//#include "extDxfLib.h"


#include "math.h"


#ifndef GMRADIAN
#define GMRADIAN 0.017453288888889
#endif

extern "C" int ads_queueexpr(TCHAR *lisp); 

BOOL PointGrid(double, UINT, UINT, int, int);
BOOL WindowGrid(double, UINT, int, int);
BOOL MakeLine(ads_name &ename, ads_point spt, ads_point ept, TCHAR *layer, int layercolor); 
void SetPoint(ads_point dest, ads_point src);
void OffsetPoint(ads_point src, ads_real x, ads_real y, ads_real z, ads_point dest);
void DeleteGridEntity(bool send);

BOOL AddEntityToSel(ads_name &sname, ads_name ename)
{
	if (ads_name_nil(ename)) return TRUE;
	int status = ads_ssadd(ename, sname, sname);
	if (status != RTNORM) {
		ads_fail(_T(" ads_ssadd fail.\n")); 
		return FALSE;
	}
	return TRUE;
}

//void CallGridErase()
extern "C" void GridErase()
{
	//AcadCmdView(FALSE);
	CmdEchoOnOff(0); // modified by lado
	DeleteGridEntity(true);
	//AcadCmdView(TRUE);
	CmdEchoOnOff(1); // modified by lado
}

//void CallGridDlg()
extern "C" void GridDraw()
{
	ads_printf(_T("\n>> Grid Draw...")); 

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	CString DwgName;
	if (isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName); 
		return;
	}

	int color1, color2;
	BOOL status = TRUE;

	CAcModuleResourceOverride thisResource;
	CGridDlg GridDlg(CWnd::FromHandle(adsw_acadMainWnd()));

	if (GridDlg.DoModal() == IDOK) {
		//AcadCmdView(FALSE);
		CmdEchoOnOff(0); // modified by lado
		color1 = RgbAcad(GridDlg.m_color1);
		color2 = RgbAcad(GridDlg.m_color2);
		switch (GridDlg.m_drawmethod) {
		case 0 :
			DeleteGridEntity(false);
			status = PointGrid(GridDlg.m_space, GridDlg.m_divide, GridDlg.m_count, color1, color2);
			break;
		case 1 :
			DeleteGridEntity(false);
			status = WindowGrid(GridDlg.m_space, GridDlg.m_divide, color1, color2);
			break;
		case 2 : //격자 삭제
			DeleteGridEntity(true);
			status = FALSE;
			//AcadCmdView(TRUE);
			CmdEchoOnOff(1); // modified by lado
			return;
		}
		if (status) {
			ads_command(RTSTR, _T("-layer"), RTSTR, _T("lo"),  
					RTSTR, _T("DEFPOINTS"), RTSTR, _T(""), RTNONE); 
		}
		//AcadCmdView(TRUE); //-->SendMessage에 의해서 컴멘드 옵션이 켜짐.
	}
}

void DrawOrderBack(ads_name sname)
{
	//AcadCmdView(FALSE);
	CmdEchoOnOff(0); // modified by lado
	//안먹힘 다음 코드는.... ==> R15에서는 먹힘..
	ads_command(RTSTR, _T("draworder"), RTPICKS, sname, RTSTR, _T(""), RTSTR, _T("back"), 0); 

	//다음의 문제는 큐를 너무 발생시키다 보니 다운 발생... 사후 처리 필요..
	//ads_queueexpr("(command \"draworder\" \"p\" \"\" \"b\")");
	//ads_queueexpr("(command \"cmdecho\" 1)");

	/*ads_command(RTSTR, "select", RTPICKS, sname, RTSTR, "", 0);
	//다음 코드가 가진 문제는 Copy & Paste이다 보니 화면에 코드가 보임..
	CString cmd;
	cmd = _T("(command \"draworder\" \"p\" \"\" \"b\") ");
	COPYDATASTRUCT cmdMsg;
	cmdMsg.dwData = (DWORD)1;
	cmdMsg.cbData = (DWORD)_tcslen(cmd) + 1;
	cmdMsg.lpData = cmd.GetBuffer(cmd.GetLength()+1);
	SendMessage(adsw_acadMainWnd(), WM_COPYDATA, (WPARAM)adsw_acadMainWnd(),
		(LPARAM)&cmdMsg);*/
	//cmd = _T("(command \"cmdecho\" 1) ");
	//cmdMsg.cbData = (DWORD)_tcslen(cmd)+1;
	//cmdMsg.lpData = cmd.GetBuffer(cmd.GetLength()+1);
	//SendMessage(adsw_acadMainWnd(), WM_COPYDATA, (WPARAM)adsw_acadMainWnd(),
	//	(LPARAM)&cmdMsg); 
}

void DeleteGridEntity(bool send)
{
	struct resbuf *buf;

	buf = ads_tblsearch(_T("LAYER"), _T("Defpoints"), 0); 
	if (!buf) {
		if (send) ads_printf(_T("\n<*WARNING*> 격자가 존재하지 않습니다.\n")); 
		return;
	}
	ads_relrb(buf);
	ads_command(RTSTR, _T("-layer"), RTSTR, _T("unlock"), RTSTR, _T("DEFPOINTS"), RTSTR, _T(""), RTNONE); 
	
	struct resbuf *filter;
	ads_name ssname;

	filter = ads_buildlist(-4, _T("<and"),  
							RTDXF0, _T("LINE"), 
							8, _T("Defpoints"), 
							-4, _T("and>"), 
							NULL);
	if (!filter) {
		if (send) ads_fail(_T(" Create to filter.\n")); 
		return;
	}
	int status = ads_ssget(_T("X"), NULL, NULL, filter, ssname); 
	ads_relrb(filter);
	if (status == RTERROR) return;
	//status = ads_entdel(ssname); --> error 단일 개체만 주어져야 함.
	ads_command(RTSTR, _T("_erase"), RTPICKS, ssname, RTSTR, _T(""), 0); 
	ads_ssfree(ssname);
}

//direction : 1(좌하단)  2(좌상단)  3(우상단) 4(우하단)
BOOL DrawGrid(ads_point p, double space, UINT divide, UINT xcount, UINT ycount,
			  double xdist, double ydist, int direction, int color1, int color2)
{
	ads_name sname, ename;
	struct resbuf *ent=NULL, *ls=NULL;
	
	ads_point spt, ept, dspt, dept;
	UINT i, j, k, xmax, ymax;
	double dividespace, xradian, yradian;
	UINT dividecount;
	int status;

	ads_name_clear(sname);
	ads_ssadd(NULL, NULL, sname);

	switch (divide) {
	case 0 : 
		dividecount = 0;
		break;
	case 1 : //2
		dividecount = 2;
		dividespace = space / dividecount;
		break;
	case 2 : //4
		dividecount = 4;
		dividespace = space / dividecount;
		break;
	case 3 : //5
		dividecount = 5;
		dividespace = space / dividecount;
		break;
	case 4 : //10
		dividecount = 10;
		dividespace = space / dividecount;
		break;
	}

	if (direction == 1 || direction == 4)
		yradian = 90 * GMRADIAN;
	else yradian = 270 * GMRADIAN;
	if (direction == 1 || direction == 2)
		xradian = 0;
	else xradian = 180 * GMRADIAN;
	////draw X coordinates//////////////////////////////////////
	xmax = (UINT)floor(fabs(xdist)/dividespace);
	for (i=0,k=0; i<xcount+1; i++) {
		ads_polar(p, xradian, space*i, spt);
		OffsetPoint(spt, 0, ydist, 0, ept); 
		status = MakeLine(ename, spt, ept, _T("DEFPOINTS"), color1); 
		if (!status || !AddEntityToSel(sname, ename)) return FALSE;
		//if (!status) return FALSE;
		for (j=1; j < dividecount && k<xmax; j++, k++) {
			ads_polar(spt, xradian, dividespace*j, dspt);
			OffsetPoint(dspt, 0, ydist, 0, dept);
			status = MakeLine(ename, dspt, dept, _T("DEFPOINTS"), color2); 
			if (!status || !AddEntityToSel(sname, ename)) return FALSE;
			//if (!status) return FALSE;
		}
		k++;
	}
	////draw Y coordinates//////////////////////////////////////
	ymax = (UINT)floor(fabs(ydist)/dividespace);
	for (i=0, k=0; i<ycount+1; i++) {
		ads_polar(p, yradian, space*i, spt);
		OffsetPoint(spt, xdist, 0, 0, ept);
		status = MakeLine(ename, spt, ept, _T("DEFPOINTS"), color1); 
		if (!status || !AddEntityToSel(sname, ename)) return FALSE;
		//if (!status) return FALSE;
		for (j=1; j < dividecount && k<ymax; j++, k++) {
			ads_polar(spt, yradian, dividespace*j, dspt);
			OffsetPoint(dspt, xdist, 0, 0, dept);
			status = MakeLine(ename, dspt, dept, _T("DEFPOINTS"), color2); 
			if (!status || !AddEntityToSel(sname, ename)) return FALSE;
			//if (!status) return FALSE;
		}
		k++;
	}

	if (ads_name_nil(sname)) return FALSE;
	DrawOrderBack(sname);
	//ads_command(RTSTR, "_draworder", 0);
	//ads_command(RTPICKS, sname, RTSTR, "", RTSTR, "Back", 0);
	//ads_command(RTSTR, "_erase", RTPICKS, sname, RTSTR, "", 0);
	ads_ssfree(sname);
	return TRUE;
}

BOOL PointGrid(double space, UINT divide, UINT count, int color1, int color2)
{
	///////////////////////////////////////////////////////
	ads_point p;
	int status;

	status = GetPoint(NULL, _T("\n시작점: "), p); 

	if (status==RTNONE)	{
		p[X] = p[Y] = p[Z] = 0.0;
		status = RTNORM;
	}

	if (status!=RTNORM) return FALSE;

	//ads_printf("<%lf, %lf>\n", p[X], p[Y]);
	///////////////////////////////////////////////////////
	
	//1 (좌하단)  2(좌상단)  3(우상단) 4(우하단)
	return DrawGrid(p, space, divide, count, count, space*count, space*count, 1, color1, color2);
}

BOOL WindowGrid(double space, UINT divide, int color1, int color2)
{
	/////////////////////////////////////////////////////////////////////////
	int status, direction;
	ads_point p1, p2;
	status = GetPoint(NULL, _T("\n영역의 대각선 시작점: "), p1); 
	double xdist, ydist, mok, xxdist, yydist;
	UINT xcount, ycount;

	if (status==RTNONE)	{
		p1[X] = p1[Y] = p1[Z] = 0.0;
		status = RTNORM;
	}

	if (status!=RTNORM) return FALSE;
	
	//ads_printf("<%lf, %lf>\n", p1[X], p1[Y]);

	status = GetCorner(p1, _T("\n영역의 대각선 끝점: "), p2); 
	switch (status) {
	case RTNORM :
		//ads_printf("<%lf, %lf>\n", p2[X], p2[Y]);
		break;
	default : return FALSE;
	}
	/////////////////////////////////////////////////
	xxdist = xdist = p2[X] - p1[X];
	if (xdist < 0) xxdist = -xdist;
	yydist = ydist = p2[Y] - p1[Y];
	if (ydist < 0) yydist = -ydist;
	mok = xxdist / space;
	xcount = (UINT)floor(mok);
	mok = yydist / space;
	ycount = (UINT)floor(mok);
	if (xcount == 0 || ycount == 0) {
		ads_printf(_T("\n<*ERROR*> 격자를 그리기엔 영역이 너무 작습니다.\n")); 
		return FALSE;
	}
	if (p1[Y] > p2[Y]) {
		if (p1[X] > p2[X]) direction = 3; //우상단
		else direction = 2; //좌상단.
	} else {
		if (p1[X] > p2[X]) direction = 4; //우하단
		else direction = 1; //좌하단.
	}
	return DrawGrid(p1, space, divide, xcount, ycount, xdist, ydist, direction, color1, color2);
}
 
BOOL MakeLine(ads_name &ename, ads_point spt, ads_point ept, TCHAR *layer, int layercolor) 
{
	struct resbuf *ent;
	ads_point p210 = {0.0, 0.0, 1.0};

	ent = ads_buildlist(RTDXF0, _T("LINE"), 
						8, layer,
						10, spt,
						11, ept,
						62, layercolor,
						210, p210,
						RTNONE);
	if (ent == NULL) {
		ads_fail(_T(" Unable to create line list.\n")); 
		return FALSE;
	}
	if (ads_entmake(ent) != RTNORM) {
		ads_relrb(ent);
		ads_fail(_T(" Unable to create line entity.\n")); 
		return FALSE;
	}
	ads_relrb(ent);

	ads_entlast(ename);
	return TRUE;
	/*struct resbuf *buf;

	buf = ads_tblsearch("LAYER", "Defpoints", 0);
	if (!buf)
		ads_command(RTSTR, "_layer", RTSTR, "make", RTSTR, "Defpoints", RTSTR, "", 0);
	ads_command(RTSTR, "line", RTPOINT, spt, RTPOINT, ept, RTSTR, "", 0);
	ads_relrb(buf);
	return TRUE;*/
}

void SetPoint(ads_point dest, ads_point src)
{
	dest[X] = src[X];
	dest[Y] = src[Y];
	dest[Z] = src[Z];
}

void OffsetPoint(ads_point src, ads_real x, ads_real y, ads_real z, ads_point dest)
{
	dest[X] = src[X] + x;
	dest[Y] = src[Y] + y;
	dest[Z] = src[Z] + z;
}