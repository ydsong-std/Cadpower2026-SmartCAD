#include "stdafx.h"
#include <afxdllx.h>
#include "NalDlg.h"
//#include "cp8layer.h"
#include "TextFunc.h" // added by lado

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "adsdlg.h"
//#include "cvar.h"
//#include "common.h" // modified by lado
//#include "swlock.h"
//#include "extDxfLib.h"
//#include "CpMacro.h" // added by lado

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


void NalProcess(CNalDlg &_Nal);

void NumAlphaDraw()
{
	ads_printf(_T("\n>> 영문 & 숫자 그리기.."));  


	if(!CheckFunction()) return;		//-- by iknow... 2004.02.17 --//

	CAcModuleResourceOverride thisResource;

	CNalDlg _Nal(CWnd::FromHandle(adsw_acadMainWnd()));

	if (_Nal.DoModal() != IDOK) return;

	AcDbObjectId layerId = acdbCurDwg()->clayer();

	//AcadCmdView(FALSE);
	CmdEchoOnOff(0); // modified by lado

	NalProcess(_Nal);

	//AcadCmdView(TRUE);
	CmdEchoOnOff(1); // modified by lado

	acdbCurDwg()->setClayer(layerId);
}

void NalProcess(CNalDlg &_Nal)
{
	BOOL FIRST = TRUE;
	int start, end, status;
	double angle = _Nal.m_angle;
	CString layer = _Nal.m_textlayer;
	double gab = _Nal.m_gab;
	double height = _Nal.m_textheight;
	int drawtype = _Nal.m_drawtype, drawmethod = _Nal.m_drawmethod;
	int inc = _Nal.m_inc;
	ads_point pt;
	double scale;
	TCHAR ch[100]; 
	VarGetReal(_T("LTSCALE"), scale); 
	height = height * scale;

	if (drawtype) {
		start = *_Nal.m_start.GetBuffer(0);
		end = *_Nal.m_end.GetBuffer(0);
	} else {
		start = _ttoi(_Nal.m_start); 
		end = _ttoi(_Nal.m_end); 
	}

	while (start <= end) {
		if (drawmethod) {
			if (FIRST) {
				status = GetPoint(NULL, _T("\n위치: "), pt); 
				if (status != RTNORM) return;
				FIRST = FALSE;
			} else {
				ads_polar(pt, DTR(angle), gab, pt);
			}
		} else {
			status = GetPoint(NULL, _T("\n위치: "), pt); 
			if (status != RTNORM) return;
		}
		//_makeCurLayer(layer);
		Make_Clayer(layer.GetBuffer(16)); // modified by lado
		layer.ReleaseBuffer(); // modified by lado
		if (drawtype) //Alphabet Draw
			_stprintf(ch, _T("%c"), start);  
		else _stprintf(ch, _T("%d"), start); 
		if (!drawmethod) 
			ads_command(RTSTR,_T("text"), RTSTR, _T("j"), RTSTR, _T("m"),  
				RTPOINT, pt, RTREAL, height, RTSTR, _T(""), RTSTR, ch, 0); 
		else ads_command(RTSTR,_T("text"), RTPOINT, pt, RTREAL, height,   
				RTSTR, _T(""), RTSTR, ch, 0); 
		if (drawtype) {
			if (start == _T('Z')) start = _T('a'); 
			else start += inc;
		} else start += inc;
	}
}
