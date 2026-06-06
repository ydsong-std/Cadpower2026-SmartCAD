#include "stdafx.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "extDxfLib.h"
//#include "cvar.h"
//#include "swlock.h"
//#include "CpMacro.h" // added by lado

//#include "postToDb.h"
#include "TextFunc.h" // added by lado


void _setBoxText();
int _getReal(TCHAR msg[], double& _VAL); 

double _HMAR=100, _VMAR=100;

void BoxTextDraw()
{
	ads_printf(_T("\n>> Box Text Draw..")); 

	if(!CheckFunction()) return;		//-- by iknow... 2004.02.17 --//	

	//AcadCmdView(FALSE);
	CmdEchoOnOff(0); // modified by lado
	double plinewid;
	VarGetReal(_T("PLINEWID"), plinewid); 
	_setBoxText();
	VarSetReal(_T("PLINEWID"), plinewid); 
	//AcadCmdView(TRUE);
	CmdEchoOnOff(1); // modified by lado
}

void _setBoxText()
{
	AcDbText *pText=NULL;
	TCHAR newstr[256], kwd[10], msg[256], *trace=NULL; 
	int status;
	ads_point pt;
	double textsize;
	ads_name ename;

	VarSetReal(_T("PLINEWID"), 0); 
	VarGetReal(_T("TEXTSIZE"), textsize); 
	ads_printf(_T("\n여백[수평(%.3lf),수직(%.3lf)]/문자높이(%.2lf)"),  
		_HMAR, _VMAR, textsize);
	while (1) {
		ads_initget(RSG_OTHER, _T("Z V H")); 
		status = GetPoint(NULL, _T("\n수평여백(Z)/수직여백(V)/문자높이(H)/<위치>: "), pt); 
		switch (status) {
		case RTCAN : return;
		case RTKWORD : 
			status = ads_getinput(kwd);
			if (status != RTNORM) continue;
			if (!_tcsicmp(kwd, _T("Z"))) { 
				_stprintf(msg, _T("\n수평여백<%.3lf>: "), _HMAR); 
				status = _getReal(msg, _HMAR);
				if (!status) return;
			} else if (!_tcsicmp(kwd, _T("V"))) { 
				_stprintf(msg, _T("\n수직여백<%.3lf>: "), _VMAR); 
				status = _getReal(msg, _VMAR);
				if (!status) return;
			} else if (!_tcsicmp(kwd, _T("H"))) { 
				VarGetReal(_T("TEXTSIZE"), textsize); 
				_stprintf(msg, _T("\n문자높이<%.3lf>: "), textsize); 
				status = _getReal(msg, textsize);
				if (!status) return;
				VarSetReal(_T("TEXTSIZE"), textsize); 
			} 

			continue;
			break;
		case RTNORM : break;
		default : return;
		}
		newstr[0] = _T('\0'); 
		status = ads_getstring(1, _T("\n문자열: "), newstr); 
		if (status != RTNORM) return;
		if (!newstr[0]) return;
		trace = newstr;
		while (*trace == _T(' ')) trace++; 
		if (!*trace) return; //공백만 들어왔을 경우
		double angle;
		status = GetAngle(pt, _T("\n각도<0>: "), &angle); 
		if (status == RTCAN) return;
		if (status != RTNORM) angle = 0;
		pText = new AcDbText(asPnt3d(pt), newstr);
		pText->setRotation(angle);
		postToDb(pText);
		ads_entlast(ename);
		//Box Draw
		struct resbuf *rb, *ls;
		ads_point p, pt1, pt2, pt3, pt4;
		rb = ads_entget(ename);
			
		ads_textbox(rb, pt1, pt2);
		double height, width, ang1, ang2, ang3, ang4;
		height = pt2[Y];
		width = pt2[X];
		ls = dxf(rb, 10);
		ads_point_set(ls->resval.rpoint, p);
		ls = dxf(rb, 50);
		ang1 = ls->resval.rreal;
		ang2 = ang1 + PI / 2;
		ang3 = ang1 - PI / 2;
		ang4 = ang1 + PI;

		ads_polar(p, ang3, _VMAR, pt2);
		ads_polar(pt2, ang4, _HMAR, pt1);
		width = width + _HMAR*2;
		height = height + _VMAR*2;
		ads_polar(pt1, ang1, width, pt2);
		ads_polar(pt1, ang2, height, pt4);
		ads_polar(pt2, ang2, height, pt3);
		//ads_command(RTSTR, "pline", RTPOINT, pt1, RTPOINT, pt2, 
		//		RTPOINT, pt3, RTPOINT, pt4, RTSTR, "c", 0);
		ads_relrb(rb);
		AcDbPolyline *pPoly = new AcDbPolyline;
		pPoly->addVertexAt(0, asPnt2d(pt1));
		pPoly->addVertexAt(1, asPnt2d(pt2));
		pPoly->addVertexAt(2, asPnt2d(pt3));
		pPoly->addVertexAt(3, asPnt2d(pt4));
		pPoly->setClosed(Adesk::kTrue);
		pPoly->setThickness(0);
		postToDb(pPoly);
	}
}

int _getReal(TCHAR msg[], double& _VAL) 
{
	double value;
	int status = ads_getreal(msg, &value);
	if (status == RTCAN) return 0;
	if (status != RTNORM) return 1;
	_VAL = value;
	return 1;
}