//
// ObjectARX defined commands

#include "StdAfx.h"
#include "StdArx.h"
#include "resource.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpVersion.h"
//#include "swlock.h"
//#include "IsActiveCmd.h"



void CenterDrawFunc();
void Offset2SideFunc();
void Text2ScriptFunc();
void Coord2TextFunc();
void ColumnElevDrawFunc();
void ColumnElevDraw2Func();
void TileDrawFunc();
void GroundSymbolDrawFunc();
void RubbleSymbolDrawFunc();


//-- by iknow... 2004.07.06 --//
bool InitCheck()
{
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return false;
	}	

	CString DwgName;
	if (isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName);	
		return false;
	}

	return true;
}

int CallCpHelp(LPCTSTR lpszCommand)
{
	CString path = acpxLocation() + HELP_FILE_NAME;
	CString dllPath = acpxLocation(2) + _T("\\CallCpHelp.dll");
	typedef int (*CallFunc) (LPCTSTR, LPCTSTR);	
	HINSTANCE hModule = ::LoadLibrary(dllPath);
	if (!hModule) return -1;

	CallFunc lpCallFunc = (CallFunc) ::GetProcAddress(hModule, "CallCpHelp");
	if (!lpCallFunc) { ::FreeLibrary(hModule); return -1; }

	int ret = lpCallFunc(lpszCommand, path);

	::FreeLibrary(hModule);
	return ret;
}

void ladoSettings(bool bInit)
{
	static struct resbuf rbCMDECHO, rbBLIPMODE, rbDIMZIN;
	struct resbuf rbNull;
	rbNull.restype = RTSHORT;
	rbNull.resval.rint = 0;
	if (bInit) {
		ads_getvar(_T("CMDECHO"), &rbCMDECHO);	
		ads_getvar(_T("BLIPMODE"), &rbBLIPMODE);	
		ads_getvar(_T("DIMZIN"), &rbDIMZIN);	

		ads_setvar(_T("CMDECHO"), &rbNull);	
		ads_setvar(_T("BLIPMODE"), &rbNull);	
		ads_setvar(_T("DIMZIN"), &rbNull); // ads_rtos() 같은 함수를 사용할 때 필요..	
	}
	else {
		ads_setvar(_T("CMDECHO"), &rbCMDECHO);	
		ads_setvar(_T("BLIPMODE"), &rbBLIPMODE);	
		ads_setvar(_T("DIMZIN"), &rbDIMZIN);	
	}
}

// This is command 'CPCENTERDRAW'
void CenterDraw()
{
	ads_printf(_T("\n>> 중심점 그리기 (Center Point Draw)..."));	

	if (!InitCheck())	return;

	ladoSettings(true);

	CenterDrawFunc();

	ladoSettings(false);
}

// This is command 'CPOFFSET2SIDE'
void Offset2Side()
{
	ads_printf(_T("\n>> 양방향 Offset (Offset Both Side)..."));	

	if (!InitCheck())	return;

	ladoSettings(true);

	Offset2SideFunc();

	ladoSettings(false);
}

// This is command 'CPTEXT2SCRIPT'
void Text2Script()
{
	ads_printf(_T("\n>> 소숫점 이하 첨자로 쓰기 (Text to SuperScript/SubScript)..."));	

	if (!InitCheck())	return;

	ladoSettings(true);

	Text2ScriptFunc();

	ladoSettings(false);
}

// This is command 'CPCOORD2TEXT'
void Coord2Text()
{
	ads_printf(_T("\n>> 좌표값 쓰기 (Coordinates to Text)..."));	

	if (!InitCheck())	return;

	ladoSettings(true);

	Coord2TextFunc();

	ladoSettings(false);
}

// This is command 'CPCOLUMNELEVDRAW'
void ColumnElevDraw()
{
	ads_printf(_T("\n>> 입면 원기둥 그리기 (Column Elevation Draw)..."));	

	if (!InitCheck())	return;

	ladoSettings(true);

	//ColumnElevDrawFunc();
	ColumnElevDraw2Func();

	ladoSettings(false);
}

// This is command 'CPTILEDRAW'
void TileDraw()
{
	ads_printf(_T("\n>> 타일 그리기 (Tile Draw)..."));	

	if (!InitCheck())	return;

	ladoSettings(true);

	TileDrawFunc();

	ladoSettings(false);
}

// This is command 'CPGROUNDSYMBOLDRAW'
void GroundSymbolDraw()
{
	ads_printf(_T("\n>> 지반 표시 그리기 (Ground Symbol Draw)..."));	

	if (!InitCheck())	return;

	ladoSettings(true);

	GroundSymbolDrawFunc();

	ladoSettings(false);
}

// This is command 'CPRUBBLESYMBOLDRAW'
void RubbleSymbolDraw()
{
	ads_printf(_T("\n>> 잡석다짐 그리기 (Rubble Symbol Draw)..."));	

	if (!InitCheck())	return;

	ladoSettings(true);

	RubbleSymbolDrawFunc();

	ladoSettings(false);
}

bool CropFunc(AcDbObjectIdArray arrPrevId);

void Crop()
{
	if (!InitCheck())	return;

	ladoSettings(true);

	AcDbObjectIdArray temp;
	CropFunc(temp);

	ladoSettings(false);
}
