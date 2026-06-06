#include "stdafx.h"
#include "AcadColor.h"
#include "stdlib.h"
#include "string.h"

struct r_g_b {                        /* RGB colour description */
        double RED, GREEN, BLUE;
};
#ifdef min
#undef  min
#endif
#define min(a,b)    ((a)<(b) ? (a) : (b))
#ifdef max
#undef  max
#endif
#define max(a,b)    ((a)>(b) ? (a) : (b))

#define         ACAD_BLOCK           0
#define         ACAD_RED             1
#define         ACAD_YELLOW          2
#define         ACAD_GREEN           3
#define         ACAD_CYAN            4
#define         ACAD_BLUE            5
#define         ACAD_MAGENTA         6
#define         ACAD_WHITE           7

#define         SAT             1.0

static void rgb_hsv(double r, double g, double b, 
		double *h, double *s, double *v)
{
    double imax = max(r, max(g, b)),
             imin = min(r, min(g, b)),
             rc, gc, bc;

    *v = imax;
    if (imax != 0)
        *s = (imax - imin) / imax;
    else
        *s = 0;

    if (*s == 0) {
        *h = -1;
    } else {
        rc = (imax - r) / (imax - imin);
        gc = (imax - g) / (imax - imin);
        bc = (imax - b) / (imax - imin);
        if (r == imax)
            *h = bc - gc;
        else if (g == imax)
            *h = 2.0 + rc - bc;
        else
            *h = 4.0 + gc - rc;
        *h *= 60.0;
        if (*h < 0.0)
            *h += 360.0;
    }
}

static void acadrgb(int hsv, struct r_g_b *rgp)
{
    static double brightfac[5] = {  /* Brightness levels */
       1.0, 0.65, 0.5, 0.3, 0.15
      }, halfsat = .5;                /* Halfway saturation */
    int ih, vs;
    double h, s, f, value;

    // assert(hsv > 0 || hsv < 256);

    switch (hsv) {
    case ACAD_BLOCK:
        rgp->RED   = 0.0;
        rgp->BLUE  = 0.0;
        rgp->GREEN = 0.0;
        value = 0.0;
        break;

    case ACAD_RED:
        rgp->RED   = SAT;
        rgp->GREEN = 0.0;
        rgp->BLUE  = 0.0;
        value = 1.0;
        break;

    case ACAD_YELLOW:
        rgp->RED   = SAT;
        rgp->GREEN = SAT;
        rgp->BLUE  = 0.0;
        value = 1.0;
        break;

    case ACAD_GREEN:
        rgp->RED   = 0.0;
        rgp->GREEN = SAT;
        rgp->BLUE  = 0.0;
        value = 1.0;
        break;

    case ACAD_CYAN:
        rgp->RED   = 0.0;
        rgp->GREEN = SAT;
        rgp->BLUE  = SAT;
        value = 1.0;
        break;

    case ACAD_BLUE:
        rgp->RED   = 0.0;
        rgp->GREEN = 0.0;
        rgp->BLUE  = SAT;
        value = 1.0;
        break;

    case ACAD_MAGENTA:
        rgp->RED   = SAT;
        rgp->GREEN = 0.0;
        rgp->BLUE  = SAT;
        value = 1.0;
        break;

    case ACAD_WHITE:
		rgp->RED   = SAT;
        rgp->GREEN = SAT;
        rgp->BLUE  = SAT;
        value = 1.0;
        break;
    case 8: //128 / 255 = 0.5
		rgp->RED = rgp->GREEN = rgp->BLUE = 0.5;
		value = 1.0;
		break;
    case 9: //192 / 255 = 0.75
		rgp->RED = rgp->GREEN = rgp->BLUE = 0.75;
		value = 1.0;
		break;

    default:
        if (hsv > 9 && hsv < 250) {

            ih = (hsv - 10) / 10;     /* Integer hue value. */
            if (ih >= 24)             /* Range is 0-23. */
                ih -= 24;
            vs = hsv % 10;            /* Encoded value and saturation */
            h = ih / 4.;              /* Map into range [0.0,6.0) */
            ih = (int)h;              /* The integer part. */
            f = h - ih;               /* Fractional part. */
            value = brightfac[vs >> 1]; /* Value in [0,1] */
            s = vs & 1 ? halfsat : 1.0; /* Saturation */

            switch (ih) {
            case 0:
                rgp->RED   = 1.0;
                rgp->GREEN = (double) (1.0 - s * (1.0 - f));
                rgp->BLUE  = (double) (1.0 - s);
                break;

            case 1:
                rgp->RED   = (double) (1.0 - s * f);
                rgp->GREEN = 1.0;
                rgp->BLUE  = (double) (1 - s);
                break;

            case 2:
                rgp->RED   = (double) (1.0 - s);
                rgp->GREEN = 1.0;
                rgp->BLUE  = (double) (1.0 - s *(1.0 - f));
                break;

            case 3:
                rgp->RED   = (double) (1.0 - s);
                rgp->GREEN = (double) (1.0 - s * f);
                rgp->BLUE  = 1.0;
                break;

            case 4:
                rgp->RED   = (double) (1.0 - s * (1.0 - f));
                rgp->GREEN = (double) (1.0 - s);
                rgp->BLUE  = 1.0;
                break;

            case 5:
                rgp->RED   = 1.0;
                rgp->GREEN = (double) (1.0 - s);
                rgp->BLUE  = (double) (1.0 - s * f);
                break;
            }
        } else {
            /* Define some extra colours from dark grey to ACAD_WHITE
               in the 250 to 255 slots */
            value = 0.33 + (hsv - 250) * 0.134;
            rgp->RED   = 1.0;
            rgp->GREEN = 1.0;
            rgp->BLUE  = 1.0;
        }
        break;                        /* Default */
    }
    rgp->RED   *= value;              /* Apply lightness scale factor */
    rgp->GREEN *= value;              /* to components resulting from */
    rgp->BLUE  *= value;              /* hue and saturation. */
}

