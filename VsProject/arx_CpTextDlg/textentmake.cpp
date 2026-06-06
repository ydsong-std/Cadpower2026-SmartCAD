#include "stdafx.h"
#include "textentmake.h"

//#include "extDxfLib.h"


int TextEntMake(TCHAR *txt, ads_point p1, int halign, int valign, 
				double height, double width, double angle,
				TCHAR *style, TCHAR *layer, int layercolor) 
{
	struct resbuf *ent;//, *ls;
	ads_point p11;
	ads_point p210 = {0.0, 0.0, 1.0};
	
	if (halign != 0) {
		p11[X] = p1[X]; 
		p11[Y] = p1[Y]; 
		p11[Z] = p1[Z];
	} else {
		p11[X] = p11[Y] = p11[Z] = 0;
	}
	if (valign != 0) valign ++; //Bottom ¹«½Ã

	ent = ads_buildlist(RTDXF0, _T("TEXT"), 
						1, txt,
						7, style,
						8, layer,
						10, p1,
						11, p11,
						40, height,
						41, width,
						50, angle,
						62, layercolor,
						71, 0,
						72, halign,
						//73, valign,
						210, p210,
						RTNONE);
	if (ent == NULL) {
		ads_fail(_T("Unable to create text buffer.\n")); 
		return FALSE;
	}
	if (ads_entmake(ent) != RTNORM) {
		ads_relrb(ent);
		ads_fail(_T("Unable to create text entity.\n")); 
		return FALSE;
	}
	ads_relrb(ent);
	return TRUE;
}
