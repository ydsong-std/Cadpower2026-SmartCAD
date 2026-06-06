#include "stdafx.h"
//#include "getAppPath.h"
#include "CpVersion.h" // modified by lado

#define __MODDLG	"CpWallMod.Dll"
#define __WOTDLG	"CpWot.Dll"

int callModDlg()
{
	typedef int (*CallFunc)();
	HINSTANCE hDll;
//	hDll = LoadLibrary(getCadpowerLocation()+__MODDLG);
	hDll = LoadLibrary(GetCadpowerLocation(2) + "\\" + __MODDLG); // modified by lado
	if (!hDll) return -1;
	CallFunc lpCallFunc=NULL;
	lpCallFunc = (CallFunc)GetProcAddress(hDll, "CallWallEndCapDlg");
	if (!lpCallFunc) return -1;
	int type = lpCallFunc();
	FreeLibrary(hDll);
	return type;
}

/************
bTHRESHOLD : 문턱 그리기 여부
bWALL     : 벽 끝과의 거리 설정 여부
DIST      : 벽 끝과의 거리
WIDTH     : 개구부 너비
*************/
int callWotDlg(BOOL& bTHRESHOLD, BOOL& bWALL, double& DIST, double& WIDTH)
{
	typedef int (*CallFunc)(BOOL&, BOOL&, double&, double&);
	HINSTANCE hDll;
//	hDll = LoadLibrary(getCadpowerLocation()+__WOTDLG);
	hDll = LoadLibrary(GetCadpowerLocation(2) + "\\" + __WOTDLG); // modified by lado
	if (!hDll) return -1;
	CallFunc lpCallFunc=NULL;
	lpCallFunc = (CallFunc)GetProcAddress(hDll, "CallWotDlg");
	if (!lpCallFunc) return -1;
	int status = lpCallFunc(bTHRESHOLD, bWALL, DIST, WIDTH);
	FreeLibrary(hDll);
	return status;
}