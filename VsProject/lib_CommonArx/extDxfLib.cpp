#include "stdafx.h"
#include "dbsymtb.h"
#include "aced.h"
#include "adslib.h"
#include "extDxfLib.h"
#include "CpMacro.h"

#ifndef _ACR14
#include "dbapserv.h"
#include "migrtion.h"
#endif

struct resbuf *dxf(struct resbuf *rchain, int code)
{
    while((rchain != NULL) && (rchain->restype != code))
        rchain = rchain->rbnext;
    return rchain;
}

//------------------------------------------------------------------------------------------------//

struct resbuf *dxftail(struct resbuf *rb)
{
	if (!rb) return NULL;
	while (rb->rbnext != NULL) rb = rb->rbnext;
	return rb;
}

//------------------------------------------------------------------------------------------------//
int ads_isverticalfont (const TCHAR *fontname)
{
    if (fontname[0] == _T('G'))      return FALSE; /* GOUNGUL */
    else if (fontname[0] == _T('W')) return TRUE; /*  WHGTXT.SHX */
    return TRUE;
}

//------------------------------------------------------------------------------------------------//

int IsHangul (const TCHAR *String)
{
	int i, maxlen, ishan;
    int c1;
    TCHAR *ch;
	TCHAR *Temp = _tcsdup(String);

    maxlen = _tcslen(String);
    for (i = 0; i < maxlen; i++) {
		ch = &Temp[i];
//		ch = &String[i];
        c1 = *ch;
//-- by iknow... 2006.5.11 --//
#if defined(UNICODE) || defined(_UNICODE)
        ishan = (c1 >= 0xac00 && c1 <= 0xD7A3);
#else
		ishan = ((c1 >= 0xFFFFFFB0 && c1 <= 0xFFFFFFC8) || (c1 == 0xFFFFFFA4));
#endif
        //ishan = ((c1 >= 0xFFFFFFB0 && c1 <= 0xFFFFFFC8) || (c1 == 0xFFFFFFA4));
//
        if (ishan)	break;
    }
	free(Temp);
	if(i!=maxlen)
		return TRUE;
	return FALSE;
}
//------------------------------------------------------------------------------------------------//