static int rgbacad(double r, double g, double b)
{
    int i, low, ccol;
    double closest = 1000.0;
    struct r_g_b rc;

    ccol = low = (r == g && r == b) ? 250 : 1;

    for (i = low; i < 256; i++) {
        double cdist;

        acadrgb(i, &rc);
        rc.RED -= r;
        rc.GREEN -= g;
        rc.BLUE -= b;
        cdist = rc.RED * rc.RED + rc.GREEN * rc.GREEN +
                rc.BLUE * rc.BLUE;
        if (cdist < closest) {
            ccol = i;
            if ((closest = cdist) == 0.0)
                break;
        }
    }
    if (ccol == 255)                  /* If synonym for ACAD_WHITE... */
        ccol = 7;                     /* ...make simple ACAD_WHITE. */
    return ccol;
}

int RgbAcad(COLORREF color)
{
	double r, g, b;

	r = (double)GetRValue(color) / 255.0;
	g = (double)GetGValue(color) / 255.0;
	b = (double)GetBValue(color) / 255.0;

	return rgbacad(r, g, b);
}

COLORREF AcadRgb(int hsv)
{
	struct r_g_b rgb;

	acadrgb(hsv, &rgb);
	return (RGB((int)(rgb.RED*255), (int)(rgb.GREEN*255), (int)(rgb.BLUE*255)));
}

CString AcadColorText(int colorvalue, BOOL BYBLOCK)
{
	CString text;

	switch (colorvalue) {
	case 0 : //Black or ByBlock
		if (BYBLOCK) text.Format(_T("ByBlock"));  // Unicode 2006.05
		else text.Format(_T("검정색")); // Unicode 2006.05
		break;
	case 1 : //Red
		text.Format(_T("빨간색"));//Format("RED"); // Unicode 2006.05
		break;
	case 2 : //Yellow
		text.Format(_T("노란색"));//Format("YELLOW"); // Unicode 2006.05
		break;
	case 3 : //Green
		text.Format(_T("초록색"));//Format("GREEN"); // Unicode 2006.05
		break;
	case 4 : //Cyan
		text.Format(_T("하늘색"));//Format("CYAN"); // Unicode 2006.05
		break;
	case 5 : //Blue
		text.Format(_T("파란색"));//Format("BLUE"); // Unicode 2006.05
		break;
	case 6 : //Magenta
		text.Format(_T("선홍색"));//Format("MAGENTA"); // Unicode 2006.05
		break;
	case 7 : //White
		text.Format(_T("흰색"));//Format("WHITE"); // Unicode 2006.05
		break;
	case 256 : text.Format(_T("ByLayer")); break; // Unicode 2006.05
	default : text.Format(_T("%d"), colorvalue); break; // Unicode 2006.05
	}
	return text;
}

#include "layer.h"
COLORREF GetRGBColor(int acadcolor, CString LAYER)
{
	COLORREF color;
	int layercolor = acadLayer::getLayerColor(LAYER.GetBuffer(LAYER.GetLength()));

	if (acadcolor == 0 || acadcolor == 256) //BYBLOCK or BYLAYER
		color = AcadRgb(layercolor); //layer color로 구하기....
	else color = AcadRgb(acadcolor);
	return color;
}
