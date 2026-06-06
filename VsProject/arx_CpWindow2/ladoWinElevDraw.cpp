// made by lado

#include "stdafx.h"			//-- by iknow... 2004.01.28 --//
#include "aced.h"

extern "C" {
void WindowSlidingElevDraw();
void WindowProjectElevDraw();
void WindowSlidingFixElevDraw();
void WindowFixSlidingElevDraw();
void WindowCurtainWallElevDraw();
}

static int g_nSelWED = 0;

extern "C" 
void WindowElevDraw()
{
	ads_printf(_T("\n>> 입면 창 그리기 (Window Elev Draw)...")); 

	//-- by iknow... 2005.7.6 --//
	if (!CheckFunction()) return;

	TCHAR prompt[256] = _T("\n슬라이딩 창(S)/프로젝트 창(P)/고정-슬라이딩 창(FS)/슬라이딩-고정 창(SF)/커튼월 창(C) "); 
	switch (g_nSelWED) {
	case 1: _tcscat(prompt, _T("<슬라이딩 창>")); break; 
	case 2: _tcscat(prompt, _T("<프로젝트 창>")); break; 
	case 3: _tcscat(prompt, _T("<고정-슬라이딩 창>")); break; 
	case 4: _tcscat(prompt, _T("<슬라이딩-고정 창>")); break; 
	case 5: _tcscat(prompt, _T("<커튼월 창>")); break; 
	}
	_tcscat(prompt, _T(": ")); 

	TCHAR buf[133]; 
	ads_initget(0, _T("S P FS SF C")); 
	int rc = ads_getkword(prompt, buf);
	if (rc == RTCAN) return;
	else if (rc == RTNORM) {
		if (_tcsicmp(buf, _T("S"))==0) g_nSelWED = 1; 
		else if (_tcsicmp(buf, _T("P"))==0) g_nSelWED = 2; 
		else if (_tcsicmp(buf, _T("FS"))==0) g_nSelWED = 3;
		else if (_tcsicmp(buf, _T("SF"))==0) g_nSelWED = 4; 
		else if (_tcsicmp(buf, _T("C"))==0) g_nSelWED = 5; 
		else return;
	}

	switch (g_nSelWED) {
	case 1: WindowSlidingElevDraw(); break;
	case 2: WindowProjectElevDraw(); break;
	case 3: WindowFixSlidingElevDraw(); break;
	case 4: WindowSlidingFixElevDraw(); break;
	case 5: WindowCurtainWallElevDraw(); break;
	}
} // added by lado