void ads_textstyle (const TCHAR *stylename, const TCHAR *engfont, const TCHAR *hanfont,
                    ads_real templateheight, ads_real widthfactor)
{
    struct resbuf *buf, *bp, sty, scale;
    ads_real height, h, w;
    TCHAR hs[10], fonts[60], ef[40], hf[40], oldf[60], newf[60];
    int vert;
	TCHAR drive[_MAX_DRIVE], dir[_MAX_DIR];
	TCHAR fname[_MAX_FNAME], ext[_MAX_EXT];
	TCHAR header[20], unifont[20], bigfont[20];

	_tcsset(bigfont, _T('\0'));		//-- by iknow... 2006.4.3 --//
    ads_getvar(_T("DIMSCALE"), &scale);
	height = scale.resval.rreal * templateheight;

	if (_tcslen(hanfont) > 0) {
		_tsplitpath(hanfont, drive, dir, fname, ext);
		_tcscpy(header, fname);
		_tcscpy(bigfont, hanfont);
		vert = ads_isverticalfont(hanfont);
	}
	else {
		// 트루타입폰트 및 영문폰트
		_tsplitpath(engfont, drive, dir, fname, ext);
		_tcscpy(header, fname);
		if (IsHangul(fname) == TRUE) { // 한글 트루타입폰트
			if (_tcscmp(fname, _T("굴림")) == 0) 
				_tcscpy(unifont, _T("Gulim.ttf"));
			else if (_tcscmp(fname, _T("굴림체")) == 0) 
				_tcscpy(unifont, _T("GulimChe.ttf"));
			else if (_tcscmp(fname, _T("궁서")) == 0) 
				_tcscpy(unifont, _T("Gungsuh.ttf"));
			else if (_tcscmp(fname, _T("궁서체")) == 0) 
				_tcscpy(unifont, _T("GungsuhChe.ttf"));
			else if (_tcscmp(fname, _T("돋움")) == 0) 
				_tcscpy(unifont, _T("Dotum.ttf"));
			else if (_tcscmp(fname, _T("돋움체")) == 0) 
				_tcscpy(unifont, _T("DotumChe.ttf"));
			else if (_tcscmp(fname, _T("바탕")) == 0) 
				_tcscpy(unifont, _T("Batang.ttf"));
			else if (_tcscmp(fname, _T("바탕체")) == 0) 
				_tcscpy(unifont, _T("BatangChe.ttf"));
			else _tcscpy(unifont, fname);
			vert = FALSE; 
		}
		else {
			_tcscpy(unifont, engfont);
			vert = TRUE; // 영문 
		}

	}

    ads_rtos(templateheight * 10, 2, 0, hs);
    //strcpy(stylename, header);
    //strcat(stylename, hs);

    _tcscpy(fonts, engfont);
    if (_tcslen(hanfont) > 0) {
        _tcscat(fonts, _T(","));
        _tcscat(fonts, hanfont);
    }

    buf = ads_tblsearch(_T("STYLE"), stylename, 0);
    if (buf == NULL) {
        if (vert == FALSE)
            ads_command(RTSTR, _T("STYLE"),
                        RTSTR,  stylename,
                        RTSTR,  fonts,
                        RTREAL, height,
                        RTREAL, widthfactor,
                        RTSTR, _T(""), RTSTR, _T(""), RTSTR, _T(""), 0);
        else
            ads_command(RTSTR, _T("STYLE"),
                        RTSTR,  stylename,
                        RTSTR,  fonts,
                        RTREAL, height,
                        RTREAL, widthfactor,
						RTSTR, _T(""), RTSTR, _T(""), RTSTR, _T(""), RTSTR, _T(""), 0);
        return;
    }
	
    bp = dxf(buf, 3);
    _tcscpy(ef, bp->resval.rstring);
    bp = dxf(buf, 4);
	if (bp == NULL) _tcsset(hf, _T('\0'));		//-- by iknow... 2006.4.3 --//
    else _tcscpy(hf, bp->resval.rstring);
    bp = dxf(buf, 40);
    h = bp->resval.rreal;
    bp = dxf(buf, 41);
    w = bp->resval.rreal;

	_tcscpy(oldf, ef);
    if (_tcslen(hf) > 0) { 
		_tcscat(oldf, _T(",")); 
		_tcscat(oldf, hf); 
	}

	_tcscpy(newf, unifont);
    if (_tcslen(bigfont) > 0) { 
		_tcscat(newf, _T(",")); 
		_tcscat(newf, bigfont); 
	}

    if ((_tcsicmp(oldf, newf) == 0) &&
		(h == height) &&
        (w == widthfactor)) {
        sty.restype = RTSTR;
        sty.resval.rstring = _tcsdup(stylename);
        ads_setvar(_T("TEXTSTYLE"), &sty);
		free(sty.resval.rstring);
    }
    else {
        if (vert == FALSE) {
            ads_command(RTSTR, _T("STYLE"),
                        RTSTR, stylename,
                        RTSTR, fonts,
                        RTREAL, height,
                        RTREAL, widthfactor,
                        RTSTR, _T(""), RTSTR, _T(""), RTSTR, _T(""), 0);
		}
        else {
            ads_command(RTSTR, _T("STYLE"),
                        RTSTR, stylename,
                        RTSTR, fonts,
                        RTREAL, height,
                        RTREAL, widthfactor,
						RTSTR, _T(""), RTSTR, _T(""), RTSTR, _T(""), RTSTR, _T(""), 0);
		}

    }
	ads_relrb(buf);
}

//------------------------------------------------------------------------------------------------//

int rgbacad(ads_real r, ads_real g, ads_real b)
{
    int i, low, ccol;
    ads_real closest = 1000.0;
    struct r_g_b rc;

    ccol = low = (r == g && r == b) ? 250 : 1;

    for (i = low; i < 256; i++) {
        ads_real cdist;

        acadrgb(i, &rc);
        rc.red -= r;
        rc.green -= g;
        rc.blue -= b;
        cdist = rc.red * rc.red + rc.green * rc.green +
                rc.blue * rc.blue;
        if (cdist < closest) {
            ccol = i;
            if ((closest = cdist) == 0.0)
                break;
        }
    }

    if (ccol == 255)                  // If synonym for white... 
        ccol = 7;                     // ...make simple white. 
    return ccol;
}

//------------------------------------------------------------------------------------------------//

void acadrgb(int hsv, struct r_g_b *rgp)
{
    static ads_real brightfac[5] = {  // Brightness levels 
       1.0, 0.65, 0.5, 0.3, 0.15
      }, halfsat = .5;                // Halfway saturation 
    int ih, vs;
    ads_real h, s, f, value;

    // assert(hsv > 0 || hsv < 256);

    switch (hsv) {
    case BLACK:
        rgp->red   = 0.0;
        rgp->blue  = 0.0;
        rgp->green = 0.0;
        value = 0.0;
        break;

    case RED:
        rgp->red   = SAT;
        rgp->green = 0.0;
        rgp->blue  = 0.0;
        value = 1.0;
        break;

    case YELLOW:
        rgp->red   = SAT;
        rgp->green = SAT;
        rgp->blue  = 0.0;
        value = 1.0;
        break;

    case GREEN:
        rgp->red   = 0.0;
        rgp->green = SAT;
        rgp->blue  = 0.0;
        value = 1.0;
        break;

    case CYAN:
        rgp->red   = 0.0;
        rgp->green = SAT;
        rgp->blue  = SAT;
        value = 1.0;
        break;

    case BLUE:
        rgp->red   = 0.0;
        rgp->green = 0.0;
        rgp->blue  = SAT;
        value = 1.0;
        break;

    case MAGENTA:
        rgp->red   = SAT;
        rgp->green = 0.0;
        rgp->blue  = SAT;
        value = 1.0;
        break;

    case WHITE:
		rgp->red   = SAT;
        rgp->green = SAT;
        rgp->blue  = SAT;
        value = 1.0;
        break;
    case 8: //128 / 255 = 0.5
		rgp->red = rgp->green = rgp->blue = 0.5;
		value = 1.0;
		break;
    case 9: //192 / 255 = 0.75
		rgp->red = rgp->green = rgp->blue = 0.75;
		value = 1.0;
		break;

    default:
        if (hsv > 9 && hsv < 250) {

            ih = (hsv - 10) / 10;     // Integer hue value. 
            if (ih >= 24)             // Range is 0-23. 
                ih -= 24;
            vs = hsv % 10;            // Encoded value and saturation 
            h = ih / 4.;              // Map into range [0.0,6.0) 
            ih = (int)h;              // The integer part. 
            f = h - ih;               // Fractional part. 
            value = brightfac[vs >> 1]; // Value in [0,1] 
            s = vs & 1 ? halfsat : 1.0; // Saturation 

            switch (ih) {
            case 0:
                rgp->red   = 1.0;
                rgp->green = (ads_real) (1.0 - s * (1.0 - f));
                rgp->blue  = (ads_real) (1.0 - s);
                break;

            case 1:
                rgp->red   = (ads_real) (1.0 - s * f);
                rgp->green = 1.0;
                rgp->blue  = (ads_real) (1 - s);
                break;

            case 2:
                rgp->red   = (ads_real) (1.0 - s);
                rgp->green = 1.0;
                rgp->blue  = (ads_real) (1.0 - s *(1.0 - f));
                break;

            case 3:
                rgp->red   = (ads_real) (1.0 - s);
                rgp->green = (ads_real) (1.0 - s * f);
                rgp->blue  = 1.0;
                break;

            case 4:
                rgp->red   = (ads_real) (1.0 - s * (1.0 - f));
                rgp->green = (ads_real) (1.0 - s);
                rgp->blue  = 1.0;
                break;

            case 5:
                rgp->red   = 1.0;
                rgp->green = (ads_real) (1.0 - s);
                rgp->blue  = (ads_real) (1.0 - s * f);
                break;
            }
        } else {
            // Define some extra colours from dark grey to white
            // in the 250 to 255 slots 
            value = 0.33 + (hsv - 250) * 0.134;
            rgp->red   = 1.0;
            rgp->green = 1.0;
            rgp->blue  = 1.0;
        }
        break;                        // Default 
    }
    rgp->red   *= value;              // Apply lightness scale factor 
    rgp->green *= value;              // to components resulting from 
    rgp->blue  *= value;              // hue and saturation. 
}

//------------------------------------------------------------------------------------------------//

int RgbAcad(COLORREF color)
{
	ads_real r, g, b;

	r = (double)GetRValue(color) / 255.0;
	g = (double)GetGValue(color) / 255.0;
	b = (double)GetBValue(color) / 255.0;

	return rgbacad(r, g, b);
}

//------------------------------------------------------------------------------------------------//

COLORREF AcadRgb(int hsv)
{
	struct r_g_b rgb;

	acadrgb(hsv, &rgb);
	return (RGB((int)(rgb.red*255), (int)(rgb.green*255), (int)(rgb.blue*255)));
}

//------------------------------------------------------------------------------------------------//

// begin-lado
void col_numtostr(short ns_col, TCHAR* str)
{
	AcadColorText(ns_col, TRUE, str);
}

void AcadColorText(int colorvalue, BOOL allow, TCHAR* str)
{
	switch(colorvalue)
    {
		case 0   : _tcscpy(str, (allow ? _T("BYBLOCK") : _T("검정색"))); break;
        case 1   : _tcscpy(str, _T("빨간색")); break;
        case 2   : _tcscpy(str, _T("노란색")); break;
        case 3   : _tcscpy(str, _T("초록색")); break;
        case 4   : _tcscpy(str, _T("하늘색")); break;
        case 5   : _tcscpy(str, _T("파란색")); break;
        case 6   : _tcscpy(str, _T("선홍색")); break;
        case 7   : _tcscpy(str, _T("흰색")); break;
        case 256 : _tcscpy(str, _T("BYLAYER")); break;
        default  : _stprintf(str, _T("%d"), colorvalue); break;
    }
}

//-- by iknow... 2006.12.7 --// 추가.
int AcadColorNum(LPCTSTR lpszColor)
{
	if		(_tcscmp(lpszColor, _T("BYBLOCK"))==0)	return 0;
	else if (_tcscmp(lpszColor, _T("빨간색"))==0)	return 1;
	else if (_tcscmp(lpszColor, _T("노란색"))==0)	return 2;
	else if (_tcscmp(lpszColor, _T("초록색"))==0)	return 3;
	else if (_tcscmp(lpszColor, _T("하늘색"))==0)	return 4;
	else if (_tcscmp(lpszColor, _T("파란색"))==0)	return 5;
	else if (_tcscmp(lpszColor, _T("선홍색"))==0)	return 6;
	else if (_tcscmp(lpszColor, _T("흰색"))==0)	return 7;
	else if (_tcscmp(lpszColor, _T("BYLAYER"))==0)	return 256;
	int nVal = _ttoi(lpszColor);
	return (0<=nVal && nVal<=256)?nVal:256;
}



/*
CString AcadColorText(int colorvalue, BOOL allow)
{
	CString text;

	switch (colorvalue) {
	case 0 : //Black or ByBlock
		if (allow) text.Format("ByBlock"); 
		else text.Format("검정색");
		break;
	case 1 : //Red
		text.Format("빨간색");//Format("RED");
		break;
	case 2 : //Yellow
		text.Format("노란색");//Format("YELLOW");
		break;
	case 3 : //Green
		text.Format("초록색");//Format("GREEN");
		break;
	case 4 : //Cyan
		text.Format("하늘색");//Format("CYAN");
		break;
	case 5 : //Blue
		text.Format("파란색");//Format("BLUE");
		break;
	case 6 : //Magenta
		text.Format("선홍색");//Format("MAGENTA");
		break;
	case 7 : //White
		text.Format("흰색");//Format("WHITE");
		break;
	case 256 : text.Format("ByLayer"); break;
	default : text.Format("%d", colorvalue); break;
	}
	return text;
} // added by lado
*/

//------------------------------------------------------------------------------------------------//

void perpendicular(ads_point pt1, ads_point& pt2, double angle, int mode)
{
	ads_point pt3, pt4;

	switch (mode) {
	case 0 : //pt1  Horizontal ... pt2 Vertical...
		ads_polar(pt1, 0, 1000, pt3);
		ads_polar(pt2, DTR(90), 1000, pt4);
		ads_inters(pt1, pt3, pt2, pt4, 0, pt2);
		break;
	case 1 : //pt1 vertical...  pt2 horizontal
		ads_polar(pt1, DTR(90), 1000, pt3);
		ads_polar(pt2, 0, 1000, pt4);
		ads_inters(pt1, pt3, pt2, pt4, 0, pt2);
		break;
	case 2 : //align
		ads_polar(pt1, angle, 1000, pt3);
		angle = RTD(angle);
		angle = angle - 90;
		if (angle < 0) angle = 360 + angle;
		ads_polar(pt2, DTR(angle), 1000, pt4);
		ads_inters(pt1, pt3, pt2, pt4, 0, pt2);
		break;
	}
}

//------------------------------------------------------------------------------------------------//

double alpha90(ads_point pt1, ads_point pt2, ads_point pt3, int mode)
{
	double ang1, ang2, angle;
	ang1 = RTD(ads_angle(pt1, pt2));
	ang2 = RTD(ads_angle(pt1, pt3));
	
	switch (mode) {
	case 0 : //horizontal
			if (ang2 >= 0 && ang2 <= 180) angle = 90;
			else angle = 270;
			break;
	case 1 : //vertical
			if (ang2 >= 90 && ang2 <= 270) angle = 180;
			else angle = 0;
			break;
	case 2 : //align
			ang2 = ang2 + 360-ang1;
			if (ang2 > 360) ang2 -= 360;
			if (ang2 >= 0 && ang2 <= 180)
				angle = ang1 + 90;
			else angle = ang1 - 90;
	}
	if (angle < 0) angle += 360;
	if (angle > 360) angle -= 360;
	angle = DTR(angle);	
	return angle;
}

//------------------------------------------------------------------------------------------------//
Acad::ErrorStatus getLayerColor(LPCTSTR layer, int& color)
{
	AcDbLayerTable* pLayerTable;
    Acad::ErrorStatus err = acdbCurDwg()->getLayerTable(pLayerTable, AcDb::kForRead);
    if (err != Acad::eOk) return err;

	AcDbLayerTableRecord* pRecord;
    err = pLayerTable->getAt(layer, pRecord, AcDb::kForRead, Adesk::kFalse);

	if (err == Acad::eOk) {
		color = pRecord->color().colorIndex();
		pRecord->close();
	}
    pLayerTable->close();
    return err;
}

/*
Acad::ErrorStatus getLayerColor(CString layer, int& color)
{
	AcDbLayerTable* pLayerTable;
    Acad::ErrorStatus err = acdbCurDwg()->getLayerTable(pLayerTable, AcDb::kForRead);
    if (err != Acad::eOk) return err;

	AcDbLayerTableRecord* pRecord;
    err = pLayerTable->getAt(layer.GetBuffer(0), pRecord, AcDb::kForRead, Adesk::kFalse);

	if (err == Acad::eOk) {
		color = pRecord->color().colorIndex();
		pRecord->close();
	}

    pLayerTable->close();

    return err;
}
*/
//------------------------------------------------------------------------------------------------//

COLORREF colorFromAcadString(LPCTSTR layer, LPCTSTR str)
{
	if (!_tcsncmp(str, _T("BYBLOCK"), 10) || !_tcsncmp(str, _T("BLACK"), 10))
		return AcadRgb(0);
	else if (!_tcsncmp(str, _T("빨간색"), 10))
		return AcadRgb(1);
	else if (!_tcsncmp(str, _T("노란색"), 10))
		return AcadRgb(2);
	else if (!_tcsncmp(str, _T("초록색"), 10))
		return AcadRgb(3);
	else if (!_tcsncmp(str, _T("하늘색"), 10))
		return AcadRgb(4);
	else if (!_tcsncmp(str, _T("파란색"), 10))
		return AcadRgb(5);
	else if (!_tcsncmp(str, _T("선홍색"), 10))
		return AcadRgb(6);
	else if (!_tcsncmp(str, _T("흰색"), 10))
		return AcadRgb(7);
	else if (!_tcsncmp(str, _T("BYLAYER"), 10)) {
		Acad::ErrorStatus es;
		int color;
		es = getLayerColor(layer, color);
		if (es == Acad::eOk) 
			return AcadRgb(color);
	} else {
		int color = _ttoi(str);
		if (color >= 0 && color < 256)
			return AcadRgb(color);
	}
	return RGB(0, 0, 0);
}

/*
COLORREF colorFromAcadString(CString layer, CString str)
{
	if (!str.CompareNoCase("BYBLOCK") || !str.CompareNoCase("BLACK"))
		return AcadRgb(0);
	else if (!str.CompareNoCase("빨간색")) 
		return AcadRgb(1); 
	else if (!str.CompareNoCase("노란색"))
		return AcadRgb(2);
	else if (!str.CompareNoCase("초록색"))
		return AcadRgb(3);
	else if (!str.CompareNoCase("하늘색"))
		return AcadRgb(4);
	else if (!str.CompareNoCase("파란색")) 
		return AcadRgb(5);
	else if (!str.CompareNoCase("선홍색"))
		return AcadRgb(6);
	else if (!str.CompareNoCase("흰색")) 
		return AcadRgb(7);
	else if (!str.CompareNoCase("BYLAYER")) {
		Acad::ErrorStatus es;
		int color;
		es = getLayerColor(layer, color);
		if (es == Acad::eOk) 
			return AcadRgb(color);
	} else {
		int color = atoi(str.GetBuffer(0));
		if (color >= 0 && color < 256)
			return AcadRgb(color);
	}

	return RGB(0, 0, 0);
}
*/
